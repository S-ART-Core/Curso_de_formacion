/* Empaquetado big-endian de una trama de telemetría independiente del relleno. */
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>

typedef struct {
    uint32_t seq;
    uint16_t counts;
    uint8_t flags;
} trama_corta_t;

static void serializar_be(const trama_corta_t *t, uint8_t out[7]) {
    out[0] = (uint8_t)(t->seq >> 24U);
    out[1] = (uint8_t)(t->seq >> 16U);
    out[2] = (uint8_t)(t->seq >> 8U);
    out[3] = (uint8_t)(t->seq & 0xFFU);
    out[4] = (uint8_t)(t->counts >> 8U);
    out[5] = (uint8_t)(t->counts & 0xFFU);
    out[6] = t->flags;
}

int main(void) {
    trama_corta_t t = {0x0000002AU, 0x04D2U, 0x01U};
    uint8_t wire[7] = {0};
    size_t i = 0U;

    serializar_be(&t, wire);
    printf("sizeof(struct)=%zu B | wire(7 B)=", sizeof(t));
    for (i = 0U; i < sizeof(wire); i++) {
        printf("%02X ", (unsigned)wire[i]);
    }
    printf("\n");
    return 0;
}
