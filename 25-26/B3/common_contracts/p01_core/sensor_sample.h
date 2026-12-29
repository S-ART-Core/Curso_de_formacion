#ifndef B3_SENSOR_SAMPLE_H
#define B3_SENSOR_SAMPLE_H

#include <stdbool.h>
#include <stdint.h>
#include "../hal/hal_status.h"

/* Banderas unificadas P01-P04 e ICD de SolarSense */
#define SOLAR_FLAG_VALID              (1u << 0)
#define SOLAR_FLAG_SATURATED          (1u << 1)
#define SOLAR_FLAG_LOW_LIGHT          (1u << 2)
#define SOLAR_FLAG_I2C_ERROR          (1u << 3)
#define SOLAR_FLAG_STALE_IMU          (1u << 4)
#define SOLAR_FLAG_IMU_ID_MISMATCH    (1u << 5)
#define SOLAR_FLAG_VM_DIAG_FAULT      (1u << 6)
#define SOLAR_FLAG_VM_CAL_VALID       (1u << 7)

/* Muestra genérica de canal usada desde C07.01 y P01 hasta P03 */
typedef struct {
    uint32_t seq;
    uint32_t timestamp_us;
    uint8_t  channel;
    int16_t  raw;
    int32_t  mv;
    uint16_t flags;
} sensor_sample_t;

/* Muestra óptica de cuatro cuadrantes de SolarSense (K857PE + ADS1115) */
typedef struct {
    int16_t  raw_q[4];      /* Q1..Q4 en cuentas ADS1115 (PGA +-2.048 V, 62.5 uV/LSB) */
    float    iph_ua[4];     /* Fotocorrientes reconstruidas (uA) desde Vout = VM - Iph*Rf */
    uint32_t timestamp_us;
    uint16_t flags;
    bool     valid;
} solar_sample_t;

/* Índices ópticos normalizados (adimensionales, no son ángulos calibrados en grados) */
typedef struct {
    float    ex;            /* (E - W) / (E + W) en [-1, +1] */
    float    ey;            /* (N - S) / (N + S) en [-1, +1] */
    float    itot_ua;       /* Suma de fotocorrientes de los cuatro cuadrantes (uA) */
    uint32_t timestamp_us;
    uint16_t flags;
    bool     valid;
} solar_indices_t;

/* Muestra inercial LSM6DSOTR (0x6A, R_imu->inst = I3) */
typedef struct {
    int16_t  gyro_raw[3];   /* gx, gy, gz (0x22..0x27, little-endian) */
    int16_t  accel_raw[3];  /* ax, ay, az (0x28..0x2D, little-endian) */
    float    gyro_dps[3];   /* +-250 dps -> 8.75 mdps/LSB */
    float    accel_g[3];    /* +-2 g -> 0.061 mg/LSB */
    uint32_t timestamp_us;
    uint16_t flags;
    bool     valid;
} imu_sample_t;

#endif /* B3_SENSOR_SAMPLE_H */
