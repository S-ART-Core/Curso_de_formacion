#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "p02_app.h"
#include "hal_timer.h"

extern void hal_mock_set_time_us(uint32_t t_us);
extern void hal_mock_advance_us(uint32_t dt_us);
extern const char *hal_mock_last_uart_line(void);

int main(void)
{
    /* Verificación de rollover modular de 32 bits */
    assert(hal_elapsed_us_32(0xFFFFFF00u, 0x00000100u) == 512u);

    p02_app_t app;
    hal_mock_set_time_us(0u);
    p02_app_init(&app);

    /* Antes del periodo de 50 ms no adquiere */
    hal_mock_advance_us(20000u);
    assert(p02_app_step(&app, 50000u) == HAL_OK);
    assert(app.seq == 0u);

    /* Al completar 50 ms adquiere y emite CSV reutilizando p01_core */
    hal_mock_advance_us(30000u);
    assert(p02_app_step(&app, 50000u) == HAL_OK);
    assert(app.seq == 1u);
    assert(cola_count(&app.queue) == 1u);
    assert(strcmp(hal_mock_last_uart_line(), "1,50000,0,2048,1650,0x0001") == 0);

    printf("P02 HOST PASS: reutilizacion P01, HAL mock, rollover 32b y superloop no bloqueante.\n");
    return 0;
}
