#include "Graphics/cNtrVrm.hpp"

#include "System/Nitro.hpp"

#pragma thumb on

struct Dimensions {
    u16 width;
    u16 height;
};

static const Dimensions sScreenSizes[]       = {{32, 32}, {64, 32}, {32, 64}, {64, 64}};
static const Dimensions sAffineSizes[]       = {{16, 16}, {32, 32}, {64, 64}, {128, 128}};
static const Dimensions sAffine256Sizes[]    = {{16, 16}, {32, 32}, {64, 64}, {128, 128}};
static const Dimensions sBitmapSizes[]       = {{128, 128}, {256, 256}, {512, 256}, {512, 512}};
static const Dimensions sDirectBitmapSizes[] = {{128, 128}, {256, 256}, {512, 256}, {512, 512}};
static const Dimensions sLargeBitmapSizes[]  = {{512, 1024}, {1024, 512}};
static const u8 sTileBytes[]                 = {32, 64};
// Fake match: these overloads keep the background size tables in the ROM. The linker drops them. The original had some code
// here that used the tables, but nothing shows what it was.
const Dimensions *GetScreenDimensions(GXBGScrSizeAffine size) {
    return &sAffineSizes[size];
}
const Dimensions *GetScreenDimensions(GXBGScrSize256x16Pltt size) {
    return &sAffine256Sizes[size];
}
const Dimensions *GetScreenDimensions(GXBGScrSize256Bmp size) {
    return &sBitmapSizes[size];
}
const Dimensions *GetScreenDimensions(GXBGScrSizeDcBmp size) {
    return &sDirectBitmapSizes[size];
}
const Dimensions *GetScreenDimensions(GXBGScrSizeLargeBmp size) {
    return &sLargeBitmapSizes[size];
}

static u32 GetVramSize(u32 banks) {
    u32 size = 0;
    if (banks & GX_VRAM_A) {
        size += HW_VRAM_A_SIZE;
    }
    if (banks & GX_VRAM_B) {
        size += HW_VRAM_B_SIZE;
    }
    if (banks & GX_VRAM_C) {
        size += HW_VRAM_C_SIZE;
    }
    if (banks & GX_VRAM_D) {
        size += HW_VRAM_D_SIZE;
    }
    if (banks & GX_VRAM_E) {
        size += HW_VRAM_E_SIZE;
    }
    if (banks & GX_VRAM_F) {
        size += HW_VRAM_F_SIZE;
    }
    if (banks & GX_VRAM_G) {
        size += HW_VRAM_G_SIZE;
    }
    if (banks & GX_VRAM_H) {
        size += HW_VRAM_H_SIZE;
    }
    if (banks & GX_VRAM_I) {
        size += HW_VRAM_I_SIZE;
    }
    return size;
}

static u32 GetBgSize(u32 banks) {
    return GetVramSize(banks);
}
static u32 GetSubBgSize(u32 banks) {
    return GetVramSize(banks);
}
static u32 GetObjSize(u32 banks) {
    return GetVramSize(banks);
}
static u32 GetSubObjSize(u32 banks) {
    return GetVramSize(banks);
}

static const Dimensions *GetScreenDimensions(u32 size) {
    return &sScreenSizes[size];
}

cNtrVrmMngr::cNtrVrmMngr(bool mainEngine) :
    mMainEngine(mainEngine) {}

void cNtrVrmBlk::Init() {
    mUnitSize = 0;
}

void cNtrVrmBlk::Reset() {
    this->Init();
}

cNtrVrmBlk::cNtrVrmBlk() {
    this->Init();
}

cNtrVrmBlk::~cNtrVrmBlk() {}

u32 cNtrVrmBlk::GetOffset() const {
    return mManager == NULL ? 0xffffffff : mStart - mManager->mStart;
}

bool cNtrVrmBlk::IsAllocated() const {
    return mStart && mSize;
}

cNtrBgVrmMngr::cNtrBgVrmMngr(bool mainEngine) :
    cNtrVrmMngr(mainEngine) {
    for (int i = 0; i < 4; i++) {
        mScreens[i] = NULL;
    }
    mMode = 0;
}

cNtrBgVrmMngr::~cNtrBgVrmMngr() {
    this->Clear();
}

void cNtrBgVrmMngr::Init(u32 start, u32 size, u32 mode) {
    this->Clear();
    this->SetRange(start, size);
    mMode = mode;
}

