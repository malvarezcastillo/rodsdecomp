#pragma once

#include "types.h"
#include <stddef.h>

// The heap index is used by the allocator that these call. The last two parameters are always 0 in the retail ROM and are
// assumed to be the caller's file name and line number.
void *operator new(size_t size, int heap, const char *file, int line);
void *operator new[](size_t size, int heap, const char *file, int line);
void operator delete(void *ptr);
void operator delete[](void *ptr);
