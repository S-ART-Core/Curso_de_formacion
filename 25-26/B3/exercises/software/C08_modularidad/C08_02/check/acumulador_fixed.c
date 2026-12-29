#include <stddef.h>
#include <stdint.h>

int main(void)
{
    const uint8_t lecturas[6] = {50u, 60u, 55u, 45u, 70u, 40u};
    uint32_t suma = 0u;

    for (size_t i = 0u; i < 6u; ++i) {
        suma += lecturas[i];
    }

    /* Suma exacta esperada: 50 + 60 + 55 + 45 + 70 + 40 = 320 */
    return (suma == 320u) ? 0 : 1;
}
