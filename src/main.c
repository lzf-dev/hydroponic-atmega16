/**
 * Hydroponics Controller - Main
 * 
 * ATmega16 @ 16MHz
 * 
 * Features:
 *   - DHT22: Air temperature & humidity (PD2)
 *   - DS18B20: Water temperature (PD3)
 *   - TDS Meter: Nutrient concentration (PA0)
 *   - 3-channel relay: Pump, Light, Fan (PC0-2)
 *   - MOSFET PWM heater with PID control (PD5)
 *   - EEPROM data logging (circular buffer)
 *   - UART debug output with levels
 */

#include "config.h"
#include "uart.h"
#include "adc.h"
#include "dht22.h"
#include "ds18b20.h"
#include "tds.h"
#include "relay.h"
#include "heater.h"
#include "eeprom_log.h"
#include "pid.h"
#include "debug.h"

/* Sensor data */
static dht22_data_t air_data;
static float water_temp = 0.0f;
static float tds_ppm = 0.0f;

/* PID controller for water temperature */
static pid_controller_t water_temp_pid;

/* Timing */
static volatile uint32_t millis_counter = 0;
static uint32_t boot_minutes = 0;

/* Log interval (minutes) */
#define LOG_INTERVAL_MIN    5

ISR(TIMER0_OVF_vect) {
    millis_counter++;
}

static void timer0_init(void) {
    TCCR0 = (1 << CS01) | (1 << CS00);  /* Prescaler 64 */
    TIMSK |= (1 << TOIE0);
    sei();
}

static uint32_t millis(void) {
    uint32_t m;
    cli();
    m = millis_counter;
    sei();
    return m;
}

static void print_banner(void) {
    uart_puts("\n\n");
    uart_puts("============================================\n");
    uart_puts("    HYDROPONICS CONTROLLER v2.1\n");
    uart_puts("    ATmega16 @ 16MHz\n");
    uart_puts("============================================\n");
    uart_puts("Features:\n");
    uart_puts("  - DHT22 (air temp/humidity)\n");
    uart_puts("  - DS18B20 (water temp)\n");
    uart_puts("  - TDS sensor (nutrients)\n");
    uart_puts("  - 3x Relay (pump/light/fan)\n");
    uart_puts("  - MOSFET PWM heater + PID\n");
    uart_puts("  - EEPROM data logging\n");
    uart_puts("============================================\n\n");
}

static void print_status(void) {
    uart_puts("\n");
    uart_puts("+------ SENSOR READINGS ------+\n");

    /* Uptime */
    uart_puts("| Uptime: ");
    debug_print_uptime(millis());
    uart_puts("\n");

    /* Air conditions */
    if (air_data.valid) {
        uart_printf("| Air Temp:    %d.%d C\n", 
                    (int)air_data.temperature, 
                    ((int)(air_data.temperature * 10)) % 10);
        uart_printf("| Humidity:    %d.%d %%\n", 
                    (int)air_data.humidity, 
                    ((int)(air_data.humidity * 10)) % 10);
    } else {
        uart_puts("| Air Temp:    ERROR\n");
        uart_puts("| Humidity:    ERROR\n");
    }

    /* Water conditions */
    uart_printf("| Water Temp:  %d.%d C (target: %d.%d)\n", 
                (int)water_temp, 
                ((int)(water_temp * 10)) % 10,
                (int)water_temp_pid.setpoint,
                ((int)(water_temp_pid.setpoint * 10)) % 10);
    uart_printf("| TDS:         %d ppm\n", (int)tds_ppm);

    uart_puts("+------ OUTPUT STATES --------+\n");
    uart_printf("| Pump:   %s\n", relay_state(RELAY_CH_PUMP) ? "ON " : "OFF");
    uart_printf("| Light:  %s\n", relay_state(RELAY_CH_LIGHT) ? "ON " : "OFF");
    uart_printf("| Fan:    %s\n", relay_state(RELAY_CH_FAN) ? "ON " : "OFF");
    uart_printf("| Heater: %d%% PWM\n", heater_get_duty());

    uart_puts("+------ EEPROM LOG -----------+\n");
    uart_printf("| Entries: %d / %d\n", eeprom_log_count(), EEPROM_MAX_ENTRIES);
    uart_puts("+-----------------------------+\n");
}

