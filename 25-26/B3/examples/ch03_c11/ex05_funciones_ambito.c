/* Saturación de lecturas ADC mediante una función auxiliar con prototipo. */
#include <stdint.h>
#include <stdio.h>

static uint16_t saturar_u16(uint32_t valor, uint16_t limite);

int main(void) {
    uint32_t lectura_a = 1800U;
    uint32_t lectura_b = 5000U;
    uint16_t acotada_a = saturar_u16(lectura_a, 4095U);
    uint16_t acotada_b = saturar_u16(lectura_b, 4095U);

    printf("saturar(1800)=%u | saturar(5000)=%u\n",
           (unsigned)acotada_a, (unsigned)acotada_b);
    return 0;
}

static uint16_t saturar_u16(uint32_t valor, uint16_t limite) {
    uint16_t resultado = (valor > (uint32_t)limite) ? limite : (uint16_t)valor;
    return resultado;
}
