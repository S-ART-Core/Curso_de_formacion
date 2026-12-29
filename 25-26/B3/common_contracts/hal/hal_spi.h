#ifndef B3_HAL_SPI_H
#define B3_HAL_SPI_H

#include <stddef.h>
#include <stdint.h>
#include "hal_status.h"

hal_status_t hal_spi_transfer(const uint8_t *tx, uint8_t *rx, size_t len);

#endif /* B3_HAL_SPI_H */
