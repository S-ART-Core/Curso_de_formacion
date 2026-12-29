/* Cálculo de la media sobre un array recibido como puntero de solo lectura. */
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>

static bool media_u16(const uint16_t *datos, size_t n, double *salida) {
    bool ok = false;
    if ((datos != NULL) && (salida != NULL) && (n > 0U)) {
        uint64_t acc = 0ULL;
        size_t i = 0U;
        for (i = 0U; i < n; i++) {
            acc += datos[i];
        }
        *salida = (double)acc / (double)n;
        ok = true;
    }
    return ok;
}

int main(void) {
    const char nombre[12] = "SolarSense";
    uint16_t muestras[4] = {1000U, 1020U, 980U, 1040U};
    double media = 0.0;

    if (media_u16(muestras, 4U, &media)) {
        printf("%s | &muestras[0]=%p | media=%.1f\n",
               nombre, (void *)&muestras[0], media);
    }
    return 0;
}
