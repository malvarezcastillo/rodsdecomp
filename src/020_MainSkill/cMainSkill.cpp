#include "058_FieldDetails/cFieldDetails.hpp"
#include "Character/cCharacter.hpp"
#include "Graphics/FadeManager.hpp"
#include "Graphics/cG2DCellAnim.hpp"
#include "Item/Inventory.hpp"
#include "Menu/MenuGraphics.hpp"
#include "Menu/MenuInput.hpp"
#include "Menu/MenuSizes.hpp"
#include "Menu/ShortcutManager.hpp"
#include "Network/Network.hpp"
#include "Skill/cSkillDatabase.hpp"
#include "Sound/SoundManager.hpp"
#include "System/Memory.hpp"
#include "System/cFile.hpp"

#include <stdio.h>

#include "Character/JobData.hpp"
#include "Guild/cGuildManager.hpp"
#include "Skill/cSkillInfo.hpp"
static const MenuRect sButtons[] = {
    {224, 176, 255, 192}, {96, 152, 159, 169},  {228, 24, 255, 40},  {0, 24, 27, 40},
    {64, 144, 111, 167},  {144, 144, 191, 167}, {24, 48, 231, 63},   {24, 64, 231, 79},
    {24, 80, 231, 95},    {24, 96, 231, 111},   {24, 112, 231, 127}, {24, 128, 231, 143},
};

static const PaletteTiming sPaletteTiming = {{11, 9, 9, 9, 35, 9, 9, 9}};

class cMainSkill : public cFieldMenuMode {
public:
    /* 0020 */ cMainSkill *mSelf;
    /* 0024 */ bool mCanLearn;
    /* 0025 */ bool mKnown;
    /* 0026 */ bool mAvailable;
    /* 0027 */ bool mNoPoints;
    /* 0028 */ s32 mDialog;
    /* 002C */ s32 mClosingDialog;
    /* 0030 */ s32 mUnlockCount;
    /* 0034 */ s32 mUnlocked[6];
    /* 004C */ s32 mUnlockIndex;
    /* 0050 */ u8 mHiddenCount;
    /* 0051 */ u8 mListPage;
    /* 0052 */ u8 mPageCount;
    /* 0053 */ u8 mRow;
    /* 0054 */ u8 mRows;
    /* 0055 */ u8 mCount;
    /* 0056 */ u8 mPaletteFrame;
    /* 0058 */ u16 mFrameTimer;
    /* 005C */ cNtrPltRamBlk mTextPalette;
    /* 007C */ cNtrBgChrVrmBlk mTextChars;
    /* 00A0 */ u8 mText[32 * 24 * 32];
    /* 60A0 */ cNtrObjChrVrmBlk mObjChars;
    /* 60C4 */ cNtrPltRamBlk mObjPalette;
    /* 60E4 */ MenuCells mCells;
    /* 60FC */ MenuAnimations mAnimations;
    /* 6114 */ cG2DCellAnim mNext;
    /* 6180 */ cG2DCellAnim mPrevious;
    /* 61EC */ cG2DCellAnim mIcon;
    /* 6258 */ cNtrBgScrVrmBlk mBg1;
    /* 6284 */ cNtrBgScrVrmBlk mBg2;
    /* 62B0 */ cNtrBgScrVrmBlk mBg3;
    /* 62DC */ cNtrBgChrVrmBlk mBgChars;
    /* 6300 */ cNtrBgChrVrmBlk mBg2Chars;
    /* 6324 */ cNtrPltRamBlk mBgPalette;
    /* 6344 */ MenuPalette mPalette;
    /* 635C */ u16 *mPaletteAddress;
    /* 6360 */ u8 mCurrentPalette;
    /* 6364 */ cMessage mSkillMessage;
    /* 638C */ cBuffer mSkillBuffer;
    /* 6398 */

    cMainSkill();
    virtual ~cMainSkill();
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

    void InitGraphics();
    void LoadPalette(cNtrPltRamBlk *block, const char *path);
    void DrawText();
    void DrawListText();
    void DrawNotice();
    void DrawSkills();
    void DrawDialogText();
    void DrawButtons();
    void DrawListButtons();
    void DrawDialogButtons();
    void ClearText();
    u8 HandleDialog(MenuTouch *touch, u8 result);
    void SetPaletteFrame(u8 frame);
    void InitSelection();
    void ResetPage();
    void UpdateDetails();
    void UpdateSkill();
    void RefreshDetails();
    void ChangePage();
    void LoadSkillBackground();
    void LoadConfirmBackground();
    bool CheckLearn(bool checkOnly);
    void CloseDialog();
    void LearnSkill();
    void ResetUnlocks();
    bool FindUnlocks(s32 id, s32 level);
    void ShowUnlock();
    void UpdateSkillStates();

    cFieldDetails *GetDetails() {
        return static_cast<cFieldDetails *>(MenuManager::GetInstance()->GetSubMenu());
    }
};
CHECK_MENU_SIZE(cMainSkill);

cMainSkill::cMainSkill() :
    mSkillMessage(24 * gGameData->GetTextCapacityMultiplier()),
    mSkillBuffer(0) {
    mSelf                                       = this;
    mMenuId                                     = 16;
    mNextMenuId                                 = 16;
    mState                                      = 0;
    mFrameTimer                                 = 0;
    mPaletteFrame                               = 0;
    mListPage                                   = 0;
    mPageCount                                  = 1;
    mRow                                        = 0;
    mRows                                       = 0;
    mCount                                      = 0;
    mKnown                                      = false;
    mAvailable                                  = false;
    mNoPoints                                   = false;
    MenuManager::GetInstance()->mShowCharacters = false;
    MenuManager::GetInstance()->mDetailCategory = 6;
    mDialog                                     = 0;
    mClosingDialog                              = 0;
    mCanLearn                                   = false;
    // Both singleton lookups are present before the first update.
    cSkillInfo::GetInstance();
    cSkillInfo::GetInstance();
}

cMainSkill::~cMainSkill() {
    this->Release();
    cSkillInfo::GetInstance();
    cSkillInfo::DestroyInstance();
}

void cMainSkill::InitGraphics() {
    GX_SetGraphicsMode(GX_DISPMODE_GRAPHICS, GX_BGMODE_0, GX_BG0_AS_3D);
    GX_SetVisibleWnd(GX_WNDMASK_NONE);
    GX_SetVisiblePlane(GX_PLANEMASK_BG1 | GX_PLANEMASK_BG2 | GX_PLANEMASK_BG3 | GX_PLANEMASK_OBJ);
    GX_SetOBJVRamModeChar(GX_OBJVRAMMODE_CHAR_1D_32K);
    G2_SetBG1Priority(1);
    G2_BG1Mosaic(FALSE);
    G2_SetBG1Control(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0x0000, GX_BG_CHARBASE_0x00000,
                     GX_BG_EXTPLTT_23);
    G2_SetBG1Offset(0, 0);
    G2_SetBG2Priority(3);
    G2_BG2Mosaic(FALSE);
    G2_SetBG2ControlText(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0x0800, GX_BG_CHARBASE_0x14000);
    G2_SetBG3Priority(2);
    G2_BG3Mosaic(FALSE);
    G2_SetBG3ControlText(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0x1000, GX_BG_CHARBASE_0x10000);
    G2_BlendNone();
    G2_SetBlendAlpha(0, GX_PLANEMASK_BG0 | GX_PLANEMASK_BG1 | GX_PLANEMASK_BG2 | GX_PLANEMASK_BG3, 13, 4);
}

void cMainSkill::AllocateScreens() {
    MenuManager::GetInstance()->GetMainBg()->AllocateScreen(&mBg1, 1, 0, 24, 0, 0, 0, 0);
    MenuManager::GetInstance()->GetMainBg()->AllocateScreen(&mBg2, 2, 0, 24, 0, 0, 5, 1);
    MenuManager::GetInstance()->GetMainBg()->AllocateScreen(&mBg3, 3, 0, 24, 0, 0, 4, 2);
    MI_CpuClearFast(mText, sizeof(mText));
    mRedraw = true;
}

void cMainSkill::LoadGraphics() {
    MI_CpuClear8((void *) HW_BG_PLTT, HW_BG_PLTT_SIZE);
    MenuManager::GetInstance()->GetMainBg()->AllocateTiles(&mTextChars, 2, 32 * 24);
    cFile::ChangeDir(gGameData->Get2DPath("/down_menu/cell"));
    bool guild = MenuManager::GetInstance()->mPreviousMainMenuId != 11;
    {
        MenuCharacters file;
        file.Load("sis1505_icon.NCGR");
        LoadObjChars(MenuManager::GetInstance()->GetMainObj(), &mObjChars, &file);
    }
    {
        MenuPalette file;
        file.Load(guild ? "sis1505_giic.NCLR" : "sis1505_icon.NCLR");
        LoadObjPalette(MenuManager::GetInstance()->GetMainObjPalette(), &mObjPalette, &file);
        mPalette.Load("sis1505_anim.NCLR");
        mPaletteAddress = (u16 *) HW_OBJ_PLTT;
        mPaletteAddress += (mObjPalette.mFirstPalette + 1) * 16;
        mCurrentPalette = 8;
    }
    mCells.Load("sis1505_icon.NCER");
    mAnimations.Load("sis1505_icon.NANR");
    mNext.Init(mCells.mData, mAnimations.mData, NULL);
    mNext.SetSequence(19, true);
    mPrevious.Init(mCells.mData, mAnimations.mData, NULL);
    mPrevious.SetSequence(20, true);
    mIcon.Init(mCells.mData, mAnimations.mData, NULL);
    mIcon.SetSequence(52, true);
    cFile::ChangeDir(gGameData->Get2DPath("/down_menu/bg"));
    cBuffer buffer(0);
    {
        buffer.Load(guild ? "sis1801_gime_bg_ncl.bin" : "sis1506_menu_bg_ncl.bin");
        cNcl file(buffer.mData);
        CopyMainBgPalette(mBgPalette, file);
    }
    {
        buffer.Load("sis1506_menu_bg_ncg.bin");
        cNcg file(buffer.mData);
        CopyMainBgChars(mBgChars, file, 8);
    }
    {
        buffer.Load("sis1506_menu_bg2_ncg.bin");
        cNcg file(buffer.mData);
        CopyMainBgChars(mBg2Chars, file, 4);
    }
    {
        buffer.Load("sis1506_menu_bg2_nsc.bin");
        cNsc file(buffer.mData);
        CopyBgScreen(file, mBg2, mBg2Chars, mBgPalette, 2, false);
    }
    this->LoadSkillBackground();
    this->LoadPalette(&mTextPalette, gGameData->GetLocalizedPath("font.NCLR", 0));
    u16 *map = (u16 *) mBg1.GetAddress();
    u16 tile = mTextChars.GetTileOffset(1) | (mTextPalette.mFirstPalette << 12);
    for (u16 i = 0; i < 32 * 24; ++i) {
        map[i] = i + tile;
    }
    if (!mSkillBuffer.mData) {
        mSkillBuffer.LoadFile(gGameData->GetLocalizedPath("msg_skill.msg", 0));
        mSkillMessage.SetData(mSkillBuffer.mData);
        mSkillMessage.SetMessage(0);
        mSkillMessage.mLineSpacing = 4;
    }
}

void cMainSkill::Init() {
    if (mState != 0) {
        return;
    }
    this->InitGraphics();
    this->AllocateScreens();
    this->LoadGraphics();
    MenuManager::GetInstance()->ResetTime();
    MenuManager::GetInstance()->mButtons[1].mOffset = -32;
    MenuManager::GetInstance()->mButtons[1].mTarget = 0;
    mState                                          = 6;
    s32 source                                      = MenuManager::GetInstance()->mCharacterSource;
    if (source == 0) {
        mCanLearn        = true;
        u8 slot          = MenuManager::GetInstance()->GetCharacterSlot();
        s32 job          = gCharacterManager->GetCharacter(slot)->mJob;
        cSkillInfo *info = cSkillInfo::GetInstance();
        info->Load((s16) job);
        this->UpdateSkillStates();
    } else {
        mListPage = 0;
        mRow      = 0;
        u8 count;
        if (source == 2) {
            u8 slot                = MenuManager::GetInstance()->GetCharacterSlot();
            cGuildManager *guild   = cGuildManager::GetInstance();
            cChrAbility &abilities = guild->mRecruits[guild->mOrder[slot]].mAbilities;
            count                  = abilities.mCounts[1] + abilities.mCounts[0];
        } else {
            u8 slot = MenuManager::GetInstance()->GetCharacterSlot();
            count   = gGameData->GetUnit(slot)->mAbilityCount;
        }
        mPageCount = count == 0 ? 1 : (count - 1) / 6 + 1;
        mCount     = count;
    }
    this->ResetUnlocks();
}

s32 cMainSkill::Update(fx32 step) {
    switch (mState) {
        case 0:
            this->Init();
            break;
        case 1:
        case 2:
        case 3:
        case 4:
        case 9:
            break;
        case 6:
            this->InitSelection();
            MenuManager::GetInstance()->SlideButtons(4);
            break;
        case 7:
            mState = 8;
            break;
        case 8:
            return 60;
        case 5:
            MenuManager::GetInstance()->UpdateTime();
            mNext.Tick(FX32_ONE);
            mPrevious.Tick(FX32_ONE);
            mIcon.Tick(FX32_ONE);
            if (MenuManager::GetInstance()->mNoticeTime > 0 && MenuManager::GetInstance()->TickMessage()) {
                MenuManager::GetInstance()->mNotice = 0;
            }
            MenuManager::GetInstance()->SlideButtons(4);
            break;
        case 10: {
            bool sub = false;
            if (mClosingDialog == 1) {
                mDialog = 0;
                sub     = true;
                this->LoadSkillBackground();
                this->UpdateDetails();
                this->ResetUnlocks();
            } else {
                mDialog = 1;
                this->LoadConfirmBackground();
            }
            FadeManager::GetInstance()->FadeIn(true, sub, 4);
            mState                                  = 5;
            MenuManager::GetInstance()->mTransition = 5;
            break;
        }
    }
    return 16;
}

