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

static const MenuRect sButtons[] = {
    {224, 176, 255, 192}, {176, 24, 207, 39},  {28, 24, 87, 43},    {88, 24, 147, 43}, {96, 152, 159, 175},
    {228, 24, 255, 40},   {0, 24, 27, 40},     {24, 48, 231, 63},   {24, 64, 231, 79}, {24, 80, 231, 95},
    {24, 96, 231, 111},   {24, 112, 231, 127}, {24, 128, 231, 143},
};

static const PaletteTiming sPaletteTiming = {{11, 9, 9, 9, 35, 9, 9, 9}};

class cMainSetShortcut : public cFieldMenuMode {
public:
    /* 0020 */ cMainSetShortcut *mSelf;
    /* 0024 */ u8 mUnk_24;
    /* 0025 */ bool mBackgroundLoaded;
    /* 0026 */ u8 mUnk_26[2];
    /* 0028 */ u8 mUnk_28;
    /* 0029 */ u8 mListPage;
    /* 002A */ u8 mPageCount;
    /* 002B */ u8 mRow;
    /* 002C */ u8 mRows;
    /* 002D */ u8 mCount;
    /* 0030 */ Ability *mAbilities;
    /* 0034 */ u8 mSkillCount;
    /* 0035 */ u8 mPaletteFrame;
    /* 0036 */ u16 mFrameTimer;
    /* 0038 */ cNtrPltRamBlk mTextPalette;
    /* 0058 */ cNtrBgChrVrmBlk mTextChars;
    /* 007C */ u8 mText[32 * 24 * 32];
    /* 607C */ cNtrObjChrVrmBlk mObjChars;
    /* 60A0 */ cNtrPltRamBlk mObjPalette;
    /* 60C0 */ MenuCells mCells;
    /* 60D8 */ MenuAnimations mAnimations;
    /* 60F0 */ cG2DCellAnim mNext;
    /* 615C */ cG2DCellAnim mPrevious;
    /* 61C8 */ cNtrBgScrVrmBlk mBg1;
    /* 61F4 */ cNtrBgScrVrmBlk mBg2;
    /* 6220 */ cNtrBgScrVrmBlk mBg3;
    /* 624C */ cNtrBgChrVrmBlk mBgChars;
    /* 6270 */ cNtrBgChrVrmBlk mBg2Chars;
    /* 6294 */ cNtrPltRamBlk mBgPalette;
    /* 62B4 */ MenuPalette mPalette;
    /* 62CC */ u16 *mPaletteAddress;
    /* 62D0 */ u8 mCurrentPalette;
    /* 62D4 */ cMessage mSkillMessage;
    /* 62FC */ cBuffer mSkillBuffer;
    /* 6308 */ cMessage mItemMessage;
    /* 6330 */ cBuffer mItemBuffer;
    /* 633C */

    cMainSetShortcut();
    virtual ~cMainSetShortcut();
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
    void DrawButtons();
    void ClearText();
    void DrawNotice();
    void DrawSkills();
    void DrawItems();
    void SetPaletteFrame(u8 frame);
    void ReturnToShortcuts();
    void AssignShortcut();
    u8 GetCurrentShortcut();
    void SelectSkills();
    void SelectItems();
    void ResetPage();
    bool SelectEntry(s32 id);
    bool ClearDuplicate(u8 id, u8 page, u8 slot);
    void UpdateDetails(bool changeTab);
    void LoadSkillBackground();
    void LoadItemBackground();

    cFieldDetails *GetDetails() {
        return static_cast<cFieldDetails *>(MenuManager::GetInstance()->GetSubMenu());
    }
};
CHECK_MENU_SIZE(cMainSetShortcut);

