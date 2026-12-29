/* Selección de modo operativo según rango térmico mediante if/else if. */
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>

typedef enum {
    MODO_SEGURO = 0,
    MODO_NOMINAL = 1,
    MODO_CALIBRACION = 2
} modo_sistema_t;

static const char *nombre_modo(modo_sistema_t modo) {
    const char *texto = "DESCONOCIDO";
    if (modo == MODO_SEGURO) {
        texto = "SEGURO";
    } else if (modo == MODO_NOMINAL) {
        texto = "NOMINAL";
    } else if (modo == MODO_CALIBRACION) {
        texto = "CALIBRACION";
    }
    return texto;
}

int main(void) {
    modo_sistema_t modo = MODO_NOMINAL;
    int32_t temp_c = 42;
    bool en_rango = (temp_c >= -10) && (temp_c <= 60);

    if (!en_rango) {
        modo = MODO_SEGURO;
    }
    printf("Estado: %s (T=%d C)\n", nombre_modo(modo), (int)temp_c);
    return 0;
}
