#ifndef B3_P02_APP_H
#define B3_P02_APP_H

#include <stdbool.h>
#include <stdint.h>
#include "cola_circular.h"
#include "sample_stats.h"

typedef struct {
    uint32_t        seq;
    uint32_t        last_acq_us;
    bool            paused;
    cola_circular_t queue;
    sample_stats_t  stats;
} p02_app_t;

void p02_app_init(p02_app_t *app);
hal_status_t p02_app_step(p02_app_t *app, uint32_t period_us);

#endif /* B3_P02_APP_H */
