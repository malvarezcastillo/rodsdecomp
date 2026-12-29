#include "Graphics/cG2DCellAnim.hpp"
#include "Map/FieldController.hpp"
#include "Menu/MenuGraphics.hpp"
#include "Menu/cFieldMenuMode.hpp"
#include "Sound/SoundManager.hpp"

#include <string.h>

static const MenuRect sButtons[] = {
    {224, 176, 255, 192}, {16, 172, 48, 188},  {48, 172, 80, 188},   {120, 172, 136, 188},
    {104, 172, 120, 188}, {88, 172, 104, 188}, {144, 172, 176, 188}, {16, 32, 240, 160},
};

class cMainMemo : public cFieldMenuMode {
public:
    /* 0020 */ cMessage mMessage;
    /* 0048 */ cBuffer mMessageBuffer;
    /* 0054 */ s32 mUnk_54;
    /* 0058 */ cNtrPltRamBlk mTextPalette;
    /* 0078 */ cNtrBgChrVrmBlk mTextChars;
    /* 009C */ u8 mText[32 * 4 * 32];
    /* 109C */ cNtrBgChrVrmBlk mCanvasChars;
    /* 10C0 */ u8 mCanvas[24][32][32];
    /* 70C0 */ cNtrObjChrVrmBlk mObjChars;
    /* 70E4 */ cNtrPltRamBlk mObjPalette;
    /* 7104 */ MenuCells mCells;
    /* 711C */ MenuAnimations mAnimations;
    /* 7134 */ cNtrBgScrVrmBlk mBg0;
    /* 7160 */ cNtrBgScrVrmBlk mBg1;
    /* 718C */ cNtrBgScrVrmBlk mBg2;
    /* 71B8 */ cNtrBgScrVrmBlk mBg3;
    /* 71E4 */ cNtrBgChrVrmBlk mBgChars;
    /* 7208 */ cNtrPltRamBlk mBgPalette;
    /* 7228 */ cG2DCellAnim mUnk_7228[3];
    /* 736C */ cG2DCellAnim mUnk_736C[3];
    /* 74B0 */ MenuPalette mPalette;
    /* 74C8 */ u8 mUnk_74C8[8];
    /* 74D0 */ s32 mSelection;
    /* 74D4 */ s32 mTool;
    /* 74D8 */ s32 mBrushSize;
    /* 74DC */

    cMainMemo();
    virtual ~cMainMemo();
    virtual void vfunc_08();
    virtual void vfunc_0C();
    virtual void vfunc_10();
    virtual void vfunc_18();
    virtual void vfunc_1C();
    virtual void vfunc_20(s32 arg);
    virtual s32 vfunc_2C(fx32 step);
    virtual s32 vfunc_30();

    virtual s32 vfunc_5C(MenuTouch *touch, s32 result);
    virtual bool vfunc_60(MenuTouch *touch, u8 index);

    void InitGraphics();
    void LoadPalette(cNtrPltRamBlk *block, const char *path);
    void DrawTitle();
    void DrawButtons();
    void ClearText();
};

cMainMemo::cMainMemo() :
    mMessage(24 * data_020ddb30->GetTextCapacityMultiplier()),
    mMessageBuffer(0) {
    mMenuId                                     = 35;
    mNextMenuId                                 = 35;
    mState                                      = 0;
    MenuManager::GetInstance()->mShowCharacters = false;
    mSelection                                  = -1;
    mTool                                       = 0;
    mBrushSize                                  = 1;
}

cMainMemo::~cMainMemo() {
    this->vfunc_1C();
}

void cMainMemo::InitGraphics() {
    GX_SetGraphicsMode(GX_DISPMODE_GRAPHICS, GX_BGMODE_0, GX_BG0_AS_2D);
    MenuManager::GetInstance()->GetMainBg()->Init(GX_VRAM_BG_128_D, GX_BGMODE_0, false);
    GX_SetVisibleWnd(GX_WNDMASK_NONE);
    GX_SetVisiblePlane(GX_PLANEMASK_BG1 | GX_PLANEMASK_BG2 | GX_PLANEMASK_BG3 | GX_PLANEMASK_OBJ);
    GX_SetOBJVRamModeChar(GX_OBJVRAMMODE_CHAR_1D_32K);
    G2_SetBG1Priority(0);
    G2_BG1Mosaic(FALSE);
    G2_SetBG1Control(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0x0800, GX_BG_CHARBASE_0x08000,
                     GX_BG_EXTPLTT_23);
    G2_SetBG1Offset(0, 0);
    G2_SetBG2Priority(2);
    G2_BG2Mosaic(FALSE);
    G2_SetBG2ControlText(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0x1000, GX_BG_CHARBASE_0x00000);
    G2_SetBG3Priority(1);
    G2_BG3Mosaic(FALSE);
    G2_SetBG3ControlText(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0x1800, GX_BG_CHARBASE_0x10000);
    G2_BlendNone();
}

