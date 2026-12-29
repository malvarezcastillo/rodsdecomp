#include "Graphics/cNitroCharacter.hpp"
#include "System/Compression.hpp"

#include <stddef.h>
#include <typeinfo>

// Fake match: without these type references the four vtables appear in a different order. The original had one more object of
// 16 or 17 bytes here, or another small class after cNsc, that the linker dropped.
// The linker discards the array and keeps the type records.
extern const std::type_info *const gCharacterTypes[] = {&typeid(cNitroCharacter), &typeid(cNcg), &typeid(cNcl), &typeid(cNsc)};

cNitroCharacter::cNitroCharacter() :
    mDecompressed(NULL) {}

cNitroCharacter::~cNitroCharacter() {
    if (mDecompressed) {
        delete[] mDecompressed;
        mDecompressed = NULL;
    }
}

void cNitroCharacter::SetData(const void *src) {
    if (mDecompressed) {
        delete[] mDecompressed;
        mDecompressed = NULL;
    }
    if (!src) {
        mDecompressed = NULL;
        return;
    }
    mDecompressed = Compression::Decompress(src);
}

cNcg::cNcg(const void *src) :
    mData(NULL) {
    this->SetData(src);
}

void cNcg::SetData(const void *src) {
    cNitroCharacter::SetData(src);
    mData = (const Header *) (mDecompressed ? mDecompressed : src);
}

u32 cNcg::GetSize(u32 count) const {
    if (!count) {
        count = mData->mTileCount;
    }
    return (32 << (mData->mFlags & 1)) * count;
}

const u8 *cNcg::GetTiles(u32 first) const {
    return (const u8 *) (mData + 1) + (32 << (mData->mFlags & 1)) * first;
}

cNcl::cNcl(const void *src) :
    mData(NULL) {
    this->SetData(src);
}

void cNcl::SetData(const void *src) {
    cNitroCharacter::SetData(src);
    mData = (const Header *) (mDecompressed ? mDecompressed : src);
}

u32 cNcl::GetSize(u32 count) const {
    if (!count) {
        count = mData->mColorCount;
    }
    return count * sizeof(u16);
}

const u16 *cNcl::GetColors(u32 first) const {
    return (const u16 *) (mData + 1) + first;
}

cNsc::cNsc(const void *src) :
    mData(NULL) {
    this->SetData(src);
}

void cNsc::SetData(const void *src) {
    cNitroCharacter::SetData(src);
    mData = (const Header *) (mDecompressed ? mDecompressed : src);
}

const u8 *cNsc::GetScreen(u32 first) const {
    int size = mData->mUnk_07 == 0 ? 2 - mData->mFormat : 2;
    return (const u8 *) (mData + 1) + first * size;
}

void cNsc::CopyRect(void *dst, u16 x, u16 y, u16 stride, u16 srcX, u16 srcY, u16 width, u16 height, u16 tile,
                    u16 palette) const {
    const Header *data = mData;
    CopyScreen(dst, x, y, stride, this->GetScreen(), srcX, srcY, data->mWidth, data->mFormat, width, height, tile, palette);
}

void cNsc::CopyScreen(void *dst, u16 x, u16 y, u16 stride, const void *src, u16 srcX, u16 srcY, u16 srcStride, u16 format,
                      u16 width, u16 height, u16 tile, u16 palette) {
    u16 offset  = tile & 0x3ff;
    u16 dstSkip = stride - width;
    u16 srcSkip = srcStride - width;
    if (format != 1) {
        u16 colors    = (palette << 12) & 0xf000;
        u16 base      = offset | colors;
        u16 *out      = (u16 *) dst + x + y * stride;
        const u16 *in = (const u16 *) src + srcX + srcY * srcStride;
        do {
            u16 count = width;
            do {
                *out++ = *in++ + base;
            } while (--count);
            out += dstSkip;
            in += srcSkip;
        } while (--height);
    } else {
        u8 *out      = (u8 *) dst + x + y * stride;
        const u8 *in = (const u8 *) src + srcX + srcY * srcStride;
        do {
            u16 count = width;
            do {
                *out++ = *in++ + offset;
            } while (--count);
            out += dstSkip;
            in += srcSkip;
        } while (--height);
    }
}
