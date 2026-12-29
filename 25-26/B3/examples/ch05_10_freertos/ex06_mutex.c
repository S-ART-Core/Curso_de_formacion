/* Exclusión mutua con xSemaphoreCreateMutex() y copia local antes de imprimir. */
#include <stdio.h>
#include <stdlib.h>
#include "FreeRTOS.h"
#include "semphr.h"
#include "task.h"

typedef struct {
    uint32_t owner_id;
    uint32_t payload;
} shared_rec_t;

static shared_rec_t g_rec = {0U, 0U};
static SemaphoreHandle_t g_mtx = NULL;

static void vSafeWriter(void *arg) {
    uint32_t id = (uint32_t)(uintptr_t)arg;
    uint32_t k = 0U;
    for (k = 0U; k < 4U; k++) {
        shared_rec_t snap = {0U, 0U};
        if (xSemaphoreTake(g_mtx, pdMS_TO_TICKS(50U)) == pdTRUE) {
            g_rec.owner_id = id;
            taskYIELD();
            g_rec.payload = (id * 100U) + k;
            /* Copiamos el registro antes de liberar el mutex para imprimir sin bloquear el recurso. */
            snap = g_rec;
            (void)xSemaphoreGive(g_mtx);
            printf("[Mutex OK] id=%u -> owner=%u payload=%u\n",
                   (unsigned)id, (unsigned)snap.owner_id, (unsigned)snap.payload);
        }
        vTaskDelay(pdMS_TO_TICKS(5U));
    }
    if (id == 1U) {
        fflush(stdout);
        exit(0);
    }
    vTaskDelete(NULL);
}

int main(void) {
    g_mtx = xSemaphoreCreateMutex();
    if (g_mtx != NULL) {
        BaseType_t ok1 = xTaskCreate(vSafeWriter, "W1", configMINIMAL_STACK_SIZE * 2U,
                                     (void *)(uintptr_t)1U, tskIDLE_PRIORITY + 2U, NULL);
        BaseType_t ok2 = xTaskCreate(vSafeWriter, "W2", configMINIMAL_STACK_SIZE * 2U,
                                     (void *)(uintptr_t)2U, tskIDLE_PRIORITY + 1U, NULL);
        if ((ok1 == pdPASS) && (ok2 == pdPASS)) {
            vTaskStartScheduler();
        }
    }
    return 1;
}
