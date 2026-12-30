#include "Graphics/FadeManager.hpp"
#include "Menu/GuildMenu.hpp"
#include "Menu/MenuSizes.hpp"

#include <stdio.h>

static GuildButton sButtons[] = {{24, 48, 112, 16}, {24, 64, 112, 16},  {24, 80, 112, 16},
                                 {24, 96, 112, 16}, {24, 112, 112, 16}, {24, 128, 112, 16},
                                 {16, 152, 48, 18}, {64, 144, 48, 24},  {144, 144, 48, 24}};
static GuildCell sCells[]     = {{13, 16, 152}, {17, 64, 144}, {17, 144, 144}};

class cMainGuildKafraSelect : public cFieldMenuMode {
public:
    /* 0020 */ cNtrBgScrVrmBlk mBg0;
    /* 004C */ cNtrBgScrVrmBlk mBg1;
    /* 0078 */ cNtrBgScrVrmBlk mBg2;
    /* 00A4 */ cNtrBgScrVrmBlk mBg3;
    /* 00D0 */ cNtrBgChrVrmBlk mBgChars;
    /* 00F4 */ cNtrBgChrVrmBlk mBg2Chars;
    /* 0118 */ cNtrPltRamBlk mBgPalette;
    /* 0138 */ cNtrBgChrVrmBlk mKafraChars;
    /* 015C */ cNtrPltRamBlk mKafraPalette;
    /* 017C */ cNtrPltRamMngr mExtPalettes;
    /* 01A8 */ cNtrObjChrVrmBlk mObjChars;
    /* 01CC */ cNtrPltRamBlk mObjPalette;
    /* 01EC */ MenuCells mCells;
    /* 0204 */ MenuAnimations mAnimations;
    /* 021C */ cMessage mMessage;
    /* 0244 */ cBuffer mMessageBuffer;
    /* 0250 */ u8 mUnk_250;
    /* 0254 */ cNtrPltRamBlk mTextPalette;
    /* 0274 */ cNtrBgChrVrmBlk mTextChars;
    /* 0298 */ u8 mText[32 * 24 * 32];
    /* 6298 */ u8 mKafra;
    /* 6299 */ u8 mPressed;
    /* 629A */ u8 mConfirm;
    /* 629B */ u8 mSlideState;
    /* 629C */ s32 mScroll;
    /* 62A0 */ u8 mPaletteFrame;
    /* 62A1 */ u8 mCurrentPalette;
    /* 62A2 */ u16 mFrameTimer;
    /* 62A4 */ u16 *mPaletteAddress;
    /* 62A8 */ MenuPalette mPalette;
    /* 62C0 */

    cMainGuildKafraSelect();
    virtual ~cMainGuildKafraSelect();
    virtual void Init();
    virtual void AllocateScreens();
    virtual void LoadGraphics();
    virtual void FreeGraphics();
    virtual void Release();
    virtual void VBlank(s32 arg);
    virtual s32 Update(fx32 step);
    virtual s32 Draw();

    virtual u8 HandleTouch(MenuTouch *touch, u8 result);
    void InitGraphics();
    void DrawText();
    void DrawButtons();
    void LoadPalette(cNtrPltRamBlk *block, const char *path);
    void ClearText();
    void SetPaletteFrame(u8 frame);
    void FadeOut();
    void LoadSelectionScreen();
    void LoadConfirmScreen();
    void LoadKafra();
    void Finish();
    bool Hit(MenuTouch touch, GuildButton button);
};
CHECK_MENU_SIZE(cMainGuildKafraSelect);

cMainGuildKafraSelect::cMainGuildKafraSelect() :
    mExtPalettes(true),
    mMessage(40 * gGameData->GetTextCapacityMultiplier()),
    mMessageBuffer(0),
    mKafra(0),
    mPressed(0),
    mConfirm(0),
    mSlideState(4),
    mScroll(-128),
    mPaletteFrame(0),
    mFrameTimer(0) {
    mMenuId                                     = 29;
    mNextMenuId                                 = 29;
    mState                                      = 0;
    MenuManager::GetInstance()->mShowCharacters = false;
    mKafra                                      = cGuildManager::GetInstance()->GetKafra();
}

cMainGuildKafraSelect::~cMainGuildKafraSelect() {
    this->Release();
}

void cMainGuildKafraSelect::Init() {
    if (mState != 0) {
        return;
    }
    this->InitGraphics();
    this->AllocateScreens();
    this->LoadGraphics();
    mPressed = 9;
    mState   = 6;
}

void cMainGuildKafraSelect::InitGraphics() {
    mExtPalettes.Init(2);
    GX_SetGraphicsMode(GX_DISPMODE_GRAPHICS, GX_BGMODE_0, GX_BG0_AS_2D);
    MenuManager::GetInstance()->GetMainBg()->Init(GX_VRAM_BG_128_D, GX_BGMODE_0, false);
    GX_SetVisibleWnd(GX_WNDMASK_NONE);
    GX_SetVisiblePlane(GX_PLANEMASK_BG0 | GX_PLANEMASK_BG1 | GX_PLANEMASK_BG2 | GX_PLANEMASK_BG3 | GX_PLANEMASK_OBJ);
    GX_SetOBJVRamModeChar(GX_OBJVRAMMODE_CHAR_1D_32K);
    G2_SetBG0Priority(1);
    G2_BG0Mosaic(FALSE);
    G2_SetBG0Control(GX_BG_SCRSIZE_TEXT_512x256, GX_BG_COLORMODE_256, GX_BG_SCRBASE_0x0000, GX_BG_CHARBASE_0x18000,
                     GX_BG_EXTPLTT_01);
    G2_SetBG0Offset(-128, 0);
    G2_SetBG1Priority(3);
    G2_BG1Mosaic(FALSE);
    G2_SetBG1Control(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0x1000, GX_BG_CHARBASE_0x14000,
                     GX_BG_EXTPLTT_23);
    G2_SetBG1Offset(0, 0);
    G2_SetBG2Priority(2);
    G2_BG2Mosaic(FALSE);
    G2_SetBG2ControlText(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0x1800, GX_BG_CHARBASE_0x10000);
    G2_SetBG3Priority(0);
    G2_BG3Mosaic(FALSE);
    G2_SetBG3ControlText(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0x2000, GX_BG_CHARBASE_0x04000);
    G2_BlendNone();
    G2_SetBlendAlpha(0, GX_PLANEMASK_BG0 | GX_PLANEMASK_BG1 | GX_PLANEMASK_BG2 | GX_PLANEMASK_BG3, 13, 4);
}

void cMainGuildKafraSelect::AllocateScreens() {
    MenuManager::GetInstance()->GetMainBg()->AllocateScreen(&mBg0, 0, 0, 24, 0, 1, 6, 0);
    MenuManager::GetInstance()->GetMainBg()->AllocateScreen(&mBg1, 1, 0, 24, 0, 0, 5, 2);
    MenuManager::GetInstance()->GetMainBg()->AllocateScreen(&mBg2, 2, 0, 24, 0, 0, 4, 3);
    MenuManager::GetInstance()->GetMainBg()->AllocateScreen(&mBg3, 3, 0, 24, 0, 0, 1, 4);
    MI_CpuClearFast(mText, sizeof(mText));
}

void cMainGuildKafraSelect::LoadGraphics() {
    MI_CpuClear8((void *) HW_BG_PLTT, HW_BG_PLTT_SIZE);
    MenuManager::GetInstance()->GetMainBg()->AllocateTiles(&mTextChars, 8, 32 * 24);
    cFile::ChangeDir(gGameData->Get2DPath("/down_menu/cell"));
    {
        MenuCharacters file;
        file.Load("sis1505_icon.NCGR");
        LoadObjChars(MenuManager::GetInstance()->GetMainObj(), &mObjChars, &file);
    }
    {
        MenuPalette file;
        file.Load("sis1505_icon.NCLR");
        LoadObjPalette(MenuManager::GetInstance()->GetMainObjPalette(), &mObjPalette, &file);
        mPalette.Load("sis1505_anim.NCLR");
        mPaletteAddress = (u16 *) HW_OBJ_PLTT;
        mPaletteAddress += (mObjPalette.mFirstPalette + 1) * 16;
        mCurrentPalette = 8;
    }
    mCells.Load("sis1505_icon.NCER");
    mAnimations.Load("sis1505_icon.NANR");
    cFile::ChangeDir(gGameData->Get2DPath("/down_menu/bg"));
    cBuffer buffer(0);
    char path[64] = {0};
    {
        buffer.Load("sis1801_gime_bg_ncl.bin");
        cNcl file(buffer.mData);
        CopyMainBgPalette(mBgPalette, file);
    }
    {
        buffer.Load("sis1506_menu_bg_ncg.bin");
        cNcg file(buffer.mData);
        CopyMainBgChars(mBgChars, file, 4);
    }
    {
        buffer.Load("sis1506_menu_bg2_ncg.bin");
        cNcg file(buffer.mData);
        CopyMainBgChars(mBg2Chars, file, 2);
    }
    {
        buffer.Load("sis1506_menu_bg2_nsc.bin");
        cNsc file(buffer.mData);
        CopyBgScreen(file, mBg1, mBg2Chars, mBgPalette, 1, false);
    }
    this->LoadSelectionScreen();
    mExtPalettes.AllocatePalettes(&mKafraPalette, 1);
    MenuManager::GetInstance()->GetMainBg()->AllocateTiles(&mKafraChars, 1, 192);
    this->LoadKafra();
    buffer.Free();
    this->LoadPalette(&mTextPalette, gGameData->GetLocalizedPath("font.NCLR", 0));
    if (!mMessageBuffer.mData) {
        mMessageBuffer.LoadFile(gGameData->GetLocalizedPath("msg_kafra.msg", 0));
        mMessage.SetData(mMessageBuffer.mData);
        mMessage.SetMessage(0);
        mUnk_250 = 0;
        this->ResetText();
        mMessage.mLineSpacing = 4;
    }
    InitTextMap(mBg3, mTextChars, mTextPalette, 3);
}

void cMainGuildKafraSelect::FreeGraphics() {
    if (!mObjChars.IsAllocated()) {
        return;
    }
    this->ClearText();
    MI_CpuCopyFast(mText, mTextChars.GetAddress(), sizeof(mText));
    MenuManager::GetInstance()->GetMainOam()->Clear();
    MI_CpuCopyFast(MenuManager::GetInstance()->GetMainOam()->mObjects, (void *) HW_OAM, HW_OAM_SIZE);
    mMessageBuffer.Free();
    mCells.Free();
    mAnimations.Free();
    MenuManager::GetInstance()->GetMainObj()->FreeChars(&mObjChars);
    MenuManager::GetInstance()->GetMainObjPalette()->FreePalette(&mObjPalette);
    MenuManager::GetInstance()->GetMainBg()->FreeChars(&mKafraChars);
    MenuManager::GetInstance()->GetMainBg()->FreeChars(&mBgChars);
    MenuManager::GetInstance()->GetMainBg()->FreeChars(&mBg2Chars);
    MenuManager::GetInstance()->GetMainBgPalette()->FreePalette(&mKafraPalette);
    MenuManager::GetInstance()->GetMainBgPalette()->FreePalette(&mBgPalette);
    MenuManager::GetInstance()->GetMainBg()->FreeScreen(&mBg0);
    MenuManager::GetInstance()->GetMainBg()->FreeScreen(&mBg1);
    MenuManager::GetInstance()->GetMainBg()->FreeScreen(&mBg2);
    MenuManager::GetInstance()->GetMainBg()->FreeScreen(&mBg3);
    mPalette.Free();
    GX_SetGraphicsMode(GX_DISPMODE_GRAPHICS, GX_BGMODE_0, GX_BG0_AS_2D);
    G2_SetBG0Offset(0, 0);
}

void cMainGuildKafraSelect::Release() {
    this->FreeGraphics();
}

void cMainGuildKafraSelect::VBlank(s32 arg) {
    if (mState == 5 || mState == 6) {
        MI_CpuCopyFast(MenuManager::GetInstance()->GetMainOam()->mObjects, (void *) HW_OAM, HW_OAM_SIZE);
        MI_CpuCopyFast(mText, mTextChars.GetAddress(), sizeof(mText));
        MenuManager::GetInstance()->GetMainOam()->Clear();
    }
}

