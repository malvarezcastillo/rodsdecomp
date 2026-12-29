#include "Graphics/CellFileCache.hpp"
#include "Graphics/cCellPack.hpp"
#include "System/Memory.hpp"

#include <string.h>

#pragma thumb on

CellPackCache::CellPackCache(s32 capacity) {
    mCapacity = capacity;
    mEntries  = new(0, NULL, 0) Entry[capacity];
    memset(mEntries, 0, sizeof(Entry) * capacity);
}

s32 CellPackCache::Load(const char *path, int heap) {
    s32 index = this->Find(path);
    if (index != -1) {
        Entry *entry = &mEntries[index];
        ++entry->mReferences;
        return index;
    }
    index              = this->FindFree();
    Entry *entry       = &mEntries[index];
    entry->mReferences = 1;
    // Original bug: the allocation has no space for the terminator that strcpy writes.
    s32 length   = strlen(path);
    entry->mPath = new(heap, NULL, 0) char[length];
    strcpy(entry->mPath, path);
    entry->mPack = new(heap, NULL, 0) cCellPack();
    entry->mPack->Load(path);
    return index;
}

void CellPackCache::Release(s32 index) {
    if (index == -1) {
        return;
    }
    Entry *entry = &mEntries[index];
    if (--entry->mReferences <= 0) {
        entry->mPack->Free();
        if (entry->mPack) {
            delete entry->mPack;
            entry->mPack = NULL;
        }
        if (entry->mPath) {
            delete[] entry->mPath;
            entry->mPath = NULL;
        }
        entry->mReferences = 0;
    }
}
s32 CellPackCache::Find(const char *path) {
    for (s32 i = 0; i < mCapacity; ++i) {
        const char *name = mEntries[i].mPath;
        if (name && strcmp(name, path) == 0) {
            return i;
        }
    }
    return -1;
}

s32 CellPackCache::FindFree() {
    for (s32 i = 0; i < mCapacity; ++i) {
        if (!mEntries[i].mPath) {
            return i;
        }
    }
    return -1;
}
