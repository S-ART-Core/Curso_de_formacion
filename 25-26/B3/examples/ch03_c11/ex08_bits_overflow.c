/* Inserción de campos de bits con máscaras y cálculo de 20!*4 en 64 bits. */
#include <stdint.h>
#include <stdio.h>

static uint16_t copiar_bits_3_6_a_5_8(uint16_t destino, uint16_t origen) {
    /* Extraemos 4 bits desde la posición 3 y limpiamos el hueco en bits 5..8. */
    uint16_t campo = (uint16_t)((origen >> 3U) & 0x000FU);
    uint16_t limpio = (uint16_t)(destino & (uint16_t)(~(0x000FU << 5U)));
    return (uint16_t)(limpio | (uint16_t)(campo << 5U));
}

int main(void) {
    uint16_t out = copiar_bits_3_6_a_5_8(0x5555U, 0xAAAAU);
    /* 20! * 4 supera el rango de uint32_t, pero cabe en uint64_t. */
    uint64_t fact = 1ULL;
    uint32_t n = 1U;
    for (n = 1U; n <= 20U; n++) {
        fact *= (uint64_t)n;
    }
    printf("Bits: 0x5555/0xAAAA -> 0x%04X | 20!*4 = %llu\n",
           (unsigned)out, (unsigned long long)(fact * 4ULL));
    return 0;
}
