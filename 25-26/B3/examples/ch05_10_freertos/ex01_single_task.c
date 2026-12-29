/* Tarea única periódica en FreeRTOS (exit(0) cierra la prueba en POSIX). */
#include <stdio.h>
#include <stdlib.h>
#include "FreeRTOS.h"
#include "task.h"

static void vHeartbeatTask(void *arg) {
    (void)arg;
    uint32_t beats = 0U;
    for (;;) {
        beats++;
        printf("[Heartbeat] latido=%u tick=%u\n",
               (unsigned)beats, (unsigned)xTaskGetTickCount());
        if (beats >= 3U) {
            fflush(stdout);
            exit(0);
        }
        vTaskDelay(pdMS_TO_TICKS(10U));
    }
}

int main(void) {
    BaseType_t ok = xTaskCreate(vHeartbeatTask, "Heartbeat",
                                configMINIMAL_STACK_SIZE * 2U,
                                NULL, tskIDLE_PRIORITY + 1U, NULL);
    if (ok == pdPASS) {
        vTaskStartScheduler();
    }
    return 1;
}
