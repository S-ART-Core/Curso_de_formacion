/* Intercambio de paquetes de longitud variable con xMessageBufferCreate(). */
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include "FreeRTOS.h"
#include "message_buffer.h"
#include "task.h"

static void vSender(void *arg) {
    MessageBufferHandle_t mb = (MessageBufferHandle_t)arg;
    const uint8_t msg_a[3] = {0x01U, 0x00U, 0x15U};
    const uint8_t msg_b[5] = {0x02U, 0x00U, 0x00U, 0x01U, 0x07U};
    size_t s1 = xMessageBufferSend(mb, msg_a, sizeof(msg_a), pdMS_TO_TICKS(10U));
    size_t s2 = xMessageBufferSend(mb, msg_b, sizeof(msg_b), pdMS_TO_TICKS(10U));
    if ((s1 != sizeof(msg_a)) || (s2 != sizeof(msg_b))) {
        printf("[MsgBuf] error de envio: s1=%zu s2=%zu\n", s1, s2);
    }
    vTaskDelete(NULL);
}

static void vReceiver(void *arg) {
    MessageBufferHandle_t mb = (MessageBufferHandle_t)arg;
    uint8_t rx[16];
    uint32_t k = 0U;
    uint32_t ok_cnt = 0U;
    for (k = 0U; k < 2U; k++) {
        size_t n = xMessageBufferReceive(mb, rx, sizeof(rx), pdMS_TO_TICKS(50U));
        if (n >= 1U) {
            ok_cnt++;
            printf("[MsgBuf] recibido msg %u: len=%zu tipo=0x%02X\n",
                   (unsigned)(k + 1U), n, (unsigned)rx[0]);
        }
    }
    fflush(stdout);
    exit((ok_cnt == 2U) ? 0 : 1);
}

int main(void) {
    MessageBufferHandle_t mb = xMessageBufferCreate(64U);
    if (mb != NULL) {
        BaseType_t ok1 = xTaskCreate(vSender, "Tx", configMINIMAL_STACK_SIZE * 2U,
                                     mb, tskIDLE_PRIORITY + 2U, NULL);
        BaseType_t ok2 = xTaskCreate(vReceiver, "Rx", configMINIMAL_STACK_SIZE * 2U,
                                     mb, tskIDLE_PRIORITY + 1U, NULL);
        if ((ok1 == pdPASS) && (ok2 == pdPASS)) {
            vTaskStartScheduler();
        }
    }
    return 1;
}
