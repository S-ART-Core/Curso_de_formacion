/* El semáforo binario conserva un único aviso aunque lleguen tres eventos consecutivos. */
#include <stdio.h>
#include <stdlib.h>
#include "FreeRTOS.h"
#include "semphr.h"
#include "task.h"

static SemaphoreHandle_t g_bin_sem = NULL;

static void vProducer(void *arg) {
    (void)arg;
    uint32_t ok_gives = 0U;
    uint32_t i = 0U;
    for (i = 0U; i < 3U; i++) {
        if (xSemaphoreGive(g_bin_sem) == pdTRUE) {
            ok_gives++;
        }
    }
    printf("[BinSem] productor emitio 3 (aceptados=%u)\n", (unsigned)ok_gives);
    vTaskDelay(pdMS_TO_TICKS(30U));
    fflush(stdout);
    exit(0);
}

static void vConsumer(void *arg) {
    (void)arg;
    uint32_t seen = 0U;
    vTaskDelay(pdMS_TO_TICKS(10U));
    while (xSemaphoreTake(g_bin_sem, pdMS_TO_TICKS(5U)) == pdTRUE) {
        seen++;
    }
    printf("[BinSem] consumidor recibio %u senal (coalescencia)\n", (unsigned)seen);
    vTaskDelete(NULL);
}

int main(void) {
    g_bin_sem = xSemaphoreCreateBinary();
    if (g_bin_sem != NULL) {
        BaseType_t ok1 = xTaskCreate(vProducer, "Prod", configMINIMAL_STACK_SIZE * 2U,
                                     NULL, tskIDLE_PRIORITY + 2U, NULL);
        BaseType_t ok2 = xTaskCreate(vConsumer, "Cons", configMINIMAL_STACK_SIZE * 2U,
                                     NULL, tskIDLE_PRIORITY + 1U, NULL);
        if ((ok1 == pdPASS) && (ok2 == pdPASS)) {
            vTaskStartScheduler();
        }
    }
    return 1;
}
