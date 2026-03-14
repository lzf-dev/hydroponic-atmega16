/**
 * EEPROM Data Logging
 * ATmega16 has 512 bytes EEPROM
 */

#ifndef EEPROM_LOG_H
#define EEPROM_LOG_H

#include <stdint.h>
#include <stdbool.h>

/* Log entry structure (8 bytes each) */
typedef struct {
    uint16_t timestamp;     /* Minutes since boot (max ~45 days) */
    int8_t air_temp;        /* °C (-128 to 127) */
    uint8_t humidity;       /* % (0-100) */
    int8_t water_temp;      /* °C */
    uint16_t tds;           /* ppm (0-65535) */
    uint8_t relay_state;    /* Bit flags */
} log_entry_t;

/* EEPROM layout:
 * 0x000-0x001: Log write index (2 bytes)
 * 0x002-0x003: Log count (2 bytes)  
 * 0x004-0x1FF: Log entries (508 bytes = 63 entries max)
 */
#define EEPROM_LOG_START    0x004
#define EEPROM_LOG_SIZE     508
#define EEPROM_MAX_ENTRIES  (EEPROM_LOG_SIZE / sizeof(log_entry_t))

/* Functions */
void eeprom_log_init(void);
void eeprom_log_write(log_entry_t *entry);
bool eeprom_log_read(uint16_t index, log_entry_t *entry);
uint16_t eeprom_log_count(void);
void eeprom_log_clear(void);
void eeprom_log_dump_all(void);

#endif /* EEPROM_LOG_H */