u8 cMainGuildKafraSelect::HandleTouch(MenuTouch *touch, u8 result) {
    if (mSlideState != 4) {
        return result;
    }
    u32 button = 9;
    if (mConfirm == 0) {
        for (u32 i = 0; i <= 6; ++i) {
            if (this->Hit(*touch, sButtons[i])) {
                button = i;
                break;
            }
        }
    } else if (mConfirm == 1) {
        for (u32 i = 7; i <= 8; ++i) {
            if (this->Hit(*touch, sButtons[i])) {
                button = i;
                break;
            }
        }
    }
    if (button == 9) {
        if (mPressed != 9) {
            mPressed = 9;
        }
    } else {
        switch (button) {
            case 0:
            case 1:
            case 2:
            case 3:
            case 4:
            case 5:
                if (touch->flags == MenuTouch::Down) {
                    mPressed = button;
                } else if (touch->flags == MenuTouch::Released && mPressed == button) {
                    if (mKafra == button) {
                        mConfirm = 1;
                        this->FadeOut();
                        gSoundManager->PlaySound(0);
                    } else {
                        mSlideState                          = 2;
                        mKafra                               = button;
                        s32 kafra                            = mKafra;
                        cGuildManager::GetInstance()->mKafra = kafra;
                        gSoundManager->PlaySound(3);
                    }
                }
                break;
            case 6:
                if (touch->flags == MenuTouch::Down) {
                    mPressed = 6;
                } else if (touch->flags == MenuTouch::Released && mPressed == 6) {
                    mConfirm = 1;
                    this->FadeOut();
                    gSoundManager->PlaySound(0);
                }
                break;
            case 7:
                if (touch->flags == MenuTouch::Down) {
                    mPressed = 7;
                } else if (touch->flags == MenuTouch::Released && mPressed == 7) {
                    this->Finish();
                    gSoundManager->PlaySound(0);
                }
                break;
            case 8:
                if (touch->flags == MenuTouch::Down) {
                    mPressed = 8;
                } else if (touch->flags == MenuTouch::Released && mPressed == 8) {
                    mConfirm = 0;
                    this->FadeOut();
                    gSoundManager->PlaySound(1);
                }
                break;
        }
    }
    return result;
}

s32 cMainGuildKafraSelect::Update(fx32 step) {
    switch (mState) {
        case 0:
            this->Init();
            break;
        case 1:
        case 2:
        case 3:
        case 4:
        case 6:
            break;
        case 7:
            mState = 8;
            break;
        case 8:
            return 60;
        case 5:
            switch (mSlideState) {
                case 0: {
                    mScroll += 16;
                    G2_SetBG0Offset(mScroll, 0);
                    s32 offset = 0;
                    if (cGuildManager::GetInstance()->GetKafra() == 5) {
                        offset = 16;
                    }
                    if (mScroll >= offset - 128) {
                        mScroll     = offset - 128;
                        mSlideState = 4;
                    }
                    break;
                }
                case 2:
                    mScroll -= 16;
                    G2_SetBG0Offset(mScroll, 0);
                    if (mScroll <= -256) {
                        mScroll     = -256;
                        mSlideState = 0;
                        this->LoadKafra();
                    }
                    break;
            }
            break;
        case 10:
            switch (mConfirm) {
                case 0:
                    MenuManager::GetInstance()->mShowCharacters = false;
                    GX_SetGraphicsMode(GX_DISPMODE_GRAPHICS, GX_BGMODE_0, GX_BG0_AS_2D);
                    G2_SetBG0Offset(mScroll, 0);
                    this->LoadSelectionScreen();
                    MenuManager::GetInstance()->mShowCharacters = false;
                    break;
                case 1:
                    MenuManager::GetInstance()->mShowCharacters = true;
                    G2_SetBG0Offset(0, 0);
                    GX_SetGraphicsMode(GX_DISPMODE_GRAPHICS, GX_BGMODE_0, GX_BG0_AS_3D);
                    this->LoadConfirmScreen();
                    break;
            }
            FadeManager::GetInstance()->FadeIn(true, false, 2);
            mState                                  = 5;
            MenuManager::GetInstance()->mTransition = 5;
            break;
    }
    return 29;
}

s32 cMainGuildKafraSelect::Draw() {
    switch (mState) {
        case 8:
            return 1;
        case 4:
        case 5:
        case 6:
            this->ClearText();
            this->DrawText();
            this->DrawButtons();
            break;
    }
    return 0;
}

