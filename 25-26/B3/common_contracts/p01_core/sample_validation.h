#ifndef B3_SAMPLE_VALIDATION_H
#define B3_SAMPLE_VALIDATION_H

#include <stdbool.h>
#include <stdint.h>
#include "sensor_sample.h"

hal_status_t sample_validate_and_convert(
    uint32_t seq,
    uint32_t timestamp_us,
    uint8_t channel,
    int16_t raw,
    int16_t raw_min,
    int16_t raw_max,
    int32_t vref_mv,
    int32_t full_scale_counts,
    sensor_sample_t *out);

#endif /* B3_SAMPLE_VALIDATION_H */
