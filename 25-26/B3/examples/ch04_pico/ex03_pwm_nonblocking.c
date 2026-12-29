/* Barrido de ciclo de trabajo PWM cada 100 ms sin retardos bloqueantes. */
#include <stdint.h>
#include "hardware/pwm.h"
#include "pico/stdlib.h"

#define PWM_PIN 15U
#define PWM_WRAP 1000U
#define STEP_PERIOD_US 100000U /* 100 ms por escalón */

int main(void) {
    uint slice = pwm_gpio_to_slice_num(PWM_PIN);
    uint16_t duty = 0U;
    uint32_t last_us = time_us_32();

    gpio_set_function(PWM_PIN, GPIO_FUNC_PWM);
    pwm_set_wrap(slice, PWM_WRAP);
    pwm_set_chan_level(slice, pwm_gpio_to_channel(PWM_PIN), 0U);
    pwm_set_enabled(slice, true);

    for (;;) {
        uint32_t now_us = time_us_32();
        if ((uint32_t)(now_us - last_us) >= STEP_PERIOD_US) {
            last_us += STEP_PERIOD_US;
            duty = (uint16_t)((duty + 100U) % (PWM_WRAP + 100U));
            pwm_set_chan_level(slice, pwm_gpio_to_channel(PWM_PIN), duty);
        }
    }
    return 0;
}
