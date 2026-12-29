#include "Character/cUnit.hpp"
#include "Guild/cGuildManager.hpp"
#include "Menu/MenuGraphics.hpp"
#include "Menu/cFieldMenuMode.hpp"

#include <stdio.h>

class cFieldGuild : public cFieldMenuMode {
public:
    /* 0020 */ cFieldGuild *mSelf;
    /* 0024 */ cNtrObjChrVrmBlk mObjChars;
    /* 0048 */ cNtrPltRamBlk mObjPalette;
    /* 0068 */ MenuCells mCells;
    /* 0080 */ MenuAnimations mAnimations;
    /* 0098 */ cNtrBgChrVrmBlk mBgChars;
    /* 00BC */ cNtrPltRamBlk mBgPalette;
    /* 00DC */ cNtrBgScrVrmBlk mBg0;
    /* 0108 */ cNtrBgScrVrmBlk mBg1;
    /* 0134 */ cNtrBgScrVrmBlk mBg2;
    /* 0160 */ cNtrBgChrVrmBlk mBlankTile;
    /* 0184 */ cNtrBgChrVrmBlk mTextChars;
    /* 01A8 */ cNtrPltRamBlk mTextPalette;
    /* 01C8 */ u8 mText[32 * 24 * 32];
    /* 61C8 */ cMessage mFameMessage;
    /* 61F0 */ cBuffer mFameBuffer;
    /* 61FC */

    cFieldGuild();
    virtual ~cFieldGuild();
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
    void func_ov057_0215b424();
    void DrawText();
    void ClearText();
};

cFieldGuild::cFieldGuild() :
    mFameMessage(24 * data_020ddb30->GetTextCapacityMultiplier()),
    mFameBuffer(0) {
    mSelf       = this;
    mMenuId     = 5;
    mNextMenuId = 5;
    mState      = 0;
}

cFieldGuild::~cFieldGuild() {
    this->Release();
}

void cFieldGuild::InitGraphics() {
    GXS_SetGraphicsMode(GX_BGMODE_0);
    GXS_SetVisibleWnd(GX_WNDMASK_NONE);
    GXS_SetVisiblePlane(GX_PLANEMASK_BG0 | GX_PLANEMASK_BG1 | GX_PLANEMASK_BG2 | GX_PLANEMASK_OBJ);
    GXS_SetOBJVRamModeChar(GX_OBJVRAMMODE_CHAR_1D_32K);
    G2S_SetBG0Priority(0);
    G2S_BG0Mosaic(FALSE);
    G2S_SetBG0Control(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0x0000, GX_BG_CHARBASE_0x00000,
                      GX_BG_EXTPLTT_01);
    G2S_SetBG1Priority(3);
    G2S_BG1Mosaic(FALSE);
    G2S_SetBG1Control(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0x0800, GX_BG_CHARBASE_0x00000,
                      GX_BG_EXTPLTT_23);
    G2S_SetBG2Priority(2);
    G2S_BG2Mosaic(FALSE);
    G2S_SetBG2ControlText(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0x1000, GX_BG_CHARBASE_0x00000);
    G2S_BlendNone();
}

void cFieldGuild::AllocateScreens() {
    MenuManager::GetInstance()->GetSubBg()->AllocateScreen(&mBg0, 0, 0, 24, 0, 0, 0, 0);
    MenuManager::GetInstance()->GetSubBg()->AllocateScreen(&mBg1, 1, 0, 24, 0, 0, 0, 1);
    MenuManager::GetInstance()->GetSubBg()->AllocateScreen(&mBg2, 2, 0, 24, 0, 0, 0, 2);
    MI_CpuClearFast(mText, sizeof(mText));
    mRedraw = true;
}

void cFieldGuild::LoadGraphics() {
    MI_CpuClear8((void *) HW_DB_BG_PLTT, HW_DB_BG_PLTT_SIZE);
    MenuManager::GetInstance()->GetSubOam()->Clear();
    MI_CpuCopyFast(MenuManager::GetInstance()->GetSubOam()->mObjects, (void *) HW_DB_OAM, HW_DB_OAM_SIZE);
    MenuManager::GetInstance()->GetSubBg()->AllocateTiles(&mTextChars, 1, 32 * 24);
    {
        MenuCharacters file;
        file.Load(data_020ddb30->Get2DPath("/up_menu/cell/sis1501_gauge.NCGR"));
        LoadObjChars(MenuManager::GetInstance()->GetSubObj(), &mObjChars, &file);
    }
    {
        MenuPalette file;
        file.Load(data_020ddb30->Get2DPath("/up_menu/cell/sis1501_gauge.NCLR"));
        LoadObjPalette(MenuManager::GetInstance()->GetSubObjPalette(), &mObjPalette, &file);
    }
    mCells.Load(data_020ddb30->Get2DPath("/up_menu/cell/sis1501_gauge.NCER"));
    mAnimations.Load(data_020ddb30->Get2DPath("/up_menu/cell/sis1501_gauge.NANR"));
    cBuffer buffer(0);
    if (MenuManager::GetInstance()->GetMainMenu()->mMenuId == 29) {
        {
            buffer.Load(data_020ddb30->Get2DPath("/up_menu/bg/sis1523_mejo_bg_ncl.bin"));
            cNcl file(buffer.mData);
            s32 size = file.GetSize();
            MenuManager::GetInstance()->GetSubBgPalette()->Allocate(&mBgPalette, size);
            MI_CpuCopyFast(file.GetColors(), mBgPalette.GetAddress(), size);
        }
        {
            buffer.Load(data_020ddb30->Get2DPath("/up_menu/bg/sis1960_text_bg_ncg.bin"));
            cNcg file(buffer.mData);
            s32 size = file.GetSize();
            MenuManager::GetInstance()->GetSubBg()->AllocateChars(&mBgChars, 2, size);
            MI_CpuCopyFast(file.GetTiles(), mBgChars.GetAddress(), size);
        }
        {
            buffer.Load(data_020ddb30->Get2DPath("/nameEntry/bg/sis15a0_name_bg2_nsc.bin"));
            cNsc file(buffer.mData);
            CopyBgScreen(file, mBg1, mBgChars, mBgPalette, 1);
        }
        GXS_SetVisiblePlane(GX_PLANEMASK_BG0 | GX_PLANEMASK_BG1);
    } else {
        {
            buffer.Load(data_020ddb30->Get2DPath("/up_menu/bg/sis1523_mejo_bg_ncl.bin"));
            cNcl file(buffer.mData);
            s32 size = file.GetSize();
            MenuManager::GetInstance()->GetSubBgPalette()->Allocate(&mBgPalette, size);
            MI_CpuCopyFast(file.GetColors(), mBgPalette.GetAddress(), size);
        }
        {
            buffer.Load(data_020ddb30->Get2DPath("/up_menu/bg/sis1523_mejo_bg_ncg.bin"));
            cNcg file(buffer.mData);
            s32 size = file.GetSize();
            MenuManager::GetInstance()->GetSubBg()->AllocateChars(&mBgChars, 6, size);
            MI_CpuCopyFast(file.GetTiles(), mBgChars.GetAddress(), size);
        }
        {
            buffer.Load(data_020ddb30->Get2DPath("/up_menu/bg/sis1523_mejo_bg2_nsc.bin"));
            cNsc file(buffer.mData);
            CopyBgScreen(file, mBg1, mBgChars, mBgPalette, 1);
        }
        {
            buffer.Load(data_020ddb30->Get2DPath("/up_menu/bg/sis1523_mejo_bg1_nsc.bin"));
            cNsc file(buffer.mData);
            CopyBgScreen(file, mBg2, mBgChars, mBgPalette, 2);
        }
    }
    this->LoadPalette(&mTextPalette, data_020ddb30->GetLocalizedPath("font.NCLR", 0));
    if (!mBlankTile.IsAllocated()) {
        MenuManager::GetInstance()->GetSubBg()->AllocateTiles(&mBlankTile, 1, 1);
    }
    InitTextTiles(mBg0, mBlankTile, mTextChars, mTextPalette);
    if (!mFameBuffer.mData) {
        mFameBuffer.LoadFile(data_020ddb30->GetLocalizedPath("msg_fame.msg", 0));
        mFameMessage.SetData(mFameBuffer.mData);
        mFameMessage.SetMessage(0);
        mFameMessage.mLineSpacing = 4;
    }
}

void cFieldGuild::Init() {
    if (mState != 0) {
        return;
    }
    this->InitGraphics();
    this->AllocateScreens();
    this->LoadGraphics();
    mState = 6;
}

s32 cFieldGuild::Update(fx32 step) {
    return this->UpdateFieldMenu(2);
}

s32 cFieldGuild::Draw() {
    switch (mState) {
        case 8:
            return 1;
        case 4:
        case 5:
        case 6:
            this->ClearText();
            this->DrawText();
            this->func_ov057_0215b424();
            break;
    }
    return 0;
}

void cFieldGuild::LoadPalette(cNtrPltRamBlk *block, const char *path) {
    LoadSubPalette(block, path);
}

void cFieldGuild::func_ov057_0215b424() {}

