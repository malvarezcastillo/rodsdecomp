#include "Menu/GuildMenu.hpp"
#include "Menu/MenuSizes.hpp"

#include <stdio.h>

static GuildButton sButtons[] = {{152, 24, 24, 24},   {176, 24, 24, 24},   {200, 24, 24, 24}, {160, 68, 112, 24},
                                 {160, 100, 112, 24}, {160, 132, 112, 24}, {224, 176, 32, 16}};
static GuildCell sCells[]     = {{10, 152, 40}, {4, 160, 60}, {4, 160, 92}, {4, 160, 124}, {6, 224, 176}};
// Fake match: no code uses the first word. As a constant of its own, the linker drops it.
static const struct GuildTabs {
    /* 00 */ u32 unk_00;
    /* 04 */ u16 sequence[3];
    /* 0C */
} sTabs                   = {1, {10, 11, 12}};
static const s32 sModes[] = {14, 20, 33};

class cMainGuildMenu : public cFieldMenuMode {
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
    /* 6298 */ u8 mTab;
    /* 6299 */ u8 mPressed;
    /* 629C */

    cMainGuildMenu();
    virtual ~cMainGuildMenu();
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
    void OpenMemberList();
    void DrawText();
    void DrawButtons();
    void LoadPalette(cNtrPltRamBlk *block, const char *path);
    void ClearText();
    bool Hit(MenuTouch touch, GuildButton button);
};
CHECK_MENU_SIZE(cMainGuildMenu);

cMainGuildMenu::cMainGuildMenu() :
    mExtPalettes(true),
    mMessage(24 * gGameData->GetTextCapacityMultiplier()),
    mMessageBuffer(0) {
    mTab                                            = MenuManager::GetInstance()->GetGuildPage();
    mPressed                                        = 0;
    mMenuId                                         = 24;
    mNextMenuId                                     = 24;
    mState                                          = 0;
    MenuManager::GetInstance()->mShowCharacters     = false;
    MenuManager::GetInstance()->mCanSelectCharacter = false;
}

cMainGuildMenu::~cMainGuildMenu() {
    this->Release();
}

void cMainGuildMenu::Init() {
    if (mState != 0) {
        return;
    }
    this->InitGraphics();
    this->AllocateScreens();
    this->LoadGraphics();
    MenuManager::GetInstance()->ClearNotice();
    mPressed = 7;
    gCharacterManager->SaveUnit(0);
    gCharacterManager->SaveUnit(1);
    gCharacterManager->SaveUnit(2);
    cUnit *leader        = gGameData->GetUnit(0);
    cGuildManager *guild = cGuildManager::GetInstance();
    guild->GenerateRecruits(leader->mStats.mBaseLevel);
    mState = 6;
}

void cMainGuildMenu::InitGraphics() {
    mExtPalettes.Init(2);
    GX_SetGraphicsMode(GX_DISPMODE_GRAPHICS, GX_BGMODE_0, GX_BG0_AS_2D);
    MenuManager::GetInstance()->GetMainBg()->Init(GX_VRAM_BG_128_D, GX_BGMODE_0, false);
    GX_SetVisibleWnd(GX_WNDMASK_NONE);
    GX_SetVisiblePlane(GX_PLANEMASK_BG0 | GX_PLANEMASK_BG1 | GX_PLANEMASK_BG2 | GX_PLANEMASK_BG3 | GX_PLANEMASK_OBJ);
    GX_SetOBJVRamModeChar(GX_OBJVRAMMODE_CHAR_1D_32K);
    G2_SetBG0Priority(2);
    G2_BG0Mosaic(FALSE);
    G2_SetBG0Control(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_256, GX_BG_SCRBASE_0x0000, GX_BG_CHARBASE_0x18000,
                     GX_BG_EXTPLTT_01);
    G2_SetBG0Offset(0, 0);
    G2_SetBG1Priority(3);
    G2_BG1Mosaic(FALSE);
    G2_SetBG1Control(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0x0800, GX_BG_CHARBASE_0x14000,
                     GX_BG_EXTPLTT_23);
    G2_SetBG1Offset(0, 0);
    G2_SetBG2Priority(1);
    G2_BG2Mosaic(FALSE);
    G2_SetBG2ControlText(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0x1000, GX_BG_CHARBASE_0x10000);
    G2_SetBG3Priority(0);
    G2_BG3Mosaic(FALSE);
    G2_SetBG3ControlText(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0x1800, GX_BG_CHARBASE_0x00000);
    G2_BlendNone();
}

