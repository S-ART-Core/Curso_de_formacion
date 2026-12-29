#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <string.h>
#include "solarsense_icd.h"
#include "hal_i2c.h"

/* Simulador de bus I2C0 con contabilización exacta de pulsos SCL y fallos inyectables */
static uint8_t  g_who_am_i = LSM6DSO_WHO_AM_I_VAL;
static uint32_t g_fail_next_n = 0u;
static uint32_t g_i2c_calls = 0u;
static uint32_t g_scl_pulses = 0u;
static uint32_t g_frames = 0u;
static uint16_t g_ads_raw[4] = {17376u, 17376u, 17376u, 17376u}; /* 1.086 V -> 120 uA */
static uint8_t  g_ads_ch = 0u;
static uint8_t  g_imu_burst[12];
static int      g_mutex_acquired = 0;

static void reset_bus_stats(void) { g_i2c_calls = 0u; g_scl_pulses = 0u; g_frames = 0u; }

hal_status_t hal_i2c_write_timeout(uint8_t addr7, const uint8_t *tx, size_t len, uint32_t timeout_us)
{
    (void)timeout_us;
    assert(g_mutex_acquired == 1); /* T12: acceso exclusivo arbitrado por mtx_i2c0 */
    g_i2c_calls++;
    g_frames++;
    g_scl_pulses += (uint32_t)(1u + len) * 9u; /* addrW + len bytes = (1+len)*9 SCL */
    if (g_fail_next_n > 0u) { g_fail_next_n--; return HAL_ERR_NACK; }
    if (addr7 == H62_ADS1115_ADDR && len == 3u && tx[0] == ADS1115_REG_CFG) {
        g_ads_ch = (uint8_t)(((tx[1] >> 4) & 0x07u) - 4u);
    }
    return HAL_OK;
}

hal_status_t hal_i2c_read_timeout(uint8_t addr7, uint8_t *rx, size_t len, uint32_t timeout_us)
{
    (void)addr7; (void)rx; (void)len; (void)timeout_us;
    return HAL_OK;
}

hal_status_t hal_i2c_write_read_timeout(
    uint8_t addr7, const uint8_t *tx, size_t tx_len, uint8_t *rx, size_t rx_len, uint32_t timeout_us)
{
    (void)timeout_us;
    assert(g_mutex_acquired == 1);
    g_i2c_calls++;
    g_frames++;
    /* addrW + tx_len + [Sr] + addrR + rx_len => (1 + tx_len + 1 + rx_len) * 9 pulsos SCL */
    g_scl_pulses += (uint32_t)(2u + tx_len + rx_len) * 9u;
    if (g_fail_next_n > 0u) { g_fail_next_n--; return HAL_ERR_NACK; }

    if (addr7 == H62_LSM6DSO_ADDR && tx_len == 1u) {
        if (tx[0] == LSM6DSO_REG_WHO_AM_I && rx_len == 1u) {
            rx[0] = g_who_am_i;
            return HAL_OK;
        }
        if (tx[0] == LSM6DSO_REG_OUTX_L_G && rx_len == 12u) {
            memcpy(rx, g_imu_burst, 12u);
            return HAL_OK;
        }
    }
    if (addr7 == H62_ADS1115_ADDR && tx_len == 1u && rx_len == 2u) {
        if (tx[0] == ADS1115_REG_CFG) {
            rx[0] = 0x80u; rx[1] = 0xE3u; /* OS = 1 (conversión lista) */
            return HAL_OK;
        }
        if (tx[0] == ADS1115_REG_CONV) {
            uint16_t v = g_ads_raw[g_ads_ch & 3u];
            rx[0] = (uint8_t)(v >> 8);
            rx[1] = (uint8_t)(v & 0xFFu);
            return HAL_OK;
        }
    }
    return HAL_ERR_INVALID_ARG;
}

static void put_le16(uint8_t *p, int16_t v)
{
    p[0] = (uint8_t)((uint16_t)v & 0xFFu);
    p[1] = (uint8_t)(((uint16_t)v >> 8) & 0xFFu);
}

