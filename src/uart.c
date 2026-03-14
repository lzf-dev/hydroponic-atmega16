/**
 * UART Driver - ATmega16
 * TX: PD1, RX: PD0
 */

#include "config.h"
#include "uart.h"
#include <stdarg.h>

void uart_init(uint32_t baud) {
    uint16_t ubrr = (F_CPU / (16UL * baud)) - 1;

    /* Set baud rate */
    UBRRH = (uint8_t)(ubrr >> 8);
    UBRRL = (uint8_t)ubrr;

    /* Enable TX and RX */
    UCSRB = (1 << RXEN) | (1 << TXEN);

    /* 8-bit data, 1 stop bit, no parity */
    UCSRC = (1 << URSEL) | (1 << UCSZ1) | (1 << UCSZ0);
}

void uart_putc(char c) {
    while (!(UCSRA & (1 << UDRE)));
    UDR = c;
}

void uart_puts(const char *s) {
    while (*s) {
        if (*s == '\n') {
            uart_putc('\r');
        }
        uart_putc(*s++);
    }
}

char uart_getc(void) {
    while (!(UCSRA & (1 << RXC)));
    return UDR;
}

uint8_t uart_available(void) {
    return (UCSRA & (1 << RXC)) ? 1 : 0;
}

/* Simple printf implementation */
static void print_int(int n) {
    char buf[12];
    int i = 0;
    int neg = 0;

    if (n < 0) {
        neg = 1;
        n = -n;
    }

    do {
        buf[i++] = '0' + (n % 10);
        n /= 10;
    } while (n > 0);

    if (neg) uart_putc('-');
    while (i > 0) uart_putc(buf[--i]);
}

static void print_uint(unsigned int n) {
    char buf[12];
    int i = 0;

    do {
        buf[i++] = '0' + (n % 10);
        n /= 10;
    } while (n > 0);

    while (i > 0) uart_putc(buf[--i]);
}

static void print_hex(unsigned int n) {
    char buf[8];
    int i = 0;
    static const char hex[] = "0123456789ABCDEF";

    do {
        buf[i++] = hex[n & 0xF];
        n >>= 4;
    } while (n > 0);

    while (i > 0) uart_putc(buf[--i]);
}

void uart_printf(const char *fmt, ...) {
    va_list args;
    va_start(args, fmt);

    while (*fmt) {
        if (*fmt == '%') {
            fmt++;
            switch (*fmt) {
                case 'd':
                case 'i':
                    print_int(va_arg(args, int));
                    break;
                case 'u':
                    print_uint(va_arg(args, unsigned int));
                    break;
                case 'x':
                case 'X':
                    print_hex(va_arg(args, unsigned int));
                    break;
                case 's':
                    uart_puts(va_arg(args, char*));
                    break;
                case 'c':
                    uart_putc((char)va_arg(args, int));
                    break;
                case '%':
                    uart_putc('%');
                    break;
                default:
                    uart_putc('%');
                    uart_putc(*fmt);
                    break;
            }
        } else {
            if (*fmt == '\n') uart_putc('\r');
            uart_putc(*fmt);
        }
        fmt++;
    }

    va_end(args);
}
