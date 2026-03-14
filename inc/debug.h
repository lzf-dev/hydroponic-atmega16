/**
 * Debug Output Macros
 */

#ifndef DEBUG_H
#define DEBUG_H

#include "uart.h"

/* Debug levels */
#define DEBUG_LEVEL_NONE    0
#define DEBUG_LEVEL_ERROR   1
#define DEBUG_LEVEL_WARN    2
#define DEBUG_LEVEL_INFO    3
#define DEBUG_LEVEL_DEBUG   4
#define DEBUG_LEVEL_VERBOSE 5

/* Set debug level (can override in config.h) */
#ifndef DEBUG_LEVEL
#define DEBUG_LEVEL DEBUG_LEVEL_INFO
#endif

/* Debug macros */
#if DEBUG_LEVEL >= DEBUG_LEVEL_ERROR
#define DEBUG_ERROR(fmt, ...) do { uart_puts("[ERR] "); uart_printf(fmt, ##__VA_ARGS__); } while(0)
#else
#define DEBUG_ERROR(fmt, ...)
#endif

#if DEBUG_LEVEL >= DEBUG_LEVEL_WARN
#define DEBUG_WARN(fmt, ...) do { uart_puts("[WRN] "); uart_printf(fmt, ##__VA_ARGS__); } while(0)
#else
#define DEBUG_WARN(fmt, ...)
#endif

#if DEBUG_LEVEL >= DEBUG_LEVEL_INFO
#define DEBUG_INFO(fmt, ...) do { uart_puts("[INF] "); uart_printf(fmt, ##__VA_ARGS__); } while(0)
#else
#define DEBUG_INFO(fmt, ...)
#endif

#if DEBUG_LEVEL >= DEBUG_LEVEL_DEBUG
#define DEBUG_DBG(fmt, ...) do { uart_puts("[DBG] "); uart_printf(fmt, ##__VA_ARGS__); } while(0)
#else
#define DEBUG_DBG(fmt, ...)
#endif

#if DEBUG_LEVEL >= DEBUG_LEVEL_VERBOSE
#define DEBUG_VERBOSE(fmt, ...) do { uart_puts("[VRB] "); uart_printf(fmt, ##__VA_ARGS__); } while(0)
#else
#define DEBUG_VERBOSE(fmt, ...)
#endif

/* Hex dump helper */
void debug_hex_dump(const uint8_t *data, uint8_t len);

/* Timing debug */
void debug_print_uptime(uint32_t ms);

#endif /* DEBUG_H */
