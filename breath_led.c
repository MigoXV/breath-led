#include "ti_msp_dl_config.h"

#define LED_PORT GPIO_LEDS_PORT
#define LED_PIN  GPIO_LEDS_USER_LED_RED_PIN

enum {
    PWM_STEPS = 100,
    STEP_DELAY_CYCLES = 2800,
    FRAME_HOLD_CYCLES = 2200,
};

static void led_on(void)
{
    DL_GPIO_setPins(LED_PORT, LED_PIN);
}

static void led_off(void)
{
    DL_GPIO_clearPins(LED_PORT, LED_PIN);
}

static void software_pwm_frame(uint32_t duty)
{
    for (uint32_t tick = 0; tick < PWM_STEPS; tick++) {
        if (tick < duty) {
            led_on();
        } else {
            led_off();
        }
        delay_cycles(STEP_DELAY_CYCLES);
    }
}

int main(void)
{
    SYSCFG_DL_init();

    while (1) {
        for (uint32_t duty = 0; duty <= PWM_STEPS; duty++) {
            software_pwm_frame(duty);
            delay_cycles(FRAME_HOLD_CYCLES);
        }

        for (uint32_t duty = PWM_STEPS; duty > 0; duty--) {
            software_pwm_frame(duty);
            delay_cycles(FRAME_HOLD_CYCLES);
        }
    }
}
