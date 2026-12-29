#include <stdio.h>
#include <string.h>
#include "hal_gpio.h"
#include "hal_timer.h"
#include "hal_adc.h"
#include "hal_uart.h"
#include "sensor_hal.h"

static uint32_t g_mock_time_us = 0u;
static bool g_gpio_state[32];
static uint16_t g_adc_val[4] = {2048u, 1024u, 3072u, 4095u};
static char g_last_uart_line[128];

void hal_mock_set_time_us(uint32_t t_us) { g_mock_time_us = t_us; }
void hal_mock_advance_us(uint32_t dt_us) { g_mock_time_us += dt_us; }
const char *hal_mock_last_uart_line(void) { return g_last_uart_line; }

uint32_t hal_time_us_32(void) { return g_mock_time_us; }
uint32_t hal_elapsed_us_32(uint32_t start_us, uint32_t now_us) { return (uint32_t)(now_us - start_us); }

hal_status_t hal_gpio_init(uint8_t pin, hal_gpio_dir_t dir, bool pull_up)
{
    (void)dir;
    if (pin >= 32u) return HAL_ERR_INVALID_ARG;
    g_gpio_state[pin] = pull_up;
    return HAL_OK;
}
hal_status_t hal_gpio_write(uint8_t pin, bool level)
{
    if (pin >= 32u) return HAL_ERR_INVALID_ARG;
    g_gpio_state[pin] = level;
    return HAL_OK;
}
hal_status_t hal_gpio_read(uint8_t pin, bool *out_level)
{
    if (pin >= 32u || !out_level) return HAL_ERR_INVALID_ARG;
    *out_level = g_gpio_state[pin];
    return HAL_OK;
}
hal_status_t hal_adc_init(void) { return HAL_OK; }
hal_status_t hal_adc_read_raw(uint8_t channel, uint16_t *out_raw)
{
    if (channel >= 4u || !out_raw) return HAL_ERR_INVALID_ARG;
    *out_raw = g_adc_val[channel];
    return HAL_OK;
}
hal_status_t hal_uart_write_line(const char *line)
{
    if (!line) return HAL_ERR_INVALID_ARG;
    snprintf(g_last_uart_line, sizeof(g_last_uart_line), "%s", line);
    return HAL_OK;
}
hal_status_t hal_uart_try_read_char(char *out_ch)
{
    (void)out_ch;
    return HAL_ERR_NOT_READY;
}
hal_status_t sensor_hal_init(void) { return hal_adc_init(); }
hal_status_t sensor_hal_read_channel(uint8_t channel, int16_t *out_raw)
{
    uint16_t u = 0u;
    hal_status_t st = hal_adc_read_raw(channel, &u);
    if (st != HAL_OK) return st;
    *out_raw = (int16_t)u;
    return HAL_OK;
}
