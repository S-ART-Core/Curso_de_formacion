#ifndef B3_SAMPLE_STATS_H
#define B3_SAMPLE_STATS_H

#include <stddef.h>
#include <stdint.h>
#include "sensor_sample.h"

typedef struct {
    uint32_t count;
    int32_t  min_mv;
    int32_t  max_mv;
    int64_t  sum_mv;
} sample_stats_t;

void sample_stats_init(sample_stats_t *st);
hal_status_t sample_stats_push(sample_stats_t *st, const sensor_sample_t *s);
hal_status_t sample_stats_mean_mv(const sample_stats_t *st, int32_t *out_mean_mv);

#endif /* B3_SAMPLE_STATS_H */
