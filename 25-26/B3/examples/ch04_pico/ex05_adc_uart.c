/* Muestreo del ADC interno (GP26) y consola de diagnóstico por UART0. */
#include <stdint.h>
#include <stdio.h>
#include "hardware/adc.h"
#include "hardware/uart.h"
#include "pico/stdlib.h"

#define UART_TX_PIN 0U /* GP0 = UART0 TX (pin fisico 1 de la Raspberry Pi Pico) */
#define UART_RX_PIN 1U /* GP1 = UART0 RX (pin fisico 2 de la Raspberry Pi Pico) */

int main(void) {
    char line[64];
    adc_init();
    adc_gpio_init(26U); /* GP26 = ADC0 (diagnóstico VM_BUF en SolarSense) */
    adc_select_input(0U);

    uart_init(uart0, 115200U);
    gpio_set_function(UART_TX_PIN, GPIO_FUNC_UART);
    gpio_set_function(UART_RX_PIN, GPIO_FUNC_UART);

    for (;;) {
        uint16_t raw = adc_read();
        uint32_t mv = ((uint32_t)raw * 3300U) / 4095U;
        (void)snprintf(line, sizeof(line), "ADC0=%u (%u mV)\r\n",
                       (unsigned)raw, (unsigned)mv);
        uart_puts(uart0, line);
        if (uart_is_readable(uart0)) {
            char cmd = uart_getc(uart0);
            if (cmd == 'S') {
                uart_puts(uart0, "STATUS=OK\r\n");
            }
        }
        sleep_ms(200);
    }
    return 0;
}
