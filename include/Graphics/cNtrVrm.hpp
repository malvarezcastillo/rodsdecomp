#pragma once

#include "System/cAreaBlockManager.hpp"

class cNtrBgScrVrmBlk;
class cNtrBgChrVrmBlk;
class cNtrObjChrVrmBlk;
class cNtrPltRamBlk;

class cNtrVrmMngr : protected cAreaBlockManager {
public:
    /* 20 */ bool mMainEngine;
    /* 24 */

    cNtrVrmMngr(bool mainEngine);
};

class cNtrVrmBlk : protected cAreaBlock {
    friend class cNtrBgVrmMngr;
    friend class cNtrObjChrVrmMngr;
    friend class cNtrPltRamMngr;

public:
    /* 18 */ u8 mUnitSize;
    /* 1C */

    void Init();
    virtual void Reset();
    cNtrVrmBlk();
    virtual ~cNtrVrmBlk();
    void *GetAddress() const {
        return (void *) mStart;
    }

    u32 GetSize() const {
        return mSize;
    }

    u32 GetOffset() const;
    bool IsAllocated() const;
};

class cNtrBgVrmMngr : public cNtrVrmMngr {
public:
    /* 24 */ cNtrBgScrVrmBlk *mScreens[4];
    /* 34 */ u32 mMode;
    /* 38 */

    cNtrBgVrmMngr(bool mainEngine);
    virtual ~cNtrBgVrmMngr();
    void Init(u32 start, u32 size, u32 mode);
    virtual u32 GetCharOffset(u32 base) const;
    virtual u32 GetScreenOffset(u32 base) const;
    virtual bool IsBg0As3D() const;
    bool ReserveScreen(cNtrBgScrVrmBlk *block, u32 offset);
    bool AllocateScreen(cNtrBgScrVrmBlk *block, u8 layer, u16 firstRow, u16 endRow, u32 size, u32 color, u32 charBase,
                        u32 screenBase);
    u8 GetTileSize(u8 layers) const;
    bool AllocateChars(cNtrBgChrVrmBlk *block, u8 layers, u16 count, u8 tileBytes);
    bool AllocateChars(cNtrBgChrVrmBlk *block, u8 layers, u32 size);
    bool AllocateTiles(cNtrBgChrVrmBlk *block, u8 layers, u16 count);
    void FreeScreen(cNtrBgScrVrmBlk *block);
    void FreeChars(cNtrBgChrVrmBlk *block);
    void Clear();
};

class cNtrBgVrmMngrA : public cNtrBgVrmMngr {
public:
    /* 38 */ u32 mBank;
    /* 3C */ u32 mCharBase;
    /* 40 */ u32 mScreenBase;
    /* 44 */ bool mBg0As3D;
    /* 48 */

    cNtrBgVrmMngrA();
    void Init(u32 bank, u32 mode, bool bg0As3D);
    void Init(u32 bank, u32 mode, bool bg0As3D, u32 charBase, u32 screenBase);
    virtual u32 GetCharOffset(u32 base) const;
    virtual u32 GetScreenOffset(u32 base) const;
    virtual bool IsBg0As3D() const;
};

class cNtrBgVrmMngrB : public cNtrBgVrmMngr {
public:
    /* 38 */ u32 mBank;
    /* 3C */

    cNtrBgVrmMngrB();
    void Init(u32 bank, u32 mode);
};

class cNtrBgVrmBlk : public cNtrVrmBlk {
    /* 1C */
};

class cNtrBgScrVrmBlk : public cNtrBgVrmBlk {
public:
    /* 1C */ u32 mType;
    /* 20 */ u16 mWidth;
    /* 22 */ u16 mHeight;
    /* 24 */ u16 mFirstRow;
    /* 26 */ u16 mEndRow;
    /* 28 */ u16 mControl;
    /* 2A */ u8 mLayer;
    /* 2C */

