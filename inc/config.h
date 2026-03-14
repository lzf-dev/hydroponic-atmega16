/**
 * Hydroponics Controller Configuration
 * ATmega16 @ 16MHz
 */

#ifndef CONFIG_H
#define CONFIG_H

#include <avr/io.h>
#include <avr/interrupt.h>
#include <util/delay.h>
#include <stdint.h>
#include <stdbool.h>

/* System clock */
#ifndef F_CPU
#define F_CPU 16000000UL
#endif

/* UART */
#define UART_BAUD       115200

/* DHT22 pin (PD2) */
#define DHT22_DDR       DDRD
#define DHT22_PORT      PORTD
#define DHT22_PIN       PIND
#define DHT22_BIT       2

/* DS18B20 pin (PD3) */
#define DS18B20_DDR     DDRD
#define DS18B20_PORT    PORTD
#define DS18B20_PIN     PIND
#define DS18B20_BIT     3

/* TDS analog input (PA0 = ADC0) */
#define TDS_ADC_CHANNEL 0

/* Relay pins (PC0-PC2) - Only 3 relays now */
#define RELAY_DDR       DDRC
#define RELAY_PORT      PORTC
#define RELAY_PUMP      0
#define RELAY_LIGHT     1
#define RELAY_FAN       2

/* Relay active level (1 = active HIGH, 0 = active LOW) */
#define RELAY_ACTIVE_HIGH   0

/* Heater MOSFET PWM output (PD5 = OC1A) */
#define HEATER_PWM_DDR  DDRD
#define HEATER_PWM_PORT PORTD
#define HEATER_PWM_PIN  5

/* Control thresholds */
#define TEMP_AIR_MIN        20.0f   /* °C */
#define TEMP_AIR_MAX        28.0f   /* °C */
#define TEMP_WATER_MIN      18.0f   /* °C */
#define TEMP_WATER_MAX      26.0f   /* °C */
#define HUMIDITY_MIN        50.0f   /* % */
#define HUMIDITY_MAX        80.0f   /* % */
#define TDS_MIN             400.0f  /* ppm */
#define TDS_MAX             1200.0f /* ppm */

/* Timing intervals (ms) */
#define SENSOR_READ_INTERVAL    2000
#define PRINT_INTERVAL          5000

/* Debug level (0=none, 1=error, 2=warn, 3=info, 4=debug, 5=verbose) */
#define DEBUG_LEVEL             3

/* PID defaults for water heater */
#define PID_KP                  10.0f
#define PID_KI                  0.5f
#define PID_KD                  2.0f
#define PID_WATER_SETPOINT      22.0f

#endif /* CONFIG_H */