u32 cNtrBgVrmMngr::GetCharOffset(u32 base) const {
    return base << 14;
}

u32 cNtrBgVrmMngr::GetScreenOffset(u32 base) const {
    return base << 11;
}

bool cNtrBgVrmMngr::ReserveScreen(cNtrBgScrVrmBlk *block, u32 offset) {
    u16 width    = block->mWidth;
    u32 rowBytes = width * block->mUnitSize;
    u32 size;
    u16 startRow = block->mFirstRow;
    u16 endRow   = block->mEndRow;
    u32 first    = startRow * rowBytes;
    u32 base     = offset + mStart;
    if (block->mType != 0 || width != 64) {
        size = rowBytes * (endRow - startRow);
    } else {
        size = endRow - startRow;
        size += block->mHeight;
        size = (rowBytes * size) >> 1;
    }
    return this->AllocateBlockAt(block, first + base, size);
}

bool cNtrBgVrmMngr::IsBg0As3D() const {
    return false;
}

bool cNtrBgVrmMngr::AllocateScreen(cNtrBgScrVrmBlk *block, u8 layer, u16 firstRow, u16 endRow, u32 size, u32 color,
                                   u32 charBase, u32 screenBase) {
    if (mScreens[layer]) {
        return false;
    }
    block->SetScreen(layer, firstRow, endRow, size, color, charBase, screenBase);
    if (this->ReserveScreen(block, this->GetScreenOffset(screenBase))) {
        mScreens[layer] = block;
        return true;
    }
    return false;
}

void cNtrBgVrmMngr::FreeScreen(cNtrBgScrVrmBlk *block) {
    mScreens[block->mLayer] = NULL;
    this->Free(block);
    block->Reset();
}

u8 cNtrBgVrmMngr::GetTileSize(u8 layers) const {
    u8 size = 0;
    for (int i = 0; i < 4; i++) {
        if (layers & (1 << i)) {
            cNtrBgScrVrmBlk *screen = mScreens[i];
            if (!screen) {
                return 0;
            }
            if (screen->IsBitmap()) {
                return 0;
            }
            size |= screen->GetTileSize();
        }
    }
    if (size != 32 && size != 64) {
        return 0;
    }
    return size;
}

bool cNtrBgVrmMngr::AllocateChars(cNtrBgChrVrmBlk *block, u8 layers, u16 count, u8 tileBytes) {
    // A tile shared across layers must fit inside the addressable range of every layer.
    u32 offsets[4];
    u16 tiles[4];
    u32 low  = 0;
    u32 high = mSize;
    for (int i = 0; i < 4; i++) {
        if (layers & (1 << i)) {
            cNtrBgScrVrmBlk *screen = mScreens[i];
            u32 begin               = this->GetCharOffset((screen->mControl & 0x3c) >> 2);
            u32 end                 = begin + (screen->mType == 1 ? 256 : 1024) * tileBytes;
            if (low < begin) {
                low = begin;
            }
            if (high > end) {
                high = end;
            }
            offsets[i] = begin;
        }
    }
    if (low > high) {
        return false;
    }
    u32 size  = count * tileBytes;
    u32 space = high - low;
    if (space < size) {
        return false;
    }
    if (!this->AllocateBlock(block, size, tileBytes, low + mStart, space)) {
        return false;
    }
    u32 start = block->GetOffset();
    for (int i = 0; i < 4; i++) {
        tiles[i] = layers & (1 << i) ? (start - offsets[i]) / tileBytes : 0xffff;
    }
    block->SetTiles(tiles[0], tiles[1], tiles[2], tiles[3], count, tileBytes);
    return true;
}

bool cNtrBgVrmMngr::AllocateChars(cNtrBgChrVrmBlk *block, u8 layers, u32 size) {
    u8 tileBytes = this->GetTileSize(layers);
    return !tileBytes ? false : this->AllocateChars(block, layers, size / tileBytes, tileBytes);
}

bool cNtrBgVrmMngr::AllocateTiles(cNtrBgChrVrmBlk *block, u8 layers, u16 count) {
    u8 tileBytes = this->GetTileSize(layers);
    return !tileBytes ? false : this->AllocateChars(block, layers, count, tileBytes);
}

void cNtrBgVrmMngr::FreeChars(cNtrBgChrVrmBlk *block) {
    this->Free(block);
    block->Reset();
}