void cMainMemo::vfunc_0C() {
    MenuManager::GetInstance()->GetMainBg()->AllocateScreen(&mBg1, 1, 0, 4, 0, 0, 2, 1);
    MenuManager::GetInstance()->GetMainBg()->AllocateScreen(&mBg2, 2, 0, 24, 0, 0, 0, 2);
    MenuManager::GetInstance()->GetMainBg()->AllocateScreen(&mBg3, 3, 0, 24, 0, 0, 4, 3);
    MI_CpuClearFast(mText, sizeof(mText));
    MI_CpuClearFast(mCanvas, sizeof(mCanvas));
    mRedraw = true;
}

void cMainMemo::vfunc_10() {
    MI_CpuClear8((void *) HW_BG_PLTT, HW_BG_PLTT_SIZE);
    MI_CpuClear8(G2_GetBG1CharPtr(), 0x1000);
    MI_CpuClear8(G2_GetBG2CharPtr(), 0x6000);
    MI_CpuClear8(G2_GetBG3CharPtr(), 0x6000);
    MI_CpuClear8(G2S_GetBG0ScrPtr(), 0x2000);
    MenuManager::GetInstance()->GetMainBg()->AllocateTiles(&mTextChars, 2, 32 * 4);
    MenuManager::GetInstance()->GetMainBg()->AllocateTiles(&mCanvasChars, 8, 32 * 24);
    {
        MenuCharacters chars;
        chars.Load(data_020ddb30->Get2DPath("/memo/obj/sis1591_memo_obj.NCGR"));
        LoadObjChars(MenuManager::GetInstance()->GetMainObj(), &mObjChars, &chars);
        MenuPalette palette;
        palette.Load(data_020ddb30->Get2DPath("/memo/obj/sis1591_memo_obj.NCLR"));
        LoadObjPalette(MenuManager::GetInstance()->GetMainObjPalette(), &mObjPalette, &palette);
        mCells.Load(data_020ddb30->Get2DPath("/memo/obj/sis1591_memo_obj.NCER"));
        mAnimations.Load(data_020ddb30->Get2DPath("/memo/obj/sis1591_memo_obj.NANR"));
    }

    cBuffer buffer(0);
    {
        buffer.Load(data_020ddb30->Get2DPath("/memo/bg/sis1590_memo_bg_ncl.bin"));
        cNcl palette(buffer.mData);
        s32 size = palette.GetSize();
        MenuManager::GetInstance()->GetMainBgPalette()->Allocate(&mBgPalette, size);
        MI_CpuCopyFast(palette.GetColors(), mBgPalette.GetAddress(), size);

        buffer.Load(data_020ddb30->Get2DPath("/memo/bg/sis1590_memo_bg_ncg.bin"));
        cNcg chars(buffer.mData);
        size = chars.GetSize();
        MenuManager::GetInstance()->GetMainBg()->AllocateChars(&mBgChars, 4, size);
        MI_CpuCopyFast(chars.GetTiles(), mBgChars.GetAddress(), size);

        buffer.Load(data_020ddb30->Get2DPath("/memo/bg/sis1590_memo_bg_nsc.bin"));
        cNsc map(buffer.mData);
        u16 height, width, stride;
        height    = map.mData->mHeight;
        width     = map.mData->mWidth;
        stride    = mBg2.mWidth;
        void *dst = mBg2.GetAddress();
        u16 tile  = mBgChars.GetTileOffset(2);
        map.CopyRect(dst, 0, 0, stride, 0, 0, width, height, tile, mBgPalette.mFirstPalette);
    }

    this->LoadPalette(&mTextPalette, data_020ddb30->GetLocalizedPath("font.NCLR", 0));
    InitTextMap(mBg1, mTextChars, mTextPalette, 1, 4);
    InitTextMap(mBg3, mCanvasChars, mTextPalette, 3);

    // Each saved tile stores one bit per pixel. The screen uses two pixels per byte.
    u8 *bits;
    for (s32 y = 4; y < 20; ++y) {
        u8 *row = (u8 *) mCanvas[y];
        bits    = (u8 *) data_020ddb30->mMemo[y - 4];
        for (s32 x = 2; x < 30; ++x) {
            for (s32 i = 0; i < 64; ++i) {
                if (i & 1) {
                    if (bits[(x - 2) * sizeof(data_020ddb30->mMemo[0][0]) + i / 8] & (1 << (i % 8))) {
                        row[x * sizeof(mCanvas[0][0]) + i / 2] |= 0x10;
                    }
                } else {
                    if (bits[(x - 2) * sizeof(data_020ddb30->mMemo[0][0]) + i / 8] & (1 << (i % 8))) {
                        row[x * sizeof(mCanvas[0][0]) + i / 2] |= 1;
                    }
                }
            }
        }
    }
}

