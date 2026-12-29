/* Registro de eventos externos mediante interrupciones en GP7. */
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include "hardware/sync.h"
#include "pico/stdlib.h"

#define IRQ_PIN 7U

typedef struct {
    uint32_t pending_count;
    uint32_t last_time_us;
} isr_event_state_t;

/* Estado compartido entre la ISR y el lazo principal. */
static volatile isr_event_state_t g_irq_state = {0U, 0U};

static void gpio_isr_callback(uint gpio, uint32_t events) {
    if ((gpio == IRQ_PIN) && ((events & GPIO_IRQ_EDGE_FALL) != 0U)) {
        g_irq_state.last_time_us = time_us_32();
        g_irq_state.pending_count++;
    }
}

static bool take_isr_snapshot(uint32_t *count_out, uint32_t *time_out) {
    /* Suspendemos las interrupciones del núcleo mientras copiamos y
     * reiniciamos el contador (válido en ejecución de un solo núcleo). */
    uint32_t saved = save_and_disable_interrupts();
    uint32_t cnt = g_irq_state.pending_count;
    uint32_t ts = g_irq_state.last_time_us;
    g_irq_state.pending_count = 0U;
    restore_interrupts(saved);
    *count_out = cnt;
    *time_out = ts;
    return (cnt > 0U);
}

int main(void) {
    stdio_init_all();
    gpio_init(IRQ_PIN);
    gpio_set_dir(IRQ_PIN, GPIO_IN);
    gpio_pull_up(IRQ_PIN);
    gpio_set_irq_enabled_with_callback(IRQ_PIN, GPIO_IRQ_EDGE_FALL,
                                       true, &gpio_isr_callback);

    for (;;) {
        uint32_t cnt = 0U;
        uint32_t ts = 0U;
        if (take_isr_snapshot(&cnt, &ts)) {
            printf("Eventos=%u ultimo_t=%u us\n", (unsigned)cnt, (unsigned)ts);
        }
    }
    return 0;
}
