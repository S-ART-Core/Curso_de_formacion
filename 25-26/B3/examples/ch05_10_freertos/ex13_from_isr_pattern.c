/* Entrega diferida de eventos hacia una tarea (en RP2040 la IRQ usa xQueueSendFromISR). */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include "FreeRTOS.h"
#include "queue.h"
#include "task.h"

static void vSimulatedEventSource(void *arg) {
    QueueHandle_t q = (QueueHandle_t)arg;
    const uint32_t words[2] = {0xCAFE0001U, 0xCAFE0002U};
    uint32_t i = 0U;
    uint32_t dropped = 0U;
    for (i = 0U; i < 2U; i++) {
        if (xQueueSend(q, &words[i], 0U) != pdPASS) {
            dropped++;
        }
    }
    if (dropped > 0U) {
        printf("[Deferred] descartados=%u\n", (unsigned)dropped);
    }
    vTaskDelete(NULL);
}

static void vDeferredHandlerTask(void *arg) {
    QueueHandle_t q = (QueueHandle_t)arg;
    uint32_t k = 0U;
    uint32_t rx_cnt = 0U;
    for (k = 0U; k < 2U; k++) {
        uint32_t w = 0U;
        if (xQueueReceive(q, &w, pdMS_TO_TICKS(50U)) == pdPASS) {
            rx_cnt++;
            printf("[Deferred] tarea proceso 0x%08X\n", (unsigned)w);
        }
    }
    fflush(stdout);
    exit((rx_cnt == 2U) ? 0 : 1);
}

int main(void) {
    QueueHandle_t q = xQueueCreate(8U, sizeof(uint32_t));
    if (q != NULL) {
        BaseType_t ok1 = xTaskCreate(vDeferredHandlerTask, "Handler",
                                     configMINIMAL_STACK_SIZE * 2U, q,
                                     tskIDLE_PRIORITY + 2U, NULL);
        BaseType_t ok2 = xTaskCreate(vSimulatedEventSource, "Src",
                                     configMINIMAL_STACK_SIZE * 2U, q,
                                     tskIDLE_PRIORITY + 1U, NULL);
        if ((ok1 == pdPASS) && (ok2 == pdPASS)) {
            vTaskStartScheduler();
        }
    }
    return 1;
}
