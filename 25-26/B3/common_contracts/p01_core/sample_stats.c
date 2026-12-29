#include "sample_stats.h"
#include <limits.h>

void sample_stats_init(sample_stats_t *st)
{
    if (!st) return;
    st->count = 0u;
    st->min_mv = INT32_MAX;
    st->max_mv = INT32_MIN;
    st->sum_mv = 0;
}

hal_status_t sample_stats_push(sample_stats_t *st, const sensor_sample_t *s)
{
    if (!st || !s) return HAL_ERR_INVALID_ARG;
    if ((s->flags & SOLAR_FLAG_VALID) == 0u) return HAL_ERR_INVALID_ARG;
    if (s->mv < st->min_mv) st->min_mv = s->mv;
    if (s->mv > st->max_mv) st->max_mv = s->mv;
    st->sum_mv += (int64_t)s->mv;
    st->count++;
    return HAL_OK;
}

hal_status_t sample_stats_mean_mv(const sample_stats_t *st, int32_t *out_mean_mv)
{
    if (!st || !out_mean_mv || st->count == 0u) return HAL_ERR_INVALID_ARG;
    *out_mean_mv = (int32_t)(st->sum_mv / (int64_t)st->count);
    return HAL_OK;
}
