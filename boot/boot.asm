; boot/boot.asm - Simple bootloader with framebuffer
bits 32

section .multiboot_header
align 8

header_start:
    dd 0xe85250d6                ; multiboot2 magic
    dd 0                         ; architecture
    dd header_end - header_start ; header length
    dd 0x100000000 - (0xe85250d6 + 0 + (header_end - header_start)) ; checksum

    ; FRAMEBUFFER TAG - MANDATORY (flags = 0)
    align 8
    dw 5                         ; type: framebuffer
    dw 0                         ; flags: REQUIRED
    dd 20                        ; size
    dd 1920                      ; width
    dd 1080                      ; height
    dd 32                        ; depth

    ; END TAG
    align 8
    dw 0                         ; type
    dw 0                         ; flags
    dd 8                         ; size
header_end:

section .bss
align 16
stack_bottom:
    resb 16384
stack_top:

section .text
global _start
extern kernel_main

_start:
    ; Setup stack
    mov esp, stack_top
    
    ; Save multiboot info pointer (in ebx)
    push ebx
    
    ; Enable SSE
    call enable_sse
    
    ; Call kernel main
    call kernel_main
    
    ; Hang if kernel returns
    cli
.hang:
    hlt
    jmp .hang

enable_sse:
    ; Check for SSE
    mov eax, 0x1
    cpuid
    test edx, 1 << 25
    jz .no_sse
    
    ; Enable SSE
    mov eax, cr0
    and ax, 0xFFFB
    or ax, 0x2
    mov cr0, eax
    
    mov eax, cr4
    or ax, 3 << 9
    mov cr4, eax
    ret
    
.no_sse:
    ret