/* Iteración acotada con for, while y do-while en lectura de sensores. */
#include <stdint.h>
#include <stdio.h>

int main(void) {
    uint32_t suma = 0U;
    uint32_t k = 0U;
    for (k = 1U; k <= 5U; k++) {
        suma += k * 100U;
    }

    uint32_t intentos = 0U;
    uint32_t listo = 0U;
    while ((listo == 0U) && (intentos < 3U)) {
        intentos++;
        if (intentos == 2U) {
            listo = 1U;
        }
    }

    uint32_t ciclos = 0U;
    do {
        ciclos++;
    } while (ciclos < 1U);

    printf("for suma=%u | while intentos=%u (listo=%u) | do-while=%u\n",
           (unsigned)suma, (unsigned)intentos,
           (unsigned)listo, (unsigned)ciclos);
    return 0;
}
