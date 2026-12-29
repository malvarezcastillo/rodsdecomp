#include "Character/cCharacterManager.hpp"
#include "Graphics/FadeManager.hpp"
#include "Graphics/Renderer.hpp"
#include "Graphics/cG2DCellAnim.hpp"
#include "Graphics/cNtrPack.hpp"
#include "Menu/MenuGraphics.hpp"
#include "Scene/cBase3DScene.hpp"
#include "Script/LuaScript.hpp"
#include "Sound/SoundManager.hpp"
#include "System/Memory.hpp"
#include "System/Touch.hpp"
#include "System/cTaskID.hpp"
#include "System/cTaskManager.hpp"
#include "Text/CFontManager.hpp"

#include <nnsys/g2d/g2d_CellTransferManager.h>
#include <stdio.h>
#include <string.h>

class cCredit : public cBase3DScene {
public:
    /* 01D8 */ cNtrPack mBackgrounds[4];
    /* 02A8 */ cNtrPack mObjects;
    /* 02DC */ cNtrObjChrVrmBlk mObjChars;
    /* 0300 */ cNtrPltRamBlk mObjPalette;
    /* 0320 */ cG2DCellAnim mAnimation;
    /* 038C */ cNtrBgScrVrmBlk mMainBg1;
    /* 03B8 */ cNtrBgScrVrmBlk mMainBg2;
    /* 03E4 */ cNtrBgScrVrmBlk mMainBg3;
    /* 0410 */ cNtrBgChrVrmBlk mMainChars;
    /* 0434 */ cNtrPltRamBlk mMainPalette;
    /* 0454 */ cNtrBgScrVrmBlk mSubBg0;
    /* 0480 */ cNtrBgScrVrmBlk mSubBg1;
    /* 04AC */ cNtrBgScrVrmBlk mSubBg2;
    /* 04D8 */ cNtrBgScrVrmBlk mSubBg3;
    /* 0504 */ cNtrBgChrVrmBlk mSubChars;
    /* 0528 */ cNtrPltRamBlk mSubPalette;
    /* 0548 */ cMessage mMessage;
    /* 0570 */ cBuffer mMessageBuffer;
    /* 057C */ cNtrPltRamBlk mTextPalette;
    /* 059C */ cNtrBgChrVrmBlk mTextChars;
    /* 05C0 */ u8 mText[32 * 24 * 32];
    /* 65C0 */ LuaScript mLua;
    /* 6628 */ s32 mState;
    /* 662C */ fx32 mTimeLeft;
    /* 6630 */ s32 mPageCount;
    /* 6634 */ s32 mPage;
    /* 6638 */ s32 mHandleX;
    /* 663C */ s32 mHandleY;
    /* 6640 */ s32 mMemberX;
    /* 6644 */ s32 mMemberY;
    /* 6648 */ s32 mMemberHeight;
    /* 664C */ s32 mOffsetX;
    /* 6650 */ s32 mOffsetY;
    /* 6654 */ fx32 mViewSeconds;
    /* 6658 */ const char *mHandle;
    /* 665C */ const char *mMembers[5];
    /* 6670 */ s32 mColors[5];
    /* 6684 */ s32 mVisualPages[32];
    /* 6704 */ s32 mVisual;
    /* 6708 */ s32 mPagesLeft;
    /* 670C */

    cCredit();
    virtual ~cCredit();
    virtual void WaitVBlank(s32 count);
    virtual s32 vfunc_10();
    virtual void vfunc_14();
    virtual void vfunc_18();
    virtual s32 vfunc_1C();

    void LoadPalette(cNtrPltRamBlk *block, const char *path);
    void DrawMessage(void *tiles, u16 stride, cMessage *message, u16 x, u16 y, u8 color, s32 font);
};

void CreateCredit() {
    cTaskManager::GetInstance()->mNextTask = new(0, NULL, 0) cCredit();
}

cCredit::cCredit() :
    mMessage(128),
    mMessageBuffer(0) {}

