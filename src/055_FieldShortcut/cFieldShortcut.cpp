#include "Menu/MenuGraphics.hpp"
#include "Menu/MenuSizes.hpp"
#include "Menu/cFieldMenuMode.hpp"
#include "Network/Network.hpp"

class cFieldShortcut : public cFieldMenuMode {
public:
    /* 0020 */ cFieldShortcut *mSelf;
    /* 0024 */ cNtrObjChrVrmBlk mObjChars;
    /* 0048 */ cNtrPltRamBlk mObjPalette;
    /* 0068 */ MenuCells mCells;
    /* 0080 */ MenuAnimations mAnimations;
    /* 0098 */ cNtrBgChrVrmBlk mBgChars;
    /* 00BC */ cNtrPltRamBlk mBgPalette;
    /* 00DC */ cNtrBgScrVrmBlk mBg0;
    /* 0108 */ cNtrBgScrVrmBlk mBg1;
    /* 0134 */ cNtrBgScrVrmBlk mBg2;
    /* 0160 */ cNtrBgScrVrmBlk mBg3;
    /* 018C */ cNtrBgChrVrmBlk mBlankTile;
    /* 01B0 */ cNtrBgChrVrmBlk mTextChars;
    /* 01D4 */ cNtrPltRamBlk mTextPalette;
    /* 01F4 */ u8 mText[32 * 24 * 32];
    /* 61F4 */

    cFieldShortcut();
    virtual ~cFieldShortcut();
    virtual void Init();
    virtual void AllocateScreens();
    virtual void LoadGraphics();
    virtual void FreeGraphics();
    virtual void Release();
    virtual void VBlank(s32 arg);
    virtual s32 Update(fx32 step);
    virtual s32 Draw();

    void InitGraphics();
    void LoadPalette(cNtrPltRamBlk *block, const char *path);
    void DrawSprites();
    void DrawText();
    void ClearText();
};
CHECK_MENU_SIZE(cFieldShortcut);

cFieldShortcut::cFieldShortcut() {
    mSelf       = this;
    mMenuId     = 2;
    mNextMenuId = 2;
    mState      = 0;
}

cFieldShortcut::~cFieldShortcut() {
    this->Release();
}

void cFieldShortcut::InitGraphics() {
    GXS_SetGraphicsMode(GX_BGMODE_0);
    GXS_SetVisibleWnd(GX_WNDMASK_NONE);
    GXS_SetVisiblePlane(GX_PLANEMASK_BG0 | GX_PLANEMASK_BG1 | GX_PLANEMASK_BG2 | GX_PLANEMASK_BG3 | GX_PLANEMASK_OBJ);
    GXS_SetOBJVRamModeChar(GX_OBJVRAMMODE_CHAR_1D_32K);
    G2S_SetBG0Priority(0);
    G2S_BG0Mosaic(FALSE);
    G2S_SetBG0Control(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0x0000, GX_BG_CHARBASE_0x10000,
                      GX_BG_EXTPLTT_01);
    G2S_SetBG1Priority(3);
    G2S_BG1Mosaic(FALSE);
    G2S_SetBG1Control(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0x1000, GX_BG_CHARBASE_0x04000,
                      GX_BG_EXTPLTT_23);
    G2S_SetBG2Priority(2);
    G2S_BG2Mosaic(FALSE);
    G2S_SetBG2ControlText(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0x2000, GX_BG_CHARBASE_0x04000);
    G2S_SetBG3Priority(1);
    G2S_BG3Mosaic(FALSE);
    G2S_SetBG3ControlText(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0x3000, GX_BG_CHARBASE_0x04000);
    G2S_BlendNone();
}

void cFieldShortcut::AllocateScreens() {
    MenuManager::GetInstance()->GetSubBg()->AllocateScreen(&mBg0, 0, 0, 24, 0, 0, 4, 0);
    MenuManager::GetInstance()->GetSubBg()->AllocateScreen(&mBg1, 1, 0, 24, 0, 0, 1, 2);
    MenuManager::GetInstance()->GetSubBg()->AllocateScreen(&mBg2, 2, 0, 24, 0, 0, 1, 4);
    MenuManager::GetInstance()->GetSubBg()->AllocateScreen(&mBg3, 3, 0, 24, 0, 0, 1, 6);
    MI_CpuClearFast(mText, sizeof(mText));
    mRedraw = true;
}

void cFieldShortcut::LoadGraphics() {
    MenuManager *menu = MenuManager::GetInstance();
    MI_CpuFill8((void *) HW_DB_BG_PLTT, 0, HW_DB_BG_PLTT_SIZE);
    menu->GetSubBg()->AllocateTiles(&mTextChars, 1, 32 * 24);
    {
        MenuCharacters file;
        file.Load(gGameData->Get2DPath("/up_menu/cell/sis1501_gauge.NCGR"));
        LoadObjChars(menu->GetSubObj(), &mObjChars, &file);
    }
    {
        MenuPalette file;
        file.Load(gGameData->Get2DPath("/up_menu/cell/sis1501_gauge.NCLR"));
        LoadObjPalette(menu->GetSubObjPalette(), &mObjPalette, &file);
    }
    mCells.Load(gGameData->Get2DPath("/up_menu/cell/sis1501_gauge.NCER"));
    mAnimations.Load(gGameData->Get2DPath("/up_menu/cell/sis1501_gauge.NANR"));
    cBuffer buffer(0);
    {
        buffer.Load(gGameData->Get2DPath("/up_menu/bg/sis1500_menu_bg_ncl.bin"));
        cNcl palette(buffer.mData);
        CopySubBgPalette(menu, mBgPalette, palette);
    }
    {
        buffer.Load(gGameData->Get2DPath("/up_menu/bg/sis1500_menu_bg_ncg.bin"));
        cNcg chars(buffer.mData);
        CopySubBgChars(menu, mBgChars, chars, 0xE);
    }
    {
        buffer.Load(gGameData->Get2DPath("/up_menu/bg/sis1500_menu_bg2_nsc.bin"));
        cNsc map(buffer.mData);
        CopyBgScreen(map, mBg1, mBgChars, mBgPalette, 1);
    }
    {
        buffer.Load(gGameData->Get2DPath("/up_menu/bg/sis1520_scso_bg1_nsc.bin"));
        cNsc map(buffer.mData);
        CopyBgScreen(map, mBg2, mBgChars, mBgPalette, 2);
    }
    {
        buffer.Load(gGameData->Get2DPath("/up_menu/bg/sis1520_scso_bg0_nsc.bin"));
        cNsc map(buffer.mData);
        CopyBgScreen(map, mBg3, mBgChars, mBgPalette, 3);
    }
    this->LoadPalette(&mTextPalette, gGameData->GetLocalizedPath("font.NCLR", 0));
    if (!mBlankTile.IsAllocated()) {
        menu->GetSubBg()->AllocateTiles(&mBlankTile, 1, 1);
    }
    InitTextTiles(mBg0, mBlankTile, mTextChars, mTextPalette);
}

void cFieldShortcut::Init() {
    if (mState != 0) {
        return;
    }
    this->InitGraphics();
    this->AllocateScreens();
    this->LoadGraphics();
    mState = 6;
}

s32 cFieldShortcut::Update(fx32 step) {
    return this->UpdateFieldMenu(2);
}

s32 cFieldShortcut::Draw() {
    switch (mState) {
        case 8:
            return 1;
        case 4:
        case 5:
        case 6:
            if (mRedraw) {
                this->ClearText();
                this->DrawText();
                this->DrawSprites();
                mRedraw = false;
            }
            break;
    }
    return 0;
}

void cFieldShortcut::LoadPalette(cNtrPltRamBlk *block, const char *path) {
    LoadSubPalette(block, path);
}

void cFieldShortcut::DrawSprites() {
    if (MenuManager::GetInstance()->mShowLinkLevel) {
        u8 sequence = 17;
        s32 level   = 0;
        if (gGameData->mMultiplayerMode == Multiplayer::MODE_WIFI) {
            sequence = 21;
        }
        if (Multiplayer::GetInstance() != NULL) {
            level = Multiplayer::GetInstance()->GetLinkLevel();
        }
        sequence += level;
        DrawSubCell(&mCells, &mAnimations, 240, 0, mObjChars, mObjPalette, 0, sequence, 0);
    }
    DrawSubCell(&mCells, &mAnimations, 65, 52, mObjChars, mObjPalette, 0, 70, 0);
    DrawSubCell(&mCells, &mAnimations, 175, 51, mObjChars, mObjPalette, 0, 71, 0);
    DrawSubCell(&mCells, &mAnimations, 73, 47, mObjChars, mObjPalette, 0, 72, 0);
}

void cFieldShortcut::DrawText() {
    MenuManager::GetInstance()->SetMenuMessage(34);
    this->DrawMessage(mText, 32, 1, &MenuManager::GetInstance()->mMenuMessage, false, 30, 82, 0, 0);
}

void cFieldShortcut::ClearText() {
    MI_CpuClearFast(mText, sizeof(mText));
}

void cFieldShortcut::VBlank(s32 arg) {
    if (mState == 5 || mState == 6) {
        MI_CpuCopyFast(MenuManager::GetInstance()->GetSubOam()->mObjects, (void *) HW_DB_OAM, HW_DB_OAM_SIZE);
        MI_CpuCopyFast(mText, mTextChars.GetAddress(), sizeof(mText));
    }
}

void cFieldShortcut::FreeGraphics() {
    if (!mObjChars.IsAllocated()) {
        return;
    }
    MI_CpuClearFast(mTextChars.GetAddress(), sizeof(mText));
    mCells.Free();
    mAnimations.Free();
    MenuManager::GetInstance()->GetSubOam()->Clear();
    MI_CpuCopyFast(MenuManager::GetInstance()->GetSubOam()->mObjects, (void *) HW_DB_OAM, HW_DB_OAM_SIZE);
    MenuManager::GetInstance()->GetSubObj()->FreeChars(&mObjChars);
    MenuManager::GetInstance()->GetSubObjPalette()->FreePalette(&mObjPalette);
    MenuManager::GetInstance()->GetSubBg()->FreeChars(&mBgChars);
    MenuManager::GetInstance()->GetSubBg()->FreeChars(&mBlankTile);
    MenuManager::GetInstance()->GetSubBg()->FreeChars(&mTextChars);
    MenuManager::GetInstance()->GetSubBgPalette()->FreePalette(&mBgPalette);
    MenuManager::GetInstance()->GetSubBgPalette()->FreePalette(&mTextPalette);
    MenuManager::GetInstance()->GetSubBg()->FreeScreen(&mBg0);
    MenuManager::GetInstance()->GetSubBg()->FreeScreen(&mBg1);
    MenuManager::GetInstance()->GetSubBg()->FreeScreen(&mBg2);
    MenuManager::GetInstance()->GetSubBg()->FreeScreen(&mBg3);
    GXS_SetVisiblePlane(GX_PLANEMASK_NONE);
}

void cFieldShortcut::Release() {
    if (mSelf != NULL) {
        this->FreeGraphics();
        mSelf = NULL;
    }
}