    void Init();
    virtual void Reset();
    cNtrBgScrVrmBlk();
    virtual ~cNtrBgScrVrmBlk();
    u16 GetWidth() const {
        return mWidth;
    }
    void SetRows(u16 first, u16 end, u16 height);
    void SetScreen(u8 layer, u16 firstRow, u16 endRow, u32 size, u32 color, u32 charBase, u32 screenBase);
    bool IsBitmap() const;
    u8 GetTileSize() const;
    void Release();
};

class cNtrBgChrVrmBlk : public cNtrBgVrmBlk {
public:
    /* 1A */ u16 mTileOffset[4];
    /* 22 */ u16 mTileCount;
    /* 24 */

    void Init();
    virtual void Reset();
    cNtrBgChrVrmBlk();
    virtual ~cNtrBgChrVrmBlk();
    void SetTiles(u16 a, u16 b, u16 c, u16 d, u16 count, u8 tileBytes);
    u16 GetTileOffset(u32 layer) const;
    void Release();
};

class cNtrObjChrVrmMngr : public cNtrVrmMngr {
public:
    /* 24 */ u32 mMapping;
    /* 28 */

    cNtrObjChrVrmMngr(bool mainEngine);
    virtual ~cNtrObjChrVrmMngr();
    void Init(u32 start, u32 size, u32 mapping);
    bool AllocateChars(cNtrObjChrVrmBlk *block, u32 format, u16 count, u8 tileBytes);
    bool AllocateCharBytes(cNtrObjChrVrmBlk *block, u32 size, u32 format);
    bool AllocateTiles(cNtrObjChrVrmBlk *block, u32 count, u32 format);
    bool AllocateTexture(cNtrObjChrVrmBlk *block, u32 size, u32 format);
    void FreeChars(cNtrObjChrVrmBlk *block);
    void Clear();
};

class cNtrObjChrVrmMngrA : public cNtrObjChrVrmMngr {
public:
    /* 28 */ u32 mBank;
    /* 2C */

    cNtrObjChrVrmMngrA();
    void Init(u32 bank, u32 mapping);
};

class cNtrObjChrVrmMngrB : public cNtrObjChrVrmMngr {
public:
    /* 28 */ u32 mBank;
    /* 2C */

    cNtrObjChrVrmMngrB();
    void Init(u32 bank, u32 mapping);
};

class cNtrObjChrVrmBlk : public cNtrVrmBlk {
public:
    /* 1C */ u32 mFormat;
    /* 20 */ u16 mTileOffset;
    /* 22 */ u16 mTileCount;
    /* 24 */

    void Init();
    virtual void Reset();
    cNtrObjChrVrmBlk();
    virtual ~cNtrObjChrVrmBlk();
    void SetTiles(u32 format, u16 offset, u16 count, u8 tileBytes);
    void Release();
};

class cNtrPltRamMngr : public cNtrVrmMngr {
public:
    /* 24 */ u32 mType;
    /* 28 */ u16 mColorsPerPalette;
    /* 2C */

    cNtrPltRamMngr(bool mainEngine);
    virtual ~cNtrPltRamMngr();
    void Init(u32 type);
    bool Allocate(cNtrPltRamBlk *block, u32 size);
    bool AllocatePalettes(cNtrPltRamBlk *block, u16 count);
    void FreePalette(cNtrPltRamBlk *block);
    void Clear();
};

class cNtrPltRamBlk : public cNtrVrmBlk {
public:
    /* 1A */ u16 mFirstColor;
    /* 1C */ u16 mColorCount;
    /* 1E */ u8 mFirstPalette;
    /* 1F */ u8 mPaletteCount;
    /* 20 */

    void Init();
    virtual void Reset();
    cNtrPltRamBlk();
    virtual ~cNtrPltRamBlk();
    void SetPalette(u16 firstColor, u16 colorCount, u8 firstPalette, u8 paletteCount);
    void Release();
};

void DisableVramBanks();
