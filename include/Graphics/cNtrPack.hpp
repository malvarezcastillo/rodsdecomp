#pragma once

#include "System/cBuffer.hpp"

class cNtrPack {
public:
    struct Header {
        /* 00 */ u32 signature;
        /* 04 */ u8 counts[7];
        /* 0C */
    };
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
    virtual u8 GetScreenCount();
    virtual u8 GetTileCount();
    virtual u8 GetColorCount();
    virtual u8 GetCellCount();
    virtual u8 GetAnimationCount();
    virtual u8 GetCharacterCount();
    virtual u8 GetPaletteCount();
    virtual void *GetScreen(s32 index);
    virtual void *GetTiles(s32 index);
    virtual void *GetColors(s32 index);
    virtual void *GetCells(s32 index);
    virtual void *GetAnimations(s32 index);
    virtual void *GetCharacters(s32 index);
    virtual void *GetPalette(s32 index);
    virtual u32 GetScreenSize(s32 index);
    virtual u32 GetTileSize(s32 index);
    virtual u32 GetColorSize(s32 index);
    virtual u32 GetCellSize(s32 index);
    virtual u32 GetAnimationSize(s32 index);
    virtual u32 GetCharacterSize(s32 index);
    virtual u32 GetPaletteSize(s32 index);
    virtual void RemoveScreens();
    virtual void RemoveTiles();
    virtual void RemoveColors();
    virtual void RemoveCells();
    virtual void RemoveAnimations();
    virtual void RemoveCharacters();
    virtual void RemovePalettes();
    virtual void RemoveGroup(int group);
};
