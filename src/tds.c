/**
 * TDS (Total Dissolved Solids) Meter Driver - ATmega16
 */

#include "config.h"
#include "tds.h"
#include "adc.h"

#define TDS_VREF            5.0f
#define TDS_ADC_RESOLUTION  1024    /* 10-bit */
#define TDS_FACTOR          0.5f
#define TEMP_COEFF          0.02f
#define NUM_SAMPLES         10

void tds_init(void) {
    /* ADC already initialized */
}

uint16_t tds_read_raw(void) {
    uint32_t sum = 0;

    for (uint8_t i = 0; i < NUM_SAMPLES; i++) {
        sum += adc_read(TDS_ADC_CHANNEL);
    }

    return sum / NUM_SAMPLES;
}

float tds_read_ppm(float water_temp_c) {
    uint16_t raw = tds_read_raw();

    /* Convert to voltage */
    float voltage = (raw * TDS_VREF) / TDS_ADC_RESOLUTION;

    /* Temperature compensation (ref 25°C) */
    float compensation = 1.0f + TEMP_COEFF * (water_temp_c - 25.0f);
    float comp_voltage = voltage / compensation;

    /* Convert to TDS (ppm) */
    float tds = (133.42f * comp_voltage * comp_voltage * comp_voltage
               - 255.86f * comp_voltage * comp_voltage
               + 857.39f * comp_voltage) * TDS_FACTOR;

    if (tds < 0) tds = 0;

    return tds;
}
