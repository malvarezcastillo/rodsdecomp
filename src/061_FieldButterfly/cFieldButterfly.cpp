#include "051_MainButterfly/cMainButterfly.hpp"
#include "Graphics/cG2DCellAnim.hpp"
#include "Menu/MenuGraphics.hpp"

#include <stdio.h>

struct MapPoint {
    u8 x;
    u8 y;
};

static MapPoint sMapPoints[] = {{155, 115}, {114, 96}, {118, 158}, {127, 29}, {85, 62}};

class cFieldButterfly : public cFieldMenuMode {
public:
    /* 0020 */ cMessage mMessage;
    /* 0048 */ cBuffer mMessageBuffer;
    /* 0054 */ s32 mUnk_54;
    /* 0058 */ cNtrPltRamBlk mTextPalette;
    /* 0078 */ cNtrBgChrVrmBlk mTextChars;
    /* 009C */ u8 mText[32 * 24 * 32];
    /* 609C */ cNtrObjChrVrmBlk mObjChars;
    /* 60C0 */ cNtrPltRamBlk mObjPalette;
    /* 60E0 */ MenuCells mCells;
    /* 60F8 */ MenuAnimations mAnimations;
    /* 6110 */ cNtrBgScrVrmBlk mBg0;
    /* 613C */ cNtrBgScrVrmBlk mBg1;
    /* 6168 */ cNtrBgScrVrmBlk mBg2;
    /* 6194 */ cNtrBgScrVrmBlk mBg3;
    /* 61C0 */ cNtrBgChrVrmBlk mBgChars;
    /* 61E4 */ cNtrPltRamBlk mBgPalette;
    /* 6204 */ cG2DCellAnim mUnk_6204[3];
    /* 6348 */ cG2DCellAnim mUnk_6348[3];
    /* 648C */ s32 mMap;
    /* 6490 */ s32 mSelection;
    /* 6494 */

    cFieldButterfly();
    virtual ~cFieldButterfly();
    virtual void vfunc_08();
    virtual void vfunc_0C();
    virtual void vfunc_10();
    virtual void vfunc_18();
    virtual void vfunc_1C();
    virtual void vfunc_20(s32 arg);
    virtual s32 vfunc_2C(fx32 step);
    virtual s32 vfunc_30();

    void InitGraphics();
    void LoadPalette(cNtrPltRamBlk *block, const char *path);
    void func_ov061_0215b3a8();
    void DrawSprites();
    void ClearText();
};

cFieldButterfly::cFieldButterfly() :
    mMessage(64 * data_020ddb30->GetTextCapacityMultiplier()),
    mMessageBuffer(0) {
    mMenuId                                      = 9;
    mNextMenuId                                  = 9;
    mState                                       = 0;
    cMenuManager::GetInstance()->mShowCharacters = false;
    mSelection                                   = -1;
    mMap                                         = 0;
}

cFieldButterfly::~cFieldButterfly() {
    this->vfunc_1C();
}

void cFieldButterfly::InitGraphics() {
    GXS_SetGraphicsMode(GX_BGMODE_0);
    GXS_SetVisibleWnd(GX_WNDMASK_NONE);
    GXS_SetVisiblePlane(GX_PLANEMASK_BG1 | GX_PLANEMASK_BG3 | GX_PLANEMASK_OBJ);
    GXS_SetOBJVRamModeChar(GX_OBJVRAMMODE_CHAR_1D_32K);
    G2S_SetBG0Priority(3);
    G2S_BG0Mosaic(FALSE);
    G2S_SetBG0Control(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0x0000, GX_BG_CHARBASE_0x00000,
                      GX_BG_EXTPLTT_01);
    G2S_SetBG0Offset(0, 0);
    G2S_SetBG1Priority(0);
    G2S_BG1Mosaic(FALSE);
    G2S_SetBG1Control(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0x0800, GX_BG_CHARBASE_0x00000,
                      GX_BG_EXTPLTT_23);
    G2S_SetBG1Offset(0, 0);
    G2S_SetBG2Priority(3);
    G2S_BG2Mosaic(FALSE);
    G2S_SetBG2ControlText(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0x1000, GX_BG_CHARBASE_0x00000);
    G2S_SetBG3Priority(2);
    G2S_BG3Mosaic(FALSE);
    G2S_SetBG3ControlText(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_256, GX_BG_SCRBASE_0x1800, GX_BG_CHARBASE_0x08000);
    G2S_BlendNone();
}