s32 cMainSkill::Draw() {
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

void cMainSkill::LoadPalette(cNtrPltRamBlk *block, const char *path) {
    LoadMainPalette(block, path);
}

void cMainSkill::DrawText() {
    if (MenuManager::GetInstance()->GetMode() == 17 || MenuManager::GetInstance()->GetMode() == 36) {
        MenuManager::GetInstance()->SetMenuMessage(87);
        this->DrawMessage(mText, 32, 1, &MenuManager::GetInstance()->mMenuMessage, false, 10, 2, 0, 0);
        MenuManager::GetInstance()->SetMenuMessage(430);
        this->DrawMessage(mText, 32, 1, &MenuManager::GetInstance()->mMenuMessage, false, 42, 29, 0, 0);
    } else if (MenuManager::GetInstance()->GetMode() == 23) {
        MenuManager::GetInstance()->SetMenuMessage(417);
        this->DrawMessage(mText, 32, 1, &MenuManager::GetInstance()->mMenuMessage, false, 10, 2, 0, 0);
        MenuManager::GetInstance()->SetMenuMessage(430);
        this->DrawMessage(mText, 32, 1, &MenuManager::GetInstance()->mMenuMessage, false, 42, 29, 0, 0);
    } else if (MenuManager::GetInstance()->mPreviousMainMenuId == 11) {
        MenuManager::GetInstance()->SetMenuMessage(80);
        this->DrawMessage(mText, 32, 1, &MenuManager::GetInstance()->mMenuMessage, false, 10, 2, 0, 0);
    } else {
        MenuManager::GetInstance()->SetMenuMessage(87);
        this->DrawMessage(mText, 32, 1, &MenuManager::GetInstance()->mMenuMessage, false, 10, 2, 0, 0);
        MenuManager::GetInstance()->SetMenuMessage(430);
        this->DrawMessage(mText, 32, 1, &MenuManager::GetInstance()->mMenuMessage, false, 42, 29, 0, 0);
    }
    switch (mDialog) {
        case 0:
            this->DrawListText();
            break;
        case 1:
        case 2:
        case 3:
            this->DrawDialogText();
            break;
    }
}

void cMainSkill::DrawListText() {
    char text[64];
    this->DrawNotice();
    sprintf(text, "%d/%d", mListPage + 1, mPageCount);
    this->DrawString(mText, 32, 1, text, 204, 27, 0, 0);
    this->DrawSkills();
    if (mCanLearn) {
        u8 slot               = MenuManager::GetInstance()->GetCharacterSlot();
        cCharacter *character = gCharacterManager->GetCharacter(slot);
        MenuManager::GetInstance()->SetMenuMessage(220);
        this->DrawMessage(mText, 32, 1, &MenuManager::GetInstance()->mMenuMessage, false, 44, 30, 0, 0);
        sprintf(text, "%2d", character->mStats.mBase.mSkillPoints);
        this->DrawString(mText, 32, 1, text, 164, 31, 0, 0);
        if (MenuManager::GetInstance()->mButtons[1].mOffset == 0) {
            if (mKnown) {
                MenuManager::GetInstance()->SetMenuMessage(173);
            } else {
                MenuManager::GetInstance()->SetMenuMessage(172);
            }
            s32 y = MenuManager::GetInstance()->GetButtonState(1);
            if (!this->CheckLearn(true)) {
                y = 0;
            }
            s32 spacing = 24;
            s32 x       = 0;
            if (gGameData->mLanguage == 1) {
                if (mKnown == 1) {
                    x -= 4;
                }
                spacing = 0;
            }
            this->DrawMessage(mText, 32, 0, &MenuManager::GetInstance()->mMenuMessage, false, 110 + x, 156 + y, 0, spacing);
        }
    }
}

void cMainSkill::DrawNotice() {
    s32 id = 257, color = 0;
    if (MenuManager::GetInstance()->GetMode() == 17 || MenuManager::GetInstance()->GetMode() == 23 ||
        MenuManager::GetInstance()->GetMode() == 36 || MenuManager::GetInstance()->mPreviousMainMenuId != 11) {
        id = 452;
    } else {
        s32 notice = MenuManager::GetInstance()->mNotice;
        // The game tests for an active notice before checking the range for this menu.
        if (notice > 0 && notice <= 19 && notice >= 17) {
            switch (notice) {
                case 17:
                    id    = 259;
                    color = 12;
                    break;
                case 18:
                    id    = 258;
                    color = 12;
                    break;
                case 19:
                    id    = 260;
                    color = 12;
                    break;
            }
        }
    }
    MenuManager::GetInstance()->SetMenuMessage(id);
    this->DrawMessage(mText, 32, color, &MenuManager::GetInstance()->mMenuMessage, false, 10, 178, 0, 0);
}

void cMainSkill::DrawSkills() {
    char text[64];
    if (mCanLearn) {
        u8 slot = MenuManager::GetInstance()->GetCharacterSlot();
        s32 job = gCharacterManager->GetCharacter(slot)->mJob;
        s32 id;
        for (s32 i = 0; i < 6; ++i) {
            if (mListPage * 6 + i == gJobData.GetSkillCount(job) - mHiddenCount) {
                break;
            }
            u8 current            = MenuManager::GetInstance()->GetCharacterSlot();
            cCharacter *character = gCharacterManager->GetCharacter(current);
            id                    = gJobData.GetSkillId(job, (u8) (mListPage * 6 + i));
            s32 index             = mListPage * 6 + i;
            switch (cSkillInfo::GetInstance()->mSkillStates[index]) {
                case 3:
                case 4:
                    sprintf(text, "Lv:%2d", character->mAbilities.GetSkillLevel(id));
                    this->DrawString(mText, 32, 0, text, 194, 51 + i * 16, 0, 0);
                // Fall through to the name for available skills.
                case 2:
                    mSkillMessage.Format(cSkillDatabase::GetInstance()->GetSkill(id)->GetName());
                    this->DrawMessage(mText, 32, 0, &mSkillMessage, false, 28, 51 + i * 16, 0, 0);
                    break;
                case 1:
                    MenuManager::GetInstance()->SetMenuMessage(174);
                    this->DrawMessage(mText, 32, 12, &MenuManager::GetInstance()->mMenuMessage, false, 200, 51 + i * 16, 0, 0);
                    mSkillMessage.Format(cSkillDatabase::GetInstance()->GetSkill(id)->GetName());
                    this->DrawMessage(mText, 32, 12, &mSkillMessage, false, 28, 51 + i * 16, 0, 0);
                    break;
                case 0:
                    mSkillMessage.Format(cSkillDatabase::GetInstance()->GetSkill(id)->GetName());
                    this->DrawMessage(mText, 32, 2, &mSkillMessage, false, 28, 51 + i * 16, 0, 0);
                    break;
            }
        }
    } else {
        Ability *abilities;
        s32 i;
        if (MenuManager::GetInstance()->GetMode() == 23) {
            u8 slot              = MenuManager::GetInstance()->GetCharacterSlot();
            cGuildManager *guild = cGuildManager::GetInstance();
            abilities            = guild->mRecruits[guild->mOrder[slot]].mSkills;
        } else {
            u8 slot   = MenuManager::GetInstance()->GetCharacterSlot();
            abilities = gGameData->GetUnit(slot)->mAbilities;
        }
        s32 y = 51;
        for (i = 0; i < 6; y += 16, ++i) {
            s32 index = mListPage * 6 + i;
            if (index >= mCount) {
                break;
            }
            u8 level = abilities[index].mLevel;
            if (level != 0xFF) {
                s32 id = abilities[index].mSkillId;
                sprintf(text, "Lv:%2d", level);
                this->DrawString(mText, 32, 0, text, 194, y, 0, 0);
                mSkillMessage.Format(cSkillDatabase::GetInstance()->GetSkill(id)->GetName());
                this->DrawMessage(mText, 32, 0, &mSkillMessage, false, 28, y, 0, 0);
            }
        }
    }
}

void cMainSkill::DrawDialogText() {
    char text[64];
    if (MenuManager::GetInstance()->mCharacterSource != 0) {
        return;
    }
    if (mDialog == 3) {
        s32 id = mUnlocked[mUnlockIndex];
        mSkillMessage.Format(cSkillDatabase::GetInstance()->GetSkill(id)->GetName());
        this->DrawMessage(mText, 32, 1, &mSkillMessage, false, 29, 42, 0, 0);
        MenuManager::GetInstance()->SetMenuMessage(38);
        this->DrawMessage(mText, 32, 1, &MenuManager::GetInstance()->mMenuMessage, false, 26, 66, 0, 0);
        return;
    }
    u8 slot               = MenuManager::GetInstance()->GetCharacterSlot();
    cCharacter *character = gCharacterManager->GetCharacter(slot);
    s32 id                = MenuManager::GetInstance()->mSkillId;
    s32 level             = character->mAbilities.GetSkillLevel(id);
    if (level != 0xFF) {
        sprintf(text, "Lv:%2d", level);
        this->DrawString(mText, 32, 1, text, 191, 42, 0, 0);
    }
    mSkillMessage.Format(cSkillDatabase::GetInstance()->GetSkill(id)->GetName());
    this->DrawMessage(mText, 32, 1, &mSkillMessage, false, 29, 42, 0, 0);
    if (mDialog == 2) {
        if (mKnown) {
            MenuManager::GetInstance()->SetMenuMessage(40);
        } else {
            MenuManager::GetInstance()->SetMenuMessage(39);
        }
        this->DrawMessage(mText, 32, 1, &MenuManager::GetInstance()->mMenuMessage, false, 26, 66, 0, 0);
        return;
    }
    if (mKnown) {
        MenuManager::GetInstance()->SetMenuMessage(37);
    } else {
        MenuManager::GetInstance()->SetMenuMessage(36);
    }
    this->DrawMessage(mText, 32, 1, &MenuManager::GetInstance()->mMenuMessage, false, 26, 66, 0, 0);
    s32 spacing = 24;
    s32 x       = 0;
    if (gGameData->mLanguage == 1) {
        spacing = 0;
        x       = 8;
    }
    MenuManager::GetInstance()->SetMenuMessage(134);
    s32 y = MenuManager::GetInstance()->GetButtonState(4) ? 151 : 150;
    this->DrawMessage(mText, 32, 0, &MenuManager::GetInstance()->mMenuMessage, false, 70 + x, y, 0, spacing);
    x = 0;
    if (gGameData->mLanguage == 1) {
        x = 12;
    }
    MenuManager::GetInstance()->SetMenuMessage(135);
    y = MenuManager::GetInstance()->GetButtonState(5) ? 151 : 150;
    this->DrawMessage(mText, 32, 0, &MenuManager::GetInstance()->mMenuMessage, false, 150 + x, y, 0, 0);
}

void cMainSkill::DrawButtons() {
    switch (mDialog) {
        case 0:
            this->DrawListButtons();
            break;
        case 1:
        case 2:
        case 3:
            this->DrawDialogButtons();
            break;
    }
}

void cMainSkill::DrawListButtons() {
    if (mCanLearn) {
        u8 button = MenuManager::GetInstance()->GetButtonState(1) ? 92 : 91;
        s32 y     = MenuManager::GetInstance()->GetButtonState(1);
        if (!this->CheckLearn(true)) {
            button = 145;
            y      = 0;
        }
        u8 palette = mObjPalette.mFirstPalette;
        u16 tile   = mObjChars.mTileOffset;
        s16 offset = MenuManager::GetInstance()->mButtons[1].mOffset;
        MenuManager::GetInstance()->GetMainOam()->DrawCell(&mCells, &mAnimations, 96, 152 + y + offset, tile, palette, 3,
                                                           button, 0);
    }
    if (mPageCount > 1) {
        if (MenuManager::GetInstance()->GetButtonState(2)) {
            DrawMainCell(&mCells, &mAnimations, 228, 24, mObjChars, mObjPalette, 2, 22, 0);
        } else {
            DrawMainAnimation(mNext, 228, 24, mObjChars, mObjPalette, 2);
        }
        if (MenuManager::GetInstance()->GetButtonState(3)) {
            DrawMainCell(&mCells, &mAnimations, 4, 24, mObjChars, mObjPalette, 2, 21, 0);
        } else {
            DrawMainAnimation(mPrevious, 4, 24, mObjChars, mObjPalette, 2);
        }
    }
    DrawMainCell(&mCells, &mAnimations, 196, 25, mObjChars, mObjPalette, 2, 136, 0);
    s32 sequence = MenuManager::GetInstance()->GetButtonState(0);
    DrawMainCell(&mCells, &mAnimations, 224, 176, mObjChars, mObjPalette, 2, (u8) sequence, 0);
    {
        u8 cursor            = mRow * 16 + 48;
        PaletteTiming timing = sPaletteTiming;
        if (++mFrameTimer >= timing.frames[mPaletteFrame]) {
            mFrameTimer = 0;
            if (++mPaletteFrame >= 8) {
                mPaletteFrame = 0;
            }
        }
        this->SetPaletteFrame(mPaletteFrame);
        DrawMainCell(&mCells, &mAnimations, 24, cursor, mObjChars, mObjPalette, 0x402, 137, 0);
    }
}

void cMainSkill::DrawDialogButtons() {
    if (mDialog == 2 || mDialog == 3) {
        DrawMainAnimation(mIcon, 228, 160, mObjChars, mObjPalette, 2);
        return;
    }
    {
        u8 sequence = MenuManager::GetInstance()->GetButtonState(4) ? 18 : 17;
        u8 palette  = mObjPalette.mFirstPalette;
        u16 tile    = mObjChars.mTileOffset;
        s32 y       = MenuManager::GetInstance()->GetButtonState(4) ? 145 : 144;
        MenuManager::GetInstance()->GetMainOam()->DrawCell(&mCells, &mAnimations, 64, y, tile, palette, 2, sequence, 0);
    }
    {
        u8 palette;
        u8 sequence = MenuManager::GetInstance()->GetButtonState(5) ? 18 : 17;
        palette     = mObjPalette.mFirstPalette;
        u16 tile    = mObjChars.mTileOffset;
        s32 y       = MenuManager::GetInstance()->GetButtonState(5) ? 145 : 144;
        MenuManager::GetInstance()->GetMainOam()->DrawCell(&mCells, &mAnimations, 144, y, tile, palette, 2, sequence, 0);
    }
}

void cMainSkill::ClearText() {
    MI_CpuClearFast(mText, sizeof(mText));
}

void cMainSkill::VBlank(s32 arg) {
    if (mState == 5 || mState == 6) {
        MI_CpuCopyFast(MenuManager::GetInstance()->GetMainOam()->mObjects, (void *) HW_OAM, HW_OAM_SIZE);
        MI_CpuCopyFast(mText, mTextChars.GetAddress(), sizeof(mText));
        MenuManager::GetInstance()->GetMainOam()->Clear();
    }
}

void cMainSkill::FreeGraphics() {
    if (!mObjChars.IsAllocated()) {
        return;
    }
    this->ClearText();
    MI_CpuCopyFast(mText, mTextChars.GetAddress(), sizeof(mText));
    mSkillBuffer.Free();
    MenuManager::GetInstance()->GetMainOam()->Clear();
    MI_CpuCopyFast(MenuManager::GetInstance()->GetMainOam()->mObjects, (void *) HW_OAM, HW_OAM_SIZE);
    mCells.Free();
    mAnimations.Free();
    MenuManager::GetInstance()->GetMainObj()->FreeChars(&mObjChars);
    MenuManager::GetInstance()->GetMainObjPalette()->FreePalette(&mObjPalette);
    MenuManager::GetInstance()->GetMainBg()->FreeChars(&mTextChars);
    MenuManager::GetInstance()->GetMainBg()->FreeChars(&mBgChars);
    MenuManager::GetInstance()->GetMainBg()->FreeChars(&mBg2Chars);
    MenuManager::GetInstance()->GetMainBgPalette()->FreePalette(&mTextPalette);
    MenuManager::GetInstance()->GetMainBgPalette()->FreePalette(&mBgPalette);
    MenuManager::GetInstance()->GetMainBg()->FreeScreen(&mBg1);
    MenuManager::GetInstance()->GetMainBg()->FreeScreen(&mBg2);
    MenuManager::GetInstance()->GetMainBg()->FreeScreen(&mBg3);
    mPalette.Free();
    GX_SetVisiblePlane(GX_PLANEMASK_NONE);
}

void cMainSkill::Release() {
    if (mSelf != NULL) {
        this->FreeGraphics();
        mSelf = NULL;
    }
}

void cMainSkill::ResetButtons() {
    if (MenuManager::GetInstance()->mButtonsEnabled) {
        MenuManager::GetInstance()->mPressedButton = 0xFF;
        MenuManager::GetInstance()->SetButtonState(0, 1, 0);
        MenuManager::GetInstance()->SetButtonState(1, 1, 0);
        MenuManager::GetInstance()->SetButtonState(2, 1, 0);
        MenuManager::GetInstance()->SetButtonState(3, 1, 0);
        MenuManager::GetInstance()->SetButtonState(4, 1, 0);
        MenuManager::GetInstance()->SetButtonState(5, 1, 0);
        MenuManager::GetInstance()->SetButtonState(12, 1, 0);
    }
}

u8 cMainSkill::HandleTouch(MenuTouch *touch, u8 result) {
    if (mState != 5) {
        return result;
    }
    bool multi = false;
    if (Multiplayer::GetInstance()) {
        multi = true;
        if (Multiplayer::GetInstance()->mMode != Multiplayer::MODE_LOCAL &&
            Multiplayer::GetInstance()->mMode != Multiplayer::MODE_WIFI) {
            multi = false;
        }
    }
    if (multi && MenuManager::GetInstance()->mTimeLeft == 0) {
        MenuManager::GetInstance()->ReturnToLobby();
        return result;
    }

    if (mDialog != 0) {
        return this->HandleDialog(touch, result);
    }
    if (this->HitButton(touch, 0)) {
        if ((touch->flags & 1) && !(touch->flags & 2)) {
            MenuManager::GetInstance()->SetButtonState(0, 1, 1);
            MenuManager::GetInstance()->mPressedButton = 0;
            result                                     = 1;
        }
        if ((touch->flags & 4) && MenuManager::GetInstance()->mPressedButton == 0) {
            MenuManager::GetInstance()->SetButtonState(0, 1, 0);
            MenuManager::GetInstance()->mTransition = 8;
            switch (MenuManager::GetInstance()->GetMode()) {
                case 17:
                    MenuManager::GetInstance()->GetSubMenu()->mNextMenuId = 1;
                    MenuManager::GetInstance()->GetSubMenu()->Close();
                    MenuManager::GetInstance()->GetMainMenu()->mNextMenuId = 27;
                    MenuManager::GetInstance()->GetMainMenu()->Close();
                    MenuManager::GetInstance()->SetMode(15);
                    break;
                case 23:
                    MenuManager::GetInstance()->GetSubMenu()->mNextMenuId = 1;
                    MenuManager::GetInstance()->GetSubMenu()->Close();
                    MenuManager::GetInstance()->GetMainMenu()->mNextMenuId = 27;
                    MenuManager::GetInstance()->GetMainMenu()->Close();
                    MenuManager::GetInstance()->SetMode(21);
                    break;
                case 36:
                    MenuManager::GetInstance()->GetSubMenu()->mNextMenuId = 1;
                    MenuManager::GetInstance()->GetSubMenu()->Close();
                    MenuManager::GetInstance()->GetMainMenu()->mNextMenuId = 27;
                    MenuManager::GetInstance()->GetMainMenu()->Close();
                    MenuManager::GetInstance()->SetMode(34);
                    break;
                default:
                    if (MenuManager::GetInstance()->mPreviousMainMenuId == 11) {
                        MenuManager::GetInstance()->GetMainMenu()->mNextMenuId = 11;
                        MenuManager::GetInstance()->GetMainMenu()->Close();
                        MenuManager::GetInstance()->GetSubMenu()->mNextMenuId = 1;
                        MenuManager::GetInstance()->GetSubMenu()->Close();
                    } else {
                        MenuManager::GetInstance()->GetSubMenu()->mNextMenuId = 1;
                        MenuManager::GetInstance()->GetSubMenu()->Close();
                        MenuManager::GetInstance()->GetMainMenu()->mNextMenuId = 27;
                        MenuManager::GetInstance()->GetMainMenu()->Close();
                    }
                    break;
            }
            gSoundManager->PlaySound(1);
        }
    }
    if (mCanLearn && this->HitButton(touch, 1)) {
        if ((touch->flags & 1) && !(touch->flags & 2)) {
            MenuManager::GetInstance()->SetButtonState(1, 1, 1);
            MenuManager::GetInstance()->mPressedButton = 1;
            result                                     = 1;
        }
        if ((touch->flags & 4) && MenuManager::GetInstance()->mPressedButton == 1) {
            MenuManager::GetInstance()->ClearButtons();
            MenuManager::GetInstance()->SetButtonState(1, 1, 0);
            this->CheckLearn(false);
            return result;
        }
    }
    if (mPageCount > 1) {
        if (this->HitButton(touch, 2)) {
            if ((touch->flags & 1) && !(touch->flags & 2)) {
                MenuManager::GetInstance()->SetButtonState(2, 1, 1);
                MenuManager::GetInstance()->mPressedButton = 2;
                result                                     = 1;
            }
            if ((touch->flags & 4) && MenuManager::GetInstance()->mPressedButton == 2) {
                MenuManager::GetInstance()->ClearButtons();
                MenuManager::GetInstance()->SetButtonState(2, 1, 0);
                mListPage = (mListPage + 1) % mPageCount;
                this->ChangePage();
                gSoundManager->PlaySound(0);
            }
        }
        if (this->HitButton(touch, 3)) {
            if ((touch->flags & 1) && !(touch->flags & 2)) {
                MenuManager::GetInstance()->SetButtonState(3, 1, 1);
                MenuManager::GetInstance()->mPressedButton = 3;
                result                                     = 1;
            }
            if ((touch->flags & 4) && MenuManager::GetInstance()->mPressedButton == 3) {
                MenuManager::GetInstance()->ClearButtons();
                MenuManager::GetInstance()->SetButtonState(3, 1, 0);
                mListPage = (mListPage + mPageCount - 1) % mPageCount;
                this->ChangePage();
                gSoundManager->PlaySound(0);
            }
        }
    }
    for (s32 i = 0; i < 6; ++i) {
        if (this->HitButton(touch, i + 6)) {
            if ((touch->flags & 1) && !(touch->flags & 2)) {
                MenuManager::GetInstance()->mPressedButton = i + 6;
                result                                     = 1;
            }
            if ((touch->flags & 4) && MenuManager::GetInstance()->mPressedButton == i + 6) {
                MenuManager::GetInstance()->ClearButtons();
                if (mRow == i) {
                    if (mCanLearn) {
                        this->CheckLearn(false);
                        return result;
                    }
                } else {
                    mRow = i;
                    this->UpdateDetails();
                    gSoundManager->PlaySound(3);
                }
            }
        }
    }
    return result;
}

u8 cMainSkill::HandleDialog(MenuTouch *touch, u8 result) {
    if (mDialog == 2 || mDialog == 3) {
        if ((touch->flags & 1) && !(touch->flags & 2)) {
            if (mUnlockCount <= 0) {
                this->CloseDialog();
                gSoundManager->PlaySound(0);
                return 0;
            }
            if (mDialog == 3) {
                if (++mUnlockIndex >= mUnlockCount) {
                    this->CloseDialog();
                    gSoundManager->PlaySound(0);
                    return 0;
                }
                this->ShowUnlock();
            } else {
                mDialog = 3;
                this->ShowUnlock();
            }
        }
        return 0;
    }
    if (this->HitButton(touch, 4)) {
        if ((touch->flags & 1) && !(touch->flags & 2)) {
            MenuManager::GetInstance()->SetButtonState(4, 1, 1);
            MenuManager::GetInstance()->mPressedButton = 4;
            result                                     = 1;
        }
        if ((touch->flags & 4) && MenuManager::GetInstance()->mPressedButton == 4) {
            MenuManager::GetInstance()->ClearButtons();
            MenuManager::GetInstance()->SetButtonState(4, 1, 0);
            this->LearnSkill();
            mDialog = 2;
            gSoundManager->PlaySound(0);
        }
    }
    if (this->HitButton(touch, 5)) {
        if ((touch->flags & 1) && !(touch->flags & 2)) {
            MenuManager::GetInstance()->SetButtonState(5, 1, 1);
            MenuManager::GetInstance()->mPressedButton = 5;
            result                                     = 1;
        }
        if ((touch->flags & 4) && MenuManager::GetInstance()->mPressedButton == 5) {
            MenuManager::GetInstance()->ClearButtons();
            MenuManager::GetInstance()->SetButtonState(5, 1, 0);
            this->CloseDialog();
            gSoundManager->PlaySound(1);
        }
    }
    return result;
}

bool cMainSkill::HitButton(MenuTouch *touch, u8 index) {
    return HitMenuButton(sButtons, touch, index);
}

bool cMainSkill::CancelButton(MenuTouch *touch, u8 index) {
    return CancelMenuButton(*this, sButtons, touch, index);
}

void cMainSkill::SetPaletteFrame(u8 frame) {
    if (mCurrentPalette != frame) {
        mCurrentPalette = frame;
        MI_CpuCopy8((u8 *) mPalette.mData->pRawData + mCurrentPalette * 32, mPaletteAddress, 18);
    }
}

void cMainSkill::InitSelection() {
    s32 source = MenuManager::GetInstance()->mCharacterSource;
    s32 job;
    if (source == 0) {
        u8 slot               = MenuManager::GetInstance()->GetCharacterSlot();
        cCharacter *character = gCharacterManager->GetCharacter(slot);
        if (character) {
            s32 local = 0;
            if (Multiplayer::GetInstance()) {
                local = Multiplayer::GetInstance()->GetLocalId();
            }
            if (character->mId == local) {
                character->mStats.mJobLevelsGained = 0;
            }
        }
        job = character->mJob;
    } else if (source == 2) {
        u8 slot              = MenuManager::GetInstance()->GetCharacterSlot();
        cGuildManager *guild = cGuildManager::GetInstance();
        job                  = guild->mRecruits[guild->mOrder[slot]].mAppearance.mJob % 17;
    } else {
        u8 slot = MenuManager::GetInstance()->GetCharacterSlot();
        job     = gGameData->GetUnit(slot)->mAppearance.mJob % 17;
    }
    if (mCanLearn) {
        mCount     = gJobData.GetSkillCount(job) - mHiddenCount;
        mRows      = 6;
        mRow       = 0;
        mPageCount = (mCount - 1) / 6 + 1;
        mListPage  = 0;
    }
    this->UpdateDetails();
}

void cMainSkill::ResetPage() {
    mRow                                = 0;
    MenuManager::GetInstance()->mItemId = 0;
    mRows                               = 0;
    for (s32 i = mListPage * 6; i < (mListPage + 1) * 6; ++i) {
        ++mRows;
        if (mRows >= mCount || i >= mCount) {
            break;
        }
    }
    if (mRows == 0) {
        MenuManager::GetInstance()->mItemId = 0xFF;
    }
}

void cMainSkill::UpdateDetails() {
    s32 index = mListPage * 6 + mRow;
    if (index < mCount) {
        MenuManager::GetInstance()->mItemId     = index;
        s32 timer                               = mNoPoints ? 0 : 1;
        MenuManager::GetInstance()->mNoticeTime = timer;
    } else {
        MenuManager::GetInstance()->mItemId     = 0xFF;
        s32 timer                               = mNoPoints ? 0 : (mCount != 0 ? 1 : 0);
        MenuManager::GetInstance()->mNoticeTime = timer;
    }
    if (mCanLearn) {
        this->UpdateSkill();
    } else {
        mAvailable = true;
        if (MenuManager::GetInstance()->mItemId == 0xFF) {
            MenuManager::GetInstance()->mSkillId = 0xFF;
        } else {
            s32 id;
            Ability *abilities;
            if (MenuManager::GetInstance()->GetMode() == 23) {
                u8 slot              = MenuManager::GetInstance()->GetCharacterSlot();
                cGuildManager *guild = cGuildManager::GetInstance();
                abilities            = guild->mRecruits[guild->mOrder[slot]].mSkills;
            } else {
                u8 slot   = MenuManager::GetInstance()->GetCharacterSlot();
                abilities = gGameData->GetUnit(slot)->mAbilities;
            }
            s16 selected                         = MenuManager::GetInstance()->mItemId;
            id                                   = abilities[selected].mSkillId;
            MenuManager::GetInstance()->mSkillId = id;
            cFieldDetails *details               = this->GetDetails();
            details->SetSkillLevel(abilities[selected].mLevel - 1);
        }
    }
    this->RefreshDetails();
}

void cMainSkill::UpdateSkill() {
    mKnown     = false;
    mAvailable = false;
    this->GetDetails()->SetSkillLevel(0xFF);
    if (MenuManager::GetInstance()->mItemId == 0xFF) {
        MenuManager::GetInstance()->mSkillId = 0xFF;
        return;
    }
    s32 job;
    s32 source = MenuManager::GetInstance()->mCharacterSource;
    if (source == 0) {
        u8 slot = MenuManager::GetInstance()->GetCharacterSlot();
        job     = gCharacterManager->GetCharacter(slot)->mJob;
    } else if (source == 2) {
        u8 slot              = MenuManager::GetInstance()->GetCharacterSlot();
        cGuildManager *guild = cGuildManager::GetInstance();
        job                  = guild->mRecruits[guild->mOrder[slot]].mAppearance.mJob % 17;
    } else {
        u8 slot = MenuManager::GetInstance()->GetCharacterSlot();
        job     = gGameData->GetUnit(slot)->mAppearance.mJob % 17;
    }
    s32 id                               = gJobData.GetSkillId(job, (u8) MenuManager::GetInstance()->mItemId);
    MenuManager::GetInstance()->mSkillId = id;
    s32 level;
    if (source == 0) {
        u8 slot = MenuManager::GetInstance()->GetCharacterSlot();
        level   = gCharacterManager->GetCharacter(slot)->mAbilities.GetSkillLevel(id);
    } else if (source == 2) {
        level = 3;
    } else {
        u8 slot                              = MenuManager::GetInstance()->GetCharacterSlot();
        Ability *abilities                   = gGameData->GetUnit(slot)->mAbilities;
        MenuManager::GetInstance()->mSkillId = id;
        level                                = 0xFF;
        for (u32 i = 0; i < 26; ++i) {
            if (id == abilities[i].mSkillId) {
                level = abilities[i].mLevel;
                break;
            }
        }
    }
    if (level != 0xFF) {
        mKnown = true;
        this->GetDetails()->SetSkillLevel(level - 1);
    } else {
        this->GetDetails()->SetSkillLevel(0xEF);
    }
    s32 index = MenuManager::GetInstance()->mItemId;
    u8 state  = cSkillInfo::GetInstance()->mSkillStates[index];
    if (state >= 1 && state <= 3) {
        mAvailable = true;
    }
}

void cMainSkill::RefreshDetails() {
    if (MenuManager::GetInstance()->mSkillId == 0xFF) {
        this->GetDetails()->ShowSkill(7);
    } else if (mKnown || mAvailable) {
        this->GetDetails()->ShowSkill(7);
    } else {
        this->GetDetails()->ShowSkill(6);
    }
}

void cMainSkill::ChangePage() {
    this->ResetPage();
    this->UpdateDetails();
}

void cMainSkill::LoadSkillBackground() {
    cBuffer buffer(0);
    buffer.Load(gGameData->Get2DPath("/down_menu/bg/sis1515_skli_bg1_nsc.bin"));
    {
        cNsc file(buffer.mData);
        CopyBgScreen(file, mBg3, mBgChars, mBgPalette, 3, false);
    }
    buffer.Free();
}

void cMainSkill::LoadConfirmBackground() {
    cBuffer buffer(0);
    buffer.Load(gGameData->Get2DPath("/down_menu/bg/sis150b_shih_bg1_nsc.bin"));
    {
        cNsc file(buffer.mData);
        CopyBgScreen(file, mBg3, mBgChars, mBgPalette, 3, false);
    }
    buffer.Free();
}

bool cMainSkill::CheckLearn(bool checkOnly) {
    if (MenuManager::GetInstance()->mSkillId == 0xFF) {
        if (!checkOnly) {
            gSoundManager->PlaySound(2);
        }
        return false;
    }
    if (!mAvailable) {
        if (!checkOnly) {
            gSoundManager->PlaySound(2);
            s32 index = MenuManager::GetInstance()->mItemId;
            u8 state  = cSkillInfo::GetInstance()->mSkillStates[index];
            if (state == 0) {
                MenuManager::GetInstance()->mNotice     = 18;
                MenuManager::GetInstance()->mNoticeTime = 120;
            } else if (state == 4) {
                MenuManager::GetInstance()->mNotice     = 19;
                MenuManager::GetInstance()->mNoticeTime = 120;
            }
        }
        return false;
    }
    if (mNoPoints) {
        if (!checkOnly) {
            gSoundManager->PlaySound(2);
            MenuManager::GetInstance()->mNotice     = 17;
            MenuManager::GetInstance()->mNoticeTime = 120;
        }
        return false;
    }
    if (checkOnly) {
        return true;
    }
    MenuManager::GetInstance()->GetMainMenu()->mState = 10;
    MenuManager::GetInstance()->mTransition           = 10;
    FadeManager::GetInstance()->FadeOut(true, false, false, 4);
    mClosingDialog = 0;
    gSoundManager->PlaySound(0);
    return true;
}

void cMainSkill::CloseDialog() {
    MenuManager::GetInstance()->GetMainMenu()->mState = 10;
    MenuManager::GetInstance()->mTransition           = 10;
    FadeManager::GetInstance()->FadeOut(true, true, false, 4);
    mClosingDialog = 1;
}

void cMainSkill::LearnSkill() {
    u8 slot                              = MenuManager::GetInstance()->GetCharacterSlot();
    cCharacter *character                = gCharacterManager->GetCharacter(slot);
    s32 id                               = gJobData.GetSkillId(character->mJob, (u8) MenuManager::GetInstance()->mItemId);
    MenuManager::GetInstance()->mSkillId = id;
    s32 level                            = character->mAbilities.GetSkillLevel(id);
    u16 uses                             = character->mAbilities.GetSkillUses(id);
    if (level == 0xFF) {
        level = 0;
        this->GetDetails()->SetSkillLevel(0);
        this->GetDetails()->ShowSkill(7);
    }
    s32 job           = character->mJob;
    s32 person        = character->mPerson;
    MenuManager *menu = MenuManager::GetInstance();
    character->mAbilities.AddSkill(id, level + 1, (u8) menu->mItemId, person, job, uses);
    gCharacterManager->SaveUnit(character->mId);
    this->FindUnlocks(id, level + 1);
    character->mStats.AddSkillPoints(-1);
    this->UpdateSkillStates();
    Inventory::GetInstance()->UpdateStackLimit();
    u8 page, button;
    ShortcutManager::GetInstance()->Find(&page, &button, 0, (u8) id);
    if (page != 3 && button != 4) {
        ShortcutManager *shortcuts = ShortcutManager::GetInstance();
        shortcuts->Set(page, button, 0, (u8) id, (u8) level, 0, 1);
    }
}

void cMainSkill::ResetUnlocks() {
    mUnlockCount = 0;
    mUnlockIndex = 0;
    for (s32 i = 0; i < 6; ++i) {
        mUnlocked[i] = 0xFF;
    }
    if (mCanLearn) {
        mNoPoints             = false;
        u8 slot               = MenuManager::GetInstance()->GetCharacterSlot();
        cCharacter *character = gCharacterManager->GetCharacter(slot);
        if (character && character->mStats.mBase.mSkillPoints == 0) {
            mNoPoints = true;
        }
    }
}

bool cMainSkill::FindUnlocks(s32 id, s32 level) {
    s32 job;
    bool found;
    s32 i;
    s32 count             = cSkillInfo::GetInstance()->mSkillCount;
    u8 slot               = MenuManager::GetInstance()->GetCharacterSlot();
    cCharacter *character = gCharacterManager->GetCharacter(slot);
    job                   = character->mJob;
    found                 = false;
    mUnlockIndex          = 0;
    mUnlockCount          = 0;
    for (i = 0; i < count; ++i) {
        if (cSkillInfo::GetInstance()->mSkillStates[i] == 0) {
            s32 skill = gJobData.GetSkillId(job, (u8) i);
            if (skill != 0xFF && cSkillInfo::GetInstance()->CheckRequirements(skill, &character->mAbilities, job) == 1) {
                mUnlocked[mUnlockCount++] = skill;
                found                     = true;
            }
        }
    }
    return found;
}

void cMainSkill::ShowUnlock() {
    s32 id                               = mUnlocked[mUnlockIndex];
    MenuManager::GetInstance()->mSkillId = id;
    this->GetDetails()->SetSkillLevel(0xEF);
    this->GetDetails()->ShowSkill(7);
    gSoundManager->PlaySound(61);
}

void cMainSkill::UpdateSkillStates() {
    s32 i;
    if (!mCanLearn) {
        return;
    }
    s16 count             = cSkillInfo::GetInstance()->mSkillCount;
    u8 slot               = MenuManager::GetInstance()->GetCharacterSlot();
    s32 job               = gCharacterManager->GetCharacter(slot)->mJob;
    u8 current            = MenuManager::GetInstance()->GetCharacterSlot();
    cCharacter *character = gCharacterManager->GetCharacter(current);
    mHiddenCount          = 0;
    for (i = 0; i < count; ++i) {
        s32 id    = gJobData.GetSkillId(job, (u8) i);
        s32 level = character->mAbilities.GetSkillLevel(id);
        if (level == 0xFF) {
            s32 currentJob                             = character->mJob;
            cSkillInfo *info                           = cSkillInfo::GetInstance();
            s32 state                                  = info->CheckRequirements(id, &character->mAbilities, currentJob);
            cSkillInfo::GetInstance()->mSkillStates[i] = state;
            if (state == 6) {
                ++mHiddenCount;
            }
        } else if (level < cSkillDatabase::GetInstance()->GetSkill(id)->GetMaxLevel()) {
            cSkillInfo::GetInstance()->mSkillStates[i] = 3;
        } else {
            cSkillInfo::GetInstance()->mSkillStates[i] = 4;
        }
    }
}
