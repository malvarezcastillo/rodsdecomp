#include "Character/cChrParam.hpp"
#include "Graphics/cG2DCellAnim.hpp"
#include "Item/Inventory.hpp"
#include "Menu/GuildMenu.hpp"
#include "Menu/MenuFace.hpp"
#include "Menu/MenuSizes.hpp"
#include <stdio.h>
#include <string.h>

static MenuRect sButtons[] = {{224, 176, 255, 192}, {192, 152, 239, 167}, {16, 152, 63, 167},
                              {70, 152, 117, 167},  {228, 24, 252, 40},   {4, 24, 28, 40},
                              {24, 48, 231, 79},    {24, 80, 231, 111},   {24, 112, 231, 143}};

// Fake match: no code uses the first four words. As a constant of their own, the linker drops them.
static const struct GuildLayout {
    /* 00 */ s32 unk_00[4];
    /* 10 */ PaletteTiming timing;
    /* 18 */ u8 jobs[17];
    /* 2C */
} sLayout = {{2, 0, 151, 32}, {{11, 9, 9, 9, 35, 9, 9, 9}}, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16}};

class cMainGuild : public cFieldMenuMode {
    struct Face {
        /* 00 */ bool mLoaded;
        /* 01 */ bool mPending;
        /* 04 */ MenuCharacters mChars;
        /* 1C */ MenuPalette mPalette;
        /* 34 */ MenuCells mCells;
        /* 4C */ MenuAnimations mAnimations;
        /* 64 */ cNtrObjChrVrmBlk mObjChars;
        /* 88 */ cNtrPltRamBlk mObjPalette;
        /* A8 */

        Face();
        void Init();
        void Load(s32 mode, s32 index);
        void Upload();
        const CharacterAppearance &GetRecruitAppearance(s32 index) {
            cGuildManager *guild = cGuildManager::GetInstance();
            return guild->mRecruits[guild->mOrder[index]].mAppearance;
        }
        void Free();
    };

public:
    /* 0020 */ cNtrBgScrVrmBlk mBg0;
    /* 004C */ cNtrBgScrVrmBlk mBg1;
    /* 0078 */ cNtrBgScrVrmBlk mBg2;
    /* 00A4 */ cNtrBgScrVrmBlk mBg3;
    /* 00D0 */ u8 mText[32 * 24 * 32];
    /* 60D0 */ cNtrPltRamBlk mTextPalette;
    /* 60F0 */ cNtrBgChrVrmBlk mTextChars;
    /* 6114 */ cMessage mMessage;
    /* 613C */ cBuffer mMessageBuffer;
    /* 6148 */ u8 mUnk_6148;
    /* 614C */ cNtrObjChrVrmBlk mObjChars;
    /* 6170 */ cNtrPltRamBlk mObjPalette;
    /* 6190 */ MenuPalette mPalette;
    /* 61A8 */ u16 *mPaletteAddress;
    /* 61AC */ s32 mCurrentPalette;
    /* 61B0 */ MenuCells mCells;
    /* 61C8 */ MenuAnimations mAnimations;
    /* 61E0 */ cG2DCellAnim mNext;
    /* 624C */ cG2DCellAnim mPrevious;
    /* 62B8 */ cG2DCellAnim mCursor;
    /* 6324 */ cNtrBgChrVrmBlk mBgChars;
    /* 6348 */ cNtrBgChrVrmBlk mBg2Chars;
    /* 636C */ cNtrPltRamBlk mBgPalette;
    /* 638C */ s32 mCount;
    /* 6390 */ s32 mIds[16];
    /* 63D0 */ s32 mPageCount;
    /* 63D4 */ s32 mListPage;
    /* 63D8 */ s32 mRow;
    /* 63DC */ Face mFaces[3];
    /* 65D4 */ s32 mParty[3];
    /* 65E0 */ s32 mPaletteFrame;
    /* 65E4 */ s32 mFrameTimer;
    /* 65E8 */ bool mChangingPage;
    /* 65EC */

    cMainGuild();
    virtual ~cMainGuild();
    virtual void Init();
    virtual void AllocateScreens();
    virtual void LoadGraphics();
    virtual void FreeGraphics();
    virtual void Release();
    virtual void VBlank(s32 arg);
    virtual s32 Update(fx32 step);
    virtual s32 Draw();
    virtual void ResetButtons();
    virtual u8 HandleTouch(MenuTouch *touch, u8 result);
    virtual bool HitButton(MenuTouch *touch, u8 index);
    virtual bool CancelButton(MenuTouch *touch, u8 index);

    void BuildList();
    void UpdateSelection(bool clamp);
    void InitGraphics();
    void InitFaces();
    void LoadFaces(bool changing);
    void FreeFaces();
    void LoadPalette(cNtrPltRamBlk *block, const char *path);
    static void Swap(s32 &a, s32 &b);
    void DrawText();
    static bool InRange(s32 value, s32 min, s32 max);
    void DrawMembers();
    void DrawButtons();
    void SetPaletteFrame(s32 frame);
    void ClearText();
    u8 HandleBack(MenuTouch *touch, u8 result);
    void SaveSelection();
    void ShowDetails();
    u8 HandleDetails(MenuTouch *touch, u8 result);
    u8 HandleNext(MenuTouch *touch, u8 result);
    u8 HandlePrevious(MenuTouch *touch, u8 result);
    bool ToggleParty(bool check);
    bool Recruit(bool check);
    bool ChangeJob(bool check);
    bool Activate(bool check);
    u8 HandleAction(MenuTouch *touch, u8 result);
    u8 HandleDismiss(MenuTouch *touch, u8 result);
    u8 HandleRow(s32 row, MenuTouch *touch, u8 result);
    static bool InRange(u32 value, u32 min, u32 max);

    bool Pressed(MenuTouch *touch) const {
        if (touch->flags & MenuTouch::Held) {
            return false;
        }
        return (touch->flags & MenuTouch::Down) != 0;
    }
    bool CanDismiss(MenuManager *menu) {
        bool enabled = false;
        s32 id       = menu->GetCharacterSlot();
        if (InRange(id, 5, 15)) {
            cUnit *unit = gGameData->GetUnit(id);
            if ((unit->mFlags & 1) && !(unit->mFlags & 4)) {
                enabled = true;
            }
        }
        return enabled;
    }

    bool Hit(MenuTouch *touch, u8 index) const {
        bool hit;
        u32 y = touch->y;
        hit   = false;

        if (InRange((u32) touch->x, (u32) sButtons[index].left, (u32) sButtons[index].right) &&
            InRange(y, (u32) sButtons[index].top, (u32) sButtons[index].bottom)) {
            hit = true;
        }
        return hit;
    }
};
CHECK_MENU_SIZE(cMainGuild);

void cMainGuild::Face::Init() {
    MenuManager *menu = MenuManager::GetInstance();
    menu->GetMainObj()->AllocateTiles(&mObjChars, 16, 0);
    menu->GetMainObjPalette()->AllocatePalettes(&mObjPalette, 1);
    mLoaded  = false;
    mPending = false;
}

void cMainGuild::Face::Load(s32 mode, s32 index) {
    this->Free();
    mLoaded = true;
    char path[512];
    CharacterAppearance appearance = mode == 20 ? this->GetRecruitAppearance(index) : gGameData->GetUnit(index)->mAppearance;
    s32 gender                     = appearance.mHead / 23;
    char sex                       = gender == 0 ? 'm' : 'f';
    s32 face                       = appearance.mHead % 23;
    s32 id                         = 0x1600 + gender * 0x80 + face;

    sprintf(path, "sis%4x_%d_%c.NCGR", id, face + 1, sex);
    mChars.Load(path);
    u8 color = appearance.mPalette % 8 + gender * 8;
    strcpy(path, gFacePalettes[color]);
    mPalette.Load(path);
    sprintf(path, "sis%4x_%d_%c.NCER", id, face + 1, sex);
    mCells.Load(path);
    sprintf(path, "sis%4x_%d_%c.NANR", id, face + 1, sex);
    mAnimations.Load(path);
    mPending = true;
}

void cMainGuild::Face::Upload() {
    if (mPending) {
        mPending          = false;
        MenuManager *menu = MenuManager::GetInstance();
        LoadObjChars(menu->GetMainObj(), &mObjChars, &mChars);
        LoadObjPalette(menu->GetMainObjPalette(), &mObjPalette, &mPalette);
    }
}

void cMainGuild::Face::Free() {
    if (mObjChars.IsAllocated()) {
        MenuManager *menu = MenuManager::GetInstance();
        menu->GetMainObj()->FreeChars(&mObjChars);
        menu->GetMainObjPalette()->FreePalette(&mObjPalette);
    }
    if (mLoaded) {
        mChars.Free();
        mPalette.Free();
        mCells.Free();
        mAnimations.Free();
        mLoaded = false;
    }
    mPending = false;
}

cMainGuild::Face::Face() {
    mLoaded  = false;
    mPending = false;
}

cMainGuild::cMainGuild() :
    mMessage(24 * gGameData->GetTextCapacityMultiplier()),
    mMessageBuffer(0) {
    mUnk_04       = this;
    mChangingPage = false;
    mMenuId       = 23;
    mNextMenuId   = 23;
    mState        = 0;
    mCount        = 0;
    for (s32 i = 0; i < 16; ++i) {
        mIds[i] = -1;
    }
    mPageCount            = 1;
    mListPage             = 0;
    mRow                  = 0;
    mFrameTimer           = 0;
    mPaletteFrame         = 0;
    MenuManager *manager  = MenuManager::GetInstance();
    MenuManager *menu     = MenuManager::GetInstance();
    menu->mShowCharacters = false;
    if (manager->mCharacterSource == 0) {
        manager->mGuildCharacterSlot = menu->GetCharacterSlot();
        manager->mGuildListIndex     = 0;
    }
}

cMainGuild::~cMainGuild() {
    this->Release();
}

void cMainGuild::Init() {
    if (mState != 0) {
        return;
    }
    GameData *data = gGameData;
    if (MenuManager::GetInstance()->GetMode() != 20) {
        mParty[0] = data->mPartyIds[0];
        mParty[1] = data->mPartyIds[1];
        mParty[2] = data->mPartyIds[2];
    }
    MenuManager *menu = MenuManager::GetInstance();
    menu->ClearNotice();
    this->BuildList();
    this->InitGraphics();
    this->AllocateScreens();
    this->LoadGraphics();
    mState = 6;
    for (s32 i = 1; i <= 3; ++i) {
        menu->SetButtonOffset(i, -32, 0);
    }
    mRedraw = true;
    if (MenuManager::GetInstance()->GetMode() == 14) {
        for (s32 i = 0; i <= 15; ++i) {
            cUnit *unit = gGameData->GetUnit(i);
            if (unit->mFlags & 1) {
                UnitStats stats = unit->GetStats();
                if (!stats.mHp) {
                    unit->SetHpSp(1, stats.mMaxSp);
                }
            }
        }
    }
}

void cMainGuild::BuildList() {
    mCount = 0;
    for (s32 i = 0; i < 16; ++i) {
        mIds[i] = -1;
    }
    MenuManager *menu = MenuManager::GetInstance();
    switch (menu->GetMode()) {
        case 20:
            mCount = 9;
            for (s32 i = 0; i < mCount; ++i) {
                mIds[i] = i;
            }
            break;
        case 33: {
            GameData *data = gGameData;
            for (s32 i = 5; i < 16; ++i) {
                if (data->GetUnit(i)->mFlags & 1) {
                    mIds[mCount++] = i;
                }
            }
            break;
        }
        case 0:
        case 14:
        default: {
            GameData *data = gGameData;
            for (s32 i = 0; i < 5; ++i) {
                if (data->GetUnit(i)->mFlags & 1) {
                    mIds[mCount++] = i;
                }
            }
            for (s32 i = 5; i < 16; ++i) {
                if (data->GetUnit(i)->mFlags & 1) {
                    mIds[mCount++] = i;
                }
            }
            break;
        }
    }
    mPageCount = (mCount + 2) / 3;
    s32 index  = menu->mGuildListIndex;
    mListPage  = index / 3;
    mRow       = index % 3;
    if (mListPage >= mPageCount) {
        mListPage = mPageCount - 1;
        mRow      = 2;
    }
    this->UpdateSelection(true);
}

void cMainGuild::UpdateSelection(bool clamp) {
    s32 index = mRow + mListPage * 3;
    s32 id;
    if (index >= 16) {
        id = 16;
    } else {
        id = mIds[index];
        if (clamp) {
            while (id < 0) {
                id = mIds[--index];
            }
            mListPage = index / 3;
            mRow      = index % 3;
        } else if (id < 0) {
            id = 16;
        }
    }
    MenuManager::GetInstance()->SetCharacterSlot(id);
}

void cMainGuild::InitGraphics() {
    GX_SetGraphicsMode(GX_DISPMODE_GRAPHICS, GX_BGMODE_0, GX_BG0_AS_2D);
    MenuManager::GetInstance()->GetMainBg()->Init(GX_VRAM_BG_128_D, GX_BGMODE_0, false);
    GX_SetVisibleWnd(GX_WNDMASK_NONE);
    GX_SetVisiblePlane(GX_PLANEMASK_BG0 | GX_PLANEMASK_BG1 | GX_PLANEMASK_BG2 | GX_PLANEMASK_BG3 | GX_PLANEMASK_OBJ);
    GX_SetOBJVRamModeChar(GX_OBJVRAMMODE_CHAR_1D_32K);
    G2_SetBG0Priority(1);
    G2_BG0Mosaic(FALSE);
    G2_SetBG0Control(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0x0000, GX_BG_CHARBASE_0x10000,
                     GX_BG_EXTPLTT_01);
    G2_SetBG0Offset(0, 0);
    G2_SetBG1Priority(0);
    G2_BG1Mosaic(FALSE);
    G2_SetBG1Control(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0x0800, GX_BG_CHARBASE_0x00000,
                     GX_BG_EXTPLTT_23);
    G2_SetBG1Offset(0, 0);
    G2_SetBG2Priority(3);
    G2_BG2Mosaic(FALSE);
    G2_SetBG2ControlText(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0x1000, GX_BG_CHARBASE_0x14000);
    G2_SetBG3Priority(2);
    G2_BG3Mosaic(FALSE);
    G2_SetBG3ControlText(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0x1800, GX_BG_CHARBASE_0x10000);
    G2_BlendNone();
}

void cMainGuild::AllocateScreens() {
    MenuManager *menu = MenuManager::GetInstance();
    menu->GetMainBg()->AllocateScreen(&mBg0, 0, 0, 24, 0, 0, 4, 0);
    menu->GetMainBg()->AllocateScreen(&mBg1, 1, 0, 24, 0, 0, 0, 1);
    menu->GetMainBg()->AllocateScreen(&mBg2, 2, 0, 24, 0, 0, 5, 2);
    menu->GetMainBg()->AllocateScreen(&mBg3, 3, 0, 24, 0, 0, 4, 3);
    MI_CpuClearFast(mText, sizeof(mText));
}

void cMainGuild::LoadGraphics() {
    MenuManager *menu = MenuManager::GetInstance();
    MI_CpuClear8((void *) HW_BG_PLTT, HW_BG_PLTT_SIZE);
    menu->GetMainBg()->AllocateTiles(&mTextChars, 2, 32 * 24);
    {
        MenuCharacters file;
        file.Load(gGameData->Get2DPath("/down_menu/cell/sis1505_icon.NCGR"));
        LoadObjChars(menu->GetMainObj(), &mObjChars, &file);
    }
    {
        MenuPalette file;
        file.Load(gGameData->Get2DPath("/down_menu/cell/sis1505_giic.NCLR"));
        LoadObjPalette(menu->GetMainObjPalette(), &mObjPalette, &file);
        mPalette.Load(gGameData->Get2DPath("/down_menu/cell/sis1505_anim.NCLR"));
        mPaletteAddress = (u16 *) HW_OBJ_PLTT;
        mPaletteAddress += (mObjPalette.mFirstPalette + 1) * 16;
        mCurrentPalette = 8;
    }
    mCells.Load(gGameData->Get2DPath("/down_menu/cell/sis1505_icon.NCER"));
    mAnimations.Load(gGameData->Get2DPath("/down_menu/cell/sis1505_icon.NANR"));
    mNext.Init(mCells.mData, mAnimations.mData, NULL);
    mNext.SetSequence(19, true);
    mPrevious.Init(mCells.mData, mAnimations.mData, NULL);
    mPrevious.SetSequence(20, true);
    mCursor.Init(mCells.mData, mAnimations.mData, NULL);
    mCursor.SetSequence(66, true);

    this->InitFaces();
    {
        cBuffer buffer(0);
        char bg0[64], bg1[64];
        {
            buffer.Load(gGameData->Get2DPath("/down_menu/bg/sis1801_gime_bg_ncl.bin"));
            cNcl file(buffer.mData);
            CopyMainBgPalette(menu, mBgPalette, file);
        }
        {
            buffer.Load(gGameData->Get2DPath("/down_menu/bg/sis1506_menu_bg_ncg.bin"));
            cNcg file(buffer.mData);
            CopyMainBgChars(menu, mBgChars, file, 9);
        }
        {
            buffer.Load(gGameData->Get2DPath("/down_menu/bg/sis1506_menu_bg2_ncg.bin"));
            cNcg file(buffer.mData);
            CopyMainBgChars(menu, mBg2Chars, file, 4);
        }
        if (MenuManager::GetInstance()->GetMode() == 20) {
            sprintf(bg0, gGameData->Get2DPath("/down_menu/bg/sis180c_mebo_bg0_nsc.bin"));
            sprintf(bg1, gGameData->Get2DPath("/down_menu/bg/sis180c_mebo_bg1_nsc.bin"));
        } else {
            sprintf(bg0, gGameData->Get2DPath("/down_menu/bg/sis1522_mejo_bg0_nsc.bin"));
            sprintf(bg1, gGameData->Get2DPath("/down_menu/bg/sis1522_mejo_bg1_nsc.bin"));
        }
        {
            buffer.Load(bg0);
            cNsc file(buffer.mData);
            CopyBgScreen(file, mBg0, mBgChars, mBgPalette, 0, false);
        }
        {
            buffer.Load(gGameData->Get2DPath("/down_menu/bg/sis1506_menu_bg2_nsc.bin"));
            cNsc file(buffer.mData);
            CopyBgScreen(file, mBg2, mBg2Chars, mBgPalette, 2, false);
        }
        {
            buffer.Load(bg1);
            cNsc file(buffer.mData);
            CopyBgScreen(file, mBg3, mBgChars, mBgPalette, 3, false);
        }
    }
    this->LoadPalette(&mTextPalette, gGameData->GetLocalizedPath("font.NCLR", 0));
    if (!mMessageBuffer.mData) {
        mMessageBuffer.LoadFile(gGameData->GetLocalizedPath("sample_test.msg", 0));
        mMessage.SetData(mMessageBuffer.mData);
        mMessage.SetMessage(0);
        mUnk_6148 = 0;
        this->ResetText();
        mMessage.mLineSpacing = 4;
    }
    InitTextMap(mBg1, mTextChars, mTextPalette, 1);
}

void cMainGuild::InitFaces() {
    Face *face = mFaces;
    for (s32 i = 0; i < 3; i++, face++) {
        face->Init();
    }
    this->LoadFaces(false);
}

void cMainGuild::LoadFaces(bool changing) {
    cFile::ChangeDir(gGameData->Get2DPath("/up_menu/face"));
    s32 mode   = MenuManager::GetInstance()->GetMode();
    s32 index  = mListPage * 3;
    Face *face = mFaces;
    for (s32 i = 0; i < 3; i++, face++) {
        if (index >= 16) {
            face->Free();
            index++;
        } else {
            s32 id = mIds[index++];
            if (id < 0) {
                face->Free();
            } else {
                face->Load(mode, id);
            }
        }
    }
    mChangingPage = changing;
}

