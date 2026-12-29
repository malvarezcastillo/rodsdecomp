#include "Graphics/CellFileCache.hpp"
#include "Graphics/cCellPack.hpp"
#include "System/GameData.hpp"
#include "System/Memory.hpp"

#include <string.h>

#pragma thumb on

typedef cG2DFile<NNSG2dPaletteData, NNS_G2D_BINFILE_SIG_PALETTEDATA> PaletteFile;

CellFileCache::CellFileCache(s32 capacity) {
    mCapacity = capacity;
    mEntries  = new(0, NULL, 0) Entry[capacity];
    memset(mEntries, 0, sizeof(Entry) * capacity);
}

s32 CellFileCache::Load(const char *path, Type type, int heap) {
    s32 index = this->Find(path);
    if (index != -1) {
        Entry *entry = &mEntries[index];
        ++entry->mReferences;
        return index;
    }
    index              = this->FindFree();
    Entry *entry       = &mEntries[index];
    entry->mReferences = 1;
    entry->mType       = type;
    entry->mPackIndex  = -1;
    // Original bug: the allocation has no space for the terminator that strcpy writes.
    s32 length   = strlen(path);
    entry->mPath = new(heap, NULL, 0) char[length];
    strcpy(entry->mPath, path);
    switch (type) {
        case Animations:
            entry->mFile = new(heap, NULL, 0) cCepkAnim::AnimationFile();
            static_cast<cCepkAnim::AnimationFile *>(entry->mFile)->Load(path);
            break;
        case Characters:
            entry->mFile = new(heap, NULL, 0) cCepkAnim::CharacterFile();
            static_cast<cCepkAnim::CharacterFile *>(entry->mFile)->Load(path);
            break;
        case Cells:
            entry->mFile = new(heap, NULL, 0) cCepkAnim::CellFile();
            static_cast<cCepkAnim::CellFile *>(entry->mFile)->Load(path);
            break;
        case Palette:
            entry->mFile = new(0, NULL, 0) PaletteFile();
            static_cast<PaletteFile *>(entry->mFile)->Load(path);
            break;
    }
    return index;
}

template <class T> static inline void FreeFile(cG2DFileBase *&file) {
    static_cast<T *>(file)->Free();
    if (file) {
        delete static_cast<T *>(file);
        file = NULL;
    }
}

void CellFileCache::Release(s32 index) {
    if (index == -1) {
        return;
    }
    Entry *entry = &mEntries[index];
    if (--entry->mReferences <= 0) {
        if (entry->mPackIndex != -1) {
            GetGameData()->mCellPacks.Release(entry->mPackIndex);
            entry->mPackIndex = -1;
        }
        switch (entry->mType) {
            case Cells:
                FreeFile<cCepkAnim::CellFile>(entry->mFile);
                break;
            case Animations:
                FreeFile<cCepkAnim::AnimationFile>(entry->mFile);
                break;
            case Characters:
                FreeFile<cCepkAnim::CharacterFile>(entry->mFile);
                break;
            case Palette:
                FreeFile<PaletteFile>(entry->mFile);
                break;
        }
        if (entry->mPath) {
            delete[] entry->mPath;
            entry->mPath = NULL;
        }
        entry->mReferences = 0;
        entry->mUnk_10     = 0;
        entry->mType       = (Type) -1;
    }
}

s32 CellFileCache::Find(const char *path) {
    for (s32 i = 0; i < mCapacity; ++i) {
        const char *name = mEntries[i].mPath;
        if (name && strcmp(name, path) == 0) {
            return i;
        }
    }
    return -1;
}

s32 CellFileCache::FindFree() {
    for (s32 i = 0; i < mCapacity; ++i) {
        if (!mEntries[i].mPath) {
            return i;
        }
    }
    return -1;
}

#include "Graphics/cG2DFileImpl.hpp"
