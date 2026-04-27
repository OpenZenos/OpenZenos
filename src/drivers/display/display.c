#include <display.h>
#include <stdarg.h>
#include <stdint.h>

#define VIDEO     ((volatile uint16_t*)0xB8000)
#define WIDTH     80
#define HEIGHT    25
#define TAB_SIZE  4
#define COLOR_WHITE 0x07
#define BLANK     ((uint16_t)((COLOR_WHITE << 8) | ' '))

static uint8_t  cursor_x = 0;
static uint8_t  cursor_y = 0;
static uint16_t shadow[WIDTH * HEIGHT];

static inline void vga_write(int y, int x, uint16_t val) {
    shadow[y * WIDTH + x] = val;
    VIDEO [y * WIDTH + x] = val;
}

static void scroll(void) {
    for (int y = 1; y < HEIGHT; y++)
        for (int x = 0; x < WIDTH; x++)
            vga_write(y - 1, x, shadow[y * WIDTH + x]);

    for (int x = 0; x < WIDTH; x++)
        vga_write(HEIGHT - 1, x, BLANK);

    cursor_y = HEIGHT - 1;
}

static void advance_cursor(void) {
    cursor_x++;
    if (cursor_x >= WIDTH) {
        cursor_x = 0;
        cursor_y++;
        if (cursor_y >= HEIGHT) {
            scroll();
        }
    }
}

int putchar(int c) {
    if (c == '\n') {
        cursor_x = 0;
        cursor_y++;
        if (cursor_y >= HEIGHT) {
            scroll();
            cursor_x = 0;
        }
        return (unsigned char)c;
    }
    if (c == '\t') {
        int spaces = TAB_SIZE - (cursor_x % TAB_SIZE);
        for (int i = 0; i < spaces; i++) putchar(' ');
        return (unsigned char)c;
    }
    if (c == '\r') {
        cursor_x = 0;
        return (unsigned char)c;
    }
    if (c == '\b') {
        if (cursor_x > 0) {
            cursor_x--;
        } else if (cursor_y > 0) {
            cursor_y--;
            cursor_x = WIDTH - 1;
        }
        vga_write(cursor_y, cursor_x, BLANK);
        return (unsigned char)c;
    }

    vga_write(cursor_y, cursor_x, (COLOR_WHITE << 8) | (uint16_t)(unsigned char)c);
    advance_cursor();
    return (unsigned char)c;
}

void puts(const char* s) {
    while (*s) putchar((unsigned char)*s++);
}

void putdec(uint64_t num) {
    if (num == 0) { putchar('0'); return; }
    char buf[21];
    int i = 0;
    while (num) { buf[i++] = '0' + (num % 10); num /= 10; }
    while (i--) putchar(buf[i]);
}

void putint(int64_t num) {
    if (num < 0) { putchar('-'); putdec((uint64_t)(-(num + 1)) + 1); }
    else          { putdec((uint64_t)num); }
}

void puthex(uint64_t num) {
    const char hex[] = "0123456789ABCDEF";
    putchar('0'); putchar('x');
    int started = 0;
    for (int i = 60; i >= 0; i -= 4) {
        uint8_t nib = (num >> i) & 0xF;
        if (nib || started || i == 0) { putchar(hex[nib]); started = 1; }
    }
}

void printf(const char* fmt, ...) {
    va_list args;
    va_start(args, fmt);
    while (*fmt) {
        if (*fmt == '%') {
            fmt++;
            switch (*fmt) {
                case 'd': case 'i': putint(va_arg(args, int));           break;
                case 'u':           putdec(va_arg(args, unsigned int));  break;
                case 'x':           puthex(va_arg(args, unsigned int));  break;
                case 'l':
                    fmt++;
                    if (*fmt == 'l') {
                        fmt++;
                        if      (*fmt == 'd') putint(va_arg(args, long long));
                        else if (*fmt == 'u') putdec(va_arg(args, unsigned long long));
                        else if (*fmt == 'x') puthex(va_arg(args, unsigned long long));
                        else putchar(*fmt);
                    } else if (*fmt == 'd') putint(va_arg(args, long));
                    else if (*fmt == 'u') putdec(va_arg(args, unsigned long));
                    else if (*fmt == 'x') puthex(va_arg(args, unsigned long));
                    else putchar(*fmt);
                    break;
                case 's': puts(va_arg(args, const char*)); break;
                case 'c': putchar(va_arg(args, int));      break;
                case '%': putchar('%');                     break;
                default:  putchar('%'); putchar(*fmt);      break;
            }
        } else {
            putchar(*fmt);
        }
        fmt++;
    }
    va_end(args);
}

void setPos(uint8_t x, uint8_t y) {
    if (x < WIDTH)  cursor_x = x;
    if (y < HEIGHT) cursor_y = y;
}

void getPos(uint8_t* x, uint8_t* y) {
    *x = cursor_x;
    *y = cursor_y;
}

void clearScreen(void) {
    for (int i = 0; i < WIDTH * HEIGHT; i++) {
        shadow[i] = BLANK;
        VIDEO[i]  = BLANK;
    }
    cursor_x = cursor_y = 0;
}