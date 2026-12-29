#include <stddef.h>
#include "p02_app.h"
#include "hal_timer.h"
#include "hal_uart.h"
#include "sensor_hal.h"
#include "sample_validation.h"
#include "telemetry_codec.h"

void p02_app_init(p02_app_t *app)
{
    app->seq = 0u;
    app->last_acq_us = hal_time_us_32();
    app->paused = false;
    cola_init(&app->queue);
    sample_stats_init(&app->stats);
    (void)sensor_hal_init();
}

hal_status_t p02_app_step(p02_app_t *app, uint32_t period_us)
{
    uint32_t now = hal_time_us_32();
    if (app->paused || hal_elapsed_us_32(app->last_acq_us, now) < period_us) {
        return HAL_OK;
    }
    app->last_acq_us = now;
    int16_t raw = 0;
    hal_status_t st = sensor_hal_read_channel(0u, &raw);
    if (st != HAL_OK) return st;

    sensor_sample_t s = {0};
    st = sample_validate_and_convert(++app->seq, now, 0u, raw, 0, 4095, 3300, 4095, &s);
    if (st != HAL_OK) return st;

    (void)sample_stats_push(&app->stats, &s);
    (void)cola_push(&app->queue, &s);

    char csv[64];
    if (telemetry_format_csv(&s, csv, sizeof(csv)) == HAL_OK) {
        (void)hal_uart_write_line(csv);
    }
    return HAL_OK;
}
