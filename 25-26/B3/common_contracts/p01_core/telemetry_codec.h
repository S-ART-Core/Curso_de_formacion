#ifndef B3_TELEMETRY_CODEC_H
#define B3_TELEMETRY_CODEC_H

#include <stddef.h>
#include <stdint.h>
#include "sensor_sample.h"

#define TELEMETRY_BIN_SIZE 16u

/* Serialización explícita big-endian (independiente de padding y endianness) */
hal_status_t telemetry_pack_be(const sensor_sample_t *s, uint8_t *buf, size_t cap);
hal_status_t telemetry_unpack_be(const uint8_t *buf, size_t len, sensor_sample_t *out);

/* Formateo CSV determinista: seq,timestamp_us,ch,raw,mv,flags */
hal_status_t telemetry_format_csv(const sensor_sample_t *s, char *out, size_t cap);

#endif /* B3_TELEMETRY_CODEC_H */
