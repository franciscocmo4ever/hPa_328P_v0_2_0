/*
 * ssd1306.c
 *
 * Created: 30/11/2025 17:32:39
 *  Author: franc
 */ 


#include "ssd1306.h"
#include "i2c_master.h"
#include "bitmap_font.h"
#include <stdarg.h>
#include <stdio.h>

uint8_t ssd1306_buffer[SSD1306_WIDTH * SSD1306_HEIGHT / 8];

static uint8_t cursor_x = 0;
static uint8_t cursor_y = 0;

static void ssd1306_sendCommand(uint8_t cmd)
{
	i2c_start();
	i2c_write((SSD1306_I2C_ADDR << 1) | 0x00); // write
	i2c_write(0x00); // Co=0, D/C#=0
	i2c_write(cmd);
	i2c_stop();
}

static void ssd1306_sendData(uint8_t *data, uint16_t len)
{
	i2c_start();
	i2c_write((SSD1306_I2C_ADDR << 1) | 0x00); // write
	i2c_write(0x40); // Co=0, D/C#=1

	for (uint16_t i = 0; i < len; i++)
	i2c_write(data[i]);

	i2c_stop();
}

void ssd1306_init(void)
{
	// pequeno delay de segurança após power-up
	for (uint8_t i=0; i<50; i++) __asm__ __volatile__("nop");

	ssd1306_sendCommand(0xAE); // display off
	ssd1306_sendCommand(0x20); // Memory Addressing Mode
	ssd1306_sendCommand(0x00); // Horizontal
	ssd1306_sendCommand(0xB0); // Page 0
	ssd1306_sendCommand(0xC8); // COM scan direction remapped
	ssd1306_sendCommand(0x00); // low column
	ssd1306_sendCommand(0x10); // high column
	ssd1306_sendCommand(0x40); // start line = 0
	ssd1306_sendCommand(0x81); // contrast
	ssd1306_sendCommand(0x7F);
	ssd1306_sendCommand(0xA1); // segment remap
	ssd1306_sendCommand(0xA6); // normal display
	ssd1306_sendCommand(0xA8); // multiplex
	ssd1306_sendCommand(0x3F); // 1/64
	ssd1306_sendCommand(0xA4); // resume, RAM content on
	ssd1306_sendCommand(0xD3); // display offset
	ssd1306_sendCommand(0x00);
	ssd1306_sendCommand(0xD5); // clock divide
	ssd1306_sendCommand(0x80);
	ssd1306_sendCommand(0xD9); // pre-charge
	ssd1306_sendCommand(0xF1);
	ssd1306_sendCommand(0xDA); // COM pins
	ssd1306_sendCommand(0x12);
	ssd1306_sendCommand(0xDB); // VCOMH
	ssd1306_sendCommand(0x40);
	ssd1306_sendCommand(0x8D); // charge pump
	ssd1306_sendCommand(0x14);
	ssd1306_sendCommand(0xAF); // display on

	ssd1306_clear();
	ssd1306_update();
}

void ssd1306_clear(void)
{
	for (uint16_t i = 0; i < sizeof(ssd1306_buffer); i++)
	ssd1306_buffer[i] = 0x00;
}

void ssd1306_update(void)
{
	for (uint8_t page = 0; page < 8; page++)
	{
		ssd1306_sendCommand(0xB0 | page); // page address
		ssd1306_sendCommand(0x00);       // lower column
		ssd1306_sendCommand(0x10);       // higher column

		ssd1306_sendData(&ssd1306_buffer[SSD1306_WIDTH * page], SSD1306_WIDTH);
	}
}

void ssd1306_drawPixel(uint8_t x, uint8_t y, uint8_t color)
{
	if (x >= SSD1306_WIDTH || y >= SSD1306_HEIGHT)
	return;

	uint16_t index = x + (y / 8) * SSD1306_WIDTH;
	uint8_t  mask  = 1 << (y & 7);

	if (color)
	ssd1306_buffer[index] |= mask;
	else
	ssd1306_buffer[index] &= ~mask;
}

// Bresenham
void ssd1306_drawLine(int x0, int y0, int x1, int y1, uint8_t color)
{
	int dx = (x1 > x0) ? (x1 - x0) : (x0 - x1);
	int sx = (x0 < x1) ? 1 : -1;
	int dy = (y1 > y0) ? (y0 - y1) : (y1 - y0);
	int sy = (y0 < y1) ? 1 : -1;
	int err = dx + dy;
	int e2;

	while (1)
	{
		ssd1306_drawPixel(x0, y0, color);
		if (x0 == x1 && y0 == y1) break;
		e2 = 2*err;
		if (e2 >= dy) { err += dy; x0 += sx; }
		if (e2 <= dx) { err += dx; y0 += sy; }
	}
}

void ssd1306_setCursor(uint8_t x, uint8_t y)
{
	cursor_x = x;
	cursor_y = y;
}

void ssd1306_putchar(char c)
{
	if (c < 32 || c > 127)
	c = '?';

	uint8_t index = c - 32;

	if (cursor_x + FONT_WIDTH >= SSD1306_WIDTH)
	{
		cursor_x = 0;
		cursor_y += FONT_HEIGHT + 1;
	}
	if (cursor_y + FONT_HEIGHT >= SSD1306_HEIGHT)
	return;

	for (uint8_t col = 0; col < FONT_WIDTH; col++)
	{
		uint8_t line = font5x7[index][col];
		for (uint8_t row=0; row<FONT_HEIGHT; row++)
		{
			if (line & (1<<row))
			ssd1306_drawPixel(cursor_x + col, cursor_y + row, 1);
			else
			ssd1306_drawPixel(cursor_x + col, cursor_y + row, 0);
		}
	}

	cursor_x += FONT_WIDTH + 1;
}

void ssd1306_print(const char *s)
{
	while (*s)
	ssd1306_putchar(*s++);
}

void ssd1306_printf(const char *fmt, ...)
{
	char buf[32];
	va_list ap;
	va_start(ap, fmt);
	vsnprintf(buf, sizeof(buf), fmt, ap);
	va_end(ap);
	ssd1306_print(buf);
}
