#pragma once

#include "System/cBuffer.hpp"

class cNitroTexture {
public:
    /* 00 (vtable) */
    /* 04 */ FSFileID mFileID;
    /* 0C */ cBuffer mBuffer;
    /* 18 */ u32 mFormat;
    /* 1C */ u32 mSizeS;
    /* 20 */ u32 mSizeT;
    /* 24 */ u32 mPaletteColor0;
    /* 28 */ u16 mWidth;
    /* 2A */ u16 mHeight;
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
