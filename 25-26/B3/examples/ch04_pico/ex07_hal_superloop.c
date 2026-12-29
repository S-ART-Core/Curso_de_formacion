/* Superloop no bloqueante desacoplado del hardware mediante tabla HAL. */
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>

typedef struct {
    uint32_t (*now_ms)(void);
    uint16_t (*read_adc)(void);
    void (*emit_csv)(uint32_t t_ms, uint16_t raw, uint32_t mv);
} simple_hal_t;

static uint32_t g_sim_ms = 0U;
static uint32_t mock_now_ms(void) { return g_sim_ms; }
static uint16_t mock_read_adc(void) { return (uint16_t)(2000U + (g_sim_ms % 500U)); }
static void mock_emit_csv(uint32_t t_ms, uint16_t raw, uint32_t mv) {
    printf("t=%u ms, raw=%u, mv=%u\n", (unsigned)t_ms, (unsigned)raw, (unsigned)mv);
}

int main(void) {
    const simple_hal_t hal = {mock_now_ms, mock_read_adc, mock_emit_csv};
    uint32_t last_acq = 0U;
    uint32_t last_hb = 0U;

    for (g_sim_ms = 0U; g_sim_ms <= 200U; g_sim_ms += 10U) {
        if ((hal.now_ms() - last_acq) >= 50U) {
            last_acq += 50U;
            uint16_t raw = hal.read_adc();
            uint32_t mv = ((uint32_t)raw * 3300U) / 4095U;
            hal.emit_csv(hal.now_ms(), raw, mv);
        }
        if ((hal.now_ms() - last_hb) >= 100U) {
            last_hb += 100U;
            printf("t=%u ms, heartbeat=TOGGLE\n", (unsigned)hal.now_ms());
        }
    }
    return 0;
}
