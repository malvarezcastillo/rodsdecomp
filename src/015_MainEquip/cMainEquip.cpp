#include "053_FieldMenu/cFieldMenu.hpp"
#include "058_FieldDetails/cFieldDetails.hpp"
#include "Character/SharedTables.hpp"
#include "Character/cCharacter.hpp"
#include "Character/cUnit.hpp"
#include "Graphics/FadeManager.hpp"
#include "Item/Inventory.hpp"
#include "Item/cItemDatabase.hpp"
#include "Menu/EquipmentPreview.hpp"
#include "Menu/MenuFace.hpp"
#include "Menu/MenuGraphics.hpp"
#include "Menu/MenuInput.hpp"
#include "Menu/MenuSizes.hpp"
#include "Network/Network.hpp"
#include "Sound/SoundManager.hpp"
#include "System/cFile.hpp"

#include <stdio.h>
#include <string.h>

static const MenuRect sButtons[]          = {{224, 176, 255, 192}, {224, 0, 255, 15},   {6, 15, 46, 41},     {42, 15, 82, 41},
                                             {78, 15, 118, 41},    {15, 40, 239, 55},   {15, 56, 239, 71},   {15, 72, 239, 87},
                                             {15, 88, 239, 103},   {15, 104, 239, 119}, {15, 120, 239, 135}, {15, 136, 239, 151},
                                             {15, 152, 239, 167}};
static const PaletteTiming sPaletteTiming = {{11, 9, 9, 9, 35, 9, 9, 9}};

static s32 GetRefineColor(s32 level) {
    return level == 0 ? 0 : 5;
}

class cMainEquip : public cFieldMenuMode {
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
        void Load(s32 index);
        void SetCharacter(s32 index) {
            if (index < 0) {
                this->Free();
            } else {
                this->Load(index);
            }
        }
        void Upload();

        void Free();
    };

    typedef EquipmentPreview<cMainEquip> Preview;

public:
    /* 0020 */ cMainEquip *mSelf;
    /* 0024 */ bool mMultiplayer;
    /* 0025 */ bool mRightDisabled;
    /* 0026 */ bool mLeftDisabled;
    /* 0027 */ bool mHelmetDisabled;
    /* 0028 */ bool mSwitchSubMenu;
    /* 0029 */ bool mCardMode;
    /* 002A */ bool mHasSlot;
    /* 002B */ bool mSecondAccessory;
    /* 002C */ bool mSecondWeapon;
    /* 0030 */ s32 mButtonTimer;
    /* 0034 */ u8 mSlot;
    /* 0035 */ u8 mUnk_35;
    /* 0036 */ u8 mPaletteFrame;
    /* 0038 */ u16 mFrameTimer;
    /* 003C */ cNtrPltRamBlk mTextPalette;
    /* 005C */ cNtrBgChrVrmBlk mTextChars;
    /* 0080 */ u8 mText[32 * 24 * 32];
    /* 6080 */ cNtrObjChrVrmBlk mObjChars;
    /* 60A4 */ cNtrPltRamBlk mObjPalette;
    /* 60C4 */ MenuCells mCells;
    /* 60DC */ MenuAnimations mAnimations;
    /* 60F4 */ cNtrBgScrVrmBlk mBg1;
    /* 6120 */ cNtrBgScrVrmBlk mBg2;
    /* 614C */ cNtrBgScrVrmBlk mBg3;
    /* 6178 */ cNtrBgChrVrmBlk mBgChars;
    /* 619C */ cNtrBgChrVrmBlk mBg2Chars;
    /* 61C0 */ cNtrPltRamBlk mBgPalette;
    /* 61E0 */ cNtrPltRamBlk mGrayMale;
    /* 6200 */ cNtrPltRamBlk mGrayFemale;
    /* 6220 */ MenuPalette mPalette;
    /* 6238 */ u16 *mPaletteAddress;
    /* 623C */ u8 mCurrentPalette;
    /* 6240 */ Face mFaces[3];
    /* 6438 */

    cMainEquip();
    virtual ~cMainEquip();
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
    void DrawNotice();

    void DrawButtons();
    s32 GetCursorPriority() {
        if (mHelmetDisabled && MenuManager::GetInstance()->mEquipSlot == 2) {
            return 0x401;
        }
        return 0x402;
    }
    void ClearText();
    void SetPaletteFrame(u8 frame);
    void SelectCharacter(u8 member);
    void CheckSlots();
    void OpenSlot(s32 slot);
    void SelectSlot(s32 slot);
    void UpdateDetailsButton(s32 slot);
    void CheckCardSlots();
    void InitFaces();
    void LoadFaces();
    void FreeFaces();
    bool HasEquipment(s32 unit, s32 slot, bool dualWield, bool arrow);
    void CompareEquipment();

    bool IsPartyMenu() {
        return MenuManager::GetInstance()->mPreviousMainMenuId == 11 ||
               MenuManager::GetInstance()->mPreviousMainMenuId == 18 ||
               MenuManager::GetInstance()->mPreviousMainMenuId == 20 ||
               MenuManager::GetInstance()->mPreviousMainMenuId == 21 || MenuManager::GetInstance()->mPreviousMainMenuId == 10;
    }
    void LoadSubMenu() {
        s32 next          = MenuManager::GetInstance()->GetSubMenu()->mNextMenuId;
        MenuManager *menu = MenuManager::GetInstance();
        menu->LoadMenu(true, next);
        MenuManager::GetInstance()->GetSubMenu()->mState = 0;
        MenuManager::GetInstance()->GetSubMenu()->Init();
        MenuManager::GetInstance()->GetSubMenu()->mState = 5;
    }
    bool IsDisabled(s32 slot) {
        bool disabled = false;
        if (slot == 0 && mRightDisabled) {
            disabled = true;
        }
        if (slot == 1 && mLeftDisabled) {
            disabled = true;
        }
        if (slot == 2 && mHelmetDisabled) {
            disabled = true;
        }
        return disabled;
    }
    void ShowDisabled(MenuManager *menu) {
        menu->mNotice     = 14;
        menu->mNoticeTime = 0;
    }
    void ShowEmpty(MenuManager *menu) {
        menu->mNotice     = 21;
        menu->mNoticeTime = 0;
    }
};
CHECK_MENU_SIZE(cMainEquip);

cMainEquip::Face::Face() {
    mLoaded  = false;
    mPending = false;
}

