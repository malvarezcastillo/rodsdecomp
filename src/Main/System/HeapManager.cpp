#include "System/HeapManager.hpp"

#include <nitro/os/common/arena.h>

extern "C" {
mspace create_mspace_with_base(void *base, size_t size, int locked);
size_t destroy_mspace(mspace space);
void mspace_free(mspace space, void *ptr);
void *mspace_malloc(mspace space, size_t size);
void *mspace_realloc(mspace space, void *ptr, size_t size);
void *mspace_memalign(mspace space, size_t alignment, size_t size);
}

#pragma thumb on

static const u8 sArenas[] = {OS_ARENA_MAIN, OS_ARENA_ITCM, OS_ARENA_SHARED};
HeapManager gHeapManager;

HeapManager::HeapManager() {
    mInitialized = false;
    for (int i = 0; i < 4; ++i) {
        mHeaps[i].mSpace = NULL;
        mHeaps[i].mBegin = NULL;
        mHeaps[i].mEnd   = NULL;
    }
    mDefaultHeap = 0;
}

HeapManager::~HeapManager() {
    Shutdown();
}

void HeapManager::Init() {
    if (!mInitialized) {
        for (int i = 0; i < 3; ++i) {
            OSArenaId arena = (OSArenaId) sArenas[i];
            u8 *lo          = (u8 *) OS_GetArenaLo(arena);
            u8 *hi          = (u8 *) OS_GetArenaHi(arena);
            OS_SetArenaLo(arena, hi);
            size_t size = hi - lo;
            if (size != 0) {
                CreateHeap(i, lo, size);
            }
        }
        mInitialized = true;
        for (int i = 0; i < 4; ++i) {
            mMutexes[i].Init();
        }
    }
}

void HeapManager::Shutdown() {
    if (mInitialized) {
        for (int i = 0; i < 4; ++i) {
            DestroyHeap(i);
        }
        mInitialized = false;
    }
}

void HeapManager::CreateHeap(int heap, void *base, size_t size) {
    if (!mHeaps[heap].mSpace) {
        mHeaps[heap].mSpace = create_mspace_with_base(base, size, 0);
        mHeaps[heap].mBegin = (u8 *) base;
        mHeaps[heap].mEnd   = (u8 *) base + size;
    }
}

void HeapManager::DestroyHeap(int heap) {
    if (mHeaps[heap].mSpace) {
        destroy_mspace(mHeaps[heap].mSpace);
        mHeaps[heap].mSpace = NULL;
        mHeaps[heap].mBegin = NULL;
        mHeaps[heap].mEnd   = NULL;
    }
}

void HeapManager::Free(void *ptr) {
    if (ptr) {
        for (int i = 0; i < 4; ++i) {
            if (mHeaps[i].mBegin <= ptr && mHeaps[i].mEnd > ptr) {
                mMutexes[i].Lock();
                mspace_free(mHeaps[i].mSpace, ptr);
                mMutexes[i].Unlock();
                return;
            }
        }
    }
}

void *HeapManager::Alloc(int heap, size_t size, const char *file, int line) {
    mMutexes[heap].Lock();
    void *ptr = mspace_malloc(mHeaps[heap].mSpace, size);
    mMutexes[heap].Unlock();
    return ptr;
}

void *HeapManager::Realloc(int heap, void *ptr, size_t size, const char *file, int line) {
    mMutexes[heap].Lock();
    void *result = mspace_realloc(mHeaps[heap].mSpace, ptr, size);
    mMutexes[heap].Unlock();
    return result;
}

void *HeapManager::AllocAligned(int heap, size_t alignment, size_t size, const char *file, int line) {
    mMutexes[heap].Lock();
    void *ptr = mspace_memalign(mHeaps[heap].mSpace, alignment, size);
    mMutexes[heap].Unlock();
    return ptr;
}
