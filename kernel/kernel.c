// kernel/kernel.c - Main kernel with taskbar

#include "framebuffer.h"
#include "font.h"
#include "stdint.h"

// Declare framebuffer functions
extern void framebuffer_init(uint32_t mb_info);
extern void framebuffer_fill(uint32_t color);
extern void framebuffer_draw_gradient(uint32_t color_top, uint32_t color_bottom);
extern void framebuffer_draw_taskbar(void);
extern void framebuffer_draw_taskbar_text(const char* text, uint32_t color);

void kernel_main(uint32_t mb_info) {
    // Initialize framebuffer
    framebuffer_init(mb_info);
    
    // Fill with baby blue background
    framebuffer_fill(COLOR_BABY_BLUE);
    
    // Or use gradient background (comment one of these)
    // framebuffer_draw_gradient(COLOR_SKY_BLUE, COLOR_POWDER_BLUE);
    
    // Draw taskbar at top
    framebuffer_draw_taskbar();
    
    // Draw "DeepOS" text on taskbar (white color)
    framebuffer_draw_taskbar_text("DeepOS", COLOR_WHITE);
    
    // Hang forever
    while (1) {
        __asm__ volatile ("hlt");
    }
}