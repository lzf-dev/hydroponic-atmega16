/**
 * ADC Driver - ATmega16
 * 10-bit ADC, PA0-PA7 inputs
 */

#include "config.h"
#include "adc.h"

void adc_init(void) {
    /* AVCC as reference, ADC0 selected initially */
    ADMUX = (1 << REFS0);

    /* Enable ADC, prescaler = 128 (16MHz/128 = 125kHz) */
    ADCSRA = (1 << ADEN) | (1 << ADPS2) | (1 << ADPS1) | (1 << ADPS0);

    /* Do a dummy conversion */
    ADCSRA |= (1 << ADSC);
    while (ADCSRA & (1 << ADSC));
}

uint16_t adc_read(uint8_t channel) {
    /* Select channel (0-7) */
    ADMUX = (ADMUX & 0xF8) | (channel & 0x07);

    /* Start conversion */
    ADCSRA |= (1 << ADSC);

    /* Wait for completion */
    while (ADCSRA & (1 << ADSC));

    return ADC;
}

float adc_read_voltage(uint8_t channel) {
    uint16_t raw = adc_read(channel);
    return (raw * 5.0f) / 1024.0f;  /* 10-bit, 5V reference */
}