void cFieldGuild::DrawText() {
    if (MenuManager::GetInstance()->GetMainMenu()->mMenuId == 29) {
        MenuManager::GetInstance()->SetMenuMessage(61);
        this->DrawMessage(mText, 32, 0, &MenuManager::GetInstance()->mMenuMessage, false, 34, 64, 0, 0);
        MenuManager::GetInstance()->SetMenuMessage(62);
        this->DrawMessage(mText, 32, 0, &MenuManager::GetInstance()->mMenuMessage, false, 34, 88, 0, 0);
        MenuManager::GetInstance()->SetMenuMessage(63);
        this->DrawMessage(mText, 32, 0, &MenuManager::GetInstance()->mMenuMessage, false, 34, 112, 0, 0);
        return;
    }

    char text[64];
    s32 offset = 0;
    if (data_020ddb30->mLanguage == 1) {
        offset = 12;
    }
    MenuManager::GetInstance()->SetMenuMessage(435);
    this->DrawMessage(mText, 32, 1, &MenuManager::GetInstance()->mMenuMessage, false, offset + 17, 26, 0, 0);
    const char *guildName = cGuildManager::GetInstance()->mName;
    MenuManager *menu     = MenuManager::GetInstance();
    menu->mMenuMessage.Format(guildName);
    this->DrawMessage(mText, 32, 1, &MenuManager::GetInstance()->mMenuMessage, false, 76, 26, 0, 0);

    MenuManager::GetInstance()->SetMenuMessage(436);
    this->DrawMessage(mText, 32, 1, &MenuManager::GetInstance()->mMenuMessage, false, 24, 74, 0, 0);
    const char *leaderName = data_020ddb30->mUnits[0].mName;
    menu                   = MenuManager::GetInstance();
    menu->mMenuMessage.Format(leaderName);
    this->DrawMessage(mText, 32, 1, &MenuManager::GetInstance()->mMenuMessage, false, 136, 74, 0, 0);

    cGuildManager::GetInstance()->AddFame(0);
    MenuManager::GetInstance()->SetMenuMessage(437);
    this->DrawMessage(mText, 32, 1, &MenuManager::GetInstance()->mMenuMessage, false, 24, 98, 0, 0);
    s32 rank = cGuildManager::GetInstance()->mRank;
    if (cGuildManager::GetInstance()->mClearQuestCount >= 99) {
        rank = 17;
    }
    mFameMessage.SetMessage(rank);
    this->DrawMessage(mText, 32, 1, &mFameMessage, false, 136, 98, 0, 0);

    MenuManager::GetInstance()->SetMenuMessage(438);
    this->DrawMessage(mText, 32, 1, &MenuManager::GetInstance()->mMenuMessage, false, 24, 122, 0, 0);
    s32 count            = data_020ddb30->GetMainMemberCount();
    cGuildManager *guild = cGuildManager::GetInstance();
    s32 members          = data_020ddb30->GetRecruitCount();
    sprintf(text, "%d/%d", count + members, count + guild->GetMemberLimit(NULL));
    this->DrawString(mText, 32, 1, text, 136, 122, 0, 0);

    MenuManager::GetInstance()->SetMenuMessage(175);
    this->DrawMessage(mText, 32, 1, &MenuManager::GetInstance()->mMenuMessage, false, 24, 146, 0, 0);
    fx32 percent =
        FX_Div(FX_MulInline(FX32_CONST(cGuildManager::GetInstance()->mClearQuestCount), FX32_CONST(100)), FX32_CONST(99));
    sprintf(text, "%d%%", (percent + FX32_HALF) >> FX32_SHIFT);
    this->DrawString(mText, 32, 1, text, 136, 146, 0, 0);
}

void cFieldGuild::ClearText() {
    MI_CpuClearFast(mText, sizeof(mText));
}

void cFieldGuild::VBlank(s32 arg) {
    if (mState == 5 || mState == 6) {
        MenuManager::GetInstance()->GetSubOam()->EndFrame();
        MI_CpuCopyFast(MenuManager::GetInstance()->GetSubOam()->mObjects, (void *) HW_DB_OAM, HW_DB_OAM_SIZE);
        MI_CpuCopyFast(mText, mTextChars.GetAddress(), sizeof(mText));
    }
}

void cFieldGuild::FreeGraphics() {
    if (!mBgChars.IsAllocated()) {
        return;
    }
    this->ClearText();
    MI_CpuCopyFast(mText, mTextChars.GetAddress(), sizeof(mText));
    mFameBuffer.Free();
    MenuManager::GetInstance()->GetSubBg()->FreeChars(&mBgChars);
    MenuManager::GetInstance()->GetSubBg()->FreeChars(&mBlankTile);
    MenuManager::GetInstance()->GetSubBg()->FreeChars(&mTextChars);
    MenuManager::GetInstance()->GetSubBgPalette()->FreePalette(&mBgPalette);
    MenuManager::GetInstance()->GetSubBgPalette()->FreePalette(&mTextPalette);
    if (mBg0.IsAllocated()) {
        MenuManager::GetInstance()->GetSubBg()->FreeScreen(&mBg0);
    }
    if (mBg1.IsAllocated()) {
        MenuManager::GetInstance()->GetSubBg()->FreeScreen(&mBg1);
    }
    if (mBg2.IsAllocated()) {
        MenuManager::GetInstance()->GetSubBg()->FreeScreen(&mBg2);
    }
    GXS_SetVisiblePlane(GX_PLANEMASK_NONE);
}

void cFieldGuild::Release() {
    if (mSelf != NULL) {
        this->FreeGraphics();
        mSelf = NULL;
    }
}
