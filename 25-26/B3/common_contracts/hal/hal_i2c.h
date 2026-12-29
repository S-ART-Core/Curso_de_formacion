#ifndef B3_HAL_I2C_H
#define B3_HAL_I2C_H

#include <stddef.h>
#include <stdint.h>
#include "hal_status.h"

hal_status_t hal_i2c_write_timeout(uint8_t addr7, const uint8_t *tx, size_t len, uint32_t timeout_us);
hal_status_t hal_i2c_read_timeout(uint8_t addr7, uint8_t *rx, size_t len, uint32_t timeout_us);
hal_status_t hal_i2c_write_read_timeout(
    uint8_t addr7,
    const uint8_t *tx, size_t tx_len,
    uint8_t *rx, size_t rx_len,
    uint32_t timeout_us);

#endif /* B3_HAL_I2C_H */
