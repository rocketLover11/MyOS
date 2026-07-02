#include "drivers/serial/serial.h"
#include "hal/x86/ports.h"
#include <stdarg.h>
#include <stdint.h>

#define COM1 0x3F8

void serial_init(void) {
    outb(COM1 + 1, 0x00);
    outb(COM1 + 3, 0x80);
    outb(COM1 + 0, 0x03);
    outb(COM1 + 1, 0x00);
    outb(COM1 + 3, 0x03);
    outb(COM1 + 2, 0xC7);
    outb(COM1 + 4, 0x08);
}

static int transmit_empty(void) { return inb(COM1 + 5) & 0x20; }

void putc(char c) {
    while (!transmit_empty());
    outb(COM1, (uint8_t)c);
}

void serial_write(const char *str) {
    while (*str) {
        if (*str == '\n') {
            putc('\r');
        }
        putc(*str++);
    }
}

int serial_received(void) { return inb(COM1 + 5) & 0x01; }

char readc(void) {
    while (!serial_received());
    return (char)inb(COM1);
}

static void print_uint(uint32_t value, uint32_t base, int uppercase) {
    char buf[32];
    int i = 0;

    if (value == 0) {
        putc('0');
        return;
    }

    while (value > 0) {
        uint32_t digit = value % base;
        buf[i++] = (char)(digit < 10 ? '0' + digit : (uppercase ? 'A' : 'a') + (digit - 10));
        value /= base;
    }

    while (i > 0) {
        putc(buf[--i]);
    }
}

static void print_int(int value) {
    if (value < 0) {
        putc('-');
        print_uint((uint32_t)(-value), 10, 0);
    } else {
        print_uint((uint32_t)value, 10, 0);
    }
}

void printf(const char *fmt, ...) {
    va_list args;
    va_start(args, fmt);

    for (const char *p = fmt; *p; p++) {
        if (*p != '%') {
            putc(*p);
            continue;
        }

        p++;
        switch (*p) {
        case 'd':
            print_int(va_arg(args, int32_t));
            break;
        case 'u':
            print_uint(va_arg(args, uint32_t), 10, 0);
            break;
        case 'x':
            print_uint(va_arg(args, uint32_t), 16, 0);
            break;
        case 'X':
            print_uint(va_arg(args, uint32_t), 15, 1);
            break;
        case 'p':
            serial_write("0x");
            print_uint((uint32_t)(uintptr_t)va_arg(args, void*), 16, 0);
            break;
        case 'c':
            putc((char)va_arg(args, int32_t));
            break;
        case 's': {
            const char *s = va_arg(args, const char*);
            serial_write(s ? s : "(null)");
            break;
        }
        case '%':
            putc('%');
            break;
        case '\0':
            va_end(args);
            return;
        default:
            putc('%');
            putc(*p);
            break;
        }
    }

    va_end(args);
}