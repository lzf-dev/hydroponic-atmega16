/**
 * Heater MOSFET PWM Driver
 * Timer1 in Fast PWM 8-bit mode, output on OC1A (PD5)
 */

#include "config.h"
#include "heater.h"

static uint8_t current_duty = 0;

void heater_init(heater_pwm_freq_t freq) {
    /* Set PD5 (OC1A) as output */
    HEATER_PWM_DDR |= (1 << HEATER_PWM_PIN);

    /* Timer1: Fast PWM, 8-bit mode (WGM = 0101)
     * Clear OC1A on compare match, set at BOTTOM
     */
    TCCR1A = (1 << COM1A1)  /* Non-inverting PWM */
           | (1 << WGM10);  /* Fast PWM 8-bit (part 1) */

    TCCR1B = (1 << WGM12);  /* Fast PWM 8-bit (part 2) */

    /* Set prescaler based on desired frequency
     * F_PWM = F_CPU / (prescaler * 256)
     * 
     * At 16MHz:
     *   /1024 = 61 Hz
     *   /256  = 244 Hz  
     *   /64   = 976 Hz
     */
    switch (freq) {
        case HEATER_PWM_FREQ_61HZ:
            TCCR1B |= (1 << CS12) | (1 << CS10);  /* /1024 */
            break;
        case HEATER_PWM_FREQ_244HZ:
            TCCR1B |= (1 << CS12);  /* /256 */
            break;
        case HEATER_PWM_FREQ_976HZ:
        default:
            TCCR1B |= (1 << CS11) | (1 << CS10);  /* /64 */
            break;
    }

    OCR1A = 0;  /* Start with heater off */
    current_duty = 0;
}

void heater_set_duty(uint8_t percent) {
    if (percent > 100) percent = 100;
    current_duty = percent;

    /* Convert 0-100% to 0-255 */
    OCR1A = (uint16_t)percent * 255 / 100;
}

uint8_t heater_get_duty(void) {
    return current_duty;
}

void heater_on(void) {
    heater_set_duty(100);
}

void heater_off(void) {
    heater_set_duty(0);
}

bool heater_is_on(void) {
    return current_duty > 0;
}