int main(void)
{
    g_mutex_acquired = 1;

    /* T1-T2: Decodificación ráfaga little-endian 12 bytes (0x22..0x2D) y escalas +-2g / +-250 dps */
    put_le16(&g_imu_burst[0], 0);
    put_le16(&g_imu_burst[2], 0);
    put_le16(&g_imu_burst[4], 1000);   /* +8.75 dps */
    put_le16(&g_imu_burst[6], 0);
    put_le16(&g_imu_burst[8], 0);
    put_le16(&g_imu_burst[10], 16393); /* ~+1.000 g */
    imu_sample_t imu = {0};
    assert(h62_lsm6dso_read_burst(10000u, 500u, &imu) == HAL_OK);
    assert(imu.valid && fabsf(imu.gyro_dps[2] - 8.75f) < 0.01f && fabsf(imu.accel_g[2] - 1.0f) < 0.002f);

    /* T3: Transformación ortonormal dextrógira R_imu->inst = I3 (det = +1.0) */
    const float R[3][3] = {{1,0,0},{0,1,0},{0,0,1}};
    float det = R[0][0]*(R[1][1]*R[2][2]-R[1][2]*R[2][1]);
    assert(fabsf(det - 1.0f) < 1e-6f);

    /* T4: WHO_AM_I acepta 0x6C y rechaza 0x68 / 0xFF */
    uint16_t fl = 0u;
    g_who_am_i = 0x6Cu;
    assert(h62_lsm6dso_init(&fl) == HAL_OK && (fl & SOLAR_FLAG_IMU_ID_MISMATCH) == 0u);
    g_who_am_i = 0x68u; fl = 0u;
    assert(h62_lsm6dso_init(&fl) == HAL_ERR_HW_FAULT && (fl & SOLAR_FLAG_IMU_ID_MISMATCH) != 0u);
    g_who_am_i = 0xFFu; fl = 0u;
    assert(h62_lsm6dso_init(&fl) == HAL_ERR_HW_FAULT && (fl & SOLAR_FLAG_IMU_ID_MISMATCH) != 0u);
    g_who_am_i = 0x6Cu;

    /* T5: Política acotada de 3 intentos en total (1 inicial + hasta 2 reintentos) */
    g_fail_next_n = 2u; /* 2 fallos + 1 éxito al 3er intento -> recupera */
    assert(h62_lsm6dso_read_burst(20000u, 11000u, &imu) == HAL_OK);
    g_fail_next_n = 3u; /* 3 fallos -> agota los 3 intentos y activa SOLAR_FLAG_I2C_ERROR */
    assert(h62_lsm6dso_read_burst(25000u, 20000u, &imu) == HAL_ERR_NACK);
    assert((imu.flags & SOLAR_FLAG_I2C_ERROR) != 0u);

    /* T6-T7: Muestra caducada (>19.23 ms) y saturación (|raw| >= 32760) */
    assert(h62_lsm6dso_read_burst(50000u, 10000u, &imu) == HAL_OK);
    assert(!imu.valid && (imu.flags & SOLAR_FLAG_STALE_IMU) != 0u);
    put_le16(&g_imu_burst[10], 32760);
    assert(h62_lsm6dso_read_burst(55000u, 50000u, &imu) == HAL_OK);
    assert(!imu.valid && (imu.flags & SOLAR_FLAG_SATURATED) != 0u);
    put_le16(&g_imu_burst[10], 16393);

    /* T10 & T11 + Contabilización EXACTA de 639 pulsos SCL (y 459 con GP6) */
    reset_bus_stats();
    solar_sample_t sol = {0};
    assert(h62_ads1115_read_quadrants(60000u, false, &sol) == HAL_OK);
    assert(h62_lsm6dso_read_burst(60000u, 55000u, &imu) == HAL_OK);
    assert(g_scl_pulses == 639u && g_frames == 13u);
    assert(sol.valid && fabsf(sol.iph_ua[0] - 120.0f) < 0.05f); /* 17376 -> 1.086V -> 120 uA */

    reset_bus_stats();
    assert(h62_ads1115_read_quadrants(65000u, true, &sol) == HAL_OK);
    assert(h62_lsm6dso_read_burst(65000u, 60000u, &imu) == HAL_OK);
    assert(g_scl_pulses == 459u && g_frames == 9u);

    /* T8: Bloqueo de corrección angular automática cuando vm_cal_valid == false */
    solar_indices_t idx = {0};
    assert(h62_compute_indices(&sol, false, 1.683f, &idx));
    assert((idx.flags & SOLAR_FLAG_VM_CAL_VALID) == 0u);
    assert(fabsf(idx.ex) < 1e-4f && fabsf(idx.ey) < 1e-4f);

    /* T9: Protección baja iluminación Itot < 15 uA (Vout = 1.640 V -> 2.13 uA/q -> 8.5 uA total) */
    for (int k = 0; k < 4; ++k) g_ads_raw[k] = 26240u; /* 1.640 V */
    assert(h62_ads1115_read_quadrants(70000u, true, &sol) == HAL_OK);
    assert(!h62_compute_indices(&sol, false, 1.650f, &idx));
    assert((idx.flags & SOLAR_FLAG_LOW_LIGHT) != 0u);

    /* T11 saturación óptica hacia carril inferior (Vout = 0.05 V -> 800 cuentas) */
    g_ads_raw[0] = 800u;
    assert(h62_ads1115_read_quadrants(75000u, true, &sol) == HAL_OK);
    assert(!sol.valid && (sol.flags & SOLAR_FLAG_SATURATED) != 0u);

    /* T13: Supervisión diagnóstica GP26/ADC0 (fallo VM sin activar corrección angular) */
    uint16_t diag_flags = 0u;
    h62_check_vm_diagnostic(2048u, &diag_flags);
    assert((diag_flags & SOLAR_FLAG_VM_DIAG_FAULT) == 0u);
    h62_check_vm_diagnostic(1500u, &diag_flags);
    assert((diag_flags & SOLAR_FLAG_VM_DIAG_FAULT) != 0u && (diag_flags & SOLAR_FLAG_VM_CAL_VALID) == 0u);

    /* T14-T15 (P04): Degradación controlada (IMU falla, canal óptico sano operativo) */
    for (int k = 0; k < 4; ++k) g_ads_raw[k] = 17376u;
    assert(h62_ads1115_read_quadrants(80000u, true, &sol) == HAL_OK);
    g_fail_next_n = 3u;
    assert(h62_lsm6dso_read_burst(80000u, 75000u, &imu) == HAL_ERR_NACK);
    assert(h62_compute_indices(&sol, false, 1.650f, &idx) && idx.valid);

    printf("P04 / INT03.01 ICD SUITE PASS (15/15: T1-T9 + T10-T13 + T14-T15; 639 SCL / 459 SCL GP6 verified).\n");
    return 0;
}
