/* Conmutación periódica del LED integrado (GP25) en Raspberry Pi Pico. */
#include <stdbool.h>
#include <stdio.h>
#include "pico/stdlib.h"

int main(void) {
    const uint LED_PIN = PICO_DEFAULT_LED_PIN; /* GP25 en Pico */
    bool state = false;

    stdio_init_all();
    gpio_init(LED_PIN);
    gpio_set_dir(LED_PIN, GPIO_OUT);

    for (;;) {
        state = !state;
        gpio_put(LED_PIN, state);
        printf("LED GP25 = %u\n", (unsigned)state);
        sleep_ms(500);
    }
    return 0;
}