void cMainGuild::FreeFaces() {
    Face *face = mFaces;
    for (s32 i = 0; i < 3; i++, face++) {
        face->Free();
    }
}

void cMainGuild::LoadPalette(cNtrPltRamBlk *block, const char *path) {
    LoadMainPalette(block, path);
}

void cMainGuild::FreeGraphics() {
    if (!mObjChars.IsAllocated()) {
        return;
    }
    MenuManager *menu = MenuManager::GetInstance();
    this->ClearText();
    MI_CpuCopyFast(mText, mTextChars.GetAddress(), sizeof(mText));
    mMessageBuffer.Free();
    menu->GetMainOam()->Clear();
    MI_CpuCopyFast(menu->GetMainOam()->mObjects, (void *) HW_OAM, HW_OAM_SIZE);
    mCells.Free();
    mAnimations.Free();
    menu->GetMainObj()->FreeChars(&mObjChars);
    menu->GetMainObjPalette()->FreePalette(&mObjPalette);
    this->FreeFaces();
    menu->GetMainBg()->FreeChars(&mTextChars);
    menu->GetMainBg()->FreeChars(&mBgChars);
    menu->GetMainBg()->FreeChars(&mBg2Chars);
    menu->GetMainBgPalette()->FreePalette(&mTextPalette);
    menu->GetMainBgPalette()->FreePalette(&mBgPalette);
    menu->GetMainBg()->FreeScreen(&mBg0);
    menu->GetMainBg()->FreeScreen(&mBg1);
    menu->GetMainBg()->FreeScreen(&mBg2);
    menu->GetMainBg()->FreeScreen(&mBg3);
    mPalette.Free();
    GX_SetVisiblePlane(GX_PLANEMASK_NONE);
}

void cMainGuild::Release() {
    if (mUnk_04) {
        this->FreeGraphics();
        mUnk_04 = NULL;
    }
}

s32 cMainGuild::Update(fx32 step) {
    switch (mState) {
        case 0:
            this->Init();
            break;
        case 1:
        case 2:
        case 3:
        case 4:
            break;
        case 6:
            MenuManager::GetInstance()->SlideButtons(4);
            break;
        case 7:
            mState = 8;
            break;
        case 8:
            if (MenuManager::GetInstance()->GetPreviousMode() == 14) {
                GameData *data = gGameData;
                if (mParty[1] != data->mPartyIds[1] || mParty[2] != data->mPartyIds[2]) {
                    cCharacterManager *characters = gCharacterManager;
                    characters->RemovePartyMember(1);
                    characters->RemovePartyMember(2);
                    if (mParty[1] < 0) {
                        Swap(mParty[1], mParty[2]);
                    }

                    characters->AddPartyMember(mParty[1], 1, true);
                    characters->AddPartyMember(mParty[2], 2, true);

                    for (s32 i = 0; i <= 15; i++) {
                        cUnit *unit = gGameData->GetUnit(i);
                        if ((unit->mFlags & 1) && i != mParty[1] && i != mParty[2]) {
                            UnitStats stats = unit->GetStats();
                            if (!stats.mHp) {
                                unit->SetHpSp(1, stats.mMaxSp);
                            }
                        }
                    }
                }
            }
            return 60;
        case 5: {
            mNext.Tick(FX32_ONE);
            mPrevious.Tick(FX32_ONE);
            mCursor.Tick(FX32_ONE);
            MenuManager *menu = MenuManager::GetInstance();
            if (menu->HasMessage() && menu->TickMessage()) {
                menu->mNotice = 0;
            }
            menu->SlideButtons(4);
            break;
        }
    }
    return 23;
}

void cMainGuild::Swap(s32 &a, s32 &b) {
    s32 temp = a;
    a        = b;
    b        = temp;
}

s32 cMainGuild::Draw() {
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

void cMainGuild::DrawText() {
    char text[64];
    bool warning = false;
    s32 title, heading, notice, mode;
    MenuManager *menu = MenuManager::GetInstance();
    title             = 87;
    heading           = 274;
    notice            = 272;
    mode              = MenuManager::GetInstance()->GetMode();
    switch (mode) {
        case 0:
            break;
        case 14:
            title   = 414;
            heading = 274;
            notice  = 449;
            if (menu->HasMessage()) {
                warning = true;
                switch (menu->mNotice) {
                    case 53:
                        notice = 455;
                        break;
                    case 54:
                        notice = 456;
                        break;
                    case 55:
                    default:
                        notice = 457;
                        break;
                }
            }
            break;
        case 20: {
            title                = 415;
            heading              = 431;
            notice               = 453;
            cGuildManager *guild = cGuildManager::GetInstance();
            u32 count            = gGameData->GetRecruitCount();
            if (count >= guild->GetMemberLimit(NULL)) {
                warning = true;
                notice  = 458;
            }
            break;
        }
        case 33: {
            title       = 416;
            heading     = 274;
            notice      = 396;
            s32 id      = menu->GetCharacterSlot();
            cUnit *unit = gGameData->GetUnit(id);
            if (id < 16 && (unit->mFlags & 1)) {
                s32 job = unit->mAppearance.mJob % 17;
                if (job <= 7) {
                    UnitStats stats = unit->GetStats();
                    if (unit->mFlags & 32) {
                        warning = true;
                        notice  = 399;
                    } else if (stats.mJobLevel < 30 ||
                               (u32) cChrParam::GetInstance()->GetTrustLevel(unit->mSettings.mTrust) < 3) {
                        warning = true;
                        notice  = 398;
                    }
                } else {
                    warning = true;
                    notice  = 397;
                }
            }
            break;
        }
    }
    cMessage *message = &menu->mMenuMessage;
    menu->SetMenuMessage(title);
    this->DrawMessage(mText, 32, 1, message, false, 10, 2, 0, 0);
    menu->SetMenuMessage(notice);
    this->DrawMessage(mText, 32, warning ? 12 : 0, message, false, 10, 178, 0, 0);
    menu->SetMenuMessage(heading);
    this->DrawMessage(mText, 32, 1, message, false, 40, 30, 0, 0);
    sprintf(text, "%d/%d", mListPage + 1, mPageCount);
    this->DrawString(mText, 32, 1, text, 203, 28, 0, 0);
    if (menu->mButtons[1].mOffset == 0) {
        menu->SetMenuMessage(425);
        s32 spacing = 24, x = 0;
        if (gGameData->mLanguage == 1) {
            spacing = 0;
            x       = 6;
        }
        s32 y = menu->GetButtonState(1) ? 157 : 156;
        this->DrawMessage(mText, 32, 0, message, false, 198 + x, y, 0, spacing);
    }
    s32 spacing = 24;
    if (gGameData->mLanguage == 1) {
        spacing = 0;
    }
    switch (mode) {
        case 14: {
            s32 offset = 0;
            if (menu->mButtons[2].mOffset == 0) {
                if (this->Activate(true) && menu->GetButtonState(2)) {
                    offset = 1;
                }
                menu->SetMenuMessage(426);
                s32 x = 0;
                if (gGameData->mLanguage == 1) {
                    x = 4;
                }
                this->DrawMessage(mText, 32, 0, message, false, 22 + x, 156 + offset, 0, spacing);
            }
            if (gGameData->mMode != 11 && menu->mButtons[3].mOffset == 0) {
                offset = this->CanDismiss(menu) && menu->GetButtonState(3) ? 1 : 0;
                menu->SetMenuMessage(427);
                this->DrawMessage(mText, 32, 0, message, false, 70, 156 + offset, 0, spacing);
            }
            break;
        }
        case 20: {
            if (menu->mButtons[2].mOffset == 0) {
                s32 offset = this->Activate(true) && menu->GetButtonState(2) ? 1 : 0;
                menu->SetMenuMessage(432);
                this->DrawMessage(mText, 32, 0, message, false, 22, 156 + offset, 0, spacing);
            }
            menu->SetMenuMessage(433);
            this->DrawMessage(mText, 32, 1, message, false, 72, 151, 0, 0);
            GameData *data = gGameData;
            s32 limit      = cGuildManager::GetInstance()->GetMemberLimit(NULL);
            s32 available  = limit - data->GetRecruitCount();
            sprintf(text, "%2d", available);
            this->DrawString(mText, 32, available <= 0 ? 12 : 1, text, 155, 151, 0, 0);
            menu->SetMenuMessage(434);
            this->DrawMessage(mText, 32, 1, message, false, 171, 151, 0, 0);
            break;
        }
        case 33:
            if (menu->mButtons[2].mOffset == 0) {
                s32 offset = 0;
                if (this->Activate(true) && menu->GetButtonState(2)) {
                    offset = 1;
                }
                menu->SetMenuMessage(194);
                s32 x = 0;
                if (gGameData->mLanguage == 1) {
                    x = 8;
                }
                this->DrawMessage(mText, 32, 0, message, false, 22 + x, 156 + offset, 0, spacing);
            }
            break;
    }
    this->DrawMembers();
}

bool cMainGuild::InRange(s32 value, s32 min, s32 max) {
    return value >= min && value <= max;
}

void cMainGuild::DrawMembers() {
    GameData *data = gGameData;
    s32 job;
    s32 mode;
    s32 i;
    s32 label;
    cGuildManager *guild = cGuildManager::GetInstance();
    MenuManager *menu    = MenuManager::GetInstance();
    mode                 = MenuManager::GetInstance()->GetMode();
    s32 index            = mListPage * 3;
    CharacterAppearance appearance;
    char text[40];
    for (i = 0; i < 3; ++i) {
        s32 y = i * 32;
        if (index >= 16) {
            break;
        }
        s32 id = mIds[index++];
        if (id < 0) {
            break;
        }
        UnitStats stats;
        if (mode == 20) {
            appearance = guild->mRecruits[guild->mOrder[id]].mAppearance;
            stats      = guild->mRecruits[guild->mOrder[id]].mStats;
            menu->SetMenuMessage(id + 104);
            this->DrawMessage(mText, 32, 1, &menu->mMenuMessage, false, 60, 51 + y, 0, 0);
        } else {
            cUnit *unit = data->GetUnit(id);
            appearance  = unit->mAppearance;
            stats       = unit->mStats;
            mMessage.Format(unit->mName);
            this->DrawMessage(mText, 32, 1, &mMessage, false, 60, 51 + y, 0, 0);
        }
        label            = 0;
        const u8 *labels = sLayout.jobs;
        job              = appearance.mJob % 17;
        if (::InRange(job, 0, 16)) {
            label = labels[job];
        }
        menu->SetJobMessage(label);
        this->DrawMessage(mText, 32, 1, &menu->mJobMessage, false, 60, 67 + y, 0, 0);
        sprintf(text, "Lv %2d/%2d", stats.mBaseLevel, stats.mJobLevel);
        this->DrawString(mText, 32, 1, text, 166, 53 + y, 1, 8);
        sprintf(text, "HP %5d", stats.mMaxHp);
        this->DrawString(mText, 32, 1, text, 166, 61 + y, 1, 8);
        sprintf(text, "SP %5d", stats.mMaxSp);
        this->DrawString(mText, 32, 1, text, 166, 69 + y, 1, 8);
    }
}

void cMainGuild::DrawButtons() {
    s32 mode;
    s32 i;
    Face *face;
    u16 tile          = mObjChars.mTileOffset;
    u8 palette        = mObjPalette.mFirstPalette;
    MenuManager *menu = MenuManager::GetInstance();

    {
        s32 pressed = 0;
        u16 sequence;

        if (menu->GetButtonState(1)) {
            sequence = 14;
            pressed  = 1;
        } else {
            sequence = 13;
        }

        s32 offset = menu->mButtons[1].mOffset;
        if (menu->mButtons[1].mTarget != offset) {
            pressed = 0;
        }
        menu->GetMainOam()->DrawCell(&mCells, &mAnimations, 192, 152 + pressed + offset, tile, palette, 3, sequence, 0);
    }

    mode = MenuManager::GetInstance()->GetMode();
    switch (mode) {
        case 14:
            if (gGameData->mMode != 11) {
                {
                    bool canDismiss = this->CanDismiss(menu);
                    s32 pressed     = 0;
                    u16 sequence;
                    if (canDismiss) {
                        if (menu->GetButtonState(3)) {
                            sequence = 14;
                            pressed  = 1;
                        } else {
                            sequence = 13;
                        }
                    } else {
                        sequence = 108;
                    }
                    s32 offset = menu->mButtons[3].mOffset;
                    if (menu->mButtons[3].mTarget != offset) {
                        pressed = 0;
                    }
                    menu->GetMainOam()->DrawCell(&mCells, &mAnimations, 64, 152 + pressed + offset, tile, palette, 3, sequence,
                                                 0);
                }
            }
        // Fall through.
        case 20:
        case 33:

        {
            s32 pressed = 0;
            u16 sequence;
            if (this->Activate(true)) {
                if (menu->GetButtonState(2)) {
                    sequence = 14;
                    pressed  = 1;
                } else {
                    sequence = 13;
                }
            } else {
                sequence = 108;
            }
            s32 offset = menu->mButtons[2].mOffset;
            if (menu->mButtons[2].mTarget != offset) {
                pressed = 0;
            }
            menu->GetMainOam()->DrawCell(&mCells, &mAnimations, 16, 152 + pressed + offset, tile, palette, 3, sequence, 0);
        }

        break;
    }
    if (mPageCount > 1) {
        if (menu->GetButtonState(4)) {
            menu->GetMainOam()->DrawCell(&mCells, &mAnimations, 228, 24, tile, palette, 2, 22, 0);
        } else {
            menu->GetMainOam()->DrawAnimation(&mNext, 228, 24, tile, palette, 2);
        }
        if (menu->GetButtonState(5)) {
            menu->GetMainOam()->DrawCell(&mCells, &mAnimations, 4, 24, tile, palette, 2, 21, 0);
        } else {
            menu->GetMainOam()->DrawAnimation(&mPrevious, 4, 24, tile, palette, 2);
        }
    }
    s32 back = menu->GetButtonState(0);
    menu->GetMainOam()->DrawCell(&mCells, &mAnimations, 224, 176, tile, palette, 2, (u8) back, 0);
    menu->GetMainOam()->DrawCell(&mCells, &mAnimations, 196, 25, tile, palette, 2, 136, 0);
    if (!mChangingPage) {
        face      = mFaces;
        s32 index = mListPage * 3;
        for (i = 0; i < 3; i++, face++) {
            if (!face->mLoaded) {
                break;
            }
            bool inParty, inFirstTwo;
            s32 id = mIds[index++];
            if (mode != 20) {
                inParty    = true;
                inFirstTwo = true;
                if (mParty[0] != id && mParty[1] != id) {
                    inFirstTwo = false;
                }
                if (!inFirstTwo && mParty[2] != id) {
                    inParty = false;
                }
                if (inParty) {
                    u8 sequence = id == 0 ? 77 : 67;
                    menu->GetMainOam()->DrawCell(&mCells, &mAnimations, 28, 52 + i * 32, tile, palette, 2, sequence, 0);
                }
            }
            menu->GetMainOam()->DrawCell(&face->mCells, &face->mAnimations, 24, 48 + i * 32, face->mObjChars.mTileOffset,
                                         face->mObjPalette.mFirstPalette, 2, 0, 0);
        }
    }
    PaletteTiming timing = sLayout.timing;
    if (++mFrameTimer >= timing.frames[mPaletteFrame]) {
        mFrameTimer   = 0;
        mPaletteFrame = (mPaletteFrame + 1) % 8;
    }
    this->SetPaletteFrame(mPaletteFrame);
    menu->GetMainOam()->DrawAnimation(&mCursor, 24, mRow * 32 + 48, tile, palette, 0);
}

void cMainGuild::SetPaletteFrame(s32 frame) {
    if (mCurrentPalette != frame) {
        mCurrentPalette = frame;
        MI_CpuCopy8((u8 *) mPalette.mData->pRawData + mCurrentPalette * 32, mPaletteAddress, 32);
    }
}

void cMainGuild::ClearText() {
    MI_CpuClearFast(mText, sizeof(mText));
}

void cMainGuild::VBlank(s32 arg) {
    if (mState == 5 || mState == 6) {
        Face *face = mFaces;
        for (s32 i = 0; i < 3; i++, face++) {
            face->Upload();
        }
        MenuManager *menu = MenuManager::GetInstance();
        MI_CpuCopyFast(menu->GetMainOam()->mObjects, (void *) HW_OAM, HW_OAM_SIZE);
        MI_CpuCopyFast(mText, mTextChars.GetAddress(), sizeof(mText));
        menu->GetMainOam()->Clear();
    }
    mChangingPage = false;
}

u8 cMainGuild::HandleTouch(MenuTouch *touch, u8 result) {
    if (this->HitButton(touch, 0)) {
        return this->HandleBack(touch, result);
    }
    MenuManager *menu = MenuManager::GetInstance();
    if (menu->IsButtonReady(1) && this->HitButton(touch, 1)) {
        return this->HandleDetails(touch, result);
    }
    if (mPageCount > 1) {
        if (this->HitButton(touch, 4)) {
            return this->HandleNext(touch, result);
        }
        if (this->HitButton(touch, 5)) {
            return this->HandlePrevious(touch, result);
        }
    }
    switch (MenuManager::GetInstance()->GetMode()) {
        case 14:
            if (gGameData->mMode != 11 && menu->IsButtonReady(3) && this->HitButton(touch, 3)) {
                return this->HandleDismiss(touch, result);
            }
        // Fall through.
        case 20:
        case 33:
            if (menu->IsButtonReady(2) && this->HitButton(touch, 2)) {
                return this->HandleAction(touch, result);
            }
            break;
    }
    for (s32 i = 0; i < 3; i++) {
        if (this->HitButton(touch, 6 + i)) {
            return this->HandleRow(i, touch, result);
        }
    }
    return result;
}

u8 cMainGuild::HandleBack(MenuTouch *touch, u8 result) {
    cFieldMenuMode *main;
    MenuManager *menu;
    cFieldMenuMode *sub;
    MenuManager *manager;
    menu = MenuManager::GetInstance();
    if (this->Pressed(touch)) {
        menu->SetButtonState(0, 1, 1);
        menu->mPressedButton = 0;
        result               = 1;
    }
    if ((touch->flags & MenuTouch::Released) && menu->mPressedButton == 0) {
        main    = MenuManager::GetInstance()->mMainMenu;
        sub     = MenuManager::GetInstance()->mSubMenu;
        manager = MenuManager::GetInstance();
        menu->SetButtonState(0, 1, 0);

        menu->mTransition = 8;
        menu->SetCharacterSlot(manager->mGuildCharacterSlot);
        manager->mCharacterSource = 0;
        MenuManager *state        = MenuManager::GetInstance();
        switch (state->GetMode()) {
            case 14:
            case 20:
            case 33: {
                GameData *data = gGameData;
                if (data->mMode == 11) {
                    menu->mTransition = 8;
                    sub->mNextMenuId  = 0;
                    sub->mState       = 7;
                    main->mNextMenuId = 10;
                    main->mState      = 7;
                    gFieldController->SetMode(FieldController::MODE_FIELD);
                    data->mMode = 12;
                    manager->SetMode(0);

                    cCharacterManager *characters = gCharacterManager;
                    characters->RemovePartyMember(1);
                    characters->RemovePartyMember(2);
                    if (mParty[1] < 0) {
                        Swap(mParty[1], mParty[2]);
                    }

                    data->mPartyIds[1] = mParty[1];
                    data->mPartyIds[2] = mParty[2];

                    for (s32 i = 0; i <= 15; i++) {
                        cUnit *unit = gGameData->GetUnit(i);
                        if ((unit->mFlags & 1) && i != mParty[1] && i != mParty[2]) {
                            UnitStats stats = unit->GetStats();
                            if (!stats.mHp) {
                                unit->SetHpSp(1, stats.mMaxSp);
                            }
                        }
                    }
                } else {
                    main->mNextMenuId = 24;
                    main->Close();
                    manager->SetMode(1);
                }
                break;
            }
            case 0:
            default:
                main->mNextMenuId = 11;
                main->Close();
                sub->mNextMenuId = 1;
                sub->Close();
                break;
        }
        gSoundManager->PlaySound(1);
        menu->ClearNotice();
    }
    return result;
}

void cMainGuild::SaveSelection() {
    MenuManager *manager     = MenuManager::GetInstance();
    manager->mGuildListIndex = mRow + 3 * mListPage;
    MenuManager *menu        = MenuManager::GetInstance();
    menu->ClearNotice();
    switch (manager->mCharacterSource) {
        case 0:
            break;
        case 1: {
            s32 slot       = menu->GetCharacterSlot();
            GameData *data = gGameData;
            for (s32 i = 0; i < 3; i++) {
                if (slot == data->mPartyIds[(u8) i]) {
                    menu->SetCharacterSlot(i);
                    menu->CalculateStats(false);
                    menu->SetCharacterSlot(slot);
                    break;
                }
            }
            break;
        }
        case 2:
            break;
    }
}

void cMainGuild::ShowDetails() {
    MenuManager *menu    = MenuManager::GetInstance();
    cFieldMenuMode *main = MenuManager::GetInstance()->GetMainMenu();
    cFieldMenuMode *sub  = MenuManager::GetInstance()->GetSubMenu();
    bool success         = true;
    MenuManager *manager = MenuManager::GetInstance();
    switch (manager->GetMode()) {
        case 14: {
            s32 id      = menu->GetCharacterSlot();
            cUnit *unit = gGameData->GetUnit(id);
            if (id < 16 && (unit->mFlags & 1)) {
                menu->mTransition = 8;
                sub->mNextMenuId  = 1;
                sub->Close();
                main->mNextMenuId = 27;
                main->Close();
                manager->SetMode(15);
                manager->mCharacterSource = 1;
            } else {
                success = false;
            }
            break;
        }
        case 20: {
            menu->mTransition = 8;
            sub->mNextMenuId  = 1;
            sub->Close();
            main->mNextMenuId = 27;
            main->Close();
            manager->SetMode(21);
            manager->mCharacterSource = 2;
            break;
        }
        case 33: {
            s32 id      = menu->GetCharacterSlot();
            cUnit *unit = gGameData->GetUnit(id);
            if (id < 16 && (unit->mFlags & 1)) {
                menu->mTransition = 8;
                sub->mNextMenuId  = 1;
                sub->Close();
                main->mNextMenuId = 27;
                main->Close();
                manager->SetMode(34);
                manager->mCharacterSource = 1;
            } else {
                success = false;
            }
            break;
        }
        case 0: {
            s32 id      = menu->GetCharacterSlot();
            cUnit *unit = gGameData->GetUnit(id);
            if (id < 16 && (unit->mFlags & 1)) {
                menu->mTransition = 8;
                sub->mNextMenuId  = 1;
                sub->Close();
                main->mNextMenuId = 27;
                main->Close();
                manager->mCharacterSource = 1;
            } else {
                success = false;
            }
            break;
        }
    }
    gSoundManager->PlaySound(success ? 0 : 2);
    if (success) {
        this->SaveSelection();
    }
}

u8 cMainGuild::HandleDetails(MenuTouch *touch, u8 result) {
    MenuManager *menu = MenuManager::GetInstance();
    if (this->Pressed(touch)) {
        menu->SetButtonState(1, 1, 1);
        menu->mPressedButton = 1;
        result               = 1;
    }
    if ((touch->flags & MenuTouch::Released) && menu->mPressedButton == 1) {
        menu->ClearButtons();
        menu->SetButtonState(1, 1, 0);
        this->ShowDetails();
    }
    return result;
}

u8 cMainGuild::HandleNext(MenuTouch *touch, u8 result) {
    MenuManager *menu = MenuManager::GetInstance();
    if (this->Pressed(touch)) {
        menu->SetButtonState(4, 1, 1);
        menu->mPressedButton = 4;
        result               = 1;
    }
    if ((touch->flags & MenuTouch::Released) && menu->mPressedButton == 4) {
        menu->ClearButtons();
        menu->SetButtonState(4, 1, 0);

        mListPage = (mListPage + 1) % mPageCount;
        this->UpdateSelection(true);
        this->LoadFaces(true);
        gSoundManager->PlaySound(0);
        menu->ClearNotice();
    }
    return result;
}

u8 cMainGuild::HandlePrevious(MenuTouch *touch, u8 result) {
    MenuManager *menu = MenuManager::GetInstance();
    if (this->Pressed(touch)) {
        menu->SetButtonState(5, 1, 1);
        menu->mPressedButton = 5;
        result               = 1;
    }
    if ((touch->flags & MenuTouch::Released) && menu->mPressedButton == 5) {
        menu->ClearButtons();
        menu->SetButtonState(5, 1, 0);

        mListPage = (mListPage - 1 + mPageCount) % mPageCount;
        this->UpdateSelection(true);
        this->LoadFaces(true);
        gSoundManager->PlaySound(0);
        menu->ClearNotice();
    }
    return result;
}

bool cMainGuild::ToggleParty(bool check) {
    bool success;
    MenuManager *menu = MenuManager::GetInstance();
    success           = false;

    s32 id      = menu->GetCharacterSlot();
    cUnit *unit = gGameData->GetUnit(id);
    if (id < 16 && (unit->mFlags & 1)) {
        if (id == 0) {
            if (!check) {
                menu->mNotice     = 53;
                menu->mNoticeTime = 120;
            }
        } else {
            bool add = true;
            for (s32 i = 0; i < 3; i++) {
                if (mParty[i] == id) {
                    if (!check) {
                        if (i == 1) {
                            mParty[1] = mParty[2];
                            mParty[2] = -1;
                        } else {
                            mParty[i] = -1;
                        }
                    }
                    add     = false;
                    success = true;
                    break;
                }
            }
            if (add) {
                for (s32 i = 0; i < 3; i++) {
                    if (mParty[i] == -1) {
                        if (!check) {
                            mParty[i] = id;
                        }
                        success = true;
                        break;
                    }
                }
                if (!success && !check) {
                    menu->mNotice     = 54;
                    menu->mNoticeTime = 120;
                }
            }
        }
    }
    return success;
}

bool cMainGuild::Recruit(bool check) {
    cGuildManager *guild = cGuildManager::GetInstance();
    u32 count            = gGameData->GetRecruitCount();
    if (count >= guild->GetMemberLimit(NULL)) {
        return false;
    }
    if (check) {
        return true;
    }
    MenuManager *manager                    = MenuManager::GetInstance();
    MenuManager::GetInstance()->mTransition = 8;
    cFieldMenuMode *main                    = MenuManager::GetInstance()->GetMainMenu();
    main->mNextMenuId                       = 25;
    main->Close();
    manager->SetMode(24);
    manager->mCharacterSource = 2;
    this->SaveSelection();
    return true;
}

bool cMainGuild::ChangeJob(bool check) {
    bool success;
    bool eligible;
    cUnit *unit;
    MenuManager *menu;
    MenuManager *manager = MenuManager::GetInstance();
    menu                 = MenuManager::GetInstance();
    success              = false;

    s32 id = menu->GetCharacterSlot();
    unit   = gGameData->GetUnit(id);
    if (id < 16 && (unit->mFlags & 1)) {
        UnitSettings settings = unit->GetSettings();
        eligible              = false;
        if (!(unit->mFlags & 32) && (u32) cChrParam::GetInstance()->GetTrustLevel(settings.mTrust) >= 3) {
            if (::InRange(unit->mAppearance.mJob % 17, 0, 7)) {
                UnitStats stats = unit->GetStats();
                if (stats.mJobLevel >= 30) {
                    eligible = true;
                }
            }
            if (eligible) {
                success = true;
                if (!check) {
                    cFieldMenuMode *main = MenuManager::GetInstance()->GetMainMenu();
                    if (Inventory::GetInstance()->CanUnequipAll(unit->mAppearance.mUnitId)) {
                        menu->mTransition = 8;
                        main->mNextMenuId = 25;
                        main->Close();
                        manager->SetMode(37);
                    } else {
                        menu->mTransition = 8;
                        main->mNextMenuId = 26;
                        main->Close();
                        manager->SetMode(39);
                    }
                    manager->mCharacterSource = 1;
                    this->SaveSelection();
                }
            }
        }
    }
    return success;
}

bool cMainGuild::Activate(bool check) {
    bool success;
    switch (MenuManager::GetInstance()->GetMode()) {
        case 14:
            success = this->ToggleParty(check);
            break;
        case 20:
            success = this->Recruit(check);
            break;
        case 33:
            success = this->ChangeJob(check);
            break;
        default:
            if (check) {
                return true;
            }
            this->ShowDetails();
            return true;
    }
    if (check) {
        return success;
    }
    gSoundManager->PlaySound(success ? 0 : 2);
    if (success) {
        MenuManager::GetInstance()->ClearNotice();
    }
    return success;
}

u8 cMainGuild::HandleAction(MenuTouch *touch, u8 result) {
    MenuManager *menu = MenuManager::GetInstance();
    if (this->Pressed(touch)) {
        menu->SetButtonState(2, 1, 1);
        menu->mPressedButton = 2;
        result               = 1;
    }
    if ((touch->flags & MenuTouch::Released) && menu->mPressedButton == 2) {
        menu->ClearButtons();
        menu->SetButtonState(2, 1, 0);
        this->Activate(false);
    }
    return result;
}

u8 cMainGuild::HandleDismiss(MenuTouch *touch, u8 result) {
    bool success;
    MenuManager *menu = MenuManager::GetInstance();
    if (this->Pressed(touch)) {
        menu->SetButtonState(3, 1, 1);
        menu->mPressedButton = 3;
        result               = 1;
    }
    if ((touch->flags & MenuTouch::Released) && menu->mPressedButton == 3) {
        menu->ClearButtons();
        menu->SetButtonState(3, 1, 0);

        success = false;
        s32 id  = menu->GetCharacterSlot();
        if (InRange(id, 5, 15) && !(gGameData->GetUnit(id)->mFlags & 4)) {
            if (gGameData->GetUnit(id)->mFlags & 1) {
                success              = true;
                cFieldMenuMode *main = MenuManager::GetInstance()->GetMainMenu();
                cFieldMenuMode *sub  = MenuManager::GetInstance()->GetSubMenu();
                menu->mTransition    = 8;
                sub->mNextMenuId     = 5;
                sub->Close();
                main->mNextMenuId = 25;
                main->Close();
                MenuManager *manager = MenuManager::GetInstance();
                manager->SetMode(18);
                manager->mCharacterSource = 1;
                this->SaveSelection();
            }
        } else {
            menu->mNotice     = 55;
            menu->mNoticeTime = 120;
        }
        gSoundManager->PlaySound(success ? 0 : 2);
    }
    return result;
}

u8 cMainGuild::HandleRow(s32 row, MenuTouch *touch, u8 result) {
    u8 index          = row + 6;
    MenuManager *menu = MenuManager::GetInstance();
    if (this->Pressed(touch)) {
        menu->mPressedButton = index;
        result               = 1;
    }
    if ((touch->flags & MenuTouch::Released) && index == menu->mPressedButton) {
        menu->ClearButtons();
        if (mRow == row) {
            this->Activate(false);
        } else {
            menu->ClearNotice();
            mRow = row;
            this->UpdateSelection(false);
            gSoundManager->PlaySound(3);
        }
    }
    return result;
}

bool cMainGuild::HitButton(MenuTouch *touch, u8 index) {
    if (index < 9 && this->Hit(touch, index)) {
        return true;
    }
    return false;
}

bool cMainGuild::InRange(u32 value, u32 min, u32 max) {
    return value >= min && value <= max;
}

bool cMainGuild::CancelButton(MenuTouch *touch, u8 index) {
    if (index < 9 && (touch->flags & MenuTouch::Held) && !this->Hit(touch, index)) {
        this->ResetButtons();
        return true;
    }
    return false;
}

void cMainGuild::ResetButtons() {
    MenuManager *menu = MenuManager::GetInstance();
    if (menu->mButtonsEnabled) {
        menu->mPressedButton = 0xff;
        menu->SetButtonState(0, 1, 0);
        menu->SetButtonState(1, 1, 0);
        menu->SetButtonState(2, 1, 0);
        menu->SetButtonState(3, 1, 0);
        menu->SetButtonState(4, 1, 0);
        menu->SetButtonState(5, 1, 0);
        menu->SetButtonState(9, 1, 0);
    }
}
