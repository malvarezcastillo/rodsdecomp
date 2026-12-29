#include "Graphics/cCellPack.hpp"

#pragma thumb on

cCellPack::cCellPack() :
    mBuffer(0),
    mHeader(NULL),
    mSize(0),
    mSequences(NULL),
    mFrames(NULL),
    mEntries(NULL) {}
cCellPack::~cCellPack() {
    this->Free();
}

bool cCellPack::LoadData(void *data, u32 size) {
    Header *header = (Header *) data;
    if (header->signature != 'KPEC') {
        return false;
    }
    mHeader    = header;
    mSize      = size;
    mSequences = (s32 *) (header + 1);
    mFrames    = (Frame *) (mSequences + header->sequenceCount);
    mEntries   = (Entry *) (mFrames + header->frameCount);
    for (int i = 0; i < header->entryCount; ++i) {
        mEntries[i].characters = (u8 *) mEntries[i].characters + (u32) data;
        mEntries[i].cells      = (u8 *) mEntries[i].cells + (u32) data;
        mEntries[i].animations = (u8 *) mEntries[i].animations + (u32) data;
    }
    return true;
}

bool cCellPack::Load(const char *path) {
    mBuffer.Load(path);
    if (!LoadData(mBuffer.mData, mBuffer.mSize)) {
        mBuffer.Free();
        return false;
    }
    return true;
}

void cCellPack::Free() {
    if (mHeader) {
        int count = mHeader->entryCount;
        for (int i = 0; i < count; ++i) {
            mEntries[i].characters = (u8 *) mEntries[i].characters - (u32) mHeader;
            mEntries[i].cells      = (u8 *) mEntries[i].cells - (u32) mHeader;
            mEntries[i].animations = (u8 *) mEntries[i].animations - (u32) mHeader;
        }
        mSequences = NULL;
        mFrames    = NULL;
        mEntries   = NULL;
        mHeader    = NULL;
        mSize      = 0;
        mBuffer.Free();
    }
}
