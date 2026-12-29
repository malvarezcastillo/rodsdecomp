#pragma once

#include "System/cBuffer.hpp"

class cNitroTexture {
public:
    /* 00 (vtable) */
    /* 04 */ FSFileID mFileID;
    /* 0C */ cBuffer mBuffer;
    /* 18 */ u32 mFormat;
    /* 1C */ u32 mUnk_1C;
    /* 20 */ u32 mUnk_20;
    /* 24 */ u32 mUnk_24;
    /* 28 */ u16 mUnk_28;
    /* 2A */ u16 mUnk_2A;
    /* 2C */

    void Reset();
    cNitroTexture();
    virtual ~cNitroTexture();
    bool Load(const char *path);
    bool Load(const FSFileID *id);
    void Clear();
    void Free();
    bool HasPalette() const;
    u8 *GetTexture();
    u32 GetTextureSize() const;
    u8 *GetPalette();
    u32 GetPaletteSize() const;

private:
    bool LoadBuffer();
};
