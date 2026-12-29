/* Adquisición y detección de ráfagas MXGS mediante tareas concurrentes en FreeRTOS. */
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#include "FreeRTOS.h"
#include "queue.h"
#include "semphr.h"
#include "task.h"

#include "clock_abstraction.h"
#include "mxgs_detector.h"

typedef struct {
    uint32_t raw_word;
    uint32_t enqueue_us; /* Marca temporal previa al envío a la cola. */
} mxgs_msg_t;

typedef struct {
    QueueHandle_t event_q;
    SemaphoreHandle_t log_mtx;
    SemaphoreHandle_t done_sem;
    mxgs_detector_t det;
    mxgs_log_t log;
    uint32_t dropped_events;
    uint32_t processed_events;
    uint32_t total_expected;
    uint32_t logged_bursts;
    uint32_t log_full_drops;
    uint32_t max_event_proc_us;   /* Encolado -> fin de procesamiento de cualquier evento. */
    uint32_t max_burst_detect_us; /* Encolado -> deteccion de rafaga (trig != 0). */
    uint32_t max_enq_to_log_us;   /* Encolado -> publicacion efectiva en LOG. */
} mxgs_app_ctx_t;

static uint32_t pack_ev(uint16_t energy, uint32_t ts) {
    return (((uint32_t)(energy & 0x3FFU)) << 22U) | (ts & MXGS_TIMETAG_MASK);
}

static void enqueue_burst(mxgs_app_ctx_t *ctx, uint32_t base_t) {
    uint32_t k = 0U;
    for (k = 0U; k < 14U; k++) {
        /* Muestreamos el reloj justo antes del envío; no representa la llegada física a la FIFO. */
        mxgs_msg_t msg = {pack_ev(320U, base_t + (k * 60U)), b3_clock_get_us()};
        if (xQueueSend(ctx->event_q, &msg, 0U) != pdPASS) {
            ctx->dropped_events++;
        }
    }
}

static int verify_and_report(mxgs_app_ctx_t *ctx, BaseType_t sem_ok) {
    int rc = 1;
    if ((sem_ok == pdTRUE) && (xSemaphoreTake(ctx->log_mtx, pdMS_TO_TICKS(50U)) == pdTRUE)) {
        mxgs_log_record_t r0 = {0};
        mxgs_log_record_t r1 = {0};
        bool logs_ok = mxgs_log_read_record(&ctx->log, 0U, &r0) &&
                       mxgs_log_read_record(&ctx->log, 1U, &r1) &&
                       (r0.trigger_flags == MXGS_FLAG_WIN_A) &&
                       (r1.trigger_flags == MXGS_FLAG_WIN_A);
        bool counts_ok = (ctx->processed_events == ctx->total_expected) &&
                         (ctx->dropped_events == 0U) &&
                         (ctx->log_full_drops == 0U) &&
                         (ctx->det.burst_count == 2U) &&
                         (ctx->logged_bursts == 2U) &&
                         (ctx->log.record_count == 2U);
        uint32_t ev_lat = ctx->max_event_proc_us;
        uint32_t log_lat = ctx->max_enq_to_log_us;
        /* Liberamos el mutex antes de escribir en consola. */
        (void)xSemaphoreGive(ctx->log_mtx);
        if (logs_ok && counts_ok) {
            printf("PASS MXGS App (bursts=2, log=2, drop=0, ev_proc_max=%u us, enq_to_log_max=%u us)\n",
                   (unsigned)ev_lat, (unsigned)log_lat);
            rc = 0;
        }
    }
    return rc;
}

static void vMxgsAcqTask(void *arg) {
    mxgs_app_ctx_t *ctx = (mxgs_app_ctx_t *)arg;
    TickType_t last_wake = xTaskGetTickCount();
    uint32_t cycle = 0U;
    uint32_t base_t = 1000U;

    for (cycle = 0U; cycle < 4U; cycle++) {
        if ((cycle == 1U) || (cycle == 3U)) {
            enqueue_burst(ctx, base_t);
            base_t += 5000U;
        }
        vTaskDelayUntil(&last_wake, pdMS_TO_TICKS(1U));
    }
    BaseType_t sem_ok = xSemaphoreTake(ctx->done_sem, pdMS_TO_TICKS(500U));
    int rc = verify_and_report(ctx, sem_ok);
    fflush(stdout);
    exit(rc);
}

static void vMxgsDetTask(void *arg) {
    mxgs_app_ctx_t *ctx = (mxgs_app_ctx_t *)arg;
    for (;;) {
        mxgs_msg_t msg;
        if (xQueueReceive(ctx->event_q, &msg, portMAX_DELAY) == pdPASS) {
            bool done = false;
            if (xSemaphoreTake(ctx->log_mtx, portMAX_DELAY) == pdTRUE) {
                uint32_t now_us = b3_clock_get_us();
                uint32_t prev_log_count = ctx->log.record_count;
                uint8_t trig = mxgs_detector_process_raw(&ctx->det, msg.raw_word,
                                                         now_us, &ctx->log);
                uint32_t lat = b3_clock_elapsed_us(msg.enqueue_us, b3_clock_get_us());
                if (lat > ctx->max_event_proc_us) {
                    ctx->max_event_proc_us = lat;
                }
                if (trig != 0U) {
                    if (lat > ctx->max_burst_detect_us) {
                        ctx->max_burst_detect_us = lat;
                    }
                    if (ctx->log.record_count > prev_log_count) {
                        ctx->logged_bursts++;
                        if (lat > ctx->max_enq_to_log_us) {
                            ctx->max_enq_to_log_us = lat;
                        }
                    } else {
                        ctx->log_full_drops++;
                    }
                }
                ctx->processed_events++;
                done = (ctx->processed_events >= ctx->total_expected);
                (void)xSemaphoreGive(ctx->log_mtx);
            }
            if (done) {
                (void)xSemaphoreGive(ctx->done_sem);
            }
        }
    }
}

int main(void) {
    static mxgs_app_ctx_t ctx;
    b3_clock_init();
    mxgs_detector_init(&ctx.det, MXGS_FLAGS_ALL, 0U);
    mxgs_log_init(&ctx.log);
    ctx.dropped_events = 0U;
    ctx.processed_events = 0U;
    ctx.total_expected = 28U;
    ctx.logged_bursts = 0U;
    ctx.log_full_drops = 0U;
    ctx.max_event_proc_us = 0U;
    ctx.max_burst_detect_us = 0U;
    ctx.max_enq_to_log_us = 0U;
    ctx.event_q = xQueueCreate(64U, sizeof(mxgs_msg_t));
    ctx.log_mtx = xSemaphoreCreateMutex();
    ctx.done_sem = xSemaphoreCreateBinary();
    if ((ctx.event_q != NULL) && (ctx.log_mtx != NULL) && (ctx.done_sem != NULL)) {
        BaseType_t o1 = xTaskCreate(vMxgsDetTask, "Det", configMINIMAL_STACK_SIZE * 2U,
                                    &ctx, tskIDLE_PRIORITY + 2U, NULL);
        BaseType_t o2 = xTaskCreate(vMxgsAcqTask, "Acq", configMINIMAL_STACK_SIZE * 2U,
                                    &ctx, tskIDLE_PRIORITY + 1U, NULL);
        if ((o1 == pdPASS) && (o2 == pdPASS)) {
            vTaskStartScheduler();
        }
    }
    return 1;
}
