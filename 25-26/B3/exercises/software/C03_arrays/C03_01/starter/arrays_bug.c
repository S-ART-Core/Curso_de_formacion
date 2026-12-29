#include <stdint.h>
#include <stdio.h>

int main(void)
{
    uint16_t muestras[8] = {100u, 200u, 300u, 400u, 500u, 600u, 700u, 800u};
    uint32_t suma = 0u;
    /* Recorre el array de 8 muestras para acumular la suma total. */
    for (size_t i = 0u; i < 8u; ++i) {
        suma += muestras[i];
    }
    printf("suma=%u\n", (unsigned)suma);
    return 0;
}
