/* Prueba negativa: confirma que un semáforo no entregado provoca salida != 0. */
#include <stdio.h>
#include <stdlib.h>

#include "FreeRTOS.h"
#include "semphr.h"
#include "task.h"

static void vTimeoutExpectFailTask(void *arg) {
    SemaphoreHandle_t sem = (SemaphoreHandle_t)arg;
    BaseType_t ok = xSemaphoreTake(sem, pdMS_TO_TICKS(15U));
    int rc = (ok == pdTRUE) ? 0 : 1;
    if (rc != 0) {
        printf("EXPECTED FAIL: timeout de semáforo detectado con código %d\n", rc);
    }
    fflush(stdout);
    exit(rc);
}

int main(void) {
    SemaphoreHandle_t sem = xSemaphoreCreateBinary();
    if (sem != NULL) {
        if (xTaskCreate(vTimeoutExpectFailTask, "NegFail", configMINIMAL_STACK_SIZE * 2U,
                        sem, tskIDLE_PRIORITY + 1U, NULL) == pdPASS) {
            vTaskStartScheduler();
        }
    }
    return 1;
}
