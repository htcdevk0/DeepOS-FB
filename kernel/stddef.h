// kernel/stddef.h - Standard definitions

#ifndef _STDDEF_H
#define _STDDEF_H

#define offsetof(type, member) ((size_t)&((type*)0)->member)

#endif