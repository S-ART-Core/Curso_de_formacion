/* Dos tareas concurrentes en FreeRTOS con periodos de 10 ms y 25 ms. */
#include <stdio.h>
#include <stdlib.h>
#include "FreeRTOS.h"
#include "task.h"

static void vFastTask(void *arg) {
    (void)arg;
    uint32_t n = 0U;
    for (;;) {
        n++;
        printf("[Fast 10ms] n=%u tick=%u\n", (unsigned)n, (unsigned)xTaskGetTickCount());
        if (n >= 5U) {
            fflush(stdout);
            exit(0);
        }
        vTaskDelay(pdMS_TO_TICKS(10U));
    }
}

static void vSlowTask(void *arg) {
    (void)arg;
    uint32_t n = 0U;
    for (;;) {
        n++;
        printf("[Slow 25ms] n=%u tick=%u\n", (unsigned)n, (unsigned)xTaskGetTickCount());
        vTaskDelay(pdMS_TO_TICKS(25U));
    }
}

int main(void) {
    BaseType_t ok1 = xTaskCreate(vFastTask, "Fast", configMINIMAL_STACK_SIZE * 2U,
                                 NULL, tskIDLE_PRIORITY + 1U, NULL);
    BaseType_t ok2 = xTaskCreate(vSlowTask, "Slow", configMINIMAL_STACK_SIZE * 2U,
                                 NULL, tskIDLE_PRIORITY + 1U, NULL);
    if ((ok1 == pdPASS) && (ok2 == pdPASS)) {
        vTaskStartScheduler();
    }
    return 1;
}
