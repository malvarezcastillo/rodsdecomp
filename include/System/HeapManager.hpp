#pragma once

#include "System/cMutex.hpp"

#include <stddef.h>

typedef void *mspace;

class HeapManager {
public:
    struct Heap {
        /* 00 */ mspace mSpace;
        /* 04 */ u8 *mBegin;
        /* 08 */ u8 *mEnd;
        /* 0C */
    };

    /* 00 */ bool mInitialized;
    /* 04 */ Heap mHeaps[4];
    /* 34 */ cMutex mMutexes[4];
    /* A4 */ int mDefaultHeap;
    /* A8 */

    HeapManager();
    ~HeapManager();

    void Init();
    void Shutdown();
    void CreateHeap(int heap, void *base, size_t size);
    void DestroyHeap(int heap);
    void Free(void *ptr);
    void *Alloc(int heap, size_t size, const char *file, int line);
    void *Realloc(int heap, void *ptr, size_t size, const char *file, int line);
    void *AllocAligned(int heap, size_t alignment, size_t size, const char *file, int line);
};

extern HeapManager gHeapManager;

// Heap 3 occupies the space reserved for it by overlay 63.
void *GetOverlayHeap();
u32 GetOverlayHeapSize();
