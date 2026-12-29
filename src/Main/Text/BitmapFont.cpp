#include "Text/Font.hpp"

#include <stddef.h>

struct FontHeader {
    /* 00 */ u8 mUnk_00[8];
    /* 08 */ u8 mHeight;
    /* 09 */ u8 mUnk_09;
    /* 0A */ u16 mGlyphCount;
    /* 0C */
};

struct GlyphEntry {
    /* 00 */ u32 mOffset;
    /* 04 */ u32 mCode;
    /* 08 */
};

// Each word contains one 8-pixel row of a 4-bit tile.
static void DrawRow(u32 *dst, u32 bits, u32 shift, u8 color) {
    u32 prev   = *dst;
    u32 pixels = 0;
    u32 mask   = ~0u;
    for (;;) {
        u32 bit = bits & 1;
        if (bit) {
            pixels |= (bit + color) << shift;
            mask &= ~(15u << shift);
        }
        bits >>= 1;
        if (!bits) {
            break;
        }
        shift = (shift + 4) & 31;
        if (!shift) {
            *dst   = pixels | (prev & mask);
            pixels = 0;
            mask   = ~0u;
            dst += 8;
            prev = *dst;
        }
    }
    *dst = pixels | (prev & mask);
}

static void DrawGlyph(u32 *dst, u32 tilesPerRow, const Font::Glyph *glyph, u16 x, u16 y, u8 color, u8 height) {
    u8 *row       = ((u8 *) dst + ((u32) x / 8) * 32 + (y % 8) * 4 + ((u32) y / 8) * tilesPerRow * 32);
    u32 shift     = x % 8 * 4;
    const u8 *src = (const u8 *) (glyph + 1);
    u8 width      = glyph->mBytesPerRow * 8;
    u32 skip      = (tilesPerRow - 1) * 32 + 4;
    u16 current   = y;
    do {
        u32 bits = 0;
        for (int i = 0; i < width; i += 8) {
            bits |= (u32) *src++ << i;
        }
        if (bits) {
            DrawRow((u32 *) row, bits, shift, color);
        }
        ++current;
        if (current % 8) {
            row += 4;
        } else {
            row += skip;
        }
    } while (current < y + height);
}

void Font::SetData(const u8 *data) {
    mData = data;
}

const Font::Glyph *Font::GetGlyph(u16 code) const {
    const FontHeader *header  = (const FontHeader *) mData;
    const GlyphEntry *entries = (const GlyphEntry *) (header + 1);
    u32 low                   = 0;
    u32 high                  = header->mGlyphCount;
    for (;;) {
        u32 mid = (low + high) / 2;
        if (entries[mid].mCode > code) {
            if (high == mid) {
                break;
            }
            high = mid;
        } else if (entries[mid].mCode < code) {
            if (low == mid) {
                break;
            }
            low = mid;
        } else {
            return (const Glyph *) (mData + entries[mid].mOffset);
        }
    }
    return this->GetGlyph(0x30ed);
}

u8 Font::GetWidth(u16 code) {
    const Glyph *glyph = this->GetGlyph(code);
    return glyph ? glyph->mWidth : 0;
}

u8 Font::DrawChar(void *dst, u8 tilesPerRow, u16 code, u16 x, u16 y, u8 color) {
    const Glyph *glyph = this->GetGlyph(code);
    if (!glyph) {
        return 0;
    }
    DrawGlyph((u32 *) dst, tilesPerRow, glyph, x, y, color, ((const FontHeader *) mData)->mHeight);
    return glyph->mWidth;
}