void cMainGuildMenu::AllocateScreens() {
    MenuManager::GetInstance()->GetMainBg()->AllocateScreen(&mBg0, 0, 0, 24, 0, 1, 6, 0);
    MenuManager::GetInstance()->GetMainBg()->AllocateScreen(&mBg1, 1, 0, 24, 0, 0, 5, 1);
    MenuManager::GetInstance()->GetMainBg()->AllocateScreen(&mBg2, 2, 0, 24, 0, 0, 4, 2);
    MenuManager::GetInstance()->GetMainBg()->AllocateScreen(&mBg3, 3, 0, 24, 0, 0, 0, 3);
    MI_CpuClearFast(mText, sizeof(mText));
}

void cMainGuildMenu::LoadGraphics() {
    MI_CpuClear8((void *) HW_BG_PLTT, HW_BG_PLTT_SIZE);
    MenuManager::GetInstance()->GetMainBg()->AllocateTiles(&mTextChars, 8, 32 * 24);
    cFile::ChangeDir(gGameData->Get2DPath("/down_menu/cell"));
    {
        MenuCharacters file;
        file.Load("sis1506_menu_ic.NCGR");
        LoadObjChars(MenuManager::GetInstance()->GetMainObj(), &mObjChars, &file);
    }
    {
        MenuPalette file;
        file.Load("sis1801_gime_ic.NCLR");
        LoadObjPalette(MenuManager::GetInstance()->GetMainObjPalette(), &mObjPalette, &file);
    }
    mCells.Load("sis1506_menu_ic.NCER");
    mAnimations.Load("sis1506_menu_ic.NANR");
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
    {
        buffer.Load("sis1801_gime_bg1_nsc.bin");
        cNsc file(buffer.mData);
        CopyBgScreen(file, mBg2, mBgChars, mBgPalette, 2, false);
    }
    {
        s32 kafra            = cGuildManager::GetInstance()->GetKafra();
        cGuildManager *guild = cGuildManager::GetInstance();
        sprintf(path, gGameData->Get2DPath("/kafra/sis188%d_kaf_0%d_ncl.bin"), guild->GetKafra(), kafra + 1);
        buffer.Load(path);
        cNcl file(buffer.mData);
        s32 size = file.GetSize();
        mExtPalettes.AllocatePalettes(&mKafraPalette, 1);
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
        CopyMainBgChars(mKafraChars, file, 1);
    }
    {
        s32 kafra            = cGuildManager::GetInstance()->GetKafra();
        cGuildManager *guild = cGuildManager::GetInstance();
        sprintf(path, gGameData->Get2DPath("/kafra/sis188%d_kaf_0%d_nsc.bin"), guild->GetKafra(), kafra + 1);
        buffer.Load(path);
        cNsc file(buffer.mData);
        CopyBgScreen(file, mBg0, mKafraChars, mKafraPalette, 0, false);
    }
    buffer.Free();
    this->LoadPalette(&mTextPalette, gGameData->GetLocalizedPath("font.NCLR", 0));
    if (!mMessageBuffer.mData) {
        mMessageBuffer.LoadFile(gGameData->GetLocalizedPath("sample_test.msg", 0));
        mMessage.SetData(mMessageBuffer.mData);
        mMessage.SetMessage(0);
        mUnk_250 = 0;
        this->ResetText();
        mMessage.mLineSpacing = 4;
    }
    InitTextMap(mBg3, mTextChars, mTextPalette, 3);
}

