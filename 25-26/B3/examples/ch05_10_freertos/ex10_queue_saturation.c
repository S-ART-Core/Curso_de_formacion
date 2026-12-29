/* Saturación de cola con espera nula y conteo explícito de descartes. */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include "FreeRTOS.h"
#include "queue.h"
#include "task.h"

static void vBurstProducer(void *arg) {
    QueueHandle_t q = (QueueHandle_t)arg;
    uint32_t sent = 0U;
    uint32_t dropped = 0U;
    uint32_t i = 0U;

    for (i = 1U; i <= 6U; i++) {
        /* Con espera 0, un envío sobre cola llena falla de inmediato y se contabiliza. */
        if (xQueueSend(q, &i, 0U) == pdPASS) {
            sent++;
        } else {
            dropped++;
        }
    }
    printf("[Sat] capacidad=3 | aceptados=%u | descartados=%u | en_cola=%u\n",
           (unsigned)sent, (unsigned)dropped, (unsigned)uxQueueMessagesWaiting(q));
    fflush(stdout);
    exit(0);
}

int main(void) {
    QueueHandle_t q = xQueueCreate(3U, sizeof(uint32_t));
    if (q != NULL) {
        if (xTaskCreate(vBurstProducer, "Burst", configMINIMAL_STACK_SIZE * 2U,
                        q, tskIDLE_PRIORITY + 1U, NULL) == pdPASS) {
            vTaskStartScheduler();
        }
    }
    return 1;
}
