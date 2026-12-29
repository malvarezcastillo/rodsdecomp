#pragma once

#include "types.h"
#include <stddef.h>

// The heap index is used by the allocator that these call. The last two parameters are always 0 in the retail ROM and are
// assumed to be the caller's file name and line number.
void *operator new(size_t size, int heap, const char *file, int line);
void *operator new[](size_t size, int heap, const char *file, int line);
void operator delete(void *ptr);
void operator delete[](void *ptr);

namespace Memory {
    void Free(void *ptr);
    void *Alloc(int heap, size_t size, const char *file, int line);
    void *Realloc(int heap, void *ptr, size_t size, const char *file, int line);
    void *AllocAligned(size_t size, int heap, size_t alignment, const char *file, int line);
} // namespace Memory
