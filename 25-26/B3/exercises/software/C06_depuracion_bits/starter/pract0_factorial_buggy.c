/*
 * Calcula el factorial de los enteros del 1 al 20,
 * multiplica cada resultado por cuatro y lo almacena
 * para su inspección mediante GDB.
 */
#include <stdint.h>

int main(void) {
    volatile uint32_t results[20] = {0U};
    uint32_t fact = 1U;
    uint32_t n = 1U;

    for (n = 1U; n < 20U; n++) {
        fact = fact * n;
        results[n - 1U] = fact * 2U;
    }

    return (int)(results[0] == 0U);
}
