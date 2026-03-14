/**
 * Heater MOSFET PWM Driver
 * 
 * Uses Timer1 OC1A output on PD5
 * Logic-level MOSFET (IRLZ44N or similar)
 * 
 * Wiring:
 *   PD5 ──[1kΩ]──┬── MOSFET Gate
 *                │
 *              [10kΩ]
 *                │
 *               GND
 * 
 *   +12V ── HEATER ── MOSFET Drain
 *                     MOSFET Source ── GND
 * 
 *   Add 1N4007 flyback diode across heater (cathode to +12V)
 */

#ifndef HEATER_H
#define HEATER_H

#include <stdint.h>
#include <stdbool.h>

/* PWM frequency options */
typedef enum {
    HEATER_PWM_FREQ_61HZ,    /* Slow - for resistive heaters */
    HEATER_PWM_FREQ_244HZ,   /* Medium */
    HEATER_PWM_FREQ_976HZ    /* Fast - less audible noise */
} heater_pwm_freq_t;

/* Functions */
void heater_init(heater_pwm_freq_t freq);
void heater_set_duty(uint8_t percent);  /* 0-100% */
uint8_t heater_get_duty(void);
void heater_on(void);                   /* 100% */
void heater_off(void);                  /* 0% */
bool heater_is_on(void);

#endif /* HEATER_H */