void cMainGuildKafraSelect::DrawText() {
    mMessage.SetMessage(12);
    this->DrawMessage(mText, 32, 1, &mMessage, false, 10, 2, 0, 0);
    if (!mConfirm) {
        mMessage.SetMessage(13);
        this->DrawMessage(mText, 32, 1, &mMessage, false, 22, 30, 0, 0);
        for (s32 i = 0; i < 6; ++i) {
            mMessage.SetMessage(i);
            this->DrawMessage(mText, 32, 0, &mMessage, false, 30, 51 + i * 16, 0, 0);
        }
        s32 spacing = 24;
        if (gGameData->mLanguage == 1) {
            spacing = 0;
        }
        MenuManager::GetInstance()->SetMenuMessage(136);
        s32 offset = mPressed == 6 ? 1 : 0;
        this->DrawMessage(mText, 32, 0, &MenuManager::GetInstance()->mMenuMessage, false, 22, 155 + offset, 0, spacing);
        mMessage.SetMessage(cGuildManager::GetInstance()->GetKafra() + 6);
        this->DrawMessage(mText, 32, 0, &mMessage, false, 10, 178, 0, 0);
    } else {
        mMessage.SetMessage(cGuildManager::GetInstance()->GetKafra());
        this->DrawMessage(mText, 32, 1, &mMessage, false, 29, 42, 0, 0);
        mMessage.SetMessage(14);
        this->DrawMessage(mText, 32, 1, &mMessage, false, 26, 66, 0, 0);
        {
            s32 spacing = 24;
            // Both languages use the same inset. Keeping the two assignments preserves the variable.
            s32 x = 8;
            if (gGameData->mLanguage == 1) {
                spacing = 0;
                x       = 8;
            }
            MenuManager::GetInstance()->SetMenuMessage(134);
            s32 offset = mPressed == 7 ? 1 : 0;
            this->DrawMessage(mText, 32, 0, &MenuManager::GetInstance()->mMenuMessage, false, 70 + x, 150 + offset, 0,
                              spacing);
        }
        {
            s32 x = 0;
            if (gGameData->mLanguage == 1) {
                x = 12;
            }
            MenuManager::GetInstance()->SetMenuMessage(135);
            s32 offset = mPressed == 8 ? 1 : 0;
            this->DrawMessage(mText, 32, 0, &MenuManager::GetInstance()->mMenuMessage, false, 150 + x, 150 + offset, 0, 0);
        }
    }
}

void cMainGuildKafraSelect::DrawButtons() {
    if (!mConfirm) {
        if (++mFrameTimer >= 8) {
            mFrameTimer = 0;
            if (++mPaletteFrame >= 8) {
                mPaletteFrame = 0;
            }
        }
        this->SetPaletteFrame(mPaletteFrame);
        u8 y = 48 + mKafra * 16;
        DrawMainCell(&mCells, &mAnimations, 24, y, mObjChars, mObjPalette, 0x402, 109, 0);

        {
            s32 offset        = mPressed == 6 ? 1 : 0;
            u8 palette        = mObjPalette.mFirstPalette;
            u16 tile          = mObjChars.mTileOffset;
            MenuManager *menu = MenuManager::GetInstance();
            menu->GetMainOam()->DrawCell(&mCells, &mAnimations, sCells[0].x, sCells[0].y + offset, tile, palette, 2,
                                         sCells[0].sequence + offset, 0);
        }
    } else {

        {
            s32 offset        = mPressed == 7 ? 1 : 0;
            u8 palette        = mObjPalette.mFirstPalette;
            u16 tile          = mObjChars.mTileOffset;
            MenuManager *menu = MenuManager::GetInstance();
            menu->GetMainOam()->DrawCell(&mCells, &mAnimations, sCells[1].x, sCells[1].y + offset, tile, palette, 1,
                                         sCells[1].sequence + offset, 0);
        }

        {
            s32 offset        = mPressed == 8 ? 1 : 0;
            u8 palette        = mObjPalette.mFirstPalette;
            u16 tile          = mObjChars.mTileOffset;
            MenuManager *menu = MenuManager::GetInstance();
            menu->GetMainOam()->DrawCell(&mCells, &mAnimations, sCells[2].x, sCells[2].y + offset, tile, palette, 1,
                                         sCells[2].sequence + offset, 0);
        }
    }
}

void cMainGuildKafraSelect::LoadPalette(cNtrPltRamBlk *block, const char *path) {
    LoadMainPalette(block, path);
}

void cMainGuildKafraSelect::ClearText() {
    MI_CpuClearFast(mText, sizeof(mText));
}

void cMainGuildKafraSelect::SetPaletteFrame(u8 frame) {
    if (mCurrentPalette != frame) {
        mCurrentPalette = frame;
        MI_CpuCopy8((u8 *) mPalette.mData->pRawData + mCurrentPalette * 32, mPaletteAddress, 32);
    }
}

