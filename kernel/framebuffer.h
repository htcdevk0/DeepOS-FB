// kernel/framebuffer.h - Framebuffer interface

#ifndef FRAMEBUFFER_H
#define FRAMEBUFFER_H

#include "stdint.h"

// Framebuffer structure
typedef struct {
    uint32_t* buffer;
    uint32_t width;
    uint32_t height;
    uint32_t pitch;
} framebuffer_t;

extern framebuffer_t fb;

// Color definitions (ARGB format)
#define COLOR_BLACK         0xFF000000
#define COLOR_WHITE         0xFFFFFFFF
#define COLOR_RED           0xFFFF0000
#define COLOR_GREEN         0xFF00FF00
#define COLOR_BLUE          0xFF0000FF
#define COLOR_BABY_BLUE     0xFF89CFF0
#define COLOR_LIGHT_BLUE    0xFFADD8E6
#define COLOR_SKY_BLUE      0xFF87CEEB
#define COLOR_POWDER_BLUE   0xFFB0E0E6

// New colors for header
#define COLOR_DARK_GRAY     0xFF2B2B2B    // Cinza escuro
#define COLOR_LIGHT_GRAY    0xFFD3D3D3    // Cinza claro
#define COLOR_BLUE_GRAY     0xFF4682B4    // Azul aço

// Functions
void framebuffer_init(uint32_t mb_info);
void framebuffer_draw_square(uint32_t x, uint32_t y, uint32_t size, uint32_t color);
void framebuffer_clear(uint32_t color);
void framebuffer_fill(uint32_t color);
void framebuffer_draw_gradient(uint32_t color_top, uint32_t color_bottom);
void framebuffer_draw_rect(uint32_t x, uint32_t y, uint32_t width, uint32_t height, uint32_t color);
void framebuffer_draw_header(void);
void framebuffer_draw_window_content(void);

#endif