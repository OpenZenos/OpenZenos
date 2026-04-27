#ifndef _DISPLAY_H
#define _DISPLAY_H
#include <stdint.h>

int putchar(int c);
void puts(const char* s);
void puthex(uint64_t num);
void putdec(uint64_t num);
void putint(int64_t num);
void printf(const char* fmt, ...);
void setPos(uint8_t x, uint8_t y);
void getPos(uint8_t* x, uint8_t* y);
void clearScreen();

#endif