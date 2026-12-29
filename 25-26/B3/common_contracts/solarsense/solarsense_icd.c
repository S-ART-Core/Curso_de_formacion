#include "solarsense_icd.h"
#include "../hal/hal_i2c.h"
#include <math.h>
#include <stdlib.h>

static hal_status_t i2c_wr_retry(uint8_t addr, const uint8_t *tx, size_t len)
{
    hal_status_t st = HAL_ERR_TIMEOUT;
    for (uint32_t attempt = 0u; attempt < H62_I2C_MAX_RETRIES; ++attempt) {
        st = hal_i2c_write_timeout(addr, tx, len, H62_I2C_TIMEOUT_US);
        if (st == HAL_OK) return HAL_OK;
    }
    return st;
}

static hal_status_t i2c_wrrd_retry(uint8_t addr, const uint8_t *tx, size_t tx_len, uint8_t *rx, size_t rx_len)
{
    hal_status_t st = HAL_ERR_TIMEOUT;
    for (uint32_t attempt = 0u; attempt < H62_I2C_MAX_RETRIES; ++attempt) {
        st = hal_i2c_write_read_timeout(addr, tx, tx_len, rx, rx_len, H62_I2C_TIMEOUT_US);
        if (st == HAL_OK) return HAL_OK;
    }
    return st;
}

hal_status_t h62_lsm6dso_init(uint16_t *out_flags)
{
    uint8_t reg = LSM6DSO_REG_WHO_AM_I;
    uint8_t who = 0u;
    hal_status_t st = i2c_wrrd_retry(H62_LSM6DSO_ADDR, &reg, 1u, &who, 1u);
    if (st != HAL_OK) {
        if (out_flags) *out_flags |= SOLAR_FLAG_I2C_ERROR;
        return st;
    }
    if (who != LSM6DSO_WHO_AM_I_VAL) {
        if (out_flags) *out_flags |= SOLAR_FLAG_IMU_ID_MISMATCH;
        return HAL_ERR_HW_FAULT;
    }
    const uint8_t sw_rst[2] = {LSM6DSO_REG_CTRL3_C, 0x01u};
    const uint8_t bdu_inc[2] = {LSM6DSO_REG_CTRL3_C, 0x44u};
    const uint8_t i3c_dis[2] = {LSM6DSO_REG_CTRL9_XL, 0x02u};
    const uint8_t xl_cfg[2]  = {LSM6DSO_REG_CTRL1_XL, 0x40u};
    const uint8_t g_cfg[2]   = {LSM6DSO_REG_CTRL2_G, 0x40u};
    const uint8_t int1_cfg[2]= {LSM6DSO_REG_INT1_CTRL, 0x03u};
    if ((st = i2c_wr_retry(H62_LSM6DSO_ADDR, sw_rst, 2u)) != HAL_OK) return st;
    if ((st = i2c_wr_retry(H62_LSM6DSO_ADDR, bdu_inc, 2u)) != HAL_OK) return st;
    if ((st = i2c_wr_retry(H62_LSM6DSO_ADDR, i3c_dis, 2u)) != HAL_OK) return st;
    if ((st = i2c_wr_retry(H62_LSM6DSO_ADDR, xl_cfg, 2u)) != HAL_OK) return st;
    if ((st = i2c_wr_retry(H62_LSM6DSO_ADDR, g_cfg, 2u)) != HAL_OK) return st;
    if ((st = i2c_wr_retry(H62_LSM6DSO_ADDR, int1_cfg, 2u)) != HAL_OK) return st;
    return HAL_OK;
}

void h62_lsm6dso_decode_burst(const uint8_t raw12[12], imu_sample_t *out)
{
    /* Little-endian 16 bits con signo + R_imu->inst = I3 (det = +1.0) */
    bool sat = false;
    for (int i = 0; i < 3; ++i) {
        int16_t g = (int16_t)((uint16_t)raw12[2*i] | ((uint16_t)raw12[2*i + 1] << 8));
        int16_t a = (int16_t)((uint16_t)raw12[6 + 2*i] | ((uint16_t)raw12[6 + 2*i + 1] << 8));
        out->gyro_raw[i] = g;
        out->accel_raw[i] = a;
        out->gyro_dps[i] = (float)g * LSM6DSO_GYRO_DPS_LSB;
        out->accel_g[i]  = (float)a * LSM6DSO_ACCEL_G_LSB;
        if (abs((int)g) >= H62_RAW_SAT_THRESH || abs((int)a) >= H62_RAW_SAT_THRESH) {
            sat = true;
        }
    }
    if (sat) {
        out->flags |= SOLAR_FLAG_SATURATED;
        out->valid = false;
    } else {
        out->flags |= SOLAR_FLAG_VALID;
        out->valid = true;
    }
}

hal_status_t h62_lsm6dso_read_burst(uint32_t now_us, uint32_t last_sample_us, imu_sample_t *out)
{
    if (!out) return HAL_ERR_INVALID_ARG;
    out->timestamp_us = now_us;
    out->flags = 0u;
    out->valid = false;

    uint8_t reg = LSM6DSO_REG_OUTX_L_G;
    uint8_t buf[12] = {0};
    hal_status_t st = i2c_wrrd_retry(H62_LSM6DSO_ADDR, &reg, 1u, buf, 12u);
    if (st != HAL_OK) {
        out->flags |= SOLAR_FLAG_I2C_ERROR;
        return st;
    }
    h62_lsm6dso_decode_burst(buf, out);
    if ((uint32_t)(now_us - last_sample_us) > H62_IMU_STALE_US) {
        out->flags |= SOLAR_FLAG_STALE_IMU;
        out->valid = false;
    }
    return HAL_OK;
}

