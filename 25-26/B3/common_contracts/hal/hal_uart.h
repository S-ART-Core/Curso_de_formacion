#ifndef B3_HAL_UART_H
#define B3_HAL_UART_H

#include <stddef.h>
#include <stdint.h>
#include "hal_status.h"

hal_status_t hal_uart_write_line(const char *line);
hal_status_t hal_uart_try_read_char(char *out_ch);

#endif /* B3_HAL_UART_H */