void cFieldButterfly::vfunc_0C() {
    cMenuManager::GetInstance()->GetSubBg()->AllocateScreen(&mBg0, 0, 0, 24, 0, 0, 0, 0);
    cMenuManager::GetInstance()->GetSubBg()->AllocateScreen(&mBg1, 1, 0, 24, 0, 0, 0, 1);
    cMenuManager::GetInstance()->GetSubBg()->AllocateScreen(&mBg2, 2, 0, 24, 0, 0, 0, 2);
    cMenuManager::GetInstance()->GetSubBg()->AllocateScreen(&mBg3, 3, 0, 24, 0, 1, 2, 3);
    MI_CpuClearFast(mText, sizeof(mText));
    mRedraw = true;
}

void cFieldButterfly::vfunc_10() {
    MI_CpuClear8((void *) HW_DB_BG_PLTT, HW_DB_BG_PLTT_SIZE);
    MI_CpuClear8(G2S_GetBG1CharPtr(), 0x6000);
    MI_CpuClear8(G2S_GetBG3CharPtr(), 0xC000);
    MI_CpuClear8(G2S_GetBG1ScrPtr(), 0x800);
    MI_CpuClear8(G2S_GetBG3ScrPtr(), 0x1000);
    cMenuManager::GetInstance()->GetSubBg()->AllocateTiles(&mTextChars, 2, 32 * 24);

    {
        MenuCharacters chars;
        chars.Load(data_020ddb30->Get2DPath("/butterfly/obj/sis1940.NCGR"));
        LoadObjChars(cMenuManager::GetInstance()->GetSubObj(), &mObjChars, &chars);
        MenuPalette palette;
        palette.Load(data_020ddb30->Get2DPath("/butterfly/obj/sis1940.NCLR"));
        LoadObjPalette(cMenuManager::GetInstance()->GetSubObjPalette(), &mObjPalette, &palette);
        mCells.Load(data_020ddb30->Get2DPath("/butterfly/obj/sis1940.NCER"));
        mAnimations.Load(data_020ddb30->Get2DPath("/butterfly/obj/sis1940.NANR"));
    }

    mMap = static_cast<cMainButterfly *>(cMenuManager::GetInstance()->GetMainMenu())->mMap;
    cBuffer buffer(0);
    char path[64];
    {
        const char *name = mMap == 0 ? "sis1930_rmap" : "sis1931_smap";
        sprintf(path, data_020ddb30->Get2DPath("/butterfly/bg/%s_ncl.bin"), name);
        buffer.Load(path);
        cNcl palette(buffer.mData);
        u32 size = palette.GetSize();
        cMenuManager::GetInstance()->GetSubBgPalette()->Allocate(&mBgPalette, size);
        MI_CpuCopyFast(palette.GetColors(), mBgPalette.GetAddress(), size);

        sprintf(path, data_020ddb30->Get2DPath("/butterfly/bg/%s_ncg.bin"), name);
        buffer.Load(path);
        cNcg chars(buffer.mData);
        size = chars.GetSize();
        cMenuManager::GetInstance()->GetSubBg()->AllocateChars(&mBgChars, 8, size);
        MI_CpuCopyFast(chars.GetTiles(), mBgChars.GetAddress(), size);

        sprintf(path, data_020ddb30->Get2DPath("/butterfly/bg/%s_nsc.bin"), name);
        buffer.Load(path);
        cNsc map(buffer.mData);
        u16 height, width, stride;
        height    = map.mData->mHeight;
        width     = map.mData->mWidth;
        stride    = mBg3.mWidth;
        void *dst = mBg3.GetAddress();
        u16 tile  = mBgChars.GetTileOffset(3);
        map.CopyRect(dst, 0, 0, stride, 0, 0, width, height, tile, mBgPalette.mFirstPalette);
    }

    this->LoadPalette(&mTextPalette, data_020ddb30->GetLocalizedPath("font.NCLR", 0));
    mMessageBuffer.func_02040528(data_020ddb30->GetLocalizedPath("msg_butterfly_1.msg", 0));
    mMessage.SetData(mMessageBuffer.mData);
    mMessage.SetMessage(0, 0);
    mMessage.mLineSpacing = 4;
    u16 *map              = (u16 *) mBg1.GetAddress();
    u16 tile              = mTextChars.GetTileOffset(1) | (mTextPalette.mFirstPalette << 12);
    for (u16 i = 0; i < 32 * 24; ++i) {
        map[i] = i + tile;
    }
}

