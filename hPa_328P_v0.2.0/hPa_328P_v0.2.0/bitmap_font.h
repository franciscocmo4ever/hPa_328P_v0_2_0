/*
 * bitmap_font.h
 *
 * Created: 30/11/2025 17:33:24
 *  Author: franc
 */ 


#ifndef BITMAP_FONT_H
#define BITMAP_FONT_H

#include <stdint.h>

// Fonte 5x7, ASCII 32..127
#define FONT_WIDTH   5
#define FONT_HEIGHT  7

extern const uint8_t font5x7[96][5];

#endif
