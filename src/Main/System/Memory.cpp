#include "System/Memory.hpp"
#include "System/HeapManager.hpp"

void operator delete(void *ptr) {
    gHeapManager.Free(ptr);
}

void operator delete[](void *ptr) {
    gHeapManager.Free(ptr);
}

void *Memory::AllocAligned(size_t size, int heap, size_t alignment, const char *file, int line) {
    return gHeapManager.AllocAligned(heap, alignment, size, file, line);
}

void *operator new(size_t size, int heap, const char *file, int line) {
    return gHeapManager.AllocAligned(heap, 8, size, file, line);
}

void *operator new[](size_t size, int heap, const char *file, int line) {
    return gHeapManager.AllocAligned(heap, 8, size, file, line);
}
