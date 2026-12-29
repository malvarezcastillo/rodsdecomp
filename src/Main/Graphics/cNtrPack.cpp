#include "Graphics/cNtrPack.hpp"
#include "System/Memory.hpp"

#include <string.h>

#pragma thumb on

cNtrPack::cNtrPack() :
    mBuffer(0),
    mData(NULL),
    mSize(0) {
    memset(mEntries, 0, sizeof(mEntries));
}

cNtrPack::~cNtrPack() {}

bool cNtrPack::LoadData(void *data, u32 size) {
    Header *header = (Header *) data;
    if (header->signature != 'PRTN') {
        return false;
    }
    mData       = data;
    mSize       = size;
    mEntries[0] = (Entry *) ((Header *) mData + 1);
    mEntries[1] = mEntries[0] + header->counts[0];
    mEntries[2] = mEntries[1] + header->counts[1];
    mEntries[3] = mEntries[2] + header->counts[2];
    mEntries[4] = mEntries[3] + header->counts[3];
    mEntries[5] = mEntries[4] + header->counts[4];
    mEntries[6] = mEntries[5] + header->counts[5];

    for (int i = 0; i < 7; ++i) {
        for (int j = 0; j < header->counts[i]; ++j) {
            mEntries[i][j].mData = (u8 *) mEntries[i][j].mData + (u32) mData;
        }
    }
    return true;
}

bool cNtrPack::Load(const char *path) {
    mBuffer.Load(path);
    if (!LoadData(mBuffer.mData, mBuffer.mSize)) {
        mBuffer.Free();
        return false;
    }
    return true;
}

void cNtrPack::Free() {
    Header *header = (Header *) mData;
    if (header) {
        for (int i = 0; i < 7; ++i) {
            for (int j = 0; j < header->counts[i]; ++j) {
                if (mEntries[i][j].mData) {
                    mEntries[i][j].mData = (u8 *) mEntries[i][j].mData - (u32) mData;
                }
            }
        }
        memset(mEntries, 0, sizeof(mEntries));
        mData = NULL;
        mSize = 0;
        mBuffer.Free();
    }
}

void cNtrPack::RemoveGroup(int group) {
    Header *header = (Header *) mData;
    if (!header->counts[group]) {
        return;
    }
    u8 *start = (u8 *) mEntries[group][0].mData;
    if (!start) {
        return;
    }
    for (int j = 0; j < header->counts[group]; ++j) {
        mEntries[group][j].mData = NULL;
        mEntries[group][j].mSize = 0;
    }
    u8 *end     = (u8 *) mData + mSize;
    u32 removed = end - start;
    for (int i = group + 1; i < 7; ++i) {
        if (!header->counts[i]) {
            continue;
        }
        u8 *next = (u8 *) mEntries[i][0].mData;
        if (!next) {
            continue;
        }
        memmove(start, next, end - next);
        removed = next - start;
        for (; i < 7; ++i) {
            for (int j = 0; j < header->counts[i]; ++j) {
                if (mEntries[i][j].mData) {
                    mEntries[i][j].mData = (u8 *) mEntries[i][j].mData - removed;
                }
            }
        }
        break;
    }
    mSize -= removed;
    if (!mBuffer.mData) {
        mData = Memory::Realloc(0, mData, mSize, NULL, 0);
    } else {
        mBuffer.Resize(mSize);
        mData = mBuffer.mData;
    }
}

void cNtrPack::RemovePalettes() {
    RemoveGroup(6);
}

void cNtrPack::RemoveCharacters() {
    RemoveGroup(5);
}

void cNtrPack::RemoveAnimations() {
    RemoveGroup(4);
}

void cNtrPack::RemoveCells() {
    RemoveGroup(3);
}

void cNtrPack::RemoveColors() {
    RemoveGroup(2);
}

void cNtrPack::RemoveTiles() {
    RemoveGroup(1);
}

void cNtrPack::RemoveScreens() {
    RemoveGroup(0);
}

u32 cNtrPack::GetPaletteSize(s32 index) {
    return mEntries[6][index].mSize;
}

u32 cNtrPack::GetCharacterSize(s32 index) {
    return mEntries[5][index].mSize;
}

u32 cNtrPack::GetAnimationSize(s32 index) {
    return mEntries[4][index].mSize;
}

u32 cNtrPack::GetCellSize(s32 index) {
    return mEntries[3][index].mSize;
}

u32 cNtrPack::GetColorSize(s32 index) {
    return mEntries[2][index].mSize;
}

u32 cNtrPack::GetTileSize(s32 index) {
    return mEntries[1][index].mSize;
}

u32 cNtrPack::GetScreenSize(s32 index) {
    return mEntries[0][index].mSize;
}

void *cNtrPack::GetPalette(s32 index) {
    return mEntries[6][index].mData;
}

void *cNtrPack::GetCharacters(s32 index) {
    return mEntries[5][index].mData;
}

void *cNtrPack::GetAnimations(s32 index) {
    return mEntries[4][index].mData;
}

void *cNtrPack::GetCells(s32 index) {
    return mEntries[3][index].mData;
}

void *cNtrPack::GetColors(s32 index) {
    return mEntries[2][index].mData;
}

void *cNtrPack::GetTiles(s32 index) {
    return mEntries[1][index].mData;
}

void *cNtrPack::GetScreen(s32 index) {
    return mEntries[0][index].mData;
}

u8 cNtrPack::GetPaletteCount() {
    return ((Header *) mData)->counts[6];
}

u8 cNtrPack::GetCharacterCount() {
    return ((Header *) mData)->counts[5];
}

u8 cNtrPack::GetAnimationCount() {
    return ((Header *) mData)->counts[4];
}

u8 cNtrPack::GetCellCount() {
    return ((Header *) mData)->counts[3];
}

u8 cNtrPack::GetColorCount() {
    return ((Header *) mData)->counts[2];
}

u8 cNtrPack::GetTileCount() {
    return ((Header *) mData)->counts[1];
}

u8 cNtrPack::GetScreenCount() {
    return ((Header *) mData)->counts[0];
}
