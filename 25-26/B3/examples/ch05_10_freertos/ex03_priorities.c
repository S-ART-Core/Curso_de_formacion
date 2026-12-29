/* Planificación por prioridad fija en FreeRTOS (prioridad 3 frente a 1). */
#include <stdio.h>
#include <stdlib.h>
#include "FreeRTOS.h"
#include "task.h"

static void vHighTask(void *arg) {
    (void)arg;
    uint32_t k = 0U;
    for (k = 1U; k <= 3U; k++) {
        printf("[High prio=3] ciclo=%u tick=%u\n",
               (unsigned)k, (unsigned)xTaskGetTickCount());
        vTaskDelay(pdMS_TO_TICKS(15U));
    }
    fflush(stdout);
    exit(0);
}

static void vLowTask(void *arg) {
    (void)arg;
    uint32_t k = 0U;
    for (;;) {
        k++;
        printf("[Low  prio=1] ciclo=%u tick=%u\n",
               (unsigned)k, (unsigned)xTaskGetTickCount());
        vTaskDelay(pdMS_TO_TICKS(20U));
    }
}

int main(void) {
    BaseType_t ok1 = xTaskCreate(vLowTask, "Low", configMINIMAL_STACK_SIZE * 2U,
                                 NULL, tskIDLE_PRIORITY + 1U, NULL);
    BaseType_t ok2 = xTaskCreate(vHighTask, "High", configMINIMAL_STACK_SIZE * 2U,
                                 NULL, tskIDLE_PRIORITY + 3U, NULL);
    if ((ok1 == pdPASS) && (ok2 == pdPASS)) {
        vTaskStartScheduler();
    }
    return 1;
}
