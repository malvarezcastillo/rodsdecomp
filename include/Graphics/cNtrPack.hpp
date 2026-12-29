#pragma once

#include "System/cBuffer.hpp"

class cNtrPack {
public:
    struct Entry {
        /* 00 */ void *mData;
        /* 04 */ u32 mSize;
        /* 08 */
    };

    /* 00 (vtable) */
    /* 04 */ cBuffer mBuffer;
    /* 10 */ void *mData;
    /* 14 */ u32 mSize;
    /* 18 */ Entry *mEntries[7];
    /* 34 */

    cNtrPack();
    virtual ~cNtrPack();
    virtual bool LoadData(void *data, u32 size);
    virtual bool Load(const char *path);
    virtual void Free();
    virtual u8 vfunc_14();
    virtual u8 vfunc_18();
    virtual u8 vfunc_1C();
    virtual u8 GetCellCount();
    virtual u8 GetAnimationCount();
    virtual u8 GetCharacterCount();
    virtual u8 GetPaletteCount();
    virtual void *vfunc_30(s32 index);
    virtual void *vfunc_34(s32 index);
    virtual void *vfunc_38(s32 index);
    virtual void *GetCells(s32 index);
    virtual void *GetAnimations(s32 index);
    virtual void *GetCharacters(s32 index);
    virtual void *GetPalette(s32 index);
};
