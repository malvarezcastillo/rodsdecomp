#include "Graphics/cNitroTexture.hpp"

struct TextureHeader {
    /* 00 */ u32 format;
    /* 04 */ u32 sizeS;
    /* 08 */ u32 sizeT;
    /* 0C */ u32 paletteColor0;
    /* 10 */ u16 width;
    /* 12 */ u16 height;
    /* 14 */ u32 textureOffset;
    /* 18 */ u32 textureSize;
    /* 1C */ u32 unk_1C;
    /* 20 */ u32 unk_20;
    /* 24 */ u32 paletteOffset;
    /* 28 */ u32 paletteSize;
    /* 2C */
};

void cNitroTexture::Reset() {
    mFormat        = 0;
    mSizeS         = 0;
    mSizeT         = 0;
    mPaletteColor0 = 0;
    mWidth         = 0;
    mHeight        = 0;
}

cNitroTexture::cNitroTexture() :
    mBuffer(0) {
    this->Reset();
}

cNitroTexture::~cNitroTexture() {}

inline bool cNitroTexture::LoadBuffer() {
    if (!mBuffer.Load(mFileID, 4)) {
        return false;
    }
    DC_StoreRange(mBuffer.mData, mBuffer.mSize);
    const TextureHeader *header = (const TextureHeader *) mBuffer.mData;
    mFormat                     = header->format;
    mSizeS                      = header->sizeS;
    mSizeT                      = header->sizeT;
    mPaletteColor0              = header->paletteColor0;
    mWidth                      = header->width;
    mHeight                     = header->height;
    return true;
}

bool cNitroTexture::Load(const char *path) {
    if (!FS_ConvertPathToFileID(&mFileID, path)) {
        return false;
    }
    return this->LoadBuffer();
}

bool cNitroTexture::Load(const FSFileID *id) {
    if (!id) {
        return false;
    }
    if (id != &mFileID) {
        MI_CpuCopy8(id, &mFileID, sizeof(mFileID));
    }
    return this->LoadBuffer();
}

void cNitroTexture::Clear() {
    this->Free();
    this->Reset();
}

void cNitroTexture::Free() {
    mBuffer.Free();
}

bool cNitroTexture::HasPalette() const {
    return mFormat != GX_TEXFMT_DIRECT;
}

u8 *cNitroTexture::GetTexture() {
    TextureHeader *header = (TextureHeader *) mBuffer.mData;
    return header && header->textureOffset ? mBuffer.mData + header->textureOffset : NULL;
}

u32 cNitroTexture::GetTextureSize() const {
    const TextureHeader *header = (const TextureHeader *) mBuffer.mData;
    return header ? header->textureSize : 0;
}

u8 *cNitroTexture::GetPalette() {
    TextureHeader *header = (TextureHeader *) mBuffer.mData;
    return header && header->paletteOffset ? mBuffer.mData + header->paletteOffset : NULL;
}

u32 cNitroTexture::GetPaletteSize() const {
    const TextureHeader *header = (const TextureHeader *) mBuffer.mData;
    return header ? header->paletteSize : 0;
}
