/* Notificación directa entre tareas con xTaskNotifyGive() y ulTaskNotifyTake(). */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include "FreeRTOS.h"
#include "task.h"

static void vWorkerTask(void *arg) {
    (void)arg;
    uint32_t count = ulTaskNotifyTake(pdTRUE, pdMS_TO_TICKS(50U));
    printf("[Notify] notificaciones acumuladas recibidas=%u\n", (unsigned)count);
    fflush(stdout);
    exit((count == 2U) ? 0 : 1);
}

static void vSignalerTask(void *arg) {
    TaskHandle_t worker = (TaskHandle_t)arg;
    (void)xTaskNotifyGive(worker);
    (void)xTaskNotifyGive(worker);
    vTaskDelete(NULL);
}

int main(void) {
    TaskHandle_t worker = NULL;
    BaseType_t ok1 = xTaskCreate(vWorkerTask, "Worker", configMINIMAL_STACK_SIZE * 2U,
                                 NULL, tskIDLE_PRIORITY + 1U, &worker);
    if ((ok1 == pdPASS) && (worker != NULL)) {
        BaseType_t ok2 = xTaskCreate(vSignalerTask, "Sig", configMINIMAL_STACK_SIZE * 2U,
                                     worker, tskIDLE_PRIORITY + 2U, NULL);
        if (ok2 == pdPASS) {
            vTaskStartScheduler();
        }
    }
    return 1;
}