void cMainMemo::vfunc_08() {
    if (mState != 0) {
        return;
    }
    this->InitGraphics();
    this->vfunc_0C();
    this->vfunc_10();
    MenuManager::GetInstance()->func_02061f24(0);
    mState = 6;
}

s32 cMainMemo::vfunc_2C(fx32 step) {
    return this->UpdateFieldMenu(35);
}

s32 cMainMemo::vfunc_30() {
    switch (mState) {
        case 8:
            return 1;
        case 4:
        case 5:
        case 6:
            this->ClearText();
            this->DrawTitle();
            this->DrawButtons();
            break;
    }
    return 0;
}

void cMainMemo::LoadPalette(cNtrPltRamBlk *block, const char *path) {
    LoadMainPalette(block, path);
}

void cMainMemo::DrawTitle() {
    MenuManager::GetInstance()->SetMenuMessage(95);
    this->DrawMessage(mText, 32, 1, &MenuManager::GetInstance()->mMenuMessage, false, 10, 2, 0, 0);
}

void cMainMemo::DrawButtons() {
    u8 sequence = mSelection == 0 ? 1 : 0;
    DrawMainCell(&mCells, &mAnimations, 224, 176, mObjChars, mObjPalette, 0, sequence, 0);
    sequence = mTool == 0 ? 3 : 2;
    DrawMainCell(&mCells, &mAnimations, 16, 172, mObjChars, mObjPalette, 0, sequence, 0);
    sequence = mTool == 1 ? 5 : 4;
    DrawMainCell(&mCells, &mAnimations, 48, 172, mObjChars, mObjPalette, 0, sequence, 0);
    sequence = mBrushSize == 0 ? 11 : 10;
    DrawMainCell(&mCells, &mAnimations, 120, 172, mObjChars, mObjPalette, 0, sequence, 0);
    sequence = mBrushSize == 1 ? 9 : 8;
    DrawMainCell(&mCells, &mAnimations, 104, 172, mObjChars, mObjPalette, 0, sequence, 0);
    sequence = mBrushSize == 2 ? 7 : 6;
    DrawMainCell(&mCells, &mAnimations, 88, 172, mObjChars, mObjPalette, 0, sequence, 0);
    sequence = mSelection == 6 ? 13 : 12;
    DrawMainCell(&mCells, &mAnimations, 144, 172, mObjChars, mObjPalette, 0, sequence, 0);
}

void cMainMemo::ClearText() {
    MI_CpuClearFast(mText, sizeof(mText));
}

void cMainMemo::vfunc_20(s32 arg) {
    if (mState == 5 || mState == 6) {
        MI_CpuCopyFast(MenuManager::GetInstance()->GetMainOam()->mObjects, (void *) HW_OAM, HW_OAM_SIZE);
        MI_CpuCopyFast(mText, mTextChars.GetAddress(), sizeof(mText));
        MI_CpuCopyFast(mCanvas, mCanvasChars.GetAddress(), sizeof(mCanvas));
        MenuManager::GetInstance()->GetMainOam()->Clear();
    }
}

void cMainMemo::vfunc_18() {
    if (!mObjChars.IsAllocated()) {
        return;
    }
    this->ClearText();
    MI_CpuCopyFast(mText, mTextChars.GetAddress(), sizeof(mText));
    MI_CpuCopyFast(mCanvas, mCanvasChars.GetAddress(), sizeof(mCanvas));
    mMessageBuffer.Free();
    MenuManager::GetInstance()->GetMainOam()->Clear();
    MI_CpuCopyFast(MenuManager::GetInstance()->GetMainOam()->mObjects, (void *) HW_OAM, HW_OAM_SIZE);
    mCells.Free();
    mAnimations.Free();
    MenuManager::GetInstance()->GetMainObj()->FreeChars(&mObjChars);
    MenuManager::GetInstance()->GetMainObjPalette()->FreePalette(&mObjPalette);
    MenuManager::GetInstance()->GetMainBg()->FreeChars(&mTextChars);
    MenuManager::GetInstance()->GetMainBg()->FreeChars(&mBgChars);
    MenuManager::GetInstance()->GetMainBg()->FreeChars(&mCanvasChars);
    MenuManager::GetInstance()->GetMainBgPalette()->FreePalette(&mTextPalette);
    MenuManager::GetInstance()->GetMainBgPalette()->FreePalette(&mBgPalette);
    MenuManager::GetInstance()->GetMainBg()->FreeScreen(&mBg1);
    MenuManager::GetInstance()->GetMainBg()->FreeScreen(&mBg2);
    MenuManager::GetInstance()->GetMainBg()->FreeScreen(&mBg3);
    mPalette.Free();
    GX_SetVisiblePlane(GX_PLANEMASK_NONE);
}

