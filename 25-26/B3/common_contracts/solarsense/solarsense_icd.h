#ifndef B3_SOLARSENSE_ICD_H
#define B3_SOLARSENSE_ICD_H

#include <stdbool.h>
#include <stdint.h>
#include "../hal/hal_status.h"
#include "../p01_core/sensor_sample.h"

/* Direcciones I2C0 de los sensores de SolarSense */
#define H62_ADS1115_ADDR        0x48u
#define H62_LSM6DSO_ADDR        0x6Au

/* Registros ADS1115 (big-endian) */
#define ADS1115_REG_CONV        0x00u
#define ADS1115_REG_CFG         0x01u
#define ADS1115_PGA_2V048_LSB_V (2.048f / 32768.0f) /* 62.5 uV/LSB */
#define H62_RF_OHM              4700.0f
#define H62_VM_NOM_V            1.650f
#define H62_ITOT_MIN_UA         15.0f

/* Registros LSM6DSOTR (little-endian) */
#define LSM6DSO_REG_INT1_CTRL   0x0Du
#define LSM6DSO_REG_WHO_AM_I    0x0Fu
#define LSM6DSO_WHO_AM_I_VAL    0x6Cu
#define LSM6DSO_REG_CTRL1_XL    0x10u
#define LSM6DSO_REG_CTRL2_G     0x11u
#define LSM6DSO_REG_CTRL3_C     0x12u
#define LSM6DSO_REG_CTRL9_XL    0x18u
#define LSM6DSO_REG_OUTX_L_G    0x22u /* Ráfaga 12 bytes: 0x22..0x2D */
#define LSM6DSO_ACCEL_G_LSB     0.000061f  /* +-2 g -> 0.061 mg/LSB */
#define LSM6DSO_GYRO_DPS_LSB    0.00875f   /* +-250 dps -> 8.75 mdps/LSB */
#define H62_IMU_STALE_US        19231u     /* > 2/104 s (19.23 ms) */
#define H62_RAW_SAT_THRESH      32760
#define H62_I2C_MAX_RETRIES     3u
#define H62_I2C_TIMEOUT_US      5000u

/* Contadores de auditoría de tráfico I2C (pulsos SCL separados de START/Sr/STOP/tBUF) */
typedef struct {
    uint32_t frames;
    uint32_t scl_pulses;
} i2c_bus_accounting_t;

hal_status_t h62_lsm6dso_init(uint16_t *out_flags);
hal_status_t h62_lsm6dso_read_burst(uint32_t now_us, uint32_t last_sample_us, imu_sample_t *out);
void h62_lsm6dso_decode_burst(const uint8_t raw12[12], imu_sample_t *out);

hal_status_t h62_ads1115_read_quadrants(uint32_t now_us, bool use_gp6_drdy, solar_sample_t *out);
bool h62_compute_indices(const solar_sample_t *s, bool vm_cal_valid, float vm_meas_v, solar_indices_t *out);
void h62_check_vm_diagnostic(uint16_t rp2040_adc0_raw, uint16_t *flags);

#endif /* B3_SOLARSENSE_ICD_H */
