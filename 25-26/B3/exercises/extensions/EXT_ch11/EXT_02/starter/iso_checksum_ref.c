#include <assert.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>

static uint16_t iso_checksum(const uint8_t *data, size_t len)
{
    uint32_t c0 = 0u, c1 = 0u;
    for (size_t i = 0u; i < len; ++i) {
        c0 = (c0 + data[i]) % 255u;
        c1 = (c1 + c0) % 255u;
    }
    uint8_t x = (uint8_t)((255u - ((c0 + c1) % 255u)) % 255u);
    uint8_t y = (uint8_t)((255u - ((c0 + x) % 255u)) % 255u);
    return (uint16_t)(((uint16_t)x << 8) | y);
}

int main(void)
{
    uint8_t pkt[6] = {0x01u, 0x02u, 0x03u, 0x04u, 0x00u, 0x00u};
    uint16_t cs = iso_checksum(pkt, 4u);
    pkt[4] = (uint8_t)(cs >> 8);
    pkt[5] = (uint8_t)(cs & 0xFFu);
    /* Con los dos bytes de checksum anexados, c0 y c1 deben anularse mod 255 */
    uint32_t c0 = 0u, c1 = 0u;
    for (size_t i = 0u; i < 6u; ++i) {
        c0 = (c0 + pkt[i]) % 255u;
        c1 = (c1 + c0) % 255u;
    }
    assert(c0 == 0u && c1 == 0u);
    /* Mutación de 1 bit detectada */
    pkt[2] ^= 0x04u;
    c0 = c1 = 0u;
    for (size_t i = 0u; i < 6u; ++i) { c0 = (c0 + pkt[i]) % 255u; c1 = (c1 + c0) % 255u; }
    assert(c0 != 0u || c1 != 0u);
    printf("EXT-02 ISO CHECKSUM PASS: cs=0x%04X, verificacion nula y mutacion detectada.\n", cs);
    return 0;
}
