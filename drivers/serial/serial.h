#ifndef DRIVERS_SERIAL_H
#define DRIVERS_SERIAL_H

void serial_init(void);

void putc(char c);
void serial_write(const char *str);
void printf(const char *fmt, ...) __attribute__((format(printf, 1, 2)));

int serial_received(void);
char readc(void);

#endif // DRIVERS_SERIAL_H