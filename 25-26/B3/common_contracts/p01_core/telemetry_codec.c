#include "telemetry_codec.h"
#include <stdio.h>

static void put_u32_be(uint8_t *p, uint32_t v)
{
    p[0] = (uint8_t)(v >> 24);
    p[1] = (uint8_t)(v >> 16);
    p[2] = (uint8_t)(v >> 8);
    p[3] = (uint8_t)(v & 0xFFu);
}

static uint32_t get_u32_be(const uint8_t *p)
{
    return ((uint32_t)p[0] << 24) | ((uint32_t)p[1] << 16) |
           ((uint32_t)p[2] << 8)  |  (uint32_t)p[3];
}

hal_status_t telemetry_pack_be(const sensor_sample_t *s, uint8_t *buf, size_t cap)
{
    if (!s || !buf || cap < TELEMETRY_BIN_SIZE) return HAL_ERR_INVALID_ARG;
    put_u32_be(&buf[0], s->seq);
    put_u32_be(&buf[4], s->timestamp_us);
    buf[8]  = s->channel;
    buf[9]  = (uint8_t)(((uint16_t)s->raw) >> 8);
    buf[10] = (uint8_t)(((uint16_t)s->raw) & 0xFFu);
    buf[11] = (uint8_t)((s->flags) >> 8);
    buf[12] = (uint8_t)((s->flags) & 0xFFu);
    /* mv compactado en 24 bits con signo (rango +-8.38e6 mV) */
    uint32_t mv_u = (uint32_t)s->mv;
    buf[13] = (uint8_t)((mv_u >> 16) & 0xFFu);
    buf[14] = (uint8_t)((mv_u >> 8) & 0xFFu);
    buf[15] = (uint8_t)(mv_u & 0xFFu);
    return HAL_OK;
}

hal_status_t telemetry_unpack_be(const uint8_t *buf, size_t len, sensor_sample_t *out)
{
    if (!buf || !out || len < TELEMETRY_BIN_SIZE) return HAL_ERR_INVALID_ARG;
    out->seq = get_u32_be(&buf[0]);
    out->timestamp_us = get_u32_be(&buf[4]);
    out->channel = buf[8];
    out->raw = (int16_t)(((uint16_t)buf[9] << 8) | (uint16_t)buf[10]);
    out->flags = (uint16_t)(((uint16_t)buf[11] << 8) | (uint16_t)buf[12]);
    uint32_t mv_u = ((uint32_t)buf[13] << 16) | ((uint32_t)buf[14] << 8) | (uint32_t)buf[15];
    if (mv_u & 0x00800000u) mv_u |= 0xFF000000u; /* extensión de signo 24->32 bits */
    out->mv = (int32_t)mv_u;
    return HAL_OK;
}

hal_status_t telemetry_format_csv(const sensor_sample_t *s, char *out, size_t cap)
{
    if (!s || !out || cap < 32u) return HAL_ERR_INVALID_ARG;
    int n = snprintf(out, cap, "%u,%u,%u,%d,%d,0x%04X",
                     (unsigned)s->seq, (unsigned)s->timestamp_us,
                     (unsigned)s->channel, (int)s->raw, (int)s->mv,
                     (unsigned)s->flags);
    return (n > 0 && (size_t)n < cap) ? HAL_OK : HAL_ERR_OVERFLOW;
}