void cNtrBgVrmMngr::Clear() {
    for (int i = 0; i < 4; i++) {
        if (mScreens[i]) {
            this->FreeScreen(mScreens[i]);
            mScreens[i] = NULL;
        }
    }
    for (cNtrBgChrVrmBlk *block = static_cast<cNtrBgChrVrmBlk *>(mHead); block;) {
        cNtrBgChrVrmBlk *next = static_cast<cNtrBgChrVrmBlk *>(block->mNext);
        this->FreeChars(block);
        block = next;
    }
}

cNtrBgVrmMngrA::cNtrBgVrmMngrA() :
    cNtrBgVrmMngr(true) {
    mBank       = 0;
    mScreenBase = 0;
    mCharBase   = 0;
    mBg0As3D    = false;
}

void cNtrBgVrmMngrA::Init(u32 bank, u32 mode, bool bg0As3D) {
    this->Init(bank, mode, bg0As3D, 0, 0);
}

void cNtrBgVrmMngrA::Init(u32 bank, u32 mode, bool bg0As3D, u32 charBase, u32 screenBase) {
    cNtrBgVrmMngr::Init(HW_BG_VRAM, GetBgSize(bank), mode);
    mBank = bank;
    if (mode == 6) {
        bg0As3D = true;
    }
    mBg0As3D    = bg0As3D;
    mCharBase   = charBase;
    mScreenBase = screenBase;
}

u32 cNtrBgVrmMngrA::GetCharOffset(u32 base) const {
    return (mCharBase << 16) + cNtrBgVrmMngr::GetCharOffset(base);
}

u32 cNtrBgVrmMngrA::GetScreenOffset(u32 base) const {
    return (mScreenBase << 16) + cNtrBgVrmMngr::GetScreenOffset(base);
}

bool cNtrBgVrmMngrA::IsBg0As3D() const {
    return mBg0As3D;
}

cNtrBgVrmMngrB::cNtrBgVrmMngrB() :
    cNtrBgVrmMngr(false),
    mBank(0) {}

void cNtrBgVrmMngrB::Init(u32 bank, u32 mode) {
    cNtrBgVrmMngr::Init(HW_DB_BG_VRAM, GetSubBgSize(bank), mode);
    mBank = bank;
}

void cNtrBgScrVrmBlk::Init() {
    mWidth    = 0;
    mHeight   = 0;
    mFirstRow = 0;
    mEndRow   = 0;
    mControl  = 0;
    mLayer    = 0;
    mType     = 0xff;
}

void cNtrBgScrVrmBlk::Reset() {
    this->Init();
    cNtrVrmBlk::Reset();
}

cNtrBgScrVrmBlk::cNtrBgScrVrmBlk() {
    this->Init();
}

cNtrBgScrVrmBlk::~cNtrBgScrVrmBlk() {
    this->Release();
}

void cNtrBgScrVrmBlk::SetRows(u16 first, u16 end, u16 height) {
    mFirstRow = first;
    if (end) {
        mEndRow = end;
    } else {
        mEndRow = height;
    }
}

void cNtrBgScrVrmBlk::SetScreen(u8 layer, u16 firstRow, u16 endRow, u32 size, u32 color, u32 charBase, u32 screenBase) {
    mUnitSize              = 2;
    const Dimensions *dims = GetScreenDimensions(size);
    mWidth                 = dims->width;
    mHeight                = dims->height;
    this->SetRows(firstRow, endRow, dims->height);
    mType    = 0;
    mControl = (size << 14) | (color << 7) | (screenBase << 8) | (charBase << 2);
    mLayer   = layer;
}

void cNtrBgScrVrmBlk::Release() {
    if (mManager) {
        ((cNtrBgVrmMngr *) mManager)->FreeScreen(this);
    }
}

bool cNtrBgScrVrmBlk::IsBitmap() const {
    switch (mType) {
        case 3:
        case 4:
        case 5:
            return true;
        default:
            return false;
    }
}

u8 cNtrBgScrVrmBlk::GetTileSize() const {
    switch (mType) {
        case 0:
            if (!(mControl & 0x80)) {
                return 32;
            }
        case 1:
        case 2:
            return 64;
    }
    return 0;
}

void cNtrBgChrVrmBlk::Init() {
    for (int i = 0; i < 4; i++) {
        mTileOffset[i] = 0xffff;
    }
    mTileCount = 0;
}

void cNtrBgChrVrmBlk::Reset() {
    this->Init();
    cNtrVrmBlk::Reset();
}

cNtrBgChrVrmBlk::cNtrBgChrVrmBlk() {
    this->Init();
}

