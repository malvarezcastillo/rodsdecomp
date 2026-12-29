#include "System/HeapManager.hpp"
#include "System/Memory.hpp"

void Memory::Free(void *ptr) {
    gHeapManager.Free(ptr);
}

void *Memory::Alloc(int heap, size_t size, const char *file, int line) {
    return gHeapManager.Alloc(heap, size, file, line);
}

void *Memory::Realloc(int heap, void *ptr, size_t size, const char *file, int line) {
    return gHeapManager.Realloc(heap, ptr, size, file, line);
}
