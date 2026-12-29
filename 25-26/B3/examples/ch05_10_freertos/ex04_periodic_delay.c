/* Activación periódica sin deriva acumulada mediante vTaskDelayUntil(). */
#include <stdio.h>
#include <stdlib.h>
#include "FreeRTOS.h"
#include "task.h"

static void vPeriodicTask(void *arg) {
    (void)arg;
    TickType_t last_wake = xTaskGetTickCount();
    const TickType_t period = pdMS_TO_TICKS(10U);
    uint32_t i = 0U;

    for (i = 1U; i <= 5U; i++) {
        vTaskDelayUntil(&last_wake, period);
        printf("[vTaskDelayUntil] iter=%u tick=%u\n",
               (unsigned)i, (unsigned)xTaskGetTickCount());
    }
    fflush(stdout);
    exit(0);
}

int main(void) {
    if (xTaskCreate(vPeriodicTask, "Periodic", configMINIMAL_STACK_SIZE * 2U,
                    NULL, tskIDLE_PRIORITY + 2U, NULL) == pdPASS) {
        vTaskStartScheduler();
    }
    return 1;
}