cCredit::~cCredit() {
    mLua.Close();
    MenuManager::GetInstance()->GetMainBg()->FreeChars(&mTextChars);
    MenuManager::GetInstance()->GetMainBgPalette()->FreePalette(&mTextPalette);
    MenuManager::GetInstance()->GetMainBgPalette()->FreePalette(&mMainPalette);
    MenuManager::GetInstance()->GetMainBg()->FreeChars(&mMainChars);
    MenuManager::GetInstance()->GetSubBgPalette()->FreePalette(&mSubPalette);
    MenuManager::GetInstance()->GetSubBg()->FreeChars(&mSubChars);
    MenuManager::GetInstance()->GetMainObjPalette()->FreePalette(&mObjPalette);
    MenuManager::GetInstance()->GetMainObj()->FreeChars(&mObjChars);
    mBackgrounds[0].Free();
    mBackgrounds[1].Free();
    mBackgrounds[2].Free();
    mBackgrounds[3].Free();
    mObjects.Free();
}

s32 cCredit::vfunc_10() {
    this->MakeCurrent();
    this->InitGraphics();
    this->vfunc_50();
    this->vfunc_54();
    GX_SetPower(GX_POWER_ALL);
    DisableVramBanks();
    GX_SetBankForSubBG(GX_VRAM_SUB_BG_128_C);
    GX_SetBankForSubOBJ(GX_VRAM_SUB_OBJ_128_D);
    GX_SetBankForBG(GX_VRAM_BG_128_A);
    GX_SetBankForOBJ(GX_VRAM_OBJ_128_B);
    MenuManager::GetInstance()->InitVram(GX_VRAM_BG_128_A, GX_VRAM_OBJ_128_B, GX_VRAM_SUB_BG_128_C, GX_VRAM_SUB_OBJ_128_D);

    GX_SetGraphicsMode(GX_DISPMODE_GRAPHICS, GX_BGMODE_0, GX_BG0_AS_3D);
    GX_SetVisibleWnd(GX_WNDMASK_NONE);
    GX_SetVisiblePlane(GX_PLANEMASK_BG1 | GX_PLANEMASK_OBJ);
    GX_SetOBJVRamModeChar(GX_OBJVRAMMODE_CHAR_1D_32K);
    G2_SetBG1Priority(1);
    G2_BG1Mosaic(FALSE);
    G2_SetBG1Control(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0x0000, GX_BG_CHARBASE_0x00000,
                     GX_BG_EXTPLTT_23);
    G2_SetBG1Offset(0, 0);
    G2_SetBG2Priority(2);
    G2_BG2Mosaic(FALSE);
    G2_SetBG2ControlText(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0x0800, GX_BG_CHARBASE_0x00000);
    G2_SetBG2Offset(0, 0);
    G2_SetBG3Priority(3);
    G2_BG3Mosaic(FALSE);
    G2_SetBG3ControlText(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_256, GX_BG_SCRBASE_0x1000, GX_BG_CHARBASE_0x00000);
    G2_SetBG3Offset(0, 0);
    G2_BlendNone();
    MenuManager::GetInstance()->GetMainBg()->AllocateScreen(&mMainBg1, 1, 0, 24, 0, 0, 0, 0);
    MenuManager::GetInstance()->GetMainBg()->AllocateScreen(&mMainBg2, 2, 0, 24, 0, 0, 0, 1);
    MenuManager::GetInstance()->GetMainBg()->AllocateScreen(&mMainBg3, 3, 0, 24, 0, 1, 0, 2);

    GXS_SetGraphicsMode(GX_BGMODE_0);
    GXS_SetVisibleWnd(GX_WNDMASK_NONE);
    GXS_SetVisiblePlane(GX_PLANEMASK_BG3 | GX_PLANEMASK_OBJ);
    GXS_SetOBJVRamModeChar(GX_OBJVRAMMODE_CHAR_1D_32K);
    G2S_SetBG1Priority(1);
    G2S_BG1Mosaic(FALSE);
    G2S_SetBG1Control(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0x0800, GX_BG_CHARBASE_0x00000,
                      GX_BG_EXTPLTT_23);
    G2S_SetBG1Offset(0, 0);
    // The game sets BG1's priority twice.
    G2S_SetBG1Priority(2);
    G2S_BG2Mosaic(FALSE);
    G2S_SetBG2ControlText(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0x1000, GX_BG_CHARBASE_0x00000);
    G2S_SetBG2Offset(0, 0);
    G2S_SetBG3Priority(3);
    G2S_BG3Mosaic(FALSE);
    G2S_SetBG3ControlText(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_256, GX_BG_SCRBASE_0x1800, GX_BG_CHARBASE_0x00000);
    G2S_SetBG3Offset(0, 0);
    MenuManager::GetInstance()->GetSubBg()->AllocateScreen(&mSubBg1, 1, 0, 24, 0, 0, 0, 1);
    MenuManager::GetInstance()->GetSubBg()->AllocateScreen(&mSubBg2, 2, 0, 24, 0, 0, 0, 2);
    MenuManager::GetInstance()->GetSubBg()->AllocateScreen(&mSubBg3, 3, 0, 24, 0, 1, 0, 3);

    MI_CpuClear8((void *) HW_BG_PLTT, HW_BG_PLTT_SIZE);
    MI_CpuClear8((void *) HW_DB_BG_PLTT, HW_DB_BG_PLTT_SIZE);
    MI_CpuClear8(G2_GetBG1CharPtr(), 32 * 24 * 32);
    MI_CpuClear8(G2_GetBG2CharPtr(), 32 * 24 * 32);
    MI_CpuClear8(G2_GetBG3CharPtr(), 32 * 24 * 64);
    MI_CpuClear8(G2_GetBG1ScrPtr(), 0x2000);
    MI_CpuClear8(G2S_GetBG1CharPtr(), 32 * 24 * 32);
    MI_CpuClear8(G2S_GetBG2CharPtr(), 32 * 24 * 32);
    MI_CpuClear8(G2S_GetBG3CharPtr(), 32 * 24 * 64);
    MI_CpuClear8(G2S_GetBG0ScrPtr(), 0x2000);

    MenuManager::GetInstance()->GetMainBg()->AllocateTiles(&mTextChars, 2, 32 * 24);
    mBackgrounds[0].Load(data_020ddb30->Get2DPath("/credit/bg/creditbg00.ntrp"));
    mBackgrounds[1].Load(data_020ddb30->Get2DPath("/credit/bg/creditbg01.ntrp"));
    mBackgrounds[2].Load(data_020ddb30->Get2DPath("/credit/bg/creditbg02.ntrp"));
    mBackgrounds[3].Load(data_020ddb30->Get2DPath("/credit/bg/creditbg03.ntrp"));
    mObjects.Load(data_020ddb30->Get2DPath("/credit/obj/creditobj.ntrp"));
    {
        MenuCharacters chars;
        MenuPalette palette;
        MenuCells cells;
        MenuAnimations animations;
        chars.LoadData(mObjects.GetCharacters(0));
        palette.LoadData(mObjects.GetPalette(0));
        cells.LoadData(mObjects.GetCells(0));
        animations.LoadData(mObjects.GetAnimations(0));
        NNSG2dCharacterData *data = chars.mData;
        LoadObjChars(MenuManager::GetInstance()->GetMainObj(), &mObjChars, data);
        NNSG2dPaletteData *colors = palette.mData;
        void *file                = palette.mBuffer.mData;
        LoadObjPalette(MenuManager::GetInstance()->GetMainObjPalette(), &mObjPalette, file, colors);
        mAnimation.Init(cells.mData, animations.mData, NULL);
        mAnimation.SetSequence(1, true);
    }
    this->LoadPalette(&mTextPalette, data_020ddb30->GetLocalizedPath("font.NCLR", 0));
    if (!mMessageBuffer.mData) {
        mMessageBuffer.func_02040528(data_020ddb30->GetLocalizedPath("msg_restart.msg", 0));
        mMessage.SetData(mMessageBuffer.mData);
        mMessage.SetMessage(0);
        mMessage.mLineSpacing = 4;
    }
    InitTextMap(mMainBg1, mTextChars, mTextPalette, 1);
    memset(mText, 0, sizeof(mText));
    *(u16 *) HW_BG_PLTT = GX_RGB(31, 31, 31);

    mLua.Open();
    lua_settop(mLua.mState, 0);
    char path[64];
    sprintf(path, "/script/dat/credit%s.lbn", data_020ddb30->GetLanguageSuffix(data_020ddb30->mLanguage));
    mLua.RunFile(path);
    mPageCount    = mLua.GetIntField("%s%s", "CreditTable", "Page");
    mHandleX      = mLua.GetIntField("%s%s", "CreditTable", "HandleX");
    mHandleY      = mLua.GetIntField("%s%s", "CreditTable", "HandleY");
    mMemberX      = mLua.GetIntField("%s%s", "CreditTable", "MemberX");
    mMemberY      = mLua.GetIntField("%s%s", "CreditTable", "MemberY");
    mMemberHeight = mLua.GetIntField("%s%s", "CreditTable", "MemberH");
    mViewSeconds  = mLua.GetFixedField("%s%s", "CreditTable", "ViewSec");
    mOffsetX      = 0;
    mOffsetY      = 0;
    mPage         = 0;
    memset(mVisualPages, 0, sizeof(mVisualPages));
    for (s32 i = 0;; ++i) {
        mVisualPages[i] = mLua.GetIntField("%s%d", "VisualTable", i + 1);
        if (mVisualPages[i] == -1) {
            break;
        }
    }
    mVisual    = 0;
    mPagesLeft = mVisualPages[mVisual];
    mState     = 0;
    mTimeLeft  = 0;
    mHandle    = NULL;
    memset(mMembers, 0, sizeof(mMembers));
    memset(mColors, 0, sizeof(mColors));
    cTaskManager::GetInstance()->mUnk_FA = false;
    return 0;
}

