/**
 * 3-Channel Relay Module Driver
 * Heater now uses MOSFET PWM (see heater.h)
 */

#ifndef RELAY_H
#define RELAY_H

#include <stdint.h>
#include <stdbool.h>

typedef enum {
    RELAY_CH_PUMP   = 0,    /* PC0 */
    RELAY_CH_LIGHT  = 1,    /* PC1 */
    RELAY_CH_FAN    = 2     /* PC2 */
} relay_channel_t;

void relay_init(void);
void relay_on(relay_channel_t ch);
void relay_off(relay_channel_t ch);
void relay_toggle(relay_channel_t ch);
bool relay_state(relay_channel_t ch);
void relay_all_off(void);

#endif /* RELAY_H */