void cMainGuildMenu::FreeGraphics() {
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
}

void cMainGuildMenu::Release() {
    this->FreeGraphics();
}

void cMainGuildMenu::VBlank(s32 arg) {
    if (mState == 5 || mState == 6) {
        MI_CpuCopyFast(MenuManager::GetInstance()->GetMainOam()->mObjects, (void *) HW_OAM, HW_OAM_SIZE);
        MI_CpuCopyFast(mText, mTextChars.GetAddress(), sizeof(mText));
        MenuManager::GetInstance()->GetMainOam()->Clear();
    }
}

void cMainGuildMenu::OpenMemberList() {
    MenuManager::GetInstance()->mTransition = 8;
    cFieldMenuMode *main                    = MenuManager::GetInstance()->GetMainMenu();
    main->mNextMenuId                       = 23;
    main->mState                            = 7;
    s32 index                               = mPressed - 3;
    MenuManager *menu                       = MenuManager::GetInstance();
    menu->SetMode(sModes[index]);
}

u8 cMainGuildMenu::HandleTouch(MenuTouch *touch, u8 result) {
    u32 button = 7;
    for (u32 i = 0; i < 7; ++i) {
        if (this->Hit(*touch, sButtons[i])) {
            button = i;
            break;
        }
    }
    if (button == 7) {
        if (mPressed != 7) {
            mPressed = 7;
        }
    } else {
        MenuManager *menu    = MenuManager::GetInstance();
        cFieldMenuMode *main = MenuManager::GetInstance()->GetMainMenu();
        cFieldMenuMode *sub  = MenuManager::GetInstance()->GetSubMenu();
        switch (button) {
            case 0:
            case 1:
            case 2:
                if (touch->flags == MenuTouch::Down && touch->flags != MenuTouch::Held) {
                    mPressed = button;
                } else if (touch->flags & MenuTouch::Held) {
                    if (mPressed != button) {
                        mPressed = 7;
                    }
                } else if (touch->flags == MenuTouch::Released && mPressed == button) {
                    if (mTab == mPressed) {
                        gSoundManager->PlaySound(2);
                    } else {
                        mTab = button;
                        MenuManager::GetInstance()->SetGuildPage(mTab);
                        MenuManager::GetInstance()->ClearNotice();
                        gSoundManager->PlaySound(0);
                    }
                }
                break;
            case 3:
                if (touch->flags == MenuTouch::Down) {
                    mPressed = 3;
                } else if (touch->flags == MenuTouch::Released && mPressed == 3) {
                    switch (mTab) {
                        case 0:
                            MenuManager::GetInstance()->mTransition = 8;
                            sub->mNextMenuId                        = 6;
                            sub->mState                             = 7;
                            main->mNextMenuId                       = 13;
                            main->mState                            = 7;
                            menu->SetMode(2);
                            break;
                        case 1:
                            this->OpenMemberList();
                            break;
                        case 2:
                            MenuManager::GetInstance()->mTransition = 8;
                            sub->mNextMenuId                        = 1;
                            sub->mState                             = 7;
                            main->mNextMenuId                       = 28;
                            main->mState                            = 7;
                            menu->SetMode(27);
                            break;
                    }
                    MenuManager::GetInstance()->ClearNotice();
                    gSoundManager->PlaySound(0);
                }
                break;
            case 4:
                if (touch->flags == MenuTouch::Down) {
                    if (mTab != 2) {
                        mPressed = 4;
                    }
                } else if (touch->flags == MenuTouch::Released && mPressed == 4) {
                    switch (mTab) {
                        case 0:
                            MenuManager::GetInstance()->mTransition = 8;
                            sub->mNextMenuId                        = 6;
                            sub->mState                             = 7;
                            main->mNextMenuId                       = 13;
                            main->mState                            = 7;
                            menu->SetMode(4);
                            MenuManager::GetInstance()->ClearNotice();
                            gSoundManager->PlaySound(0);
                            break;
                        case 1:
                            this->OpenMemberList();
                            MenuManager::GetInstance()->ClearNotice();
                            gSoundManager->PlaySound(0);
                            break;
                        case 2:
                            break;
                    }
                }
                break;
            case 5:
                if (touch->flags == MenuTouch::Down) {
                    if (mTab != 2) {
                        mPressed = 5;
                    }
                } else if (touch->flags == MenuTouch::Released && mPressed == 5) {
                    switch (mTab) {
                        case 0:
                            MenuManager::GetInstance()->mTransition = 8;
                            sub->mNextMenuId                        = 6;
                            sub->mState                             = 7;
                            main->mNextMenuId                       = 30;
                            main->mState                            = 7;
                            menu->SetMode(6);
                            MenuManager::GetInstance()->ClearNotice();
                            gSoundManager->PlaySound(0);
                            break;
                        case 1:
                            if (gGameData->GetRecruitCount()) {
                                this->OpenMemberList();
                                MenuManager::GetInstance()->ClearNotice();
                                gSoundManager->PlaySound(0);
                            } else {
                                MenuManager::GetInstance()->mNoticeTime = 120;
                                gSoundManager->PlaySound(2);
                                mPressed = 7;
                            }
                            break;
                        case 2:
                            break;
                    }
                }
                break;
            case 6:
                if (touch->flags == MenuTouch::Down) {
                    mPressed = 6;
                } else if (touch->flags == MenuTouch::Released && mPressed == 6) {
                    MenuManager::GetInstance()->mTransition = 7;
                    main->mNextMenuId                       = 10;
                    main->mState                            = 7;
                    gFieldController->SetMode(FieldController::MODE_FIELD);
                    gGameData->mMode = 7;
                    menu->SetMode(0);
                    menu->mCharacterSource = 0;
                    MenuManager::GetInstance()->ClearNotice();
                    gSoundManager->PlaySound(1);
                }
                break;
        }
    }
    return result;
}

