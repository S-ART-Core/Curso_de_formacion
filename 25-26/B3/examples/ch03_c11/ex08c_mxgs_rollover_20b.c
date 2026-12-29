/* Resta modular de marcas temporales MXGS de 20 bits atravesando desbordamiento. */
#include <stdint.h>
#include <stdio.h>

#define MXGS_TIMETAG_MASK 0xFFFFFU
#define MXGS_WIN_A_US     1000U

/* Diferencia modular válida para intervalos menores que una vuelta (2^20 us). */
static uint32_t timetag_diff_20b(uint32_t prev_us, uint32_t curr_us) {
    return (curr_us - prev_us) & MXGS_TIMETAG_MASK;
}

int main(void) {
    uint32_t dt_nom = timetag_diff_20b(1000U, 1500U);
    uint32_t dt_ok = timetag_diff_20b(0xFFFC0U, 0x003A8U);
    uint32_t dt_late = timetag_diff_20b(0xFFFC0U, 0x003A9U);

    printf("Nominal:  1000 -> 1500      = %u us\n", (unsigned)dt_nom);
    printf("Rollover: 0xFFFC0 -> 0x003A8 = %u us (ventana A: %s)\n",
           (unsigned)dt_ok, (dt_ok <= MXGS_WIN_A_US) ? "DISPARA" : "NO");
    printf("Rollover: 0xFFFC0 -> 0x003A9 = %u us (ventana A: %s)\n",
           (unsigned)dt_late, (dt_late <= MXGS_WIN_A_US) ? "DISPARA" : "NO");
    return ((dt_nom == 500U) && (dt_ok == 1000U) && (dt_late == 1001U)) ? 0 : 1;
}