cNtrBgChrVrmBlk::~cNtrBgChrVrmBlk() {
    this->Release();
}

void cNtrBgChrVrmBlk::SetTiles(u16 a, u16 b, u16 c, u16 d, u16 count, u8 tileBytes) {
    mTileOffset[0] = a;
    mTileOffset[1] = b;
    mTileOffset[2] = c;
    mTileOffset[3] = d;
    mTileCount     = count;
    mUnitSize      = tileBytes;
}

void cNtrBgChrVrmBlk::Release() {
    if (mManager) {
        ((cNtrBgVrmMngr *) mManager)->FreeChars(this);
    }
}

u16 cNtrBgChrVrmBlk::GetTileOffset(u32 layer) const {
    return mTileOffset[layer];
}

cNtrObjChrVrmMngr::cNtrObjChrVrmMngr(bool mainEngine) :
    cNtrVrmMngr(mainEngine),
    mMapping(0) {}

cNtrObjChrVrmMngr::~cNtrObjChrVrmMngr() {
    this->Clear();
}

void cNtrObjChrVrmMngr::Init(u32 start, u32 size, u32 mapping) {
    this->Clear();
    this->SetRange(start, size);
    mMapping = mapping;
}

bool cNtrObjChrVrmMngr::AllocateChars(cNtrObjChrVrmBlk *block, u32 format, u16 count, u8 tileBytes) {
    u16 alignment = 32;
    switch (mMapping) {
        case GX_OBJVRAMMODE_CHAR_1D_64K:
            alignment <<= 1;
            break;
        case GX_OBJVRAMMODE_CHAR_1D_128K:
            alignment <<= 2;
            break;
        case GX_OBJVRAMMODE_CHAR_1D_256K:
            alignment <<= 3;
            break;
    }
    u32 size = tileBytes * count;
    if (!this->AllocateBlock(block, size, alignment, mStart, mSize)) {
        return false;
    }
    u16 offset = block->GetOffset() / 32;
    switch (mMapping) {
        case GX_OBJVRAMMODE_CHAR_1D_64K:
            offset >>= 1;
            break;
        case GX_OBJVRAMMODE_CHAR_1D_128K:
            offset >>= 2;
            break;
        case GX_OBJVRAMMODE_CHAR_1D_256K:
            offset >>= 3;
            break;
    }
    block->SetTiles(format, offset, count, tileBytes);
    return true;
}

bool cNtrObjChrVrmMngr::AllocateCharBytes(cNtrObjChrVrmBlk *block, u32 size, u32 format) {
    u8 tileBytes = sTileBytes[format];
    return this->AllocateChars(block, format, size / tileBytes, tileBytes);
}

bool cNtrObjChrVrmMngr::AllocateTiles(cNtrObjChrVrmBlk *block, u32 count, u32 format) {
    return this->AllocateChars(block, format, count, sTileBytes[format]);
}

bool cNtrObjChrVrmMngr::AllocateTexture(cNtrObjChrVrmBlk *block, u32 size, u32 format) {
    u32 type;
    switch (format) {
        case GX_TEXFMT_PLTT16:
            type = 0;
            break;
        case GX_TEXFMT_PLTT256:
            type = 1;
            break;
        default:
            return false;
    }
    return this->AllocateCharBytes(block, size, type);
}

void cNtrObjChrVrmMngr::FreeChars(cNtrObjChrVrmBlk *block) {
    this->Free(block);
    block->Reset();
}

void cNtrObjChrVrmMngr::Clear() {
    for (cNtrObjChrVrmBlk *block = static_cast<cNtrObjChrVrmBlk *>(mHead); block;) {
        cNtrObjChrVrmBlk *next = static_cast<cNtrObjChrVrmBlk *>(block->mNext);
        this->FreeChars(block);
        block = next;
    }
}

cNtrObjChrVrmMngrA::cNtrObjChrVrmMngrA() :
    cNtrObjChrVrmMngr(true),
    mBank(0) {}
void cNtrObjChrVrmMngrA::Init(u32 bank, u32 mapping) {
    cNtrObjChrVrmMngr::Init(HW_OBJ_VRAM, GetObjSize(bank), mapping);
    mBank = bank;
}

cNtrObjChrVrmMngrB::cNtrObjChrVrmMngrB() :
    cNtrObjChrVrmMngr(false),
    mBank(0) {}

