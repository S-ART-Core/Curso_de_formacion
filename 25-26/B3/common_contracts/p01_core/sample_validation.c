#include "sample_validation.h"

hal_status_t sample_validate_and_convert(
    uint32_t seq,
    uint32_t timestamp_us,
    uint8_t channel,
    int16_t raw,
    int16_t raw_min,
    int16_t raw_max,
    int32_t vref_mv,
    int32_t full_scale_counts,
    sensor_sample_t *out)
{
    if (!out || full_scale_counts <= 0 || raw_min >= raw_max || vref_mv <= 0) {
        return HAL_ERR_INVALID_ARG;
    }
    out->seq = seq;
    out->timestamp_us = timestamp_us;
    out->channel = channel;
    out->raw = raw;
    out->flags = 0u;

    if (raw < raw_min || raw > raw_max) {
        out->mv = 0;
        out->flags |= SOLAR_FLAG_SATURATED;
        return HAL_ERR_OVERFLOW;
    }

    int64_t num = (int64_t)raw * (int64_t)vref_mv;
    int64_t half = (int64_t)full_scale_counts / 2;
    out->mv = (int32_t)((num >= 0 ? (num + half) : (num - half)) / full_scale_counts);
    out->flags |= SOLAR_FLAG_VALID;
    return HAL_OK;
}