static void control_logic(uint32_t now) {
    /* Fan control (simple on/off based on temp/humidity) */
    if (air_data.valid) {
        if (air_data.temperature > TEMP_AIR_MAX || air_data.humidity > HUMIDITY_MAX) {
            relay_on(RELAY_CH_FAN);
            DEBUG_DBG("Fan ON (temp=%d, hum=%d)\n", 
                     (int)air_data.temperature, (int)air_data.humidity);
        } else if (air_data.temperature < (TEMP_AIR_MAX - 2.0f) && 
                   air_data.humidity < (HUMIDITY_MAX - 5.0f)) {
            relay_off(RELAY_CH_FAN);
        }
    }

    /* Water heater - PID control via MOSFET PWM */
    if (water_temp > 0) {  /* Valid reading */
        float pid_output = pid_compute(&water_temp_pid, water_temp, now);
        heater_set_duty((uint8_t)pid_output);

        DEBUG_VERBOSE("PID: input=%d.%d, output=%d%%\n",
                     (int)water_temp, ((int)(water_temp * 10)) % 10,
                     (int)pid_output);
    }
}

static void log_data(void) {
    log_entry_t entry;

    entry.timestamp = (uint16_t)boot_minutes;
    entry.air_temp = air_data.valid ? (int8_t)air_data.temperature : -128;
    entry.humidity = air_data.valid ? (uint8_t)air_data.humidity : 0;
    entry.water_temp = (int8_t)water_temp;
    entry.tds = (uint16_t)tds_ppm;
    entry.relay_state = (relay_state(RELAY_CH_PUMP) << 0)
                      | (relay_state(RELAY_CH_LIGHT) << 1)
                      | (relay_state(RELAY_CH_FAN) << 2)
                      | (heater_is_on() << 3);

    eeprom_log_write(&entry);
    DEBUG_INFO("Logged entry #%d at minute %u\n", eeprom_log_count(), boot_minutes);
}

static void process_uart_command(void) {
    if (!uart_available()) return;

    char c = uart_getc();

    switch (c) {
        case 'h':
        case '?':
            uart_puts("\n=== COMMANDS ===\n");
            uart_puts("  h/? - Help\n");
            uart_puts("  s   - Status\n");
            uart_puts("  d   - Dump EEPROM log\n");
            uart_puts("  c   - Clear EEPROM log\n");
            uart_puts("  p   - Pump toggle\n");
            uart_puts("  l   - Light toggle\n");
            uart_puts("  f   - Fan toggle\n");
            uart_puts("  +/- - Adjust water temp setpoint\n");
            uart_puts("  0-9 - Set heater PWM (0=off, 9=90%)\n");
            uart_puts("  r   - Reset PID\n");
            uart_puts("================\n");
            break;

        case 's':
            print_status();
            break;

        case 'd':
            eeprom_log_dump_all();
            break;

        case 'c':
            eeprom_log_clear();
            uart_puts("EEPROM log cleared.\n");
            break;

        case 'p':
            relay_toggle(RELAY_CH_PUMP);
            uart_printf("Pump: %s\n", relay_state(RELAY_CH_PUMP) ? "ON" : "OFF");
            break;

        case 'l':
            relay_toggle(RELAY_CH_LIGHT);
            uart_printf("Light: %s\n", relay_state(RELAY_CH_LIGHT) ? "ON" : "OFF");
            break;

        case 'f':
            relay_toggle(RELAY_CH_FAN);
            uart_printf("Fan: %s\n", relay_state(RELAY_CH_FAN) ? "ON" : "OFF");
            break;

        case '+':
            water_temp_pid.setpoint += 0.5f;
            uart_printf("Water setpoint: %d.%d C\n",
                       (int)water_temp_pid.setpoint,
                       ((int)(water_temp_pid.setpoint * 10)) % 10);
            break;

        case '-':
            water_temp_pid.setpoint -= 0.5f;
            uart_printf("Water setpoint: %d.%d C\n",
                       (int)water_temp_pid.setpoint,
                       ((int)(water_temp_pid.setpoint * 10)) % 10);
            break;

        case '0': case '1': case '2': case '3': case '4':
        case '5': case '6': case '7': case '8': case '9':
            {
                uint8_t duty = (c - '0') * 10;
                if (duty > 90) duty = 100;
                heater_set_duty(duty);
                uart_printf("Heater: %d%% (manual)\n", duty);
                pid_reset(&water_temp_pid);  /* Reset PID to avoid fighting manual control */
            }
            break;

        case 'r':
            pid_reset(&water_temp_pid);
            uart_puts("PID reset.\n");
            break;

        default:
            uart_printf("Unknown command: '%c'. Press 'h' for help.\n", c);
            break;
    }
}

