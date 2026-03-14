/**
 * DHT22 Temperature & Humidity Sensor Driver - ATmega16
 * 
 * Protocol:
 * 1. MCU sends start signal (low for 1ms, then high)
 * 2. DHT22 responds with low (80us) then high (80us)
 * 3. DHT22 sends 40 bits (5 bytes):
 *    - Bytes 0-1: Humidity (16-bit, 0.1% resolution)
 *    - Bytes 2-3: Temperature (16-bit, 0.1°C resolution, MSB = sign)
 *    - Byte 4: Checksum
 * 4. Each bit: low 50us, then high (26-28us = 0, 70us = 1)
 */

#include "config.h"
#include "dht22.h"

/* Pin macros */
#define DHT22_OUTPUT()  (DHT22_DDR |= (1 << DHT22_BIT))
#define DHT22_INPUT()   (DHT22_DDR &= ~(1 << DHT22_BIT))
#define DHT22_HIGH()    (DHT22_PORT |= (1 << DHT22_BIT))
#define DHT22_LOW()     (DHT22_PORT &= ~(1 << DHT22_BIT))
#define DHT22_READ()    ((DHT22_PIN >> DHT22_BIT) & 1)

static uint8_t dht22_wait_state(uint8_t state, uint16_t timeout_us) {
    while (timeout_us--) {
        if (DHT22_READ() == state) {
            return 1;
        }
        _delay_us(1);
    }
    return 0;
}

void dht22_init(void) {
    /* Set as output, high (idle) */
    DHT22_OUTPUT();
    DHT22_HIGH();
    _delay_ms(1000);  /* DHT22 needs 1s after power-up */
}

bool dht22_read(dht22_data_t *data) {
    uint8_t bytes[5] = {0};
    uint8_t bit_idx = 7;
    uint8_t byte_idx = 0;

    data->valid = false;

    /* Send start signal */
    DHT22_OUTPUT();
    DHT22_LOW();
    _delay_ms(1);
    DHT22_HIGH();
    _delay_us(30);

    /* Switch to input (external pull-up) */
    DHT22_INPUT();

    /* Wait for DHT22 response */
    if (!dht22_wait_state(0, 100)) return false;
    if (!dht22_wait_state(1, 100)) return false;
    if (!dht22_wait_state(0, 100)) return false;

    /* Read 40 bits */
    for (uint8_t i = 0; i < 40; i++) {
        /* Wait for rising edge */
        if (!dht22_wait_state(1, 100)) return false;

        /* Measure high time */
        uint16_t high_time = 0;
        while (DHT22_READ() && high_time < 100) {
            _delay_us(1);
            high_time++;
        }

        /* High > 40us = '1' */
        if (high_time > 40) {
            bytes[byte_idx] |= (1 << bit_idx);
        }

        if (bit_idx == 0) {
            bit_idx = 7;
            byte_idx++;
        } else {
            bit_idx--;
        }
    }

    /* Verify checksum */
    uint8_t checksum = bytes[0] + bytes[1] + bytes[2] + bytes[3];
    if (checksum != bytes[4]) {
        return false;
    }

    /* Parse humidity */
    uint16_t raw_humidity = ((uint16_t)bytes[0] << 8) | bytes[1];
    data->humidity = raw_humidity / 10.0f;

    /* Parse temperature */
    uint16_t raw_temp = ((uint16_t)bytes[2] << 8) | bytes[3];
    if (raw_temp & 0x8000) {
        raw_temp &= 0x7FFF;
        data->temperature = -(raw_temp / 10.0f);
    } else {
        data->temperature = raw_temp / 10.0f;
    }

    data->valid = true;
    return true;
}
