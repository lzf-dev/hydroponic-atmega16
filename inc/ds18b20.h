/**
 * DS18B20 Waterproof Temperature Sensor Driver
 */

#ifndef DS18B20_H
#define DS18B20_H

#include <stdint.h>
#include <stdbool.h>

typedef enum {
    DS18B20_RES_9BIT  = 0x1F,  /* 93.75ms */
    DS18B20_RES_10BIT = 0x3F,  /* 187.5ms */
    DS18B20_RES_11BIT = 0x5F,  /* 375ms */
    DS18B20_RES_12BIT = 0x7F   /* 750ms (default) */
} ds18b20_resolution_t;

void ds18b20_init(void);
bool ds18b20_start_conversion(void);
bool ds18b20_read_temperature(float *temp);
bool ds18b20_set_resolution(ds18b20_resolution_t res);

#endif /* DS18B20_H */
