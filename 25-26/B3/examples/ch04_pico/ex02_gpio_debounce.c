/* Antirrebotes software para pulsador con pull-up: exige 20 ms estables. */
#include <stdbool.h>
#include <stdint.h>
#include "pico/stdlib.h"

#define BTN_PIN 14U
#define LED_PIN PICO_DEFAULT_LED_PIN
#define DEBOUNCE_US 20000U

typedef struct {
    bool stable_state;
    bool last_raw;
    uint32_t last_edge_us;
} debounce_t;

static bool debounce_update(debounce_t *d, bool raw, uint32_t now_us) {
    bool rising_edge = false;
    if (raw != d->last_raw) {
        d->last_raw = raw;
        d->last_edge_us = now_us;
    } else if ((raw != d->stable_state) &&
               ((uint32_t)(now_us - d->last_edge_us) >= DEBOUNCE_US)) {
        d->stable_state = raw;
        rising_edge = raw;
    }
    return rising_edge;
}

int main(void) {
    debounce_t btn = {false, false, time_us_32()};
    bool led_on = false;

    gpio_init(BTN_PIN);
    gpio_set_dir(BTN_PIN, GPIO_IN);
    gpio_pull_up(BTN_PIN);
    gpio_init(LED_PIN);
    gpio_set_dir(LED_PIN, GPIO_OUT);

    for (;;) {
        /* Con resistencia pull-up interna, el pulsador activo entrega nivel bajo (0). */
        bool raw = (gpio_get(BTN_PIN) == 0);
        if (debounce_update(&btn, raw, time_us_32())) {
            led_on = !led_on;
            gpio_put(LED_PIN, led_on);
        }
    }
    return 0;
}
