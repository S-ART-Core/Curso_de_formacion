/* Cadena adquisición -> cola -> telemetría con contexto compartido y mutex. */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include "FreeRTOS.h"
#include "queue.h"
#include "semphr.h"
#include "task.h"

typedef struct {
    uint32_t seq;
    uint32_t voltage_mv;
} meas_t;

typedef struct {
    QueueHandle_t meas_q;
    SemaphoreHandle_t stats_mtx;
    uint32_t total_tx;
    uint32_t dropped;
} pipeline_ctx_t;

static void vAcqTask(void *arg) {
    pipeline_ctx_t *ctx = (pipeline_ctx_t *)arg;
    TickType_t last = xTaskGetTickCount();
    uint32_t i = 0U;
    for (i = 1U; i <= 5U; i++) {
        meas_t m = {i, 1600U + (i * 15U)};
        if (xQueueSend(ctx->meas_q, &m, pdMS_TO_TICKS(10U)) != pdPASS) {
            ctx->dropped++;
        }
        vTaskDelayUntil(&last, pdMS_TO_TICKS(10U));
    }
    vTaskDelete(NULL);
}

static void vTelemetryTask(void *arg) {
    pipeline_ctx_t *ctx = (pipeline_ctx_t *)arg;
    for (;;) {
        meas_t m;
        if (xQueueReceive(ctx->meas_q, &m, pdMS_TO_TICKS(100U)) == pdPASS) {
            uint32_t tx_snap = 0U;
            if (xSemaphoreTake(ctx->stats_mtx, pdMS_TO_TICKS(20U)) == pdTRUE) {
                /* Copiamos las estadísticas antes de liberar el mutex para imprimir fuera del bloqueo. */
                ctx->total_tx++;
                tx_snap = ctx->total_tx;
                (void)xSemaphoreGive(ctx->stats_mtx);
                printf("[Pipeline] CSV: %u,%u mV (tx=%u)\n",
                       (unsigned)m.seq, (unsigned)m.voltage_mv, (unsigned)tx_snap);
                if (tx_snap >= 5U) {
                    fflush(stdout);
                    exit(0);
                }
            }
        }
    }
}

int main(void) {
    static pipeline_ctx_t ctx = {NULL, NULL, 0U, 0U};
    ctx.meas_q = xQueueCreate(8U, sizeof(meas_t));
    ctx.stats_mtx = xSemaphoreCreateMutex();
    if ((ctx.meas_q != NULL) && (ctx.stats_mtx != NULL)) {
        BaseType_t ok1 = xTaskCreate(vAcqTask, "Acq", configMINIMAL_STACK_SIZE * 2U,
                                     &ctx, tskIDLE_PRIORITY + 2U, NULL);
        BaseType_t ok2 = xTaskCreate(vTelemetryTask, "TM", configMINIMAL_STACK_SIZE * 2U,
                                     &ctx, tskIDLE_PRIORITY + 1U, NULL);
        if ((ok1 == pdPASS) && (ok2 == pdPASS)) {
            vTaskStartScheduler();
        }
    }
    return 1;
}