s32 cCredit::vfunc_1C() {
    return 0;
}

void cCredit::LoadPalette(cNtrPltRamBlk *block, const char *path) {
    LoadMainPalette(block, path);
}

void cCredit::vfunc_14() {
    MenuTouch touch;
    GetTouch(&touch);
    switch (mState) {
        case 0: {
            s32 page = mPage;
            mHandle  = mLua.GetStringField("%s%d%s", "CreditTable", page + 1, "Handle");
            for (s32 i = 0; i < 5; ++i) {
                mMembers[i] = mLua.GetStringField("%s%d%s%d", "CreditTable", page + 1, "Member", i + 1);
                mColors[i]  = mLua.GetIntField("%s%d%s%d", "CreditTable", page + 1, "Color", i + 1);
            }
            mOffsetX = mLua.GetIntField("%s%d%s", "CreditTable", page + 1, "OffsetX");
            mOffsetY = mLua.GetIntField("%s%d%s", "CreditTable", page + 1, "OffsetY");
            if (mPagesLeft == mVisualPages[mVisual]) {
                MenuManager::GetInstance()->GetSubBgPalette()->FreePalette(&mSubPalette);
                MenuManager::GetInstance()->GetSubBg()->FreeChars(&mSubChars);
                s32 index = mVisual % 4;
                s32 pack  = mVisual / 4;
                cNcl palette(mBackgrounds[pack].vfunc_38(index));
                s32 size = palette.GetSize();
                MenuManager::GetInstance()->GetSubBgPalette()->Allocate(&mSubPalette, size);
                MI_CpuCopyFast(palette.GetColors(), mSubPalette.GetAddress(), size);
                cNcg chars(mBackgrounds[pack].vfunc_34(index));
                size = chars.GetSize();
                MenuManager::GetInstance()->GetSubBg()->AllocateChars(&mSubChars, 8, size);
                MI_CpuCopyFast(chars.GetTiles(), mSubChars.GetAddress(), size);
                cNsc screen(mBackgrounds[pack].vfunc_30(index));
                mMainChars.GetTileOffset(3);
            // The screen uses the main palette index even though the tiles are on the sub engine.
                CopyBgScreen(screen, mSubBg3, mSubChars, mMainPalette, 3, false);
                FadeManager::GetInstance()->FadeIn(true, true, 20);
            } else {
                FadeManager::GetInstance()->FadeIn(true, false, 20);
            }
            ++mState;
            break;
        }
        case 1:
            if (!FadeManager::GetInstance()->mFading) {
                mTimeLeft = mViewSeconds;
                ++mState;
            }
            break;
        case 2:
            mTimeLeft -= FX32_ONE / 60;
            if (mTimeLeft <= 0) {
                if (mPage < mPageCount - 1) {
                    if (mPagesLeft <= 1) {
                        FadeManager::GetInstance()->FadeOut(true, true, 1, 20);
                    } else {
                        FadeManager::GetInstance()->FadeOut(true, false, 1, 20);
                    }
                } else {
                    data_020ddbd8->StopBgm(110);
                    FadeManager::GetInstance()->FadeOut(true, true, 1, 120);
                }
                ++mState;
            }
            break;
        case 3:
            if (!FadeManager::GetInstance()->mFading) {
                if (--mPagesLeft <= 0) {
                    ++mVisual;
                    mPagesLeft = mVisualPages[mVisual];
                }
                ++mPage;
                if (mPage < mPageCount) {
                    mState = 0;
                } else {
                    data_020ddb30->mMapType       = 5;
                    data_020ddb30->mMapNo         = 0;
                    data_020ddb30->mPosNo         = 0;
                    cTaskID::GetInstance()->mNext = 2;
                    mUnk_08                       = 0;
                    mState                        = 256;
                }
            }
            break;
    }
}