cMainSetShortcut::cMainSetShortcut() :
    mSkillMessage(40 * gGameData->GetTextCapacityMultiplier()),
    mSkillBuffer(0),
    mItemMessage(40 * gGameData->GetTextCapacityMultiplier()),
    mItemBuffer(0) {
    mSelf                                       = this;
    mMenuId                                     = 15;
    mNextMenuId                                 = 15;
    mState                                      = 0;
    mFrameTimer                                 = 0;
    mPaletteFrame                               = 0;
    mListPage                                   = 0;
    mPageCount                                  = 0;
    mRow                                        = 0;
    mRows                                       = 0;
    mCount                                      = 0;
    mUnk_28                                     = 0xFF;
    mBackgroundLoaded                           = false;
    MenuManager::GetInstance()->mDetailCategory = 7;
    MenuManager::GetInstance()->mEquipped       = false;
    mAbilities                                  = NULL;
}

cMainSetShortcut::~cMainSetShortcut() {
    if (mAbilities) {
        delete[] mAbilities;
        mAbilities = NULL;
    }
    this->Release();
}

void cMainSetShortcut::InitGraphics() {
    GX_SetVisibleWnd(GX_WNDMASK_NONE);
    GX_SetVisiblePlane(GX_PLANEMASK_BG1 | GX_PLANEMASK_BG2 | GX_PLANEMASK_BG3 | GX_PLANEMASK_OBJ);
    GX_SetOBJVRamModeChar(GX_OBJVRAMMODE_CHAR_1D_32K);
    G2_SetBG1Priority(1);
    G2_BG1Mosaic(FALSE);
    G2_SetBG1Control(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0x0000, GX_BG_CHARBASE_0x00000,
                     GX_BG_EXTPLTT_01);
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

void cMainSetShortcut::AllocateScreens() {
    MenuManager::GetInstance()->GetMainBg()->AllocateScreen(&mBg1, 1, 0, 24, 0, 0, 0, 0);
    MenuManager::GetInstance()->GetMainBg()->AllocateScreen(&mBg2, 2, 0, 24, 0, 0, 5, 1);
    MenuManager::GetInstance()->GetMainBg()->AllocateScreen(&mBg3, 3, 0, 24, 0, 0, 4, 2);
    MI_CpuClearFast(mText, sizeof(mText));
    mRedraw = true;
}

void cMainSetShortcut::LoadGraphics() {
    MI_CpuClear8((void *) HW_DB_BG_PLTT, HW_DB_BG_PLTT_SIZE);
    MenuManager::GetInstance()->GetMainBg()->AllocateTiles(&mTextChars, 2, 32 * 24);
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
    mNext.Init(mCells.mData, mAnimations.mData, NULL);
    mNext.SetSequence(19, true);
    mPrevious.Init(mCells.mData, mAnimations.mData, NULL);
    mPrevious.SetSequence(20, true);
    cFile::ChangeDir(gGameData->Get2DPath("/down_menu/bg"));
    cBuffer buffer(0);
    {
        buffer.Load("sis1506_menu_bg_ncl.bin");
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
    mBackgroundLoaded = true;
    this->LoadPalette(&mTextPalette, gGameData->GetLocalizedPath("font.NCLR", 0));
    u16 *map = (u16 *) mBg1.GetAddress();
    u16 tile = mTextChars.GetTileOffset(1) | (mTextPalette.mFirstPalette << 12);
    for (u16 i = 0; i < 32 * 24; ++i) {
        map[i] = i + tile;
    }
    if (!mSkillBuffer.mData) {
        mSkillBuffer.LoadFile(gGameData->GetLocalizedPath("msg_skill_sub.msg", 0));
        mSkillMessage.SetData(mSkillBuffer.mData);
        mSkillMessage.SetMessage(0);
        this->ResetText();
        mSkillMessage.mLineSpacing = 4;
    }
    if (!mItemBuffer.mData) {
        mItemBuffer.LoadFile(gGameData->GetLocalizedPath("msg_consumption.msg", 0));
        mItemMessage.SetData(mItemBuffer.mData);
        mItemMessage.SetMessage(0);
        this->ResetText();
        mItemMessage.mLineSpacing = 4;
    }
}

void cMainSetShortcut::Init() {
    if (mState != 0) {
        return;
    }
    this->InitGraphics();
    this->AllocateScreens();
    this->LoadGraphics();
    MenuManager::GetInstance()->ResetTime();
    mState                                          = 6;
    MenuManager::GetInstance()->mButtons[4].mOffset = -32;
    u8 slot                                         = MenuManager::GetInstance()->GetCharacterSlot();
    cCharacter *character                           = gCharacterManager->GetCharacter(slot);
    mSkillCount                                     = character->mAbilities.mCounts[0];
    if (mSkillCount) {
        mAbilities = new(0, NULL, 0) Ability[mSkillCount];
        character->mAbilities.CopyAbilities(mAbilities, 0);
    }
    for (u8 i = 0; i < 3; ++i) {
        MenuManager::GetInstance()->mPartyStatsUp[i]   = 0;
        MenuManager::GetInstance()->mPartyStatsDown[i] = 0;
        MenuManager::GetInstance()->mPartyEquipped[i]  = 0;
        MenuManager::GetInstance()->mPartyEnabled[i]   = 1;
    }
}

s32 cMainSetShortcut::Update(fx32 step) {
    switch (mState) {
        case 0:
            this->Init();
            break;
        case 1:
        case 2:
        case 3:
        case 4:
        case 9:
        case 10:
            break;
        case 6: {
            u8 id = this->GetCurrentShortcut();
            if (MenuManager::GetInstance()->mDetailCategory == 7) {
                this->LoadSkillBackground();
                this->SelectSkills();
                if (id != 0xFF) {
                    this->SelectEntry(id);
                }
                this->GetDetails()->AllocateIcons();
                this->GetDetails()->LoadSkillBackground();
                this->UpdateDetails(false);
            } else {
                this->LoadItemBackground();
                this->SelectItems();
                if (id != 0xFF) {
                    this->SelectEntry(id);
                }
                this->GetDetails()->AllocateIcons();
                this->GetDetails()->LoadItemBackground();
                this->GetDetails()->LoadIcons(2);
                this->UpdateDetails(false);
            }
            break;
        }
        case 7:
            mState = 8;
            break;
        case 8:
            return 60;
        case 5:
            MenuManager::GetInstance()->UpdateTime();
            mNext.Tick(FX32_ONE);
            mPrevious.Tick(FX32_ONE);
            if (MenuManager::GetInstance()->mNoticeTime > 0 && MenuManager::GetInstance()->TickMessage()) {
                MenuManager::GetInstance()->mNotice = 0;
            }
            MenuManager::GetInstance()->SlideButtons(4);
            break;
    }
    return 15;
}

s32 cMainSetShortcut::Draw() {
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

void cMainSetShortcut::LoadPalette(cNtrPltRamBlk *block, const char *path) {
    LoadMainPalette(block, path);
}

void cMainSetShortcut::DrawText() {
    MenuManager::GetInstance()->SetMenuMessage(84);
    this->DrawMessage(mText, 32, 1, &MenuManager::GetInstance()->mMenuMessage, false, 10, 2, 0, 0);
    this->DrawNotice();
    switch (MenuManager::GetInstance()->mDetailCategory) {
        case 7:
            this->DrawSkills();
            break;
        case 0:
            this->DrawItems();
            break;
    }
    MenuManager::GetInstance()->SetMenuMessage(151);
    this->DrawMessage(mText, 32, 0, &MenuManager::GetInstance()->mMenuMessage, false, 42, 28, 0, 0);
    MenuManager::GetInstance()->SetMenuMessage(127);
    this->DrawMessage(mText, 32, 0, &MenuManager::GetInstance()->mMenuMessage, false, 102, 28, 0, 0);
    if (!MenuManager::GetInstance()->mButtons[4].mOffset) {
        MenuManager::GetInstance()->SetMenuMessage(152);
        u16 y = 0;
        if (MenuManager::GetInstance()->mItemId != 0xFF) {
            y = MenuManager::GetInstance()->GetButtonState(4);
        }
        s32 x = 0;
        if (gGameData->mLanguage == 1) {
            x = 9;
        }
        this->DrawMessage(mText, 32, 0, &MenuManager::GetInstance()->mMenuMessage, false, 110 + x, 156 + y, 0, 0);
    }
}

void cMainSetShortcut::DrawNotice() {
    s32 id, color;
    switch (MenuManager::GetInstance()->mNotice) {
        case 1:
            color = 12;
            id    = 238;
            break;
        case 6:
            color = 12;
            id    = 252;
            break;
        default:
            color = 0;
            if (MenuManager::GetInstance()->mDetailCategory == 7) {
                id = 250;
            } else {
                id = 251;
            }
            break;
    }
    MenuManager::GetInstance()->SetMenuMessage(id);
    this->DrawMessage(mText, 32, color, &MenuManager::GetInstance()->mMenuMessage, false, 10, 178, 0, 0);
}

void cMainSetShortcut::DrawSkills() {
    char text[64];
    sprintf(text, "%d/%d", mListPage + 1, mPageCount);
    this->DrawString(mText, 32, 1, text, 204, 27, 0, 0);
    for (s32 i = mListPage * 6; i < mListPage * 6 + mRows; ++i) {
        if (i >= mCount) {
            break;
        }
        s16 id           = mAbilities[i].mSkillId;
        const char *name = cSkillDatabase::GetInstance()->GetSkill(id)->GetName();
        mSkillMessage.Format(name);
        this->DrawMessage(mText, 32, 0, &mSkillMessage, false, 28, 51 + i % 6 * 16, 0, 0);
        sprintf(text, "Lv:%2d", mAbilities[i].mLevel);
        this->DrawString(mText, 32, 0, text, 194, 51 + i % 6 * 16, 0, 0);
    }
}

void cMainSetShortcut::DrawItems() {
    char text[64];
    sprintf(text, "%d/%d", mListPage + 1, mPageCount);
    this->DrawString(mText, 32, 1, text, 204, 27, 0, 0);
    for (s32 i = mListPage * 6; i < mListPage * 6 + mRows; ++i) {
        if (i >= mCount) {
            break;
        }
        mItemMessage.SetMessage(Inventory::GetInstance()->GetItemId(ITEM_CONSUMPTION, i, 1));
        this->DrawMessage(mText, 32, 0, &mItemMessage, false, 29, 51 + i % 6 * 16, 0, 0);
        s32 count            = Inventory::GetInstance()->GetItemCount(ITEM_CONSUMPTION, i, 1);
        s32 id               = Inventory::GetInstance()->GetItemId(ITEM_CONSUMPTION, i, 1);
        Inventory *inventory = Inventory::GetInstance();
        s32 limit            = inventory->GetMaxQuantity(ITEM_CONSUMPTION, id, 1);
        sprintf(text, "%2d", count);
        MenuManager *menu = MenuManager::GetInstance();
        s32 color         = menu->GetQuantityColor(count, limit);
        this->DrawString(mText, 32, color, text, 215, 51 + i % 6 * 16, 0, 0);
    }
}

void cMainSetShortcut::DrawButtons() {
    s32 sequence = MenuManager::GetInstance()->mDetailCategory == 7 ? 111 : 110;
    DrawMainCell(&mCells, &mAnimations, 28, 24, mObjChars, mObjPalette, 2, (u8) sequence, 0);
    sequence = MenuManager::GetInstance()->mDetailCategory == 0 ? 111 : 110;
    DrawMainCell(&mCells, &mAnimations, 88, 24, mObjChars, mObjPalette, 2, (u8) sequence, 0);
    u8 button;
    s32 y;
    if (MenuManager::GetInstance()->mItemId != 0xFF) {
        button = MenuManager::GetInstance()->GetButtonState(4) ? 92 : 91;
        y      = MenuManager::GetInstance()->GetButtonState(4);
    } else {
        button = 145;
        y      = 0;
    }
    u8 palette = mObjPalette.mFirstPalette;
    u16 tile   = mObjChars.mTileOffset;
    s16 offset = MenuManager::GetInstance()->mButtons[4].mOffset;
    MenuManager::GetInstance()->GetMainOam()->DrawCell(&mCells, &mAnimations, 96, 152 + y + offset, tile, palette, 3, button,
                                                       0);
    if (mPageCount > 1) {
        if (MenuManager::GetInstance()->GetButtonState(5)) {
            DrawMainCell(&mCells, &mAnimations, 228, 24, mObjChars, mObjPalette, 2, 22, 0);
        } else {
            DrawMainAnimation(mNext, 228, 24, mObjChars, mObjPalette, 2);
        }
        if (MenuManager::GetInstance()->GetButtonState(6)) {
            DrawMainCell(&mCells, &mAnimations, 4, 24, mObjChars, mObjPalette, 2, 21, 0);
        } else {
            DrawMainAnimation(mPrevious, 4, 24, mObjChars, mObjPalette, 2);
        }
    }
    DrawMainCell(&mCells, &mAnimations, 196, 25, mObjChars, mObjPalette, 2, 136, 0);
    sequence = MenuManager::GetInstance()->GetButtonState(0);
    DrawMainCell(&mCells, &mAnimations, 224, 176, mObjChars, mObjPalette, 2, (u8) sequence, 0);
    if (mRows) {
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

void cMainSetShortcut::ClearText() {
    MI_CpuClearFast(mText, sizeof(mText));
}

void cMainSetShortcut::VBlank(s32 arg) {
    if (mState == 5 || mState == 6) {
        MI_CpuCopyFast(MenuManager::GetInstance()->GetMainOam()->mObjects, (void *) HW_OAM, HW_OAM_SIZE);
        MenuManager::GetInstance()->GetMainOam()->Clear();
        MI_CpuCopyFast(mText, mTextChars.GetAddress(), sizeof(mText));
        if (!mBackgroundLoaded) {
            if (MenuManager::GetInstance()->mDetailCategory == 7) {
                this->LoadSkillBackground();
            } else {
                this->LoadItemBackground();
            }
            mBackgroundLoaded = true;
        }
    }
}

void cMainSetShortcut::FreeGraphics() {
    if (!mObjChars.IsAllocated()) {
        return;
    }
    this->ClearText();
    MI_CpuCopyFast(mText, mTextChars.GetAddress(), sizeof(mText));
    mSkillBuffer.Free();
    mItemBuffer.Free();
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

void cMainSetShortcut::Release() {
    if (mSelf != NULL) {
        this->FreeGraphics();
        mSelf = NULL;
    }
}

void cMainSetShortcut::ResetButtons() {
    if (MenuManager::GetInstance()->mButtonsEnabled) {
        MenuManager::GetInstance()->mPressedButton = 0xFF;
        MenuManager::GetInstance()->SetButtonState(1, 1, 0);
        MenuManager::GetInstance()->SetButtonState(2, 1, 0);
        MenuManager::GetInstance()->SetButtonState(3, 1, 0);
        MenuManager::GetInstance()->SetButtonState(4, 1, 0);
        MenuManager::GetInstance()->SetButtonState(5, 1, 0);
        MenuManager::GetInstance()->SetButtonState(6, 1, 0);
        MenuManager::GetInstance()->SetButtonState(0, 1, 0);
        MenuManager::GetInstance()->SetButtonState(13, 1, 0);
        mUnk_28 = 0xFF;
    }
}

u8 cMainSetShortcut::HandleTouch(MenuTouch *touch, u8 result) {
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

    if (MenuManager::GetInstance()->GetSubMenu()->mMenuId == 6 && this->GetDetails()->IsFading()) {
        return result;
    }
    if (this->HitButton(touch, 0)) {
        if ((touch->flags & 1) && !(touch->flags & 2)) {
            MenuManager::GetInstance()->SetButtonState(0, 1, 1);
            MenuManager::GetInstance()->mPressedButton = 0;
            result                                     = 1;
        }
        if ((touch->flags & 4) && MenuManager::GetInstance()->mPressedButton == 0) {
            this->ReturnToShortcuts();
            gSoundManager->PlaySound(1);
        }
    }
    if (MenuManager::GetInstance()->mDetailCategory == 0 && this->HitButton(touch, 2)) {
        if ((touch->flags & 1) && !(touch->flags & 2)) {
            MenuManager::GetInstance()->SetButtonState(2, 1, 1);
            MenuManager::GetInstance()->mPressedButton = 2;
            result                                     = 1;
        }
        if ((touch->flags & 4) && MenuManager::GetInstance()->mPressedButton == 2) {
            MenuManager::GetInstance()->ClearButtons();
            MenuManager::GetInstance()->SetButtonState(2, 1, 0);
            this->SelectSkills();
            this->UpdateDetails(true);
            gSoundManager->PlaySound(0);
        }
    }
    if (MenuManager::GetInstance()->mDetailCategory == 7 && this->HitButton(touch, 3)) {
        if ((touch->flags & 1) && !(touch->flags & 2)) {
            MenuManager::GetInstance()->SetButtonState(3, 1, 1);
            MenuManager::GetInstance()->mPressedButton = 3;
            result                                     = 1;
        }
        if ((touch->flags & 4) && MenuManager::GetInstance()->mPressedButton == 3) {
            MenuManager::GetInstance()->ClearButtons();
            MenuManager::GetInstance()->SetButtonState(3, 1, 0);
            this->SelectItems();
            this->UpdateDetails(true);
            gSoundManager->PlaySound(0);
        }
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
            if (mRows) {
                this->AssignShortcut();
            }
        }
    }
    if (mPageCount > 1) {
        if (this->HitButton(touch, 5)) {
            if ((touch->flags & 1) && !(touch->flags & 2)) {
                MenuManager::GetInstance()->SetButtonState(5, 1, 1);
                MenuManager::GetInstance()->mPressedButton = 5;
                result                                     = 1;
            }
            if ((touch->flags & 4) && MenuManager::GetInstance()->mPressedButton == 5) {
                MenuManager::GetInstance()->ClearButtons();
                MenuManager::GetInstance()->SetButtonState(5, 1, 0);
                mListPage = (mListPage + 1) % mPageCount;
                this->ResetPage();
                this->UpdateDetails(false);
                gSoundManager->PlaySound(0);
            }
        }
        if (this->HitButton(touch, 6)) {
            if ((touch->flags & 1) && !(touch->flags & 2)) {
                MenuManager::GetInstance()->SetButtonState(6, 1, 1);
                MenuManager::GetInstance()->mPressedButton = 6;
                result                                     = 1;
            }
            if ((touch->flags & 4) && MenuManager::GetInstance()->mPressedButton == 6) {
                MenuManager::GetInstance()->ClearButtons();
                MenuManager::GetInstance()->SetButtonState(6, 1, 0);
                mListPage = (mListPage + mPageCount - 1) % mPageCount;
                this->ResetPage();
                this->UpdateDetails(false);
                gSoundManager->PlaySound(0);
            }
        }
    }
    for (s32 i = 0; i < 6; ++i) {
        if (this->HitButton(touch, i + 7)) {
            if ((touch->flags & 1) && !(touch->flags & 2)) {
                MenuManager::GetInstance()->mPressedButton = i + 7;
                result                                     = 1;
            }
            if ((touch->flags & 4) && MenuManager::GetInstance()->mPressedButton == i + 7) {
                MenuManager::GetInstance()->ClearButtons();
                if (mRow == i) {
                    this->AssignShortcut();
                } else {
                    mRow = i;
                    this->UpdateDetails(false);
                    gSoundManager->PlaySound(3);
                }
            }
        }
    }
    return result;
}

bool cMainSetShortcut::HitButton(MenuTouch *touch, u8 index) {
    return HitMenuButton(sButtons, touch, index);
}

bool cMainSetShortcut::CancelButton(MenuTouch *touch, u8 index) {
    return CancelMenuButton(*this, sButtons, touch, index);
}

void cMainSetShortcut::SetPaletteFrame(u8 frame) {
    if (mCurrentPalette != frame) {
        mCurrentPalette = frame;
        MI_CpuCopy8((u8 *) mPalette.mData->pRawData + mCurrentPalette * 32, mPaletteAddress, 18);
    }
}

void cMainSetShortcut::ReturnToShortcuts() {
    MenuManager::GetInstance()->mTransition                = 8;
    MenuManager::GetInstance()->GetSubMenu()->mState       = 8;
    MenuManager::GetInstance()->GetSubMenu()->mNextMenuId  = 2;
    MenuManager::GetInstance()->GetMainMenu()->mState      = 8;
    MenuManager::GetInstance()->GetMainMenu()->mNextMenuId = 14;
    FadeManager::GetInstance()->FadeOut(true, true, false, 2);
    this->ResetButtons();
    MenuManager::GetInstance()->ClearNotice();
}

void cMainSetShortcut::AssignShortcut() {
    u16 index = MenuManager::GetInstance()->mItemId;
    if (index == 0xFF) {
        gSoundManager->PlaySound(2);
        return;
    }
    // The two tabs set the list mode to 0 (items) or 7 (skills).
    s32 type;
    u8 page = MenuManager::GetInstance()->mShortcutPage;
    u8 slot = MenuManager::GetInstance()->mShortcutSlot;
    switch (MenuManager::GetInstance()->mDetailCategory) {
        case 0:
            type = 1;
            break;
        case 7:
            type = 0;
            break;
    }
    if (type == 0) {
        if (this->ClearDuplicate(mAbilities[index].mSkillId, page, slot)) {
            ShortcutManager *shortcuts = ShortcutManager::GetInstance();
            shortcuts->Set(page, slot, type, mAbilities[index].mSkillId, mAbilities[index].mLevel - 1, 0, 1);
        }
    } else {
        if (this->ClearDuplicate(Inventory::GetInstance()->GetItemId(ITEM_CONSUMPTION, index, 1), page, slot)) {
            Inventory *inventory       = Inventory::GetInstance();
            ShortcutManager *shortcuts = ShortcutManager::GetInstance();
            shortcuts->Set(page, slot, type, inventory->GetItemId(ITEM_CONSUMPTION, index, 1), 0, 0, 1);
        }
    }
    this->ReturnToShortcuts();
    MenuManager::GetInstance()->mNotice     = 44;
    MenuManager::GetInstance()->mNoticeTime = 120;
    gSoundManager->PlaySound(0);
}

u8 cMainSetShortcut::GetCurrentShortcut() {
    u8 page = MenuManager::GetInstance()->mShortcutPage;
    u8 id;
    u8 slot                         = MenuManager::GetInstance()->mShortcutSlot;
    id                              = 0xFF;
    ShortcutManager::Slot *shortcut = ShortcutManager::GetInstance()->GetSlot(page, slot);
    switch (shortcut->mType) {
        case 0:
            MenuManager::GetInstance()->mDetailCategory = 7;
            id                                          = shortcut->mId;
            break;
        case 1:
            MenuManager::GetInstance()->mDetailCategory = 0;
            id                                          = shortcut->mId;
            break;
        case 3:
            MenuManager::GetInstance()->mDetailCategory = 7;
            break;
    }
    return id;
}

void cMainSetShortcut::SelectSkills() {
    MenuManager::GetInstance()->mDetailCategory = 7;
    mBackgroundLoaded                           = false;
    mCount                                      = mSkillCount;
    mPageCount                                  = (mCount - 1) / 6 + 1;
    mListPage                                   = 0;
    mRow                                        = 0;
    this->ResetPage();
    if (!mCount) {
        MenuManager::GetInstance()->mNotice     = 6;
        MenuManager::GetInstance()->mNoticeTime = 0;
    }
}

void cMainSetShortcut::SelectItems() {
    MenuManager::GetInstance()->mDetailCategory = 0;
    mBackgroundLoaded                           = false;
    mCount                                      = Inventory::GetInstance()->GetCount(ITEM_CONSUMPTION, 1);
    mPageCount                                  = (mCount - 1) / 6 + 1;
    mListPage                                   = 0;
    mRow                                        = 0;
    this->ResetPage();
    if (!mCount) {
        MenuManager::GetInstance()->mNotice     = 1;
        MenuManager::GetInstance()->mNoticeTime = 0;
    }
}

void cMainSetShortcut::ResetPage() {
    mRow                                = 0;
    MenuManager::GetInstance()->mItemId = 0;
    mRows                               = 0;
    // This lookup is present even though the row loop only reads the local list.
    MenuManager::GetInstance();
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

bool cMainSetShortcut::SelectEntry(s32 id) {
    if (MenuManager::GetInstance()->mDetailCategory == 7) {
        for (s32 i = 0; i < mCount; ++i) {
            if (id == mAbilities[i].mSkillId) {
                mListPage = i / 6;
                mRow      = i % 6;
                return true;
            }
        }
    } else {
        for (s32 i = 0; i < mCount; ++i) {
            if (id == Inventory::GetInstance()->GetItemId(ITEM_CONSUMPTION, i, 1)) {
                mListPage = i / 6;
                mRow      = i % 6;
                return true;
            }
        }
    }
    return false;
}

bool cMainSetShortcut::ClearDuplicate(u8 id, u8 page, u8 slot) {
    if (MenuManager::GetInstance()->mDetailCategory == 7) {
        for (s32 i = 0; i < 3; ++i) {
            for (s32 j = 0; j < 4; ++j) {
                if (ShortcutManager::GetInstance()->GetType(i, j) == 0 && ShortcutManager::GetInstance()->GetId(i, j) == id) {
                    ShortcutManager::GetInstance()->Clear(i, j);
                    if (i == page && j == slot) {
                        return false;
                    }
                    return true;
                }
            }
        }
    } else {
        for (s32 i = 0; i < 3; ++i) {
            for (s32 j = 0; j < 4; ++j) {
                if (ShortcutManager::GetInstance()->GetType(i, j) == 1 && ShortcutManager::GetInstance()->GetId(i, j) == id) {
                    ShortcutManager::GetInstance()->Clear(i, j);
                    if (i == page && j == slot) {
                        return false;
                    }
                    return true;
                }
            }
        }
    }
    return true;
}

void cMainSetShortcut::UpdateDetails(bool changeTab) {
    s32 index = mListPage * 6 + mRow;
    if (index < mCount) {
        MenuManager::GetInstance()->mItemId     = index;
        MenuManager::GetInstance()->mNoticeTime = 1;
        if (MenuManager::GetInstance()->mDetailCategory == 7) {
            s32 skill                            = mAbilities[mListPage * 6 + mRow].mSkillId;
            MenuManager::GetInstance()->mSkillId = skill;
            cFieldDetails *details               = this->GetDetails();
            details->SetSkillLevel(mAbilities[mListPage * 6 + mRow].mLevel - 1);
        }
    } else {
        MenuManager::GetInstance()->mItemId     = 0xFF;
        s32 timer                               = mCount != 0 ? 1 : 0;
        MenuManager::GetInstance()->mNoticeTime = timer;
        if (MenuManager::GetInstance()->mDetailCategory == 7) {
            MenuManager::GetInstance()->mSkillId = 0xFF;
        }
    }
    if (changeTab) {
        s32 mode = MenuManager::GetInstance()->mDetailCategory;
        this->GetDetails()->ShowShortcut(mode == 0);
    } else {
        this->GetDetails()->mRedraw = true;
        this->GetDetails()->Refresh();
    }
}

void cMainSetShortcut::LoadSkillBackground() {
    cBuffer buffer(0);
    buffer.Load(gGameData->Get2DPath("/down_menu/bg/sis151c_scss_bg1_nsc.bin"));
    {
        cNsc file(buffer.mData);
        CopyBgScreen(file, mBg3, mBgChars, mBgPalette, 3, false);
    }
    buffer.Free();
}

void cMainSetShortcut::LoadItemBackground() {
    cBuffer buffer(0);
    buffer.Load(gGameData->Get2DPath("/down_menu/bg/sis151b_scss_bg1_nsc.bin"));
    {
        cNsc file(buffer.mData);
        CopyBgScreen(file, mBg3, mBgChars, mBgPalette, 3, false);
    }
    buffer.Free();
}
