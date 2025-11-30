/*
 * ssd1306.h
 *
 * Created: 30/11/2025 17:32:28
 *  Author: franc
 */ 


#ifndef SSD1306_H
#define SSD1306_H

#include <stdint.h>

#define SSD1306_WIDTH   128
#define SSD1306_HEIGHT   64

// Endereço I2C típico do SSD1306 128x64
#define SSD1306_I2C_ADDR  0x3C

void ssd1306_init(void);
void ssd1306_clear(void);
void ssd1306_update(void);

void ssd1306_drawPixel(uint8_t x, uint8_t y, uint8_t color);

// texto
void ssd1306_setCursor(uint8_t x, uint8_t y);
void ssd1306_putchar(char c);
void ssd1306_print(const char *s);
void ssd1306_printf(const char *fmt, ...);

// linha simples (Bresenham)
void ssd1306_drawLine(int x0, int y0, int x1, int y1, uint8_t color);

// acesso direto ao “framebuffer” (se você quiser mexer)
extern uint8_t ssd1306_buffer[SSD1306_WIDTH * SSD1306_HEIGHT / 8];

#endif
