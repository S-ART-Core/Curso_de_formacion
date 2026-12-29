/* Configuración y adquisición de datos de los sensores de SolarSense
 * mediante un bus I2C simulado. */
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>

#define SS_ADS1115_ADDR 0x48U
#define SS_ADS1115_REG_CONV 0x00U
#define SS_ADS1115_REG_CFG 0x01U

#define SS_LSM6DSO_ADDR 0x6AU
#define SS_LSM6DSO_REG_WHOAMI 0x0FU
#define SS_LSM6DSO_REG_CTRL3 0x12U
#define SS_LSM6DSO_REG_CTRL9 0x18U
#define SS_LSM6DSO_REG_OUTX_L 0x28U
#define SS_LSM6DSO_WHOAMI_VAL 0x6CU

#define SS_MAX_ATTEMPTS 3U /* 1 intento inicial + hasta 2 reintentos */

typedef struct {
    bool transient_nack_once;
    bool permanent_fault;
    uint8_t ads_cfg[2];
    uint8_t imu_ctrl3;
    uint8_t imu_ctrl9;
    uint8_t ads_conv_be[2];
    uint8_t imu_ax_le[2];
} mock_i2c_bus_t;

static bool mock_i2c_write_reg(mock_i2c_bus_t *bus, uint8_t addr, uint8_t reg,
                               const uint8_t *data, uint32_t len) {
    bool ok = false;
    if ((bus != NULL) && (data != NULL) && (!bus->permanent_fault)) {
        if ((addr == SS_ADS1115_ADDR) && (reg == SS_ADS1115_REG_CFG) && (len == 2U)) {
            bus->ads_cfg[0] = data[0];
            bus->ads_cfg[1] = data[1];
            ok = true;
        } else if ((addr == SS_LSM6DSO_ADDR) && (reg == SS_LSM6DSO_REG_CTRL3) && (len == 1U)) {
            bus->imu_ctrl3 = data[0];
            ok = true;
        } else if ((addr == SS_LSM6DSO_ADDR) && (reg == SS_LSM6DSO_REG_CTRL9) && (len == 1U)) {
            bus->imu_ctrl9 = data[0];
            ok = true;
        }
    }
    return ok;
}

static bool mock_i2c_read_reg(mock_i2c_bus_t *bus, uint8_t addr, uint8_t reg,
                              uint8_t *dst, uint32_t len) {
    bool ok = false;
    if ((bus != NULL) && (dst != NULL) && (!bus->permanent_fault)) {
        if ((addr == SS_LSM6DSO_ADDR) && (reg == SS_LSM6DSO_REG_WHOAMI) && (len == 1U)) {
            if (bus->transient_nack_once) {
                bus->transient_nack_once = false;
            } else {
                dst[0] = SS_LSM6DSO_WHOAMI_VAL;
                ok = true;
            }
        } else if ((addr == SS_ADS1115_ADDR) && (reg == SS_ADS1115_REG_CONV) && (len == 2U)) {
            dst[0] = bus->ads_conv_be[0];
            dst[1] = bus->ads_conv_be[1];
            ok = true;
        } else if ((addr == SS_LSM6DSO_ADDR) && (reg == SS_LSM6DSO_REG_OUTX_L) && (len == 2U)) {
            dst[0] = bus->imu_ax_le[0];
            dst[1] = bus->imu_ax_le[1];
            ok = true;
        }
    }
    return ok;
}

static bool i2c_read_bounded(mock_i2c_bus_t *bus, uint8_t addr, uint8_t reg,
                             uint8_t *dst, uint32_t len) {
    bool ok = false;
    uint32_t attempt = 0U;
    /* Contamos los intentos fallidos para limitar el número de accesos al bus. */
    while ((!ok) && (attempt < SS_MAX_ATTEMPTS)) {
        ok = mock_i2c_read_reg(bus, addr, reg, dst, len);
        attempt++;
    }
    return ok;
}

int main(void) {
    mock_i2c_bus_t bus = {true, false, {0U, 0U}, 0U, 0U, {0x3EU, 0x80U}, {0x00U, 0x40U}};
    const uint8_t ads_cfg[2] = {0xC4U, 0x83U}; /* PGA +-2.048 V, modo single-shot */
    const uint8_t ctrl3_bdu = 0x44U;           /* BDU=1, IF_INC=1 */
    const uint8_t ctrl9_noi3c = 0x02U;         /* I3C_disable=1 */
    uint8_t whoami = 0U;
    uint8_t ads_raw[2] = {0U, 0U};
    uint8_t imu_raw[2] = {0U, 0U};
    int status = 1;

    bool cfg_ok = mock_i2c_write_reg(&bus, SS_ADS1115_ADDR, SS_ADS1115_REG_CFG, ads_cfg, 2U) &&
                  mock_i2c_write_reg(&bus, SS_LSM6DSO_ADDR, SS_LSM6DSO_REG_CTRL3, &ctrl3_bdu, 1U) &&
                  mock_i2c_write_reg(&bus, SS_LSM6DSO_ADDR, SS_LSM6DSO_REG_CTRL9, &ctrl9_noi3c, 1U);
    bool rd_ok = i2c_read_bounded(&bus, SS_LSM6DSO_ADDR, SS_LSM6DSO_REG_WHOAMI, &whoami, 1U) &&
                 (whoami == SS_LSM6DSO_WHOAMI_VAL) &&
                 i2c_read_bounded(&bus, SS_ADS1115_ADDR, SS_ADS1115_REG_CONV, ads_raw, 2U) &&
                 i2c_read_bounded(&bus, SS_LSM6DSO_ADDR, SS_LSM6DSO_REG_OUTX_L, imu_raw, 2U);

    bus.permanent_fault = true;
    bool fault_rejected = !i2c_read_bounded(&bus, SS_ADS1115_ADDR, SS_ADS1115_REG_CONV, ads_raw, 2U);

    if (cfg_ok && rd_ok && fault_rejected) {
        /* El ADS1115 transmite primero el byte más significativo (big-endian). */
        int16_t ads_cnt = (int16_t)(((uint16_t)ads_raw[0] << 8U) | ads_raw[1]);
        double ads_mv = (double)ads_cnt * 0.0625; /* 62.5 uV/LSB en PGA +-2.048 V */
        /* El LSM6DSO transmite primero el byte menos significativo (little-endian). */
        int16_t ax_cnt = (int16_t)(((uint16_t)imu_raw[1] << 8U) | imu_raw[0]);
        double ax_mg = (double)ax_cnt * 0.061;    /* 0.061 mg/LSB en rango +-2 g */
        printf("PASS SolarSense drivers (write+read+fault): WHO_AM_I=0x%02X ADS=%.2f mV AX=%.1f mg\n",
               (unsigned)whoami, ads_mv, ax_mg);
        status = 0;
    }
    return status;
}