void cCredit::vfunc_18() {
    MI_CpuClearFast(mText, sizeof(mText));
    if (mHandle) {
        mMessage.Format(mHandle);
        this->DrawMessage(mText, 32, &mMessage, mHandleX + mOffsetX, mHandleY + mOffsetY, 3, 0);
    }
    for (s32 i = 0; i < 5; ++i) {
        if (mMembers[i]) {
            mMessage.Format(mMembers[i]);
            this->DrawMessage(mText, 32, &mMessage, mMemberX + mOffsetX, mMemberY + i * mMemberHeight + mOffsetY, mColors[i],
                              0);
        }
    }
    if (mPage == mPageCount) {
        DrawMainAnimation(mAnimation, 128, 96, mObjChars, mObjPalette, 1);
    }
}

void cCredit::WaitVBlank(s32 count) {
    NNS_G2dUpdateCellTransferStateManager();
    cTaskManager::GetInstance()->SwapBuffersAndWaitVBlank();
    NNS_GfdDoVramTransfer();
    GX_BeginLoadTex();
    GX_BeginLoadTexPltt();
    data_020ddb08->UploadTextures(0);
    GX_EndLoadTex();
    GX_EndLoadTexPltt();
    MI_CpuCopyFast(MenuManager::GetInstance()->GetMainOam()->mObjects, (void *) HW_OAM, HW_OAM_SIZE);
    MI_CpuCopyFast(MenuManager::GetInstance()->GetSubOam()->mObjects, (void *) HW_DB_OAM, HW_DB_OAM_SIZE);
    MI_CpuCopyFast(mText, mTextChars.GetAddress(), sizeof(mText));
    MenuManager::GetInstance()->GetMainOam()->Clear();
    MenuManager::GetInstance()->GetSubOam()->Clear();
}

void cCredit::DrawMessage(void *tiles, u16 stride, cMessage *message, u16 x, u16 y, u8 color, s32 font) {
    s32 i;
    Font *face = &CFontManager::GetInstance()->mFonts[font];
    u16 start  = x;
    message->SetPosition(0);
    for (i = 0; i < message->mLength; ++i) {
        u16 c = message->GetChar(true);
        if (c == 0) {
            return;
        }
        if (c == '\n' || x >= 256) {
            x = start;
            y += message->mLineSpacing + 12;
            if (y >= 192) {
                return;
            }
            if (c == '\n') {
                continue;
            }
        }
        x += face->DrawChar(tiles, stride, c, x, y, color);
    }
}
