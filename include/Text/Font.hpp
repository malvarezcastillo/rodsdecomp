#pragma once

#include "types.h"

class Font {
public:
    struct Glyph {
        /* 00 */ u8 mWidth;
        /* 01 */ u8 mBytesPerRow;
        /* 02 */
    };

    /* 00 */ const u8 *mData;
    /* 04 */

    Font() :
        mData(0) {}
    void SetData(const u8 *data);
    const Glyph *GetGlyph(u16 code) const;
    u8 GetWidth(u16 code);
    u8 DrawChar(void *dst, u8 tilesPerRow, u16 code, u16 x, u16 y, u8 color);
};