s32 cMainGuildMenu::Update(fx32 step) {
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
            MenuManager::GetInstance()->TickMessage();
            break;
    }
    return 24;
}

s32 cMainGuildMenu::Draw() {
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

void cMainGuildMenu::DrawText() {
    MenuManager::GetInstance()->SetMenuMessage(65);
    this->DrawMessage(mText, 32, 1, &MenuManager::GetInstance()->mMenuMessage, false, 10, 2, 0, 0);
    switch (mTab) {
        case 0: {
            {
                MenuManager::GetInstance()->SetMenuMessage(100);
                s32 y = mPressed == 3 ? 1 : 0;
                this->DrawMessage(mText, 32, 0, &MenuManager::GetInstance()->mMenuMessage, false, 168, 70 + y, 256, 192, 0, 0);
            }
            {
                MenuManager::GetInstance()->SetMenuMessage(101);
                s32 y = mPressed == 4 ? 1 : 0;
                this->DrawMessage(mText, 32, 0, &MenuManager::GetInstance()->mMenuMessage, false, 168, 102 + y, 256, 192, 0,
                                  0);
            }
            {
                MenuManager::GetInstance()->SetMenuMessage(333);
                s32 y = mPressed == 5 ? 1 : 0;
                this->DrawMessage(mText, 32, 0, &MenuManager::GetInstance()->mMenuMessage, false, 168, 134 + y, 256, 192, 0,
                                  0);
            }
            MenuManager::GetInstance()->SetMenuMessage(439);
            this->DrawMessage(mText, 32, 0, &MenuManager::GetInstance()->mMenuMessage, false, 10, 178, 0, 0);
            break;
        }
        case 1: {
            {
                MenuManager::GetInstance()->SetMenuMessage(414);
                s32 y = mPressed == 3 ? 1 : 0;
                this->DrawMessage(mText, 32, 0, &MenuManager::GetInstance()->mMenuMessage, false, 168, 70 + y, 256, 192, 0, 0);
            }
            {
                MenuManager::GetInstance()->SetMenuMessage(415);
                s32 y = mPressed == 4 ? 1 : 0;
                this->DrawMessage(mText, 32, 0, &MenuManager::GetInstance()->mMenuMessage, false, 168, 102 + y, 256, 192, 0,
                                  0);
            }
            {
                MenuManager::GetInstance()->SetMenuMessage(416);
                s32 y = mPressed == 5 ? 1 : 0;
                this->DrawMessage(mText, 32, 0, &MenuManager::GetInstance()->mMenuMessage, false, 168, 134 + y, 256, 192, 0,
                                  0);
            }
            if (MenuManager::GetInstance()->mNoticeTime > 0) {
                MenuManager::GetInstance()->SetMenuMessage(400);
                this->DrawMessage(mText, 32, 12, &MenuManager::GetInstance()->mMenuMessage, false, 10, 178, 0, 0);
            } else {
                MenuManager::GetInstance()->SetMenuMessage(440);
                this->DrawMessage(mText, 32, 0, &MenuManager::GetInstance()->mMenuMessage, false, 10, 178, 0, 0);
            }
            break;
        }
        case 2: {
            {
                MenuManager::GetInstance()->SetMenuMessage(96);
                s32 y = mPressed == 3 ? 1 : 0;
                this->DrawMessage(mText, 32, 0, &MenuManager::GetInstance()->mMenuMessage, false, 168, 70 + y, 256, 192, 0, 0);
            }
            MenuManager::GetInstance()->SetMenuMessage(441);
            this->DrawMessage(mText, 32, 0, &MenuManager::GetInstance()->mMenuMessage, false, 10, 178, 0, 0);
            break;
        }
    }
}

void cMainGuildMenu::DrawButtons() {
    for (s32 i = 0; i < 3; ++i) {
        s32 offset        = mPressed == i + 3 ? 1 : 0;
        u8 palette        = mObjPalette.mFirstPalette;
        u16 tile          = mObjChars.mTileOffset;
        MenuManager *menu = MenuManager::GetInstance();
        menu->GetMainOam()->DrawCell(&mCells, &mAnimations, sCells[i + 1].x, sCells[i + 1].y + (s16) offset, tile, palette, 1,
                                     sCells[i + 1].sequence + (s16) offset, 0);
        if (mTab == 2) {
            break;
        }
    }
    {
        u8 palette        = mObjPalette.mFirstPalette;
        u16 tile          = mObjChars.mTileOffset;
        MenuManager *menu = MenuManager::GetInstance();
        menu->GetMainOam()->DrawCell(&mCells, &mAnimations, sCells[0].x, sCells[0].y, tile, palette, 1, sTabs.sequence[mTab],
                                     0);
    }
    {
        s32 offset        = mPressed == 6 ? 1 : 0;
        u8 palette        = mObjPalette.mFirstPalette;
        u16 tile          = mObjChars.mTileOffset;
        MenuManager *menu = MenuManager::GetInstance();
        menu->GetMainOam()->DrawCell(&mCells, &mAnimations, sCells[4].x, sCells[4].y + offset, tile, palette, 1,
                                     sCells[4].sequence + offset, 0);
    }
}

void cMainGuildMenu::LoadPalette(cNtrPltRamBlk *block, const char *path) {
    LoadMainPalette(block, path);
}

void cMainGuildMenu::ClearText() {
    MI_CpuClearFast(mText, sizeof(mText));
}

bool cMainGuildMenu::Hit(MenuTouch touch, GuildButton button) {
    return HitGuildButton(touch, button);
}