hal_status_t h62_ads1115_read_quadrants(uint32_t now_us, bool use_gp6_drdy, solar_sample_t *out)
{
    if (!out) return HAL_ERR_INVALID_ARG;
    out->timestamp_us = now_us;
    out->flags = 0u;
    out->valid = true;

    /* MUX single-ended AIN0..AIN3 = 0x4, 0x5, 0x6, 0x7; PGA=+-2.048V (010); 860 SPS (111); OS=1 */
    for (uint8_t ch = 0u; ch < 4u; ++ch) {
        uint16_t cfg = (uint16_t)(0x8000u | ((uint16_t)(4u + ch) << 12) | (0x2u << 9) | 0x0100u | 0x00E3u);
        uint8_t wr[3] = {ADS1115_REG_CFG, (uint8_t)(cfg >> 8), (uint8_t)(cfg & 0xFFu)};
        hal_status_t st = i2c_wr_retry(H62_ADS1115_ADDR, wr, 3u);
        if (st != HAL_OK) {
            out->flags |= SOLAR_FLAG_I2C_ERROR;
            out->valid = false;
            return st;
        }
        if (!use_gp6_drdy) {
            uint8_t reg_cfg = ADS1115_REG_CFG;
            uint8_t poll[2] = {0};
            st = i2c_wrrd_retry(H62_ADS1115_ADDR, &reg_cfg, 1u, poll, 2u);
            if (st != HAL_OK) {
                out->flags |= SOLAR_FLAG_I2C_ERROR;
                out->valid = false;
                return st;
            }
        }
        uint8_t reg_conv = ADS1115_REG_CONV;
        uint8_t rx[2] = {0};
        st = i2c_wrrd_retry(H62_ADS1115_ADDR, &reg_conv, 1u, rx, 2u);
        if (st != HAL_OK) {
            out->flags |= SOLAR_FLAG_I2C_ERROR;
            out->valid = false;
            return st;
        }
        int16_t raw = (int16_t)(((uint16_t)rx[0] << 8) | (uint16_t)rx[1]);
        out->raw_q[ch] = raw;
        float vout = (float)raw * ADS1115_PGA_2V048_LSB_V;
        /* Cátodo común de D1 a +3V3: Vout = VM - Iph * Rf */
        float iph_ua = ((H62_VM_NOM_V - vout) / H62_RF_OHM) * 1.0e6f;
        out->iph_ua[ch] = iph_ua;
        /* Saturación hacia carril inferior (~0.05 V => ~800 cuentas) o fuera de rango ADC */
        if (vout <= 0.06f || raw <= 0 || abs((int)raw) >= H62_RAW_SAT_THRESH) {
            out->flags |= SOLAR_FLAG_SATURATED;
            out->valid = false;
        }
    }
    if (out->valid) out->flags |= SOLAR_FLAG_VALID;
    return HAL_OK;
}

bool h62_compute_indices(const solar_sample_t *s, bool vm_cal_valid, float vm_meas_v, solar_indices_t *out)
{
    (void)vm_meas_v;
    if (!s || !out) return false;
    out->timestamp_us = s->timestamp_us;
    out->flags = s->flags;
    out->valid = false;
    out->ex = 0.0f;
    out->ey = 0.0f;

    /* T8 / REQ-DIAG-01: si vm_cal_valid == false, corrección angular automática deshabilitada */
    if (!vm_cal_valid) {
        out->flags &= (uint16_t)(~SOLAR_FLAG_VM_CAL_VALID);
    } else {
        out->flags |= SOLAR_FLAG_VM_CAL_VALID;
    }

    if (!s->valid) return false;

    float q1 = s->iph_ua[0], q2 = s->iph_ua[1], q3 = s->iph_ua[2], q4 = s->iph_ua[3];
    float itot = q1 + q2 + q3 + q4;
    out->itot_ua = itot;

    /* T9: protección frente a denominador nulo y baja iluminación óptica (Itot < 15 uA) */
    if (itot < H62_ITOT_MIN_UA || itot <= 1e-6f) {
        out->flags |= SOLAR_FLAG_LOW_LIGHT;
        return false;
    }
    float east = q1 + q4;
    float west = q2 + q3;
    float north = q1 + q2;
    float south = q3 + q4;
    out->ex = (east - west) / itot;
    out->ey = (north - south) / itot;
    out->flags |= SOLAR_FLAG_VALID;
    out->valid = true;
    return true;
}

void h62_check_vm_diagnostic(uint16_t rp2040_adc0_raw, uint16_t *flags)
{
    /* Supervisión puramente diagnóstica de GP26/ADC0 (nominal 2048 +- 250 cuentas -> ~1.45..1.85 V) */
    if (!flags) return;
    if (rp2040_adc0_raw < 1800u || rp2040_adc0_raw > 2300u) {
        *flags |= SOLAR_FLAG_VM_DIAG_FAULT;
    }
}
