#pragma once

#include "types.h"

class cNitroCharacter {
public:
    /* 00 (vtable) */
    /* 04 */ u8 *mDecompressed;
    /* 08 */

    cNitroCharacter();
    virtual ~cNitroCharacter();
    virtual void SetData(const void *src);
};

// The weak inline destructors let overlays use the copies already in main.
class cNcg : public cNitroCharacter {
public:
    struct Header {
        /* 00 */ u32 mUnk_00;
        /* 04 */ u16 mTileCount;
        /* 06 */ u8 mFlags;
        /* 07 */ u8 mUnk_07;
        /* 08 */
    };

    /* 08 */ const Header *mData;
    /* 0C */

    explicit cNcg(const void *src);
    __declspec(weak) virtual ~cNcg() {}
    virtual void SetData(const void *src);
    u32 GetSize(u32 count = 0) const;
    const u8 *GetTiles(u32 first = 0) const;
};

class cNcl : public cNitroCharacter {
public:
    struct Header {
        /* 00 */ u32 mUnk_00;
        /* 04 */ u16 mColorCount;
        /* 06 */ u16 mUnk_06;
        /* 08 */
    };

    /* 08 */ const Header *mData;
    /* 0C */

    explicit cNcl(const void *src);
    __declspec(weak) virtual ~cNcl() {}
    virtual void SetData(const void *src);
    u32 GetSize(u32 count = 0) const;
    const u16 *GetColors(u32 first = 0) const;
};

class cNsc : public cNitroCharacter {
public:
    struct Header {
        /* 00 */ u32 mUnk_00;
        /* 04 */ u16 mUnk_04;
        /* 06 */ u8 mFormat;
        /* 07 */ u8 mUnk_07;
        /* 08 */ u8 mWidth;
        /* 09 */ u8 mHeight;
        /* 0A */ u8 mUnk_0A[2];
        /* 0C */
    };

    /* 08 */ const Header *mData;
    /* 0C */

    explicit cNsc(const void *src);
    __declspec(weak) virtual ~cNsc() {}
    virtual void SetData(const void *src);
    const u8 *GetScreen(u32 first = 0) const;
    void CopyRect(void *dst, u16 x, u16 y, u16 stride, u16 srcX, u16 srcY, u16 width, u16 height, u16 tile, u16 palette) const;
    static void CopyScreen(void *dst, u16 x, u16 y, u16 stride, const void *src, u16 srcX, u16 srcY, u16 srcStride, u16 format,
                           u16 width, u16 height, u16 tile, u16 palette);
};
