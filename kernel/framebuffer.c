// kernel/framebuffer.c - Framebuffer implementation

#include "framebuffer.h"
#include "multiboot.h"
#include "font.h"

framebuffer_t fb;  // Agora apenas aqui, não no header

// Find framebuffer from multiboot info
static void parse_multiboot_info(uint32_t mb_info) {
    if (mb_info == 0) return;
    
    uint8_t* tags = (uint8_t*)(mb_info + 8);
    
    while (1) {
        uint32_t* tag = (uint32_t*)tags;
        uint32_t type = tag[0];
        uint32_t size = tag[1];
        
        // End tag
        if (type == 0 && size == 8) break;
        
        // Framebuffer tag
        if (type == 8) {
            struct multiboot_tag_framebuffer* fb_tag = (struct multiboot_tag_framebuffer*)tag;
            fb.buffer = (uint32_t*)(uintptr_t)fb_tag->framebuffer_addr;
            fb.width = fb_tag->framebuffer_width;
            fb.height = fb_tag->framebuffer_height;
            fb.pitch = fb_tag->framebuffer_pitch;
            break;
        }
        
        // Next tag (aligned to 8 bytes)
        tags += size;
        uint32_t align = (uintptr_t)tags % 8;
        if (align) tags += (8 - align);
    }
}

void framebuffer_init(uint32_t mb_info) {
    // Clear framebuffer struct
    fb.buffer = 0;
    fb.width = 1920;
    fb.height = 1080;
    fb.pitch = 1920 * 4;
    
    // Try to get framebuffer from multiboot
    parse_multiboot_info(mb_info);
}

void framebuffer_draw_square(uint32_t x, uint32_t y, uint32_t size, uint32_t color) {
    if (!fb.buffer) return;
    
    for (uint32_t dy = 0; dy < size; dy++) {
        for (uint32_t dx = 0; dx < size; dx++) {
            uint32_t px = x + dx;
            uint32_t py = y + dy;
            
            if (px < fb.width && py < fb.height) {
                uint32_t offset = py * fb.width + px;
                fb.buffer[offset] = color;
            }
        }
    }
}

void framebuffer_clear(uint32_t color) {
    if (!fb.buffer) return;
    
    for (uint32_t y = 0; y < fb.height; y++) {
        for (uint32_t x = 0; x < fb.width; x++) {
            uint32_t offset = y * fb.width + x;
            fb.buffer[offset] = color;
        }
    }
}

static void vga_fill(uint32_t color) {
    volatile uint16_t* vga = (uint16_t*)0xB8000;
    uint8_t vga_color = 0x10; // Blue background default
    
    // Extract blue component from ARGB color
    uint8_t blue = (color >> 16) & 0xFF;
    if (blue > 128) {
        vga_color = 0x10; // Blue
    } else {
        vga_color = 0x90; // Light blue
    }
    
    for (int i = 0; i < 80 * 25; i++) {
        vga[i] = (vga_color << 8) | ' ';
    }
}
// Fill entire screen with a color
void framebuffer_fill(uint32_t color) {
    if (!fb.buffer) {
        vga_fill(color);
        return;
    }
    
    for (uint32_t y = 0; y < fb.height; y++) {
        for (uint32_t x = 0; x < fb.width; x++) {
            uint32_t offset = y * fb.width + x;
            fb.buffer[offset] = color;
        }
    }
}

// Helper: VGA fallback fill

// Draw a vertical gradient
void framebuffer_draw_gradient(uint32_t color_top, uint32_t color_bottom) {
    if (!fb.buffer) return;
    
    // Extract color components
    uint8_t top_r = (color_top >> 16) & 0xFF;
    uint8_t top_g = (color_top >> 8) & 0xFF;
    uint8_t top_b = color_top & 0xFF;
    
    uint8_t bottom_r = (color_bottom >> 16) & 0xFF;
    uint8_t bottom_g = (color_bottom >> 8) & 0xFF;
    uint8_t bottom_b = color_bottom & 0xFF;
    
    for (uint32_t y = 0; y < fb.height; y++) {
        // Calculate interpolation factor (0.0 to 1.0)
        float factor = (float)y / (float)fb.height;
        
        // Interpolate colors
        uint8_t r = top_r + (uint8_t)((bottom_r - top_r) * factor);
        uint8_t g = top_g + (uint8_t)((bottom_g - top_g) * factor);
        uint8_t b = top_b + (uint8_t)((bottom_b - top_b) * factor);
        
        // Create ARGB color
        uint32_t color = 0xFF000000 | (r << 16) | (g << 8) | b;
        
        // Draw horizontal line
        for (uint32_t x = 0; x < fb.width; x++) {
            uint32_t offset = y * fb.width + x;
            fb.buffer[offset] = color;
        }
    }
}

void framebuffer_draw_rect(uint32_t x, uint32_t y, uint32_t width, uint32_t height, uint32_t color) {
    if (!fb.buffer) return;
    
    // Draw top and bottom borders
    for (uint32_t dx = 0; dx < width; dx++) {
        uint32_t px = x + dx;
        
        // Top border
        if (y < fb.height && px < fb.width) {
            uint32_t offset = y * fb.width + px;
            fb.buffer[offset] = color;
        }
        
        // Bottom border
        if ((y + height - 1) < fb.height && px < fb.width) {
            uint32_t offset = (y + height - 1) * fb.width + px;
            fb.buffer[offset] = color;
        }
    }
    
    // Draw left and right borders
    for (uint32_t dy = 0; dy < height; dy++) {
        uint32_t py = y + dy;
        
        // Left border
        if (py < fb.height && x < fb.width) {
            uint32_t offset = py * fb.width + x;
            fb.buffer[offset] = color;
        }
        
        // Right border
        if (py < fb.height && (x + width - 1) < fb.width) {
            uint32_t offset = py * fb.width + (x + width - 1);
            fb.buffer[offset] = color;
        }
    }
    
    // Fill interior (optional - uncomment if you want filled rectangle)
    /*
    for (uint32_t dy = 1; dy < height - 1; dy++) {
        for (uint32_t dx = 1; dx < width - 1; dx++) {
            uint32_t px = x + dx;
            uint32_t py = y + dy;
            
            if (px < fb.width && py < fb.height) {
                uint32_t offset = py * fb.width + px;
                fb.buffer[offset] = color;
            }
        }
    }
    */
}

// kernel/framebuffer.c - Add these functions

// Draw window header (like Windows/macOS)
void framebuffer_draw_taskbar(void) {
    if (!fb.buffer) return;
    
    uint32_t taskbar_height = 40;     // Height of taskbar
    
    // Draw taskbar background (dark gray)
    for (uint32_t y = 0; y < taskbar_height; y++) {
        for (uint32_t x = 0; x < fb.width; x++) {
            if (y < fb.height && x < fb.width) {
                uint32_t offset = y * fb.width + x;
                fb.buffer[offset] = COLOR_DARK_GRAY;
            }
        }
    }
    
    // Draw top highlight (light gray)
    for (uint32_t x = 0; x < fb.width; x++) {
        if (0 < fb.height && x < fb.width) {
            fb.buffer[x] = COLOR_LIGHT_GRAY;
        }
    }
    
    // Draw bottom border (darker gray)
    for (uint32_t x = 0; x < fb.width; x++) {
        if (taskbar_height - 1 < fb.height && x < fb.width) {
            uint32_t offset = (taskbar_height - 1) * fb.width + x;
            fb.buffer[offset] = 0xFF1A1A1A; // Very dark gray
        }
    }
}

// Draw text on taskbar
void framebuffer_draw_taskbar_text(const char* text, uint32_t color) {
    if (!fb.buffer) return;
    
    uint32_t taskbar_height = 40;
    uint32_t text_x = 10;
    uint32_t text_y = (taskbar_height - 8) / 2; // Center vertically (font is 8px tall)
    
    // Draw "DeepOS" text on taskbar
    font_draw_string(text_x, text_y, text, color);
}