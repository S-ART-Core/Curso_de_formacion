#ifndef B3_HAL_GPIO_H
#define B3_HAL_GPIO_H

#include <stdbool.h>
#include <stdint.h>
#include "hal_status.h"

typedef enum { HAL_GPIO_IN = 0, HAL_GPIO_OUT = 1 } hal_gpio_dir_t;

hal_status_t hal_gpio_init(uint8_t pin, hal_gpio_dir_t dir, bool pull_up);
hal_status_t hal_gpio_write(uint8_t pin, bool level);
hal_status_t hal_gpio_read(uint8_t pin, bool *out_level);

#endif /* B3_HAL_GPIO_H */