cMainEquip::cMainEquip() {
    mSelf                                           = this;
    mMultiplayer                                    = false;
    mMenuId                                         = 17;
    mNextMenuId                                     = 17;
    mState                                          = 0;
    mButtonTimer                                    = 0;
    mFrameTimer                                     = 0;
    mPaletteFrame                                   = 0;
    mRightDisabled                                  = false;
    mLeftDisabled                                   = false;
    mHelmetDisabled                                 = false;
    mSwitchSubMenu                                  = false;
    mCardMode                                       = false;
    mHasSlot                                        = false;
    mSecondAccessory                                = false;
    mSecondWeapon                                   = false;
    mSlot                                           = 0xff;
    MenuManager::GetInstance()->mShowCharacters     = false;
    MenuManager::GetInstance()->mCanSelectCharacter = true;
}
cMainEquip::~cMainEquip() {
    this->Release();
    MenuManager::GetInstance()->mHasDetails = 0;
}

void cMainEquip::InitGraphics() {
    GX_SetGraphicsMode(GX_DISPMODE_GRAPHICS, GX_BGMODE_0, GX_BG0_AS_3D);
    GX_SetVisibleWnd(GX_WNDMASK_NONE);
    GX_SetVisiblePlane(GX_PLANEMASK_BG1 | GX_PLANEMASK_BG2 | GX_PLANEMASK_BG3 | GX_PLANEMASK_OBJ);
    GX_SetOBJVRamModeChar(GX_OBJVRAMMODE_CHAR_1D_32K);
    G2_SetBG1Priority(1);
    G2_BG1Mosaic(FALSE);
    G2_SetBG1Control(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0x0000, GX_BG_CHARBASE_0x00000,
                     GX_BG_EXTPLTT_23);
    G2_SetBG2Priority(3);
    G2_BG2Mosaic(FALSE);
    G2_SetBG2ControlText(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0x0800, GX_BG_CHARBASE_0x14000);
    G2_SetBG3Priority(2);
    G2_BG3Mosaic(FALSE);
    G2_SetBG3ControlText(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0x1000, GX_BG_CHARBASE_0x10000);
    G2_BlendNone();
    G2_SetBlendAlpha(0, GX_PLANEMASK_BG0 | GX_PLANEMASK_BG1 | GX_PLANEMASK_BG2 | GX_PLANEMASK_BG3, 13, 4);
}

void cMainEquip::AllocateScreens() {
    MenuManager::GetInstance()->GetMainBg()->AllocateScreen(&mBg1, 1, 0, 24, 0, 0, 0, 0);
    MenuManager::GetInstance()->GetMainBg()->AllocateScreen(&mBg2, 2, 0, 24, 0, 0, 5, 1);
    MenuManager::GetInstance()->GetMainBg()->AllocateScreen(&mBg3, 3, 0, 24, 0, 0, 4, 2);
    MI_CpuClearFast(mText, sizeof(mText));
    mRedraw = true;
}

