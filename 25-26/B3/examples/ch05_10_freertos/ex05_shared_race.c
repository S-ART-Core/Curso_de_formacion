/* Intercalado entre dos escritores sobre una estructura sin exclusión mutua. */
#include <stdio.h>
#include <stdlib.h>
#include "FreeRTOS.h"
#include "task.h"

typedef struct {
    uint32_t owner_id;
    uint32_t payload;
} shared_rec_t;

static shared_rec_t g_rec = {0U, 0U};

static void vWriterA(void *arg) {
    (void)arg;
    uint32_t k = 0U;
    for (k = 0U; k < 4U; k++) {
        g_rec.owner_id = 1U;
        taskYIELD();
        g_rec.payload = 100U + k;
        printf("[A sin mutex] owner=%u payload=%u\n",
               (unsigned)g_rec.owner_id, (unsigned)g_rec.payload);
        vTaskDelay(pdMS_TO_TICKS(5U));
    }
    fflush(stdout);
    exit(0);
}

static void vWriterB(void *arg) {
    (void)arg;
    uint32_t k = 0U;
    for (;;) {
        g_rec.owner_id = 2U;
        g_rec.payload = 200U + (k++);
        vTaskDelay(pdMS_TO_TICKS(5U));
    }
}

int main(void) {
    BaseType_t ok1 = xTaskCreate(vWriterA, "W_A", configMINIMAL_STACK_SIZE * 2U,
                                 NULL, tskIDLE_PRIORITY + 1U, NULL);
    BaseType_t ok2 = xTaskCreate(vWriterB, "W_B", configMINIMAL_STACK_SIZE * 2U,
                                 NULL, tskIDLE_PRIORITY + 1U, NULL);
    if ((ok1 == pdPASS) && (ok2 == pdPASS)) {
        vTaskStartScheduler();
    }
    return 1;
}