void cFieldButterfly::vfunc_08() {
    if (mState != 0) {
        return;
    }
    GX_ResetBankForSubBGExtPltt();
    this->InitGraphics();
    this->vfunc_0C();
    this->vfunc_10();
    cMenuManager::GetInstance()->func_02061f24(0);
    mState = 6;
}

s32 cFieldButterfly::vfunc_2C(fx32 step) {
    return this->UpdateFieldMenu(35);
}

s32 cFieldButterfly::vfunc_30() {
    switch (mState) {
        case 8:
            return 1;
        case 4:
        case 5:
        case 6:
            this->ClearText();
            this->func_ov061_0215b3a8();
            this->DrawSprites();
            break;
    }
    return 0;
}

void cFieldButterfly::LoadPalette(cNtrPltRamBlk *block, const char *path) {
    LoadSubPalette(block, path);
}

void cFieldButterfly::func_ov061_0215b3a8() {}

void cFieldButterfly::DrawSprites() {
    if (mMap != -1) {
        s32 start, end;
        if (mMap == 0) {
            start = 0;
            end   = 3;
        } else {
            start = 3;
            end   = 5;
        }
        for (s32 i = start; i < end; ++i) {
            u8 sequence        = i == mSelection ? 1 : 0;
            u8 palette         = mObjPalette.mFirstPalette;
            u16 tile           = mObjChars.mTileOffset;
            cMenuManager *menu = cMenuManager::GetInstance();
            menu->GetSubOam()->DrawCell(&mCells, &mAnimations, sMapPoints[i].x, sMapPoints[i].y, tile, palette, 2, sequence,
                                        0);
        }
    }
    DrawSubCell(&mCells, &mAnimations, 128, 96, mObjChars, mObjPalette, 2, 2, 0);
    u8 sequence = mMap == 0 ? 4 : 5;
    DrawSubCell(&mCells, &mAnimations, 128, 96, mObjChars, mObjPalette, 1, sequence, 0);
}

void cFieldButterfly::ClearText() {
    MI_CpuClearFast(mText, sizeof(mText));
}

void cFieldButterfly::vfunc_20(s32 arg) {
    if (mState == 5 || mState == 6) {
        MI_CpuCopyFast(cMenuManager::GetInstance()->GetSubOam()->mObjects, (void *) HW_DB_OAM, HW_DB_OAM_SIZE);
        MI_CpuCopyFast(mText, mTextChars.GetAddress(), sizeof(mText));
        cMenuManager::GetInstance()->GetSubOam()->Clear();
    }
}

void cFieldButterfly::vfunc_18() {
    if (!mObjChars.IsAllocated()) {
        return;
    }
    this->ClearText();
    MI_CpuCopyFast(mText, mTextChars.GetAddress(), sizeof(mText));
    mMessageBuffer.Free();
    cMenuManager::GetInstance()->GetSubOam()->Clear();
    MI_CpuCopyFast(cMenuManager::GetInstance()->GetSubOam()->mObjects, (void *) HW_DB_OAM, HW_DB_OAM_SIZE);
    mCells.Free();
    mAnimations.Free();
    cMenuManager::GetInstance()->GetSubObj()->FreeChars(&mObjChars);
    cMenuManager::GetInstance()->GetSubObjPalette()->FreePalette(&mObjPalette);
    cMenuManager::GetInstance()->GetSubBg()->FreeChars(&mTextChars);
    cMenuManager::GetInstance()->GetSubBg()->FreeChars(&mBgChars);
    cMenuManager::GetInstance()->GetSubBgPalette()->FreePalette(&mTextPalette);
    cMenuManager::GetInstance()->GetSubBgPalette()->FreePalette(&mBgPalette);
    cMenuManager::GetInstance()->GetSubBg()->FreeScreen(&mBg0);
    cMenuManager::GetInstance()->GetSubBg()->FreeScreen(&mBg1);
    cMenuManager::GetInstance()->GetSubBg()->FreeScreen(&mBg2);
    cMenuManager::GetInstance()->GetSubBg()->FreeScreen(&mBg3);
    GX_SetVisiblePlane(GX_PLANEMASK_NONE);
}

void cFieldButterfly::vfunc_1C() {
    if (this != NULL) {
        this->vfunc_18();
    }
}
