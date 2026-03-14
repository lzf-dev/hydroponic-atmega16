/**
 * DHT22 Temperature & Humidity Sensor Driver
 */

#ifndef DHT22_H
#define DHT22_H

#include <stdint.h>
#include <stdbool.h>

typedef struct {
    float temperature;  /* °C */
    float humidity;     /* % RH */
    bool valid;
} dht22_data_t;

void dht22_init(void);
bool dht22_read(dht22_data_t *data);

#endif /* DHT22_H */
