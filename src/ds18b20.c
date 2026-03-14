/**
 * DS18B20 Waterproof Temperature Sensor Driver - ATmega16
 * Dallas 1-Wire protocol
 */

#include "config.h"
#include "ds18b20.h"

/* 1-Wire commands */
#define OW_CMD_SKIP_ROM         0xCC
#define DS18B20_CMD_CONVERT     0x44
#define DS18B20_CMD_READ_SCRATCH 0xBE
#define DS18B20_CMD_WRITE_SCRATCH 0x4E

/* Pin macros */
#define OW_OUTPUT()     (DS18B20_DDR |= (1 << DS18B20_BIT))
#define OW_INPUT()      (DS18B20_DDR &= ~(1 << DS18B20_BIT))
#define OW_HIGH()       (DS18B20_PORT |= (1 << DS18B20_BIT))
#define OW_LOW()        (DS18B20_PORT &= ~(1 << DS18B20_BIT))
#define OW_READ()       ((DS18B20_PIN >> DS18B20_BIT) & 1)

/* 1-Wire Reset */
static uint8_t ow_reset(void) {
    uint8_t presence;

    OW_OUTPUT();
    OW_LOW();
    _delay_us(480);

    OW_INPUT();
    _delay_us(70);

    presence = !OW_READ();
    _delay_us(410);

    return presence;
}

/* Write a single bit */
static void ow_write_bit(uint8_t bit) {
    OW_OUTPUT();
    OW_LOW();

    if (bit) {
        _delay_us(6);
        OW_INPUT();
        _delay_us(64);
    } else {
        _delay_us(60);
        OW_INPUT();
        _delay_us(10);
    }
}

/* Read a single bit */
static uint8_t ow_read_bit(void) {
    uint8_t bit;

    OW_OUTPUT();
    OW_LOW();
    _delay_us(6);

    OW_INPUT();
    _delay_us(9);
    bit = OW_READ();

    _delay_us(55);
    return bit;
}

/* Write a byte */
static void ow_write_byte(uint8_t byte) {
    for (uint8_t i = 0; i < 8; i++) {
        ow_write_bit(byte & 0x01);
        byte >>= 1;
    }
}

/* Read a byte */
static uint8_t ow_read_byte(void) {
    uint8_t byte = 0;
    for (uint8_t i = 0; i < 8; i++) {
        byte >>= 1;
        if (ow_read_bit()) {
            byte |= 0x80;
        }
    }
    return byte;
}

void ds18b20_init(void) {
    OW_INPUT();  /* External pull-up */
}

bool ds18b20_start_conversion(void) {
    if (!ow_reset()) return false;

    ow_write_byte(OW_CMD_SKIP_ROM);
    ow_write_byte(DS18B20_CMD_CONVERT);

    return true;
}

bool ds18b20_read_temperature(float *temp) {
    uint8_t scratch[9];

    if (!ow_reset()) return false;

    ow_write_byte(OW_CMD_SKIP_ROM);
    ow_write_byte(DS18B20_CMD_READ_SCRATCH);

    /* Read scratchpad */
    for (uint8_t i = 0; i < 9; i++) {
        scratch[i] = ow_read_byte();
    }

    /* CRC check */
    uint8_t crc = 0;
    for (uint8_t i = 0; i < 8; i++) {
        uint8_t byte = scratch[i];
        for (uint8_t j = 0; j < 8; j++) {
            uint8_t mix = (crc ^ byte) & 0x01;
            crc >>= 1;
            if (mix) crc ^= 0x8C;
            byte >>= 1;
        }
    }
    if (crc != scratch[8]) return false;

    /* Parse temperature (12-bit) */
    int16_t raw = ((int16_t)scratch[1] << 8) | scratch[0];
    *temp = raw / 16.0f;

    return true;
}

bool ds18b20_set_resolution(ds18b20_resolution_t res) {
    if (!ow_reset()) return false;

    ow_write_byte(OW_CMD_SKIP_ROM);
    ow_write_byte(DS18B20_CMD_WRITE_SCRATCH);
    ow_write_byte(0x00);  /* TH */
    ow_write_byte(0x00);  /* TL */
    ow_write_byte(res);   /* Config */

    return true;
}
