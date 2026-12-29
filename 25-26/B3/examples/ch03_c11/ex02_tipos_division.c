/* División entera, división en coma flotante y aritmética modular. */
#include <stdint.h>
#include <stdio.h>

int main(void) {
    int32_t cuentas = 5;
    int32_t divisor = 2;
    /* Dos operandos enteros producen división entera con truncamiento. */
    int32_t cociente_entero = cuentas / divisor;
    /* Convertir a double antes de dividir conserva la parte fraccionaria. */
    double cociente_real = (double)cuentas / (double)divisor;
    uint8_t contador = 250U;
    /* La conversión explícita a uint8_t reduce el resultado módulo 256. */
    uint8_t suma_mod256 = (uint8_t)(contador + 10U);

    printf("Entera: %d/%d = %d | Real: %.2f\n",
           cuentas, divisor, cociente_entero, cociente_real);
    printf("uint8_t 250 + 10 = %u (envoltura mod 256)\n",
           (unsigned)suma_mod256);
    return 0;
}
