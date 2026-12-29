/* Implementacion de la capa HAL sobre Pico SDK para Raspberry Pi Pico (RP2040). */
#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>

#include "pico/stdlib.h"
#include "hardware/adc.h"
#include "hardware/gpio.h"
#include "hardware/timer.h"
#include "hardware/uart.h"

#include "hal_gpio.h"
#include "hal_timer.h"
#include "hal_adc.h"
#include "hal_uart.h"
#include "sensor_hal.h"

#define P02_UART_INST   uart0
#define P02_UART_BAUD   115200U
#define P02_UART_TX_PIN 0U /* GP0 = UART0 TX (pin fisico 1) */
#define P02_UART_RX_PIN 1U /* GP1 = UART0 RX (pin fisico 2) */

uint32_t hal_time_us_32(void) {
    return time_us_32();
}

uint32_t hal_elapsed_us_32(uint32_t start_us, uint32_t now_us) {
    return (uint32_t)(now_us - start_us);
}

hal_status_t hal_gpio_init(uint8_t pin, hal_gpio_dir_t dir, bool pull_up) {
    hal_status_t st = HAL_ERR_INVALID_ARG;
    if (pin < 30U) {
        gpio_init(pin);
        gpio_set_dir(pin, (dir == HAL_GPIO_DIR_OUT));
        if (pull_up) {
            gpio_pull_up(pin);
        }
        st = HAL_OK;
    }
    return st;
}

hal_status_t hal_gpio_write(uint8_t pin, bool level) {
    hal_status_t st = HAL_ERR_INVALID_ARG;
    if (pin < 30U) {
        gpio_put(pin, level);
        st = HAL_OK;
    }
    return st;
}

hal_status_t hal_gpio_read(uint8_t pin, bool *out_level) {
    hal_status_t st = HAL_ERR_INVALID_ARG;
    if ((pin < 30U) && (out_level != NULL)) {
        *out_level = gpio_get(pin);
        st = HAL_OK;
    }
    return st;
}

hal_status_t hal_adc_init(void) {
    adc_init();
    adc_gpio_init(26U); /* GP26 = ADC0 (pin fisico 31) */
    uart_init(P02_UART_INST, P02_UART_BAUD);
    gpio_set_function(P02_UART_TX_PIN, GPIO_FUNC_UART);
    gpio_set_function(P02_UART_RX_PIN, GPIO_FUNC_UART);
    return HAL_OK;
}

hal_status_t hal_adc_read_raw(uint8_t channel, uint16_t *out_raw) {
    hal_status_t st = HAL_ERR_INVALID_ARG;
    if ((channel < 4U) && (out_raw != NULL)) {
        adc_select_input(channel);
        *out_raw = adc_read();
        st = HAL_OK;
    }
    return st;
}

hal_status_t hal_uart_write_line(const char *line) {
    hal_status_t st = HAL_ERR_INVALID_ARG;
    if (line != NULL) {
        uart_puts(P02_UART_INST, line);
        uart_puts(P02_UART_INST, "\r\n");
        st = HAL_OK;
    }
    return st;
}

hal_status_t hal_uart_try_read_char(char *out_ch) {
    hal_status_t st = HAL_ERR_NOT_READY;
    if (out_ch == NULL) {
        st = HAL_ERR_INVALID_ARG;
    } else if (uart_is_readable(P02_UART_INST)) {
        *out_ch = uart_getc(P02_UART_INST);
        st = HAL_OK;
    }
    return st;
}

hal_status_t sensor_hal_init(void) {
    return hal_adc_init();
}

hal_status_t sensor_hal_read_channel(uint8_t channel, int16_t *out_raw) {
    hal_status_t st = HAL_ERR_INVALID_ARG;
    uint16_t raw_u16 = 0U;
    if ((out_raw != NULL) && (hal_adc_read_raw(channel, &raw_u16) == HAL_OK)) {
        *out_raw = (int16_t)raw_u16;
        st = HAL_OK;
    }
    return st;
}
