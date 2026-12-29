/* Contraste entre variables automáticas, estado estático y reserva en heap. */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

static uint32_t siguiente_secuencia(void) {
    static uint32_t contador = 0U; /* Persiste entre llamadas */
    contador++;
    return contador;
}

int main(void) {
    int status = 1;
    uint32_t s1 = siguiente_secuencia();
    uint32_t s2 = siguiente_secuencia();
    uint16_t *bufer = (uint16_t *)calloc(4U, sizeof(uint16_t));

    if (bufer != NULL) {
        bufer[0] = 4095U;
        printf("seq=%u,%u | heap bufer[0]=%u\n",
               (unsigned)s1, (unsigned)s2, (unsigned)bufer[0]);
        free(bufer);
        status = 0;
    }
    return status;
}
