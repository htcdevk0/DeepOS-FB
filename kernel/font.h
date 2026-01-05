// kernel/font.h - Bitmap font system for DeepOS

#ifndef FONT_H
#define FONT_H

#include "stdint.h"

// Font structure
typedef struct {
    uint8_t width;
    uint8_t height;
    const uint8_t* data;
} font_t;

// Function declarations
void font_draw_char(uint32_t x, uint32_t y, char c, uint32_t color);
void font_draw_string(uint32_t x, uint32_t y, const char* str, uint32_t color);
uint32_t font_get_char_width(char c);
uint32_t font_get_string_width(const char* str);

// 8x8 font data (simple bitmap)
extern const uint8_t font_8x8[128][8];
extern const font_t font_default;

#endif