// kernel/multiboot.h - Multiboot2 structures

#ifndef MULTIBOOT_H
#define MULTIBOOT_H

#include "stdint.h"

// Framebuffer tag structure
struct multiboot_tag_framebuffer {
    uint32_t type;
    uint32_t size;
    uint64_t framebuffer_addr;
    uint32_t framebuffer_pitch;
    uint32_t framebuffer_width;
    uint32_t framebuffer_height;
    uint8_t framebuffer_bpp;
    uint8_t framebuffer_type;
    uint8_t reserved;
};

#endif