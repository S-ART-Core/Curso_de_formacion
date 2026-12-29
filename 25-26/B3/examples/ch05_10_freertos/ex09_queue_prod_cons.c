/* Productor y consumidor comunicados por copia mediante xQueueCreate(). */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include "FreeRTOS.h"
#include "queue.h"
#include "task.h"

typedef struct {
    uint32_t seq;
    uint16_t raw_counts;
} sample_msg_t;

static void vProducer(void *arg) {
    QueueHandle_t q = (QueueHandle_t)arg;
    uint32_t i = 0U;
    uint32_t fails = 0U;
    for (i = 1U; i <= 4U; i++) {
        sample_msg_t m = {i, (uint16_t)(1000U + (i * 50U))};
        if (xQueueSend(q, &m, pdMS_TO_TICKS(10U)) != pdPASS) {
            fails++;
        }
    }
    if (fails > 0U) {
        printf("[Queue] advertencia: fallos_envio=%u\n", (unsigned)fails);
    }
    vTaskDelete(NULL);
}

static void vConsumer(void *arg) {
    QueueHandle_t q = (QueueHandle_t)arg;
    uint32_t received = 0U;
    while (received < 4U) {
        sample_msg_t m;
        if (xQueueReceive(q, &m, pdMS_TO_TICKS(50U)) == pdPASS) {
            printf("[Queue] seq=%u raw=%u\n", (unsigned)m.seq, (unsigned)m.raw_counts);
            received++;
        }
    }
    fflush(stdout);
    exit(0);
}

int main(void) {
    QueueHandle_t q = xQueueCreate(4U, sizeof(sample_msg_t));
    if (q != NULL) {
        BaseType_t ok1 = xTaskCreate(vProducer, "Prod", configMINIMAL_STACK_SIZE * 2U,
                                     q, tskIDLE_PRIORITY + 2U, NULL);
        BaseType_t ok2 = xTaskCreate(vConsumer, "Cons", configMINIMAL_STACK_SIZE * 2U,
                                     q, tskIDLE_PRIORITY + 1U, NULL);
        if ((ok1 == pdPASS) && (ok2 == pdPASS)) {
            vTaskStartScheduler();
        }
    }
    return 1;
}