void cMainMemo::vfunc_1C() {
    if (this != NULL) {
        this->vfunc_18();
    }
}

s32 cMainMemo::vfunc_5C(MenuTouch *touch, s32 result) {
    s32 button = -1;
    if (touch->flags) {
        for (u32 i = 0; i < 8; ++i) {
            if (this->vfunc_60(touch, i)) {
                button = i;
                break;
            }
        }
    }
    DrawTouchStroke(mCanvas, mCanvasChars.GetTileOffset(3), mTool == 0 ? 1 : 0, mBrushSize, 0);
    for (s32 y = 0; y < 24; ++y) {
        u8 *row = (u8 *) mCanvas[y];
        if (y >= 4 && y < 20) {
            memset(row, 0, 2 * 32);
            memset(row + 30 * 32, 0, 2 * 32);
        } else {
            memset(row, 0, sizeof(mCanvas[y]));
        }
    }
    if (button == -1) {
        mSelection = -1;
    } else {
        switch (button) {
            case 0:
                if (touch->flags == 1) {
                    mSelection = button;
                } else if (touch->flags == 4 && mSelection == button) {
                    memset(data_020ddb30->mMemo, 0, sizeof(data_020ddb30->mMemo));
                    for (s32 y = 4; y < 20; ++y) {
                        u8 *row  = (u8 *) mCanvas[y];
                        u8 *bits = (u8 *) data_020ddb30->mMemo[y - 4];
                        for (s32 x = 2; x < 30; ++x) {
                            for (s32 i = 0; i < 64; ++i) {
                                if (i & 1) {
                                    if (row[x * sizeof(mCanvas[0][0]) + i / 2] & 0xF0) {
                                        bits[(x - 2) * sizeof(data_020ddb30->mMemo[0][0]) + i / 8] |= 1 << (i % 8);
                                    }
                                } else {
                                    if (row[x * sizeof(mCanvas[0][0]) + i / 2] & 0x0F) {
                                        bits[(x - 2) * sizeof(data_020ddb30->mMemo[0][0]) + i / 8] |= 1 << (i % 8);
                                    }
                                }
                            }
                        }
                    }
                    MenuManager::GetInstance()->mUnk_E9C                   = 7;
                    MenuManager::GetInstance()->GetSubMenu()->mNextMenuId  = 0;
                    MenuManager::GetInstance()->GetSubMenu()->mState       = 7;
                    MenuManager::GetInstance()->GetMainMenu()->mNextMenuId = 10;
                    MenuManager::GetInstance()->GetMainMenu()->mState      = 7;
                    data_020ddbbc->SetMode(0);
                    data_020ddb30->mMode = 7;
                    data_020ddbd8->PlaySound(1);
                }
                break;
            case 1:
                if (touch->flags == 1) {
                    mSelection = button;
                    mTool      = 0;
                    data_020ddbd8->PlaySound(0);
                }
                break;
            case 2:
                if (touch->flags == 1) {
                    mSelection = button;
                    mTool      = 1;
                    data_020ddbd8->PlaySound(0);
                }
                break;
            case 3:
                if (touch->flags == 1) {
                    mSelection = button;
                    mBrushSize = 0;
                    data_020ddbd8->PlaySound(0);
                }
                break;
            case 4:
                if (touch->flags == 1) {
                    mSelection = button;
                    mBrushSize = 1;
                    data_020ddbd8->PlaySound(0);
                }
                break;
            case 5:
                if (touch->flags == 1) {
                    mSelection = button;
                    mBrushSize = 2;
                    data_020ddbd8->PlaySound(0);
                }
                break;
            case 6:
                if (touch->flags == 1) {
                    mSelection = button;
                    MI_CpuClear8(mCanvas, sizeof(mCanvas));
                    data_020ddbd8->PlaySound(0);
                }
                break;
            case 7:
                if (touch->flags == 1) {
                    mSelection = button;
                }
                break;
        }
    }
    return result;
}

bool cMainMemo::vfunc_60(MenuTouch *touch, u8 index) {
    return sButtons[index].Contains(touch);
}