void cMainEquip::LoadGraphics() {
    MI_CpuClear8((void *) HW_BG_PLTT, HW_BG_PLTT_SIZE);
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

    this->InitFaces();
    MenuPalette gray;
    gray.Load(gGameData->Get2DPath("/up_menu/face/sis1708_gray_m.NCLR"));
    // Original bug: this replaces the palette for men before it is copied, so both get the one for women.
    gray.Load(gGameData->Get2DPath("/up_menu/face/sis1788_gray_f.NCLR"));
    LoadObjPalette(MenuManager::GetInstance()->GetMainObjPalette(), &mGrayMale, &gray);
    LoadObjPalette(MenuManager::GetInstance()->GetMainObjPalette(), &mGrayFemale, &gray);
    cFile::ChangeDir(gGameData->Get2DPath("/down_menu/bg"));
    cBuffer buffer(0);
    {
        buffer.Load(MenuManager::GetInstance()->mCharacterSource ? "sis1801_gime_bg_ncl.bin" : "sis1506_menu_bg_ncl.bin");
        cNcl file(buffer.mData);
        CopyMainBgPalette(mBgPalette, file);
    }
    {
        buffer.Load("sis1508_stat_bg_ncg.bin");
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
    {
        buffer.Load("sis150c_soit_bg1_nsc.bin");
        cNsc file(buffer.mData);
        CopyBgScreen(file, mBg3, mBgChars, mBgPalette, 3, false);
    }

    this->LoadPalette(&mTextPalette, gGameData->GetLocalizedPath("font.NCLR", 0));

    InitTextMap(mBg1, mTextChars, mTextPalette, 1);
}

void cMainEquip::Init() {
    if (mState != 0) {
        return;
    }
    this->InitGraphics();
    this->AllocateScreens();
    this->LoadGraphics();
    MenuManager *menu = MenuManager::GetInstance();
    menu->mEquipped   = true;
    if (menu->mFromLobby) {
        mMultiplayer              = true;
        menu->mCanSelectCharacter = false;
        menu->ResetTime();
    }
    if (Multiplayer::IsActive()) {
        s32 local = 0;
        if (Multiplayer::GetInstance()) {
            local = Multiplayer::GetInstance()->GetLocalId();
        }
        MenuManager::GetInstance()->SetCharacterSlot(local);
    }
    if (MenuManager::GetInstance()->mPreviousMainMenuId == 27) {
        menu->mCanSelectCharacter = false;
    }
    for (s32 i = 0; i < 3; i++) {
        menu->mPartyStatsUp[(u8) i]   = 0;
        menu->mPartyStatsDown[(u8) i] = 0;
        menu->mPartyEquipped[(u8) i]  = 0;
        menu->mPartyEnabled[(u8) i]   = 1;
    }
    if (MenuManager::GetInstance()->mPreviousMainMenuId != 18) {
        if (menu->mCardMode == 4) {
            u32 card             = menu->mCardIndex;
            Inventory *inv       = Inventory::GetInstance();
            s32 id               = inv->GetCardId(card);
            cItemDatabase *items = cItemDatabase::GetInstance();
            s32 slot             = items->GetItem(ITEM_CARD, id)->GetCardSlotType();
            menu->mEquipSlot     = slot;
            mSlot                = slot;
            mCardMode            = true;
            this->CheckCardSlots();
            menu->mSlotOverride = 0;
        } else {
            menu->mDetailCategory = 1;
            menu->mEquipSlot      = 8;
            this->UpdateDetailsButton(menu->mEquipSlot);
        }
    } else {
        mSlot = menu->mEquipSlot;
        this->UpdateDetailsButton(menu->mEquipSlot);
        this->CompareEquipment();
    }
    MenuManager::GetInstance()->GetSubMenu()->mRedraw = true;
    if (MenuManager::GetInstance()->GetMode() != 22) {
        this->CheckSlots();
    }
    mState = 6;
}

s32 cMainEquip::Update(fx32 step) {
    switch (mState) {
        case 0:
            this->Init();
            break;
        case 1:
        case 2:
        case 3:
        case 4:
        case 6:
        case 9:
            break;
        case 7:
            mState = 8;
            break;
        case 8:
            MenuManager::GetInstance()->ClearNotice();
            return 60;
        case 5:
            MenuManager::GetInstance()->UpdateTime();
            if (mButtonTimer > 0 && --mButtonTimer == 0) {
                this->ResetButtons();
            }
            if (MenuManager::GetInstance()->HasMessage() && MenuManager::GetInstance()->TickMessage()) {
                MenuManager::GetInstance()->mNotice               = 0;
                MenuManager::GetInstance()->GetSubMenu()->mRedraw = true;
            }
            break;
        case 10:
            if (mSwitchSubMenu) {
                this->LoadSubMenu();
                MenuManager::GetInstance()->GetMainMenu()->mState = 5;
                MenuManager::GetInstance()->mTransition           = 5;
                FadeManager::GetInstance()->FadeIn(false, true, 2);
                mSwitchSubMenu = false;
            }
            break;
    }
    return 17;
}

s32 cMainEquip::Draw() {
    switch (mState) {
        case 8:
            return 1;
        case 4:
        case 5:
        case 10:
        case 6:
            this->ClearText();
            this->DrawText();
            this->DrawButtons();
            break;
    }
    return 0;
}

void cMainEquip::LoadPalette(cNtrPltRamBlk *block, const char *path) {
    LoadMainPalette(block, path);
}

void cMainEquip::DrawText() {
    if (MenuManager::GetInstance()->GetMode() == 16 || MenuManager::GetInstance()->GetMode() == 35) {
        MenuManager::GetInstance()->SetMenuMessage(87);
        this->DrawMessage(mText, 32, 1, &MenuManager::GetInstance()->mMenuMessage, false, 10, 2, 0, 0);
        MenuManager::GetInstance()->SetMenuMessage(451);
        this->DrawMessage(mText, 32, 0, &MenuManager::GetInstance()->mMenuMessage, false, 10, 178, 0, 0);

    } else if (MenuManager::GetInstance()->GetMode() == 22) {
        MenuManager::GetInstance()->SetMenuMessage(417);
        this->DrawMessage(mText, 32, 1, &MenuManager::GetInstance()->mMenuMessage, false, 10, 2, 0, 0);
        MenuManager::GetInstance()->SetMenuMessage(451);
        this->DrawMessage(mText, 32, 0, &MenuManager::GetInstance()->mMenuMessage, false, 10, 178, 0, 0);

    } else if (this->IsPartyMenu()) {
        MenuManager::GetInstance()->SetMenuMessage(76);
        this->DrawMessage(mText, 32, 1, &MenuManager::GetInstance()->mMenuMessage, false, 10, 2, 0, 0);

        this->DrawNotice();
        if (!mCardMode) {
            if (!MenuManager::GetInstance()->GetButtonState(1) && !mSwitchSubMenu) {
                MenuManager::GetInstance();
            }
            MenuManager::GetInstance()->SetMenuMessage(156);
            this->DrawMessage(mText, 32, 0, &MenuManager::GetInstance()->mMenuMessage, false, 231, 2, 0, 0);
        }
    } else {
        MenuManager::GetInstance()->SetMenuMessage(87);
        this->DrawMessage(mText, 32, 1, &MenuManager::GetInstance()->mMenuMessage, false, 10, 2, 0, 0);
        MenuManager::GetInstance()->SetMenuMessage(451);
        this->DrawMessage(mText, 32, 0, &MenuManager::GetInstance()->mMenuMessage, false, 10, 178, 0, 0);
    }
    switch (MenuManager::GetInstance()->GetMode()) {
        case 16:
        case 35:
            break;
        case 22:
            return;
    }
    s32 unit;
    if (!MenuManager::GetInstance()->mCharacterSource) {
        u8 member = MenuManager::GetInstance()->GetCharacterSlot();
        unit      = gCharacterManager->GetCharacter(member)->GetAppearance().mUnitId;
    } else {
        unit = MenuManager::GetInstance()->GetCharacterSlot();
    }
    for (s32 i = 0; i < 8; i++) {
        ItemType type;
        s32 id;
        if (Inventory::GetInstance()->GetEquippedItem(unit, (EquipSlot) i, &type, &id)) {
            Inventory *inventory = Inventory::GetInstance();
            MenuManager *menu    = MenuManager::GetInstance();
            menu->mMenuMessage.Format(inventory->GetItemName(type, id));
            s32 color = GetRefineColor(Inventory::GetInstance()->GetEquippedRefine(unit, i));
            this->DrawMessage(mText, 32, color, &MenuManager::GetInstance()->mMenuMessage, false, 36, 43 + 16 * i, 0, 0);
            u32 slots = Inventory::GetInstance()->GetCardSlotCount(type, id);
            if (slots) {
                s32 count    = Inventory::GetInstance()->CountEquippedCards(unit, i);
                u16 sequence = gCardSlotSequences[slots - 1][count];
                DrawMainCell(&mCells, &mAnimations, 224, 40 + 16 * i, mObjChars, mObjPalette, 1, sequence, 0);
            }
        }
    }
}

void cMainEquip::DrawNotice() {
    s32 color, message, slot;
    MenuManager *menu = MenuManager::GetInstance();
    color             = 0;
    message           = 261;
    if (mCardMode) {
        slot    = MenuManager::GetInstance()->mEquipSlot;
        message = 284;
        color   = 12;
        if (slot != 6) {
            u8 member = MenuManager::GetInstance()->GetCharacterSlot();
            if (gCharacterManager->GetCharacter(member)->mJob == 12 && slot == 0 && (mHasSlot || mSecondWeapon)) {
                message = 247;
                color   = 0;
            } else if (mHasSlot) {
                message = 247;
                color   = 0;
            }
        } else if (slot == 6 && (mHasSlot || mSecondAccessory)) {
            message = 247;
            color   = 0;
        }
    }
    switch (menu->mNotice) {
        case 14:
            color   = 12;
            message = 265;
            break;
        case 46:
            color   = 12;
            message = 281;
            break;
        case 47:
            color   = 12;
            message = 282;
            break;
        case 21:
            color   = 12;
            message = 280;
            break;
    }
    menu->SetMenuMessage(message);
    this->DrawMessage(mText, 32, color, &menu->mMenuMessage, false, 10, 178, 0, 0);
}

void cMainEquip::DrawButtons() {
    s32 back = MenuManager::GetInstance()->GetButtonState(0);
    DrawMainCell(&mCells, &mAnimations, 224, 176, mObjChars, mObjPalette, 0, (u8) back, 0);

    {
        u16 sequence = 27;
        if (mRightDisabled) {
            DrawMainCell(&mCells, &mAnimations, 16, 40, mObjChars, mObjPalette, 0x402, 107, 0);
            sequence = 28;
        }
        DrawMainCell(&mCells, &mAnimations, 15, 40, mObjChars, mObjPalette, 0, sequence, 0);
    }

    {
        u16 sequence = 29;
        if (mLeftDisabled) {
            DrawMainCell(&mCells, &mAnimations, 16, 56, mObjChars, mObjPalette, 0x402, 107, 0);
            sequence = 30;
        }
        DrawMainCell(&mCells, &mAnimations, 15, 56, mObjChars, mObjPalette, 0, sequence, 0);
    }

    {
        u16 sequence = 37;
        if (mHelmetDisabled) {
            DrawMainCell(&mCells, &mAnimations, 16, 72, mObjChars, mObjPalette, 0x402, 107, 0);
            sequence = 38;
        }
        DrawMainCell(&mCells, &mAnimations, 15, 72, mObjChars, mObjPalette, 0, sequence, 0);
    }
    DrawMainCell(&mCells, &mAnimations, 15, 88, mObjChars, mObjPalette, 0, 31, 0);
    DrawMainCell(&mCells, &mAnimations, 15, 104, mObjChars, mObjPalette, 0, 39, 0);
    DrawMainCell(&mCells, &mAnimations, 15, 120, mObjChars, mObjPalette, 0, 41, 0);
    DrawMainCell(&mCells, &mAnimations, 15, 136, mObjChars, mObjPalette, 0, 33, 0);
    DrawMainCell(&mCells, &mAnimations, 15, 152, mObjChars, mObjPalette, 0, 35, 0);

    if (this->IsPartyMenu()) {
        if (!mCardMode) {
            DrawDetailsButton(1, mSwitchSubMenu, &mCells, &mAnimations, mObjChars, mObjPalette);
        }
        s32 i;
        Face *face = mFaces;
        for (i = 0; i < 3; face++, i++) {
            cCharacter *character = gCharacterManager->GetCharacter(i);
            if (!character) {
                continue;
            }
            if (face->mLoaded) {
                if (i == MenuManager::GetInstance()->GetCharacterSlot()) {
                    u8 palette = face->mObjPalette.mFirstPalette;
                    u16 tile   = face->mObjChars.mTileOffset;
                    MenuManager::GetInstance()->GetMainOam()->DrawCell(&face->mCells, &face->mAnimations, 10 + 36 * i, 13,
                                                                       tile, palette, 0, 0, 0);
                } else {
                    u8 gender  = character->GetAppearance().mHead / 23;
                    u16 tile   = face->mObjChars.mTileOffset;
                    u8 palette = gender ? mGrayFemale.mFirstPalette : mGrayMale.mFirstPalette;
                    MenuManager::GetInstance()->GetMainOam()->DrawCell(&face->mCells, &face->mAnimations, 10 + 36 * i, 13,
                                                                       tile, palette, 3, 0, 0);
                }
            }
            s32 sequence = i == MenuManager::GetInstance()->GetCharacterSlot() ? 141 : 140;
            s32 priority = i == MenuManager::GetInstance()->GetCharacterSlot() ? 0 : 3;
            DrawMainCell(&mCells, &mAnimations, 6 + 36 * i, 15, mObjChars, mObjPalette, priority, sequence, 0);
        }
    }
    if (mSlot == 0xff) {
        return;
    }
    s32 priority         = this->GetCursorPriority();
    u8 y                 = 40 + mSlot * 16;
    PaletteTiming timing = sPaletteTiming;
    if (++mFrameTimer >= timing.frames[mPaletteFrame]) {
        mFrameTimer = 0;
        if (++mPaletteFrame >= 8) {
            mPaletteFrame = 0;
        }
    }
    this->SetPaletteFrame(mPaletteFrame);

    DrawMainCell(&mCells, &mAnimations, 16, y, mObjChars, mObjPalette, priority, 5, 0);
    if (mCardMode) {
        s32 i;
        s32 slot              = MenuManager::GetInstance()->mEquipSlot;
        u8 member             = MenuManager::GetInstance()->GetCharacterSlot();
        cCharacter *character = gCharacterManager->GetCharacter(member);
        ItemType type         = ITEM_CONSUMPTION;
        s32 unit              = character->GetAppearance().mUnitId;
        Inventory::GetInstance()->GetEquippedItem(unit, SLOT_LEFT_HAND, &type, NULL);
        for (i = 0; i < 8; i++) {
            if (slot == 6 && i >= 6 && i <= 7) {
                return;
            }
            if (i == 1 && slot == 0 && character->mJob == 12 && type >= ITEM_KNIFE && type <= ITEM_BOOK) {
                continue;
            }
            if (slot != i) {
                u8 palette = mObjPalette.mFirstPalette;
                u16 tile   = mObjChars.mTileOffset;
                MenuManager::GetInstance()->GetMainOam()->DrawCell(&mCells, &mAnimations, 16, 40 + i * 16, tile, palette,
                                                                   priority, 107, 0);
            }
        }
    }
}

void cMainEquip::ClearText() {
    MI_CpuClearFast(mText, sizeof(mText));
}

void cMainEquip::VBlank(s32 arg) {
    if (mState != 5 && mState != 6 && mState != 10) {
        return;
    }

    Face *face = mFaces;
    for (s32 i = 0; i < 3; ++i, ++face) {
        face->Upload();
    }
    MI_CpuCopyFast(MenuManager::GetInstance()->GetMainOam()->mObjects, (void *) HW_OAM, HW_OAM_SIZE);
    MI_CpuCopyFast(mText, mTextChars.GetAddress(), sizeof(mText));
    MenuManager::GetInstance()->GetMainOam()->Clear();
}

void cMainEquip::FreeGraphics() {
    if (!mObjChars.IsAllocated()) {
        return;
    }
    this->ClearText();
    MI_CpuCopyFast(mText, mTextChars.GetAddress(), sizeof(mText));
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
    this->FreeFaces();
    mPalette.Free();
    MenuManager::GetInstance()->GetMainObjPalette()->FreePalette(&mGrayMale);
    MenuManager::GetInstance()->GetMainObjPalette()->FreePalette(&mGrayFemale);
    GX_SetVisiblePlane(GX_PLANEMASK_NONE);
}

void cMainEquip::Release() {
    if (mSelf) {
        this->FreeGraphics();
        if (gCharacterManager->GetCharacter(29)) {
            gCharacterManager->DeleteCharacter(29);
        }
        mSelf = NULL;
    }
}

void cMainEquip::ResetButtons() {
    if (MenuManager::GetInstance()->mButtonsEnabled) {
        MenuManager::GetInstance()->mPressedButton = 0xff;
        MenuManager::GetInstance()->SetButtonState(1, 1, 0);
        MenuManager::GetInstance()->SetButtonState(0, 1, 0);
        MenuManager::GetInstance()->SetButtonState(13, 1, 0);
    }
}

u8 cMainEquip::HandleTouch(MenuTouch *touch, u8 result) {
    if (FadeManager::GetInstance()->mFading || mButtonTimer > 0) {
        return 0;
    }
    if (Multiplayer::IsActive() && MenuManager::GetInstance()->mTimeLeft == 0) {
        MenuManager::GetInstance()->ReturnToLobby();
        return result;
    }

    if (((!mMultiplayer && MenuManager::GetInstance()->mPreviousMainMenuId == 11) ||
         MenuManager::GetInstance()->mPreviousMainMenuId == 18 || MenuManager::GetInstance()->mPreviousMainMenuId == 20 ||
         MenuManager::GetInstance()->mPreviousMainMenuId == 21 || MenuManager::GetInstance()->mPreviousMainMenuId == 10) &&
        MenuManager::GetInstance()->mCanSelectCharacter) {
        for (s32 i = 0; i < 3; i++) {
            if (!gCharacterManager->GetCharacter(i)) {
                continue;
            }
            s32 button = i + 2;
            if (this->HitButton(touch, button)) {
                if ((touch->flags & 1) && !(touch->flags & 2)) {
                    MenuManager::GetInstance()->SetButtonState(button, 1, 1);
                    MenuManager::GetInstance()->mPressedButton = button;
                    result                                     = 1;
                }
                if ((touch->flags & 4) && button == MenuManager::GetInstance()->mPressedButton) {
                    if (Multiplayer::IsActive()) {
                        s32 local = 0;
                        if (Multiplayer::GetInstance()) {
                            local = Multiplayer::GetInstance()->GetLocalId();
                        }
                        if (i != local) {
                            gSoundManager->PlaySound(2);
                            continue;
                        }
                    }
                    this->SelectCharacter(i);
                    mButtonTimer = 10;
                    gSoundManager->PlaySound(0);
                    return 1;
                }
            }
        }
    }
    if (this->IsPartyMenu()) {
        if (this->HitButton(touch, 1) && MenuManager::GetInstance()->mHasDetails && !mCardMode) {
            if ((touch->flags & 1) && !(touch->flags & 2)) {
                MenuManager::GetInstance()->SetButtonState(1, 1, 1);
                MenuManager::GetInstance()->mPressedButton = 1;
                result                                     = 1;
            }
            if ((touch->flags & 4) && MenuManager::GetInstance()->mPressedButton == 1) {
                MenuManager::GetInstance()->ClearButtons();
                MenuManager::GetInstance()->SetButtonState(1, 1, 0);
                MenuManager::GetInstance()->GetMainMenu()->mState = 10;
                if (MenuManager::GetInstance()->GetSubMenu()->mMenuId == 1) {
                    MenuManager::GetInstance()->GetSubMenu()->mNextMenuId = 6;
                } else {
                    MenuManager::GetInstance()->GetSubMenu()->mNextMenuId = 1;
                }
                MenuManager::GetInstance()->GetSubMenu()->mState = 8;
                MenuManager::GetInstance()->mTransition          = 10;
                FadeManager::GetInstance()->FadeOut(false, true, 0, 2);
                mSwitchSubMenu = true;
                gSoundManager->PlaySound(0);
            }
        }
    }
    for (s32 i = 0; i < 8; i++) {
        if (this->HitButton(touch, i + 5)) {
            if ((touch->flags & 1) && !(touch->flags & 2)) {
                MenuManager::GetInstance()->mPressedButton = i + 5;
                result                                     = 1;
            }
            if ((touch->flags & 4) && i + 5 == MenuManager::GetInstance()->mPressedButton) {
                MenuManager::GetInstance()->ClearButtons();
                if (mSlot == i) {
                    if (mCardMode) {
                        s32 slot = MenuManager::GetInstance()->mEquipSlot;
                        if (slot < 6) {
                            u8 member = MenuManager::GetInstance()->GetCharacterSlot();
                            if (gCharacterManager->GetCharacter(member)->mJob == 12 && slot == 0) {
                                if ((i == 0 && mHasSlot) || (i == 1 && mSecondWeapon)) {
                                    if (i == 1) {
                                        MenuManager::GetInstance()->mSlotOverride = 2;
                                    }
                                    MenuManager::GetInstance()->mTransition                = 8;
                                    MenuManager::GetInstance()->GetMainMenu()->mNextMenuId = 21;
                                    MenuManager::GetInstance()->GetMainMenu()->Close();
                                    gSoundManager->PlaySound(0);
                                    return 1;
                                }
                            } else if (slot == i && mHasSlot) {
                                MenuManager::GetInstance()->mTransition                = 8;
                                MenuManager::GetInstance()->GetMainMenu()->mNextMenuId = 21;
                                MenuManager::GetInstance()->GetMainMenu()->Close();
                                gSoundManager->PlaySound(0);
                                return 1;

                            } else {
                                gSoundManager->PlaySound(2);
                            }
                        } else if (slot == 6 && ((i == 6 && mHasSlot) || (i == 7 && mSecondAccessory))) {
                            if (i == 7) {
                                MenuManager::GetInstance()->mSlotOverride = 1;
                            }
                            MenuManager::GetInstance()->GetCharacterSlot();
                            MenuManager::GetInstance()->mTransition                = 8;
                            MenuManager::GetInstance()->GetMainMenu()->mNextMenuId = 21;
                            MenuManager::GetInstance()->GetMainMenu()->Close();
                            gSoundManager->PlaySound(0);
                            return 1;

                        } else {
                            gSoundManager->PlaySound(2);
                        }
                    } else if (this->IsPartyMenu()) {
                        if (MenuManager::GetInstance()->mNotice != 21) {
                            this->OpenSlot(i);
                        } else {
                            gSoundManager->PlaySound(2);
                        }
                    }
                } else if (mCardMode) {
                    mSlot = i;
                    gSoundManager->PlaySound(0);
                } else {
                    this->SelectSlot(i);
                    if (MenuManager::GetInstance()->GetSubMenu()->mMenuId == 6) {
                        if (MenuManager::GetInstance()->mHasDetails) {
                            MenuManager::GetInstance()->GetSubMenu()->mRedraw = true;
                            static_cast<cFieldDetails *>(MenuManager::GetInstance()->GetSubMenu())->Refresh();
                        }
                    } else if (MenuManager::GetInstance()->GetSubMenu()->mMenuId == 1) {
                        MenuManager::GetInstance()->GetSubMenu()->mRedraw = true;
                    }
                }
            }
        }
    }
    if (this->HitButton(touch, 0)) {
        if ((touch->flags & 1) && !(touch->flags & 2)) {
            MenuManager::GetInstance()->SetButtonState(0, 1, 1);
            MenuManager::GetInstance()->mPressedButton = 0;
            result                                     = 1;
        }
        if ((touch->flags & 4) && 0 == MenuManager::GetInstance()->mPressedButton) {
            MenuManager::GetInstance()->SetButtonState(0, 1, 0);
            MenuManager::GetInstance()->mTransition = 8;
            switch (MenuManager::GetInstance()->GetMode()) {
                case 16:
                    MenuManager::GetInstance()->GetMainMenu()->mNextMenuId = 27;
                    MenuManager::GetInstance()->GetMainMenu()->Close();
                    MenuManager::GetInstance()->SetMode(15);
                    break;
                case 22:
                    MenuManager::GetInstance()->GetMainMenu()->mNextMenuId = 27;
                    MenuManager::GetInstance()->GetMainMenu()->Close();
                    MenuManager::GetInstance()->SetMode(21);
                    break;
                case 35:
                    MenuManager::GetInstance()->GetMainMenu()->mNextMenuId = 27;
                    MenuManager::GetInstance()->GetMainMenu()->Close();
                    MenuManager::GetInstance()->SetMode(34);
                    break;

                default:
                    if (mCardMode) {
                        MenuManager::GetInstance()->mTransition               = 8;
                        MenuManager::GetInstance()->GetSubMenu()->mNextMenuId = 6;
                        MenuManager::GetInstance()->GetSubMenu()->Close();
                        MenuManager::GetInstance()->GetMainMenu()->mNextMenuId = 20;
                        MenuManager::GetInstance()->GetMainMenu()->Close();

                        MenuManager::GetInstance()->mCardMode     = 0;
                        MenuManager::GetInstance()->mSlotOverride = 0;
                    } else if (this->IsPartyMenu()) {
                        if (MenuManager::GetInstance()->GetSubMenu()->mMenuId != 1) {
                            MenuManager::GetInstance()->GetSubMenu()->mNextMenuId = 1;
                            MenuManager::GetInstance()->GetSubMenu()->Close();
                        }
                        MenuManager::GetInstance()->GetMainMenu()->mNextMenuId = 11;
                        MenuManager::GetInstance()->GetMainMenu()->Close();

                        MenuManager::GetInstance()->mCanSelectCharacter   = false;
                        MenuManager::GetInstance()->GetSubMenu()->mRedraw = true;
                        mSwitchSubMenu                                    = true;
                        MenuManager::GetInstance()->mHasDetails           = 0;
                        MenuManager::GetInstance()->mEquipped             = false;
                    } else {
                        MenuManager::GetInstance()->GetMainMenu()->mNextMenuId = 27;
                        MenuManager::GetInstance()->GetMainMenu()->Close();
                    }
                    break;
            }
            gSoundManager->PlaySound(1);
        }
    }
    return result;
}

bool cMainEquip::HitButton(MenuTouch *touch, u8 index) {
    return HitMenuButton(sButtons, touch, index);
}

bool cMainEquip::CancelButton(MenuTouch *touch, u8 index) {
    return CancelMenuButton(*this, sButtons, touch, index);
}

void cMainEquip::SetPaletteFrame(u8 frame) {
    if (mCurrentPalette != frame) {
        mCurrentPalette = frame;
        MI_CpuCopy8((u8 *) mPalette.mData->pRawData + mCurrentPalette * 32, mPaletteAddress, 18);
    }
}

void cMainEquip::SelectCharacter(u8 member) {
    s32 slot;
    MenuManager *menu = MenuManager::GetInstance();
    slot              = menu->mEquipSlot;
    if (gGameData->mPartyIds[member] != -1) {
        if (member == menu->GetCharacterSlot()) {
            return;
        }
        menu->SetCharacterSlot(member);
        MenuManager::GetInstance()->GetSubMenu()->mRedraw = true;
        menu->CalculateStats(true);
        this->CheckSlots();
        if (!mCardMode) {
            cCharacter *character = gCharacterManager->GetCharacter(member);
            bool available        = true;
            if (slot < 8) {
                s32 unit  = character->GetAppearance().mUnitId;
                bool dual = character->mJob == 12;
                available = this->HasEquipment(unit, slot, dual, character->UsesBow());
            }
            if (available) {
                menu->mNotice     = 0;
                menu->mNoticeTime = 0;
            } else {
                this->ShowEmpty(menu);
            }
        }
        if (MenuManager::GetInstance()->GetSubMenu()->mMenuId == 1) {
            cFieldMenu *field = dynamic_cast<cFieldMenu *>(MenuManager::GetInstance()->GetSubMenu());
            if (field) {
                field->UploadFace();
            }
        }
    }
    if (mCardMode) {
        this->CheckCardSlots();
    } else {
        this->UpdateDetailsButton(slot);
    }
    if (this->IsDisabled(slot)) {
        this->ShowDisabled(menu);
    }
    if (MenuManager::GetInstance()->GetSubMenu()->mMenuId == 6) {
        if (menu->mHasDetails) {
            MenuManager::GetInstance()->GetSubMenu()->mRedraw = true;
            static_cast<cFieldDetails *>(MenuManager::GetInstance()->GetSubMenu())->Refresh();
        }
    } else if (MenuManager::GetInstance()->GetSubMenu()->mMenuId == 1) {
        MenuManager::GetInstance()->GetSubMenu()->mRedraw = true;
    }
    if (!MenuManager::GetInstance()->mCharacterSource) {
        this->CompareEquipment();
    }
}

void cMainEquip::CheckSlots() {
    mRightDisabled  = false;
    mLeftDisabled   = false;
    mHelmetDisabled = false;
    s32 unit, job;
    switch (MenuManager::GetInstance()->GetMode()) {
        case 16:
        case 35:
            unit = MenuManager::GetInstance()->GetCharacterSlot();
            job  = gGameData->GetUnit(unit)->mAppearance.mJob % 17;
            break;
        case 22:
            return;
        default: {
            u8 member = 0xff;
            if (MenuManager::GetInstance()->mPreviousMainMenuId == 27) {
                for (u32 i = 0; i < 3; i++) {
                    MenuManager *menu = MenuManager::GetInstance();
                    s32 id            = gGameData->mPartyIds[(u8) i];
                    if (id == menu->GetCharacterSlot()) {
                        member = i;
                        break;
                    }
                }
            } else {
                member = MenuManager::GetInstance()->GetCharacterSlot();
            }
            if (member == 0xff) {
                unit = MenuManager::GetInstance()->GetCharacterSlot();
                job  = gGameData->GetUnit(unit)->mAppearance.mJob % 17;
            } else {
                cCharacter *character = gCharacterManager->GetCharacter(member);
                unit                  = character->GetAppearance().mUnitId;
                job                   = character->mJob;
            }
            break;
        }
    }
    if (mCardMode) {
        return;
    }
    if (job == 7) {
        mRightDisabled = true;
    }
    ItemType type;
    s32 id;
    Inventory::GetInstance()->GetEquippedItem(unit, SLOT_RIGHT_HAND, &type, &id);
    if (type == ITEM_2H_SWORD || type == ITEM_2H_SPEAR || type == ITEM_2H_AX || type == ITEM_KATAR) {
        mLeftDisabled = true;
    }
    if (unit == 1 && gGameData->mProgress < 1400) {
        mHelmetDisabled = true;
    }
}

void cMainEquip::OpenSlot(s32 slot) {
    if (slot == 0 && mRightDisabled) {
        gSoundManager->PlaySound(2);
        return;
    }
    if (slot == 1 && mLeftDisabled) {
        gSoundManager->PlaySound(2);
        return;
    }
    if (slot == 2 && mHelmetDisabled) {
        gSoundManager->PlaySound(2);
        return;
    }
    MenuManager::GetInstance()->ClearButtons();
    MenuManager::GetInstance()->mTransition                = 8;
    MenuManager::GetInstance()->GetMainMenu()->mNextMenuId = 18;
    MenuManager::GetInstance()->GetMainMenu()->Close();
    gSoundManager->PlaySound(0);
}

void cMainEquip::SelectSlot(s32 slot) {
    bool disabled;
    s32 unit;
    MenuManager *menu = MenuManager::GetInstance();
    disabled          = false;
    if (slot == 0 && mRightDisabled) {
        disabled = true;
    }
    if (slot == 1 && mLeftDisabled) {
        disabled = true;
    }
    if (slot == 2 && mHelmetDisabled) {
        disabled = true;
    }
    if (disabled) {
        this->ShowDisabled(menu);
    }
    mSlot                = slot;
    menu->mEquipSlot     = slot;
    Inventory *inventory = Inventory::GetInstance();
    CharacterAppearance appearance;
    s32 job;
    switch (MenuManager::GetInstance()->mCharacterSource) {
        case 0: {
            cCharacter *character = gCharacterManager->GetCharacter(menu->GetCharacterSlot());
            appearance            = character->GetAppearance();
            job                   = character->mJob;
            unit                  = appearance.mUnitId;
            break;
        }
        case 1:
            appearance = gGameData->GetUnit(menu->GetCharacterSlot())->mAppearance;
            job        = appearance.mJob % 17;
            unit       = appearance.mUnitId;
            break;
        default:
            gSoundManager->PlaySound(0);
            return;
    }
    if (!mCardMode) {
        EquipSlot selected = (EquipSlot) MenuManager::GetInstance()->mEquipSlot;
        ItemType type;
        s32 id;
        s32 equipped = inventory->GetEquippedItem(unit, selected, &type, &id);
        bool dual    = job == 12;
        bool arrow   = appearance.mWeaponType == 4;
        u8 count     = inventory->CountEquipment(1, selected, dual, arrow);
        if (count + equipped <= 0) {
            this->ShowEmpty(menu);
        } else if (!disabled) {
            if (this->HasEquipment(unit, selected, dual, arrow)) {
                if (!menu->HasMessage()) {
                    menu->mNotice     = 0;
                    menu->mNoticeTime = 0;
                }
            } else {
                this->ShowEmpty(menu);
            }
        }
        if (!MenuManager::GetInstance()->mCharacterSource) {
            this->UpdateDetailsButton(slot);
        }
    }
    if (!MenuManager::GetInstance()->mCharacterSource) {
        this->CompareEquipment();
    }
    gSoundManager->PlaySound(0);
}

void cMainEquip::UpdateDetailsButton(s32 slot) {
    if (slot == 8) {
        MenuManager::GetInstance()->mHasDetails = 0;
        return;
    }
    s32 enabled = 0;
    u8 member   = MenuManager::GetInstance()->GetCharacterSlot();
    s32 unit    = gCharacterManager->GetCharacter(member)->GetAppearance().mUnitId;
    ItemType type;
    s32 id;
    if (Inventory::GetInstance()->GetEquippedItem(unit, (EquipSlot) slot, &type, &id)) {
        enabled = 1;
    }
    if (MenuManager::GetInstance()->mHasDetails == 1) {
        if (enabled == 0) {
            mSwitchSubMenu = false;
            if (MenuManager::GetInstance()->GetSubMenu()->mMenuId == 6) {
                MenuManager::GetInstance()->ClearButtons();
                MenuManager::GetInstance()->SetButtonState(1, 1, 0);
                MenuManager::GetInstance()->GetMainMenu()->mState     = 10;
                MenuManager::GetInstance()->GetSubMenu()->mNextMenuId = 1;
                MenuManager::GetInstance()->GetSubMenu()->mState      = 8;
                MenuManager::GetInstance()->mTransition               = 10;
                FadeManager::GetInstance()->FadeOut(false, true, 0, 2);
                mSwitchSubMenu = true;
            }
            MenuManager::GetInstance()->mHasDetails = 0;
        }
    } else if (enabled == 1) {
        MenuManager::GetInstance()->mHasDetails = 1;
    }
}

void cMainEquip::CheckCardSlots() {
    u8 member                        = MenuManager::GetInstance()->GetCharacterSlot();
    cCharacter *character            = gCharacterManager->GetCharacter(member);
    CharacterAppearance::UnitId unit = character->GetAppearance().mUnitId;
    s32 slot                         = MenuManager::GetInstance()->mEquipSlot;
    if (slot == 1 && character->mJob == 12) {
        ItemType type = ITEM_CONSUMPTION;
        s32 id        = 0;
        Inventory::GetInstance()->GetEquippedItem(unit, SLOT_LEFT_HAND, &type, &id);
        if (type >= ITEM_KNIFE && type <= ITEM_BOOK) {
            mHasSlot = false;
        } else {
            mHasSlot = Inventory::GetInstance()->HasEmptyEquippedSlot(unit, slot);
        }
    } else {
        mHasSlot = Inventory::GetInstance()->HasEmptyEquippedSlot(unit, slot);
    }
    if (slot >= 6 && slot <= 7) {
        mSecondAccessory = Inventory::GetInstance()->HasEmptyEquippedSlot(unit, 7);
    } else if (slot == 0 && character->mJob == 12) {
        ItemType type = ITEM_CONSUMPTION;
        Inventory::GetInstance()->GetEquippedItem(unit, SLOT_LEFT_HAND, &type, NULL);
        if (type >= ITEM_KNIFE && type <= ITEM_BOOK) {
            mSecondWeapon = Inventory::GetInstance()->HasEmptyEquippedSlot(unit, 1);
        }
    }
}

void cMainEquip::InitFaces() {
    Face *face = mFaces;
    for (s32 i = 0; i < 3; i++, face++) {
        face->Init();
    }
    this->LoadFaces();
}

void cMainEquip::LoadFaces() {
    cFile::ChangeDir(gGameData->Get2DPath("/up_menu/face"));
    Face *face = mFaces;
    for (s32 i = 0; i < 3; i++, face++) {
        face->SetCharacter(i);
    }
}

void cMainEquip::FreeFaces() {
    Face *face = mFaces;
    for (s32 i = 0; i < 3; i++, face++) {
        face->Free();
    }
}

bool cMainEquip::HasEquipment(s32 unit, s32 slot, bool dualWield, bool arrow) {
    u8 member;
    s32 i;
    Inventory *inv = Inventory::GetInstance();
    bool found     = false;
    if (!MenuManager::GetInstance()->mCharacterSource) {
        if (inv->GetEquippedItem(unit, (EquipSlot) slot, NULL, NULL)) {
            found = true;
        } else {
            u8 count = inv->CountEquipment(1, slot, dualWield, arrow);
            member   = MenuManager::GetInstance()->GetCharacterSlot();
            for (i = 0; i < count; i++) {
                s32 index = inv->FindEquipment(1, slot, i, dualWield, arrow);
                ItemType type;
                s32 id;
                inv->GetEquipment(1, index, &type, &id);
                if (Preview::CanEquip(member, type, id)) {
                    found = true;
                    break;
                }
            }
        }
    } else {
        found = true;
    }
    return found;
}

void cMainEquip::CompareEquipment() {
    u8 i;
    MenuManager *menu = MenuManager::GetInstance();
    s32 slot          = menu->mEquipSlot;
    if (slot == 8) {
        return;
    }
    CharacterAppearance::UnitId unit = gCharacterManager->GetCharacter(menu->GetCharacterSlot())->GetAppearance().mUnitId;
    Equipment item;
    item = *Inventory::GetInstance()->GetEquippedData(unit, slot);
    u32 id;
    u32 type = item.mType;
    if (type < ITEM_KNIFE || type > ITEM_ACCESSORY) {
        for (u8 i = 0; i < 3; i++) {
            menu->mPartyStatsUp[i]   = 0;
            menu->mPartyStatsDown[i] = 0;
            menu->mPartyEquipped[i]  = 0;
        }
        menu->mPartyEnabled[0] = 1;
        menu->mPartyEnabled[1] = 1;
        menu->mPartyEnabled[2] = 1;
        return;
    }
    id = (u8) item.mId;
    for (i = 0; i < 3; ++i) {
        bool up = false, down = false;
        EquipSlot equip = Preview::ChooseSlot(i, (ItemType) type);
        if (menu->mItemId != 0xff && Preview::CanEquip(i, (ItemType) type, id)) {
            Preview::Compare(i, equip, item, &up, &down);
        }
        bool equipped            = Preview::IsEquipped(i, (ItemType) type, item.mId);
        menu->mPartyStatsUp[i]   = up;
        menu->mPartyStatsDown[i] = down;
        menu->mPartyEquipped[i]  = equipped;
    }

    menu->UpdateEquipEligibility((u8) type, (u8) id);
}

void cMainEquip::Face::Init() {
    MenuManager *menu = MenuManager::GetInstance();
    menu->GetMainObj()->AllocateTiles(&mObjChars, 16, 0);
    menu->GetMainObjPalette()->AllocatePalettes(&mObjPalette, 1);
    mLoaded  = false;
    mPending = false;
}

void cMainEquip::Face::Load(s32 index) {
    this->Free();
    mLoaded               = true;
    cCharacter *character = gCharacterManager->GetCharacter(index);
    if (!character) {
        return;
    }
    char path[512];
    CharacterAppearance appearance = character->GetAppearance();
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

void cMainEquip::Face::Upload() {
    if (mPending) {
        mPending          = false;
        MenuManager *menu = MenuManager::GetInstance();
        LoadObjChars(menu->GetMainObj(), &mObjChars, &mChars);
        LoadObjPalette(menu->GetMainObjPalette(), &mObjPalette, &mPalette);
    }
}

void cMainEquip::Face::Free() {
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
