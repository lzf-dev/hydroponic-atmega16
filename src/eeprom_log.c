/**
 * EEPROM Data Logging - ATmega16
 * Circular buffer for sensor data logging
 */

#include "config.h"
#include "eeprom_log.h"
#include "uart.h"
#include <avr/eeprom.h>

/* EEPROM addresses for metadata */
#define EEPROM_ADDR_INDEX   ((uint16_t*)0x000)
#define EEPROM_ADDR_COUNT   ((uint16_t*)0x002)

static uint16_t write_index;
static uint16_t log_count;

void eeprom_log_init(void) {
    /* Read current state from EEPROM */
    write_index = eeprom_read_word(EEPROM_ADDR_INDEX);
    log_count = eeprom_read_word(EEPROM_ADDR_COUNT);

    /* Validate (check for uninitialized EEPROM) */
    if (write_index >= EEPROM_MAX_ENTRIES || write_index == 0xFFFF) {
        write_index = 0;
        eeprom_update_word(EEPROM_ADDR_INDEX, write_index);
    }
    if (log_count > EEPROM_MAX_ENTRIES || log_count == 0xFFFF) {
        log_count = 0;
        eeprom_update_word(EEPROM_ADDR_COUNT, log_count);
    }
}

void eeprom_log_write(log_entry_t *entry) {
    uint16_t addr = EEPROM_LOG_START + (write_index * sizeof(log_entry_t));

    /* Write entry byte by byte */
    eeprom_update_block(entry, (void*)addr, sizeof(log_entry_t));

    /* Update index (circular) */
    write_index++;
    if (write_index >= EEPROM_MAX_ENTRIES) {
        write_index = 0;
    }
    eeprom_update_word(EEPROM_ADDR_INDEX, write_index);

    /* Update count */
    if (log_count < EEPROM_MAX_ENTRIES) {
        log_count++;
        eeprom_update_word(EEPROM_ADDR_COUNT, log_count);
    }
}

bool eeprom_log_read(uint16_t index, log_entry_t *entry) {
    if (index >= log_count) {
        return false;
    }

    /* Calculate actual index (handle circular buffer) */
    uint16_t actual_idx;
    if (log_count < EEPROM_MAX_ENTRIES) {
        actual_idx = index;
    } else {
        /* Buffer is full, oldest entry is at write_index */
        actual_idx = (write_index + index) % EEPROM_MAX_ENTRIES;
    }

    uint16_t addr = EEPROM_LOG_START + (actual_idx * sizeof(log_entry_t));
    eeprom_read_block(entry, (void*)addr, sizeof(log_entry_t));

    return true;
}

uint16_t eeprom_log_count(void) {
    return log_count;
}

void eeprom_log_clear(void) {
    write_index = 0;
    log_count = 0;
    eeprom_update_word(EEPROM_ADDR_INDEX, write_index);
    eeprom_update_word(EEPROM_ADDR_COUNT, log_count);
}

void eeprom_log_dump_all(void) {
    log_entry_t entry;

    uart_printf("\n=== EEPROM Log Dump (%d entries) ===\n", log_count);
    uart_puts("Time(min) | AirT | Hum | WatT | TDS  | Relay\n");
    uart_puts("----------|------|-----|------|------|------\n");

    for (uint16_t i = 0; i < log_count; i++) {
        if (eeprom_log_read(i, &entry)) {
            uart_printf("%9u | %4d | %3u | %4d | %4u | 0x%02X\n",
                       entry.timestamp,
                       entry.air_temp,
                       entry.humidity,
                       entry.water_temp,
                       entry.tds,
                       entry.relay_state);
        }
    }
    uart_puts("=================================\n");
}
