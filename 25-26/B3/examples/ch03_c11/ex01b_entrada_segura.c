/* Lectura de cuentas ADC desde stdin con validación de formato y rango. */
#include <errno.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void descartar_resto_linea(void) {
    int ch = getchar();
    while ((ch != '\n') && (ch != EOF)) {
        ch = getchar();
    }
}

static bool parsear_entero_acotado(const char *texto, int32_t min_v,
                                   int32_t max_v, int32_t *out) {
    bool ok = false;
    if ((texto != NULL) && (out != NULL)) {
        char *fin = NULL;
        errno = 0;
        long val = strtol(texto, &fin, 10);
        /* Aceptamos la entrada solo si se consumió toda la línea sin desbordar. */
        if ((errno == 0) && (fin != texto) &&
            ((*fin == '\n') || (*fin == '\0')) &&
            (val >= (long)min_v) && (val <= (long)max_v)) {
            *out = (int32_t)val;
            ok = true;
        }
    }
    return ok;
}

int main(void) {
    char linea[32];
    uint32_t validas = 0U;
    uint32_t rechazadas = 0U;

    while (fgets(linea, (int)sizeof(linea), stdin) != NULL) {
        size_t len = strlen(linea);
        /* Si falta '\n' antes de EOF, la línea superó el búfer y descartamos el resto. */
        bool truncada = (len > 0U) && (linea[len - 1U] != '\n') && !feof(stdin);
        if (truncada) {
            descartar_resto_linea();
            rechazadas++;
            printf("Entrada rechazada: línea demasiado larga\n");
        } else {
            int32_t cuentas = 0;
            if (parsear_entero_acotado(linea, 0, 4095, &cuentas)) {
                validas++;
                printf("Entrada válida: cuentas=%d\n", (int)cuentas);
            } else {
                rechazadas++;
                printf("Entrada rechazada: formato o rango inválido\n");
            }
        }
    }
    printf("Resumen stdin: válidas=%u rechazadas=%u\n",
           (unsigned)validas, (unsigned)rechazadas);
    return (validas > 0U) ? 0 : 1;
}