int main(void) {
    uint32_t last_sensor_read = 0;
    uint32_t last_print = 0;
    uint32_t last_log = 0;
    uint32_t last_minute = 0;
    uint8_t ds18b20_converting = 0;
    uint32_t ds18b20_start_time = 0;

    /* Initialize peripherals */
    timer0_init();
    uart_init(UART_BAUD);
    adc_init();
    dht22_init();
    ds18b20_init();
    tds_init();
    relay_init();
    eeprom_log_init();

    /* Initialize MOSFET heater PWM */
    heater_init(HEATER_PWM_FREQ_976HZ);

    /* Initialize PID for water temperature */
    pid_init(&water_temp_pid, PID_KP, PID_KI, PID_KD);
    pid_set_setpoint(&water_temp_pid, PID_WATER_SETPOINT);
    pid_set_limits(&water_temp_pid, 0.0f, 100.0f);
    pid_set_sample_time(&water_temp_pid, 1000);

    print_banner();
    DEBUG_INFO("System initialized. Press 'h' for commands.\n");

    _delay_ms(100);

    while (1) {
        uint32_t now = millis();

        /* Track minutes for logging */
        if ((now - last_minute) >= 60000) {
            last_minute = now;
            boot_minutes++;
        }

        /* Read sensors */
        if ((now - last_sensor_read) >= SENSOR_READ_INTERVAL) {
            last_sensor_read = now;

            /* DHT22 */
            if (dht22_read(&air_data)) {
                DEBUG_VERBOSE("DHT22: T=%d.%d H=%d.%d\n",
                             (int)air_data.temperature, 
                             ((int)(air_data.temperature * 10)) % 10,
                             (int)air_data.humidity,
                             ((int)(air_data.humidity * 10)) % 10);
            } else {
                DEBUG_WARN("DHT22 read failed\n");
            }

            /* Start DS18B20 conversion */
            if (!ds18b20_converting) {
                if (ds18b20_start_conversion()) {
                    ds18b20_converting = 1;
                    ds18b20_start_time = now;
                    DEBUG_VERBOSE("DS18B20 conversion started\n");
                } else {
                    DEBUG_WARN("DS18B20 start failed\n");
                }
            }

            /* TDS */
            tds_ppm = tds_read_ppm(water_temp > 0 ? water_temp : 25.0f);
            DEBUG_VERBOSE("TDS: %d ppm\n", (int)tds_ppm);

            /* Run control logic */
            control_logic(now);
        }

        /* DS18B20 conversion complete */
        if (ds18b20_converting && (now - ds18b20_start_time) >= 750) {
            if (ds18b20_read_temperature(&water_temp)) {
                DEBUG_VERBOSE("DS18B20: %d.%d C\n",
                             (int)water_temp, ((int)(water_temp * 10)) % 10);
            } else {
                DEBUG_WARN("DS18B20 read failed\n");
            }
            ds18b20_converting = 0;
        }

        /* Log to EEPROM periodically */
        if ((now - last_log) >= (LOG_INTERVAL_MIN * 60000UL)) {
            last_log = now;
            log_data();
        }

        /* Print status */
        if ((now - last_print) >= PRINT_INTERVAL) {
            last_print = now;
            print_status();
        }

        /* Process UART commands */
        process_uart_command();

        _delay_ms(10);
    }

    return 0;
}
