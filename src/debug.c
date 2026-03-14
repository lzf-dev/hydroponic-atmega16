/**
 * Debug Output Helpers
 */

#include "config.h"
#include "debug.h"

void debug_hex_dump(const uint8_t *data, uint8_t len) {
    uart_puts("HEX: ");
    for (uint8_t i = 0; i < len; i++) {
        uart_printf("%02X ", data[i]);
    }
    uart_puts("\n");
}

void debug_print_uptime(uint32_t ms) {
    uint32_t seconds = ms / 1000;
    uint32_t minutes = seconds / 60;
    uint32_t hours = minutes / 60;
    uint32_t days = hours / 24;

    if (days > 0) {
        uart_printf("%lud %02lu:%02lu:%02lu",
                   days,
                   hours % 24,
                   minutes % 60,
                   seconds % 60);
    } else if (hours > 0) {
        uart_printf("%02lu:%02lu:%02lu",
                   hours,
                   minutes % 60,
                   seconds % 60);
    } else {
        uart_printf("%02lu:%02lu",
                   minutes,
                   seconds % 60);
    }
}
