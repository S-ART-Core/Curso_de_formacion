#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <stddef.h>
#include "../../../../../common_contracts/hal/hal_spi.h"

/* Simulador ejecutable de esclavo SPI modo 0 que devuelve WHO_AM_I = 0x6C ante lectura 0x8F */
hal_status_t hal_spi_transfer(const uint8_t *tx, uint8_t *rx, size_t len)
{
    if (!tx || !rx || len < 2u) return HAL_ERR_INVALID_ARG;
    rx[0] = 0xFFu;
    if (tx[0] == (0x80u | 0x0Fu)) {
        rx[1] = 0x6Cu;
    } else {
        rx[1] = 0x00u;
    }
    for (size_t i = 2u; i < len; ++i) rx[i] = 0x00u;
    return HAL_OK;
}

int main(void)
{
    uint8_t tx[2] = {0x8Fu, 0x00u};
    uint8_t rx[2] = {0u, 0u};
    assert(hal_spi_transfer(tx, rx, sizeof(tx)) == HAL_OK);
    assert(rx[1] == 0x6Cu);
    printf("EMB04.03 SPI SIM PASS: TX=0x%02X -> WHO_AM_I RX=0x%02X\n", tx[0], rx[1]);
    return 0;
}
