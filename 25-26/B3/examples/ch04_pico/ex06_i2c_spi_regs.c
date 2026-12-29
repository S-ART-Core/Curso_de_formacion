/* Lectura del registro WHO_AM_I (0x0F) por I2C0 a 400 kHz y por SPI0. */
#include <stdbool.h>
#include <stdint.h>
#include "hardware/i2c.h"
#include "hardware/spi.h"
#include "pico/stdlib.h"

#define IMU_I2C_ADDR 0x6AU
#define IMU_REG_WHOAMI 0x0FU
#define I2C_TIMEOUT_US 5000U
#define SPI_RX_PIN 16U  /* GP16 = SPI0 RX/MISO (pin fisico 21) */
#define SPI_CS_PIN 17U  /* GP17 = SPI0 CSn     (pin fisico 22) */
#define SPI_SCK_PIN 18U /* GP18 = SPI0 SCK     (pin fisico 24) */
#define SPI_TX_PIN 19U  /* GP19 = SPI0 TX/MOSI (pin fisico 25) */

static bool i2c_read_reg(uint8_t addr, uint8_t reg, uint8_t *val) {
    bool ok = false;
    if (val != NULL) {
        /* nostop=true mantiene el bus ocupado para enlazar con repeated START. */
        int w = i2c_write_timeout_us(i2c0, addr, &reg, 1U, true, I2C_TIMEOUT_US);
        if (w == 1) {
            int r = i2c_read_timeout_us(i2c0, addr, val, 1U, false, I2C_TIMEOUT_US);
            ok = (r == 1);
        }
    }
    return ok;
}

static bool spi_read_reg(uint cs_pin, uint8_t reg, uint8_t *val) {
    bool ok = false;
    if (val != NULL) {
        /* En el LSM6DSO el bit 7 a 1 indica operación de lectura SPI. */
        uint8_t tx[2] = {(uint8_t)(reg | 0x80U), 0x00U};
        uint8_t rx[2] = {0U, 0U};
        gpio_put(cs_pin, 0);
        int n = spi_write_read_blocking(spi0, tx, rx, 2U);
        gpio_put(cs_pin, 1);
        if (n == 2) {
            *val = rx[1];
            ok = true;
        }
    }
    return ok;
}

int main(void) {
    uint8_t whoami_i2c = 0U;
    uint8_t whoami_spi = 0U;
    bool ok_i2c = false;
    bool ok_spi = false;

    i2c_init(i2c0, 400000U);
    gpio_set_function(4U, GPIO_FUNC_I2C);
    gpio_set_function(5U, GPIO_FUNC_I2C);

    spi_init(spi0, 1000000U);
    gpio_set_function(18U, GPIO_FUNC_SPI);
    gpio_set_function(19U, GPIO_FUNC_SPI);
    gpio_set_function(16U, GPIO_FUNC_SPI);
    gpio_init(SPI_CS_PIN);
    gpio_set_dir(SPI_CS_PIN, GPIO_OUT);
    gpio_put(SPI_CS_PIN, 1);

    ok_i2c = i2c_read_reg(IMU_I2C_ADDR, IMU_REG_WHOAMI, &whoami_i2c);
    ok_spi = spi_read_reg(SPI_CS_PIN, IMU_REG_WHOAMI, &whoami_spi);
    return (ok_i2c && ok_spi && (whoami_i2c == 0x6CU)) ? 0 : 1;
}