void cMainGuildKafraSelect::FadeOut() {
    mState                                  = 10;
    MenuManager::GetInstance()->mTransition = 10;
    FadeManager::GetInstance()->FadeOut(true, false, 0, 2);
}

void cMainGuildKafraSelect::LoadSelectionScreen() {
    cBuffer buffer(0);
    buffer.Load(gGameData->Get2DPath("/down_menu/bg/sis180b_kafr_bg1_nsc.bin"));
    cNsc file(buffer.mData);
    CopyBgScreen(file, mBg2, mBgChars, mBgPalette, 2, false);
    buffer.Free();
}

void cMainGuildKafraSelect::LoadConfirmScreen() {
    cBuffer buffer(0);
    buffer.Load(gGameData->Get2DPath("/down_menu/bg/sis150b_shih_bg1_nsc.bin"));
    cNsc file(buffer.mData);
    CopyBgScreen(file, mBg2, mBgChars, mBgPalette, 2, false);
    buffer.Free();
}

void cMainGuildKafraSelect::LoadKafra() {
    cBuffer buffer(0);
    char path[64] = {0};
    if (mKafraPalette.IsAllocated()) {
        MI_CpuClearFast(mKafraPalette.GetAddress(), mKafraPalette.GetSize());
    }
    if (mKafraChars.IsAllocated()) {
        // The game uses the palette size here too.
        MI_CpuClearFast(mKafraChars.GetAddress(), mKafraPalette.GetSize());
    }
    if (mBg0.IsAllocated()) {
        MI_CpuClearFast(mBg0.GetAddress(), mBg0.GetSize());
    }
    {
        s32 kafra            = cGuildManager::GetInstance()->GetKafra();
        cGuildManager *guild = cGuildManager::GetInstance();
        sprintf(path, gGameData->Get2DPath("/kafra/sis188%d_kaf_0%d_ncl.bin"), guild->GetKafra(), kafra + 1);
        buffer.Load(path);
        cNcl file(buffer.mData);
        s32 size = file.GetSize();
        DC_FlushRange(file.GetColors(), size);
        GX_BeginLoadBGExtPltt();
        GX_LoadBGExtPltt(file.GetColors(), (u32) mKafraPalette.GetAddress(), size);
        GX_EndLoadBGExtPltt();
    }
    {
        s32 kafra            = cGuildManager::GetInstance()->GetKafra();
        cGuildManager *guild = cGuildManager::GetInstance();
        sprintf(path, gGameData->Get2DPath("/kafra/sis188%d_kaf_0%d_ncg.bin"), guild->GetKafra(), kafra + 1);
        buffer.Load(path);
        cNcg file(buffer.mData);
        s32 size = file.GetSize();
        MI_CpuCopyFast(file.GetTiles(), mKafraChars.GetAddress(), size);
    }
    {
        s32 kafra            = cGuildManager::GetInstance()->GetKafra();
        cGuildManager *guild = cGuildManager::GetInstance();
        sprintf(path, gGameData->Get2DPath("/kafra/sis188%d_kaf_0%d_nsc.bin"), guild->GetKafra(), kafra + 1);
        buffer.Load(path);
        u16 *map = (u16 *) mBg0.GetAddress();
        u16 tile = mKafraChars.GetTileOffset(0) | (mKafraPalette.mFirstPalette << 12);
        for (s32 i = 0; i < 64 * 32; ++i) {
            map[i] = tile;
        }
        cNsc file(buffer.mData);
        CopyBgScreen(file, mBg0, mKafraChars, mKafraPalette, 0, false);
    }
}

void cMainGuildKafraSelect::Finish() {
    mConfirm                                               = 2;
    MenuManager::GetInstance()->mTransition                = 7;
    MenuManager::GetInstance()->GetSubMenu()->mNextMenuId  = 5;
    MenuManager::GetInstance()->GetSubMenu()->mState       = 7;
    MenuManager::GetInstance()->GetMainMenu()->mNextMenuId = 10;
    MenuManager::GetInstance()->GetMainMenu()->mState      = 7;
    gFieldController->SetMode(FieldController::MODE_FIELD);
    gGameData->mMode = 7;
    MenuManager::GetInstance()->SetMode(0);
}

bool cMainGuildKafraSelect::Hit(MenuTouch touch, GuildButton button) {
    return HitGuildButton(touch, button);
}
