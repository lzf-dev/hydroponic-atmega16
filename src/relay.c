/**
 * 3-Channel Relay Module Driver - ATmega16
 * Pins: PC0 (Pump), PC1 (Light), PC2 (Fan)
 * Heater moved to MOSFET PWM on PD5
 */

#include "config.h"
#include "relay.h"

#define NUM_RELAYS 3

static uint8_t relay_states = 0;

void relay_init(void) {
    /* Set relay pins as outputs */
    RELAY_DDR |= (1 << RELAY_PUMP) 
               | (1 << RELAY_LIGHT) 
               | (1 << RELAY_FAN);

    /* All relays OFF */
#if RELAY_ACTIVE_HIGH
    RELAY_PORT &= ~((1 << RELAY_PUMP) | (1 << RELAY_LIGHT) | (1 << RELAY_FAN));
#else
    /* Active LOW: HIGH = OFF */
    RELAY_PORT |= (1 << RELAY_PUMP) | (1 << RELAY_LIGHT) | (1 << RELAY_FAN);
#endif
    relay_states = 0;
}

void relay_on(relay_channel_t ch) {
    if (ch >= NUM_RELAYS) return;

#if RELAY_ACTIVE_HIGH
    RELAY_PORT |= (1 << ch);
#else
    RELAY_PORT &= ~(1 << ch);
#endif
    relay_states |= (1 << ch);
}

void relay_off(relay_channel_t ch) {
    if (ch >= NUM_RELAYS) return;

#if RELAY_ACTIVE_HIGH
    RELAY_PORT &= ~(1 << ch);
#else
    RELAY_PORT |= (1 << ch);
#endif
    relay_states &= ~(1 << ch);
}

void relay_toggle(relay_channel_t ch) {
    if (relay_states & (1 << ch)) {
        relay_off(ch);
    } else {
        relay_on(ch);
    }
}

bool relay_state(relay_channel_t ch) {
    return (relay_states >> ch) & 1;
}

void relay_all_off(void) {
    for (uint8_t i = 0; i < NUM_RELAYS; i++) {
        relay_off((relay_channel_t)i);
    }
}