void cNtrObjChrVrmMngrB::Init(u32 bank, u32 mapping) {
    cNtrObjChrVrmMngr::Init(HW_DB_OBJ_VRAM, GetSubObjSize(bank), mapping);
    mBank = bank;
}

void cNtrObjChrVrmBlk::Init() {
    mFormat     = 0;
    mTileOffset = 0;
    mTileCount  = 0;
}

void cNtrObjChrVrmBlk::Reset() {
    this->Init();
    cNtrVrmBlk::Reset();
}

cNtrObjChrVrmBlk::cNtrObjChrVrmBlk() {
    this->Init();
}

cNtrObjChrVrmBlk::~cNtrObjChrVrmBlk() {
    this->Release();
}

void cNtrObjChrVrmBlk::SetTiles(u32 format, u16 offset, u16 count, u8 tileBytes) {
    mFormat     = format;
    mTileOffset = offset;
    mTileCount  = count;
    mUnitSize   = tileBytes;
}

void cNtrObjChrVrmBlk::Release() {
    if (mManager) {
        ((cNtrObjChrVrmMngr *) mManager)->FreeChars(this);
    }
}

cNtrPltRamMngr::cNtrPltRamMngr(bool mainEngine) :
    cNtrVrmMngr(mainEngine) {}

cNtrPltRamMngr::~cNtrPltRamMngr() {
    this->Clear();
}

void cNtrPltRamMngr::Init(u32 type) {
    this->Clear();
    bool mainEngine = mMainEngine;
    switch (type) {
        case 0:
            this->SetRange(mainEngine ? HW_BG_PLTT : HW_DB_BG_PLTT, HW_BG_PLTT_SIZE);
            break;
        case 1:
            this->SetRange(mainEngine ? HW_OBJ_PLTT : HW_DB_OBJ_PLTT, HW_OBJ_PLTT_SIZE);
            break;
        case 2:
            this->SetRange(0, 0x2000);
            break;
        case 3:
            this->SetRange(0x2000, 0x2000);
            break;
        case 4:
            this->SetRange(0x4000, 0x2000);
            break;
        case 5:
            this->SetRange(0x6000, 0x2000);
            break;
        case 6:
            this->SetRange(0, 0x2000);
            break;
    }
    switch (type) {
        case 0:
        case 1:
            mColorsPerPalette = 16;
            break;
        default:
            mColorsPerPalette = 256;
    }
    mType = type;
}

bool cNtrPltRamMngr::Allocate(cNtrPltRamBlk *block, u32 size) {
    u32 bytes   = mColorsPerPalette * 2;
    bool result = this->AllocateBlock(block, size, bytes, mStart, mSize);
    if (result) {
        u16 first = block->GetOffset() / bytes;
        u16 count = block->mSize / bytes;
        block->SetPalette(first * mColorsPerPalette, count * mColorsPerPalette, first, count);
    }
    return result;
}

bool cNtrPltRamMngr::AllocatePalettes(cNtrPltRamBlk *block, u16 count) {
    return this->Allocate(block, count * mColorsPerPalette * 2);
}

void cNtrPltRamMngr::FreePalette(cNtrPltRamBlk *block) {
    this->Free(block);
    block->Reset();
}

void cNtrPltRamMngr::Clear() {
    for (cNtrPltRamBlk *block = static_cast<cNtrPltRamBlk *>(mHead); block;) {
        cNtrPltRamBlk *next = static_cast<cNtrPltRamBlk *>(block->mNext);
        this->FreePalette(block);
        block = next;
    }
}

void cNtrPltRamBlk::Init() {
    mFirstColor   = 0;
    mColorCount   = 0;
    mFirstPalette = 0;
    mPaletteCount = 0;
}

void cNtrPltRamBlk::Reset() {
    this->Init();
    cNtrVrmBlk::Reset();
}

cNtrPltRamBlk::cNtrPltRamBlk() {
    this->Init();
}

cNtrPltRamBlk::~cNtrPltRamBlk() {
    this->Release();
}

void cNtrPltRamBlk::SetPalette(u16 firstColor, u16 colorCount, u8 firstPalette, u8 paletteCount) {
    mFirstColor   = firstColor + 3;
    mColorCount   = colorCount;
    mFirstPalette = firstPalette;
    mPaletteCount = paletteCount;
    mUnitSize     = 2;
}

void cNtrPltRamBlk::Release() {
    if (mManager) {
        ((cNtrPltRamMngr *) mManager)->FreePalette(this);
    }
}
