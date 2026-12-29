/* Conversión básica de cuentas de un ADC de 12 bits a milivoltios. */
#include <stdint.h>
#include <stdio.h>

int main(void) {
    const double VREF_MV = 3300.0;
    const uint16_t ADC_MAX = 4095U;
    uint16_t raw_counts = 2048U;
    double voltage_mv = ((double)raw_counts * VREF_MV) / (double)ADC_MAX;

    printf("SolarSense demo | cuentas=%u | tension=%.2f mV\n",
           (unsigned)raw_counts, voltage_mv);
    return 0;
}
