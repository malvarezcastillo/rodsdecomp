#include "053_FieldMenu/cFieldMenu.hpp"
#include "058_FieldDetails/cFieldDetails.hpp"
#include "Character/cCharacter.hpp"
#include "Character/cUnit.hpp"
#include "Graphics/FadeManager.hpp"
#include "Item/Inventory.hpp"
#include "Item/cItemDatabase.hpp"
#include "Menu/EquipmentPreview.hpp"
#include "Menu/MenuFace.hpp"
#include "Menu/MenuGraphics.hpp"
#include "Menu/MenuInput.hpp"
#include "Network/Network.hpp"
#include "Sound/SoundManager.hpp"
#include "System/cFile.hpp"

#include <stdio.h>
#include <string.h>

extern u16 data_020c4cc0[4][5];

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
    /* 0024 */ bool mUnk_24;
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
    virtual void vfunc_08();
    virtual void vfunc_0C();
    virtual void vfunc_10();
    virtual void vfunc_18();
    virtual void vfunc_1C();
    virtual void vfunc_20(s32 arg);
    virtual s32 vfunc_2C(fx32 step);
    virtual s32 vfunc_30();
    virtual void vfunc_58();
    virtual u8 vfunc_5C(MenuTouch *touch, u8 result);
    virtual bool vfunc_60(MenuTouch *touch, u8 index);
    virtual bool vfunc_64(MenuTouch *touch, u8 index);

    void InitGraphics();
    void LoadPalette(cNtrPltRamBlk *block, const char *path);
    void DrawText();
    void DrawNotice();

    void DrawDetailsButton() {
        u8 palette;
        u16 tile;
        bool details = false;
        if (MenuManager::GetInstance()->GetButtonState(1) || mSwitchSubMenu ||
            MenuManager::GetInstance()->GetSubMenu()->mMenuId == 6) {
            details = true;
        }
        u8 sequence;
        if (!MenuManager::GetInstance()->mUnk_EDA[2] && !details) {
            sequence = 142;
        } else {
            sequence = details ? 10 : 9;
        }
        palette          = mObjPalette.mFirstPalette;
        tile             = mObjChars.mTileOffset;
        MenuManager *oam = MenuManager::GetInstance();
        oam->GetMainOam()->DrawCell(&mCells, &mAnimations, 224, 0, tile, palette, 2, sequence, 0);
    }
    void DrawButtons();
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
        MenuManager::GetInstance()->GetSubMenu()->vfunc_08();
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
        menu->mUnk_EB0 = 14;
        menu->mUnk_EAC = 0;
    }
    void ShowEmpty(MenuManager *menu) {
        menu->mUnk_EB0 = 21;
        menu->mUnk_EAC = 0;
    }
};

cMainEquip::Face::Face() {
    mLoaded  = false;
    mPending = false;
}

cMainEquip::cMainEquip() {
    mSelf                                       = this;
    mUnk_24                                     = false;
    mMenuId                                     = 17;
    mNextMenuId                                 = 17;
    mState                                      = 0;
    mButtonTimer                                = 0;
    mFrameTimer                                 = 0;
    mPaletteFrame                               = 0;
    mRightDisabled                              = false;
    mLeftDisabled                               = false;
    mHelmetDisabled                             = false;
    mSwitchSubMenu                              = false;
    mCardMode                                   = false;
    mHasSlot                                    = false;
    mSecondAccessory                            = false;
    mSecondWeapon                               = false;
    mSlot                                       = 0xff;
    MenuManager::GetInstance()->mShowCharacters = false;
    MenuManager::GetInstance()->mUnk_EBB        = true;
}
cMainEquip::~cMainEquip() {
    this->vfunc_1C();
    MenuManager::GetInstance()->mUnk_EDA[2] = 0;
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

void cMainEquip::vfunc_0C() {
    MenuManager::GetInstance()->GetMainBg()->AllocateScreen(&mBg1, 1, 0, 24, 0, 0, 0, 0);
    MenuManager::GetInstance()->GetMainBg()->AllocateScreen(&mBg2, 2, 0, 24, 0, 0, 5, 1);
    MenuManager::GetInstance()->GetMainBg()->AllocateScreen(&mBg3, 3, 0, 24, 0, 0, 4, 2);
    MI_CpuClearFast(mText, sizeof(mText));
    mRedraw = true;
}

void cMainEquip::vfunc_10() {
    MI_CpuClear8((void *) HW_BG_PLTT, HW_BG_PLTT_SIZE);
    MenuManager::GetInstance()->GetMainBg()->AllocateTiles(&mTextChars, 2, 32 * 24);
    cFile::ChangeDir(data_020ddb30->Get2DPath("/down_menu/cell"));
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
    gray.Load(data_020ddb30->Get2DPath("/up_menu/face/sis1708_gray_m.NCLR"));
    gray.Load(data_020ddb30->Get2DPath("/up_menu/face/sis1788_gray_f.NCLR"));
    LoadObjPalette(MenuManager::GetInstance()->GetMainObjPalette(), &mGrayMale, &gray);
    LoadObjPalette(MenuManager::GetInstance()->GetMainObjPalette(), &mGrayFemale, &gray);
    cFile::ChangeDir(data_020ddb30->Get2DPath("/down_menu/bg"));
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

    this->LoadPalette(&mTextPalette, data_020ddb30->GetLocalizedPath("font.NCLR", 0));

    InitTextMap(mBg1, mTextChars, mTextPalette, 1);
}

void cMainEquip::vfunc_08() {
    if (mState != 0) {
        return;
    }
    this->InitGraphics();
    this->vfunc_0C();
    this->vfunc_10();
    MenuManager *menu = MenuManager::GetInstance();
    menu->mEquipped   = true;
    if (menu->mUnk_EB9) {
        mUnk_24        = true;
        menu->mUnk_EBB = false;
        menu->func_02062994();
    }
    if (Multiplayer::IsActive()) {
        s32 local = 0;
        if (Multiplayer::GetInstance()) {
            local = Multiplayer::GetInstance()->GetLocalId();
        }
        MenuManager::GetInstance()->SetCharacterSlot(local);
    }
    if (MenuManager::GetInstance()->mPreviousMainMenuId == 27) {
        menu->mUnk_EBB = false;
    }
    for (s32 i = 0; i < 3; i++) {
        menu->mUnk_EC0[(u8) i]      = 0;
        menu->mUnk_EC3[(u8) i]      = 0;
        menu->mUnk_EC6[(u8) i]      = 0;
        menu->mPartyEnabled[(u8) i] = 1;
    }
    if (MenuManager::GetInstance()->mPreviousMainMenuId != 18) {
        if (menu->mUnk_EEC == 4) {
            u32 card             = menu->mCardIndex;
            Inventory *inv       = Inventory::GetInstance();
            s32 id               = inv->GetCardId(card);
            cItemDatabase *items = cItemDatabase::GetInstance();
            s32 slot             = items->GetItem(ITEM_CARD, id)->GetCardSlotType();
            menu->mEquipSlot     = slot;
            mSlot                = slot;
            mCardMode            = true;
            this->CheckCardSlots();
            menu->mUnk_EDD = 0;
        } else {
            menu->mUnk_EA0   = 1;
            menu->mEquipSlot = 8;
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

s32 cMainEquip::vfunc_2C(fx32 step) {
    switch (mState) {
        case 0:
            this->vfunc_08();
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
            MenuManager::GetInstance()->func_020629ec();
            if (mButtonTimer > 0 && --mButtonTimer == 0) {
                this->vfunc_58();
            }
            if (MenuManager::GetInstance()->HasMessage() && MenuManager::GetInstance()->TickMessage()) {
                MenuManager::GetInstance()->mUnk_EB0              = 0;
                MenuManager::GetInstance()->GetSubMenu()->mRedraw = true;
            }
            break;
        case 10:
            if (mSwitchSubMenu) {
                this->LoadSubMenu();
                MenuManager::GetInstance()->GetMainMenu()->mState = 5;
                MenuManager::GetInstance()->mUnk_E9C              = 5;
                FadeManager::GetInstance()->FadeIn(false, true, 2);
                mSwitchSubMenu = false;
            }
            break;
    }
    return 17;
}

s32 cMainEquip::vfunc_30() {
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
        unit      = data_020ddb08->GetCharacter(member)->GetAppearance().mUnk_00;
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
                u16 sequence = data_020c4cc0[slots - 1][count];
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
            if (data_020ddb08->GetCharacter(member)->mJob == 12 && slot == 0 && (mHasSlot || mSecondWeapon)) {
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
    switch (menu->mUnk_EB0) {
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
            this->DrawDetailsButton();
        }
        s32 i;
        Face *face = mFaces;
        for (i = 0; i < 3; face++, i++) {
            cCharacter *character = data_020ddb08->GetCharacter(i);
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
                    u8 gender  = character->GetAppearance().mUnk_08 / 23;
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
    s32 priority         = mHelmetDisabled && MenuManager::GetInstance()->mEquipSlot == 2 ? 0x401 : 0x402;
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
        cCharacter *character = data_020ddb08->GetCharacter(member);
        ItemType type         = ITEM_CONSUMPTION;
        s32 unit              = character->GetAppearance().mUnk_00;
        Inventory::GetInstance()->GetEquippedItem(unit, SLOT_LEFT_HAND, &type, NULL);
        for (i = 0; i < 8; i++) {
            if (slot == 6 && i >= 6 && i <= 7) {
                return;
            }
            if (i == 1 && slot == 0 && character->mJob == 12 && type >= ITEM_KNIFE && type <= ITEM_BOOK) {
                continue;
            }
            if (slot != i) {
                DrawMainCell(&mCells, &mAnimations, 16, 40 + i * 16, mObjChars, mObjPalette, priority, 107, 0);
            }
        }
    }
}

void cMainEquip::ClearText() {
    MI_CpuClearFast(mText, sizeof(mText));
}

void cMainEquip::vfunc_20(s32 arg) {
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

void cMainEquip::vfunc_18() {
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

void cMainEquip::vfunc_1C() {
    if (mSelf) {
        this->vfunc_18();
        if (data_020ddb08->GetCharacter(29)) {
            data_020ddb08->DeleteCharacter(29);
        }
        mSelf = NULL;
    }
}

void cMainEquip::vfunc_58() {
    if (MenuManager::GetInstance()->mUnk_1013) {
        MenuManager::GetInstance()->mPressedButton = 0xff;
        MenuManager::GetInstance()->SetButtonState(1, 1, 0);
        MenuManager::GetInstance()->SetButtonState(0, 1, 0);
        MenuManager::GetInstance()->SetButtonState(13, 1, 0);
    }
}

u8 cMainEquip::vfunc_5C(MenuTouch *touch, u8 result) {
    if (FadeManager::GetInstance()->mFading || mButtonTimer > 0) {
        return 0;
    }
    if (Multiplayer::IsActive() && MenuManager::GetInstance()->mUnk_EF8 == 0) {
        MenuManager::GetInstance()->func_02062be8();
        return result;
    }

    if (((!mUnk_24 && MenuManager::GetInstance()->mPreviousMainMenuId == 11) ||
         MenuManager::GetInstance()->mPreviousMainMenuId == 18 || MenuManager::GetInstance()->mPreviousMainMenuId == 20 ||
         MenuManager::GetInstance()->mPreviousMainMenuId == 21 || MenuManager::GetInstance()->mPreviousMainMenuId == 10) &&
        MenuManager::GetInstance()->mUnk_EBB) {
        for (s32 i = 0; i < 3; i++) {
            if (!data_020ddb08->GetCharacter(i)) {
                continue;
            }
            s32 button = i + 2;
            if (this->vfunc_60(touch, button)) {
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
                            data_020ddbd8->PlaySound(2);
                            continue;
                        }
                    }
                    this->SelectCharacter(i);
                    mButtonTimer = 10;
                    data_020ddbd8->PlaySound(0);
                    return 1;
                }
            }
        }
    }
    if (this->IsPartyMenu()) {
        if (this->vfunc_60(touch, 1) && MenuManager::GetInstance()->mUnk_EDA[2] && !mCardMode) {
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
                MenuManager::GetInstance()->mUnk_E9C             = 10;
                FadeManager::GetInstance()->FadeOut(false, true, 0, 2);
                mSwitchSubMenu = true;
                data_020ddbd8->PlaySound(0);
            }
        }
    }
    for (s32 i = 0; i < 8; i++) {
        if (this->vfunc_60(touch, i + 5)) {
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
                            if (data_020ddb08->GetCharacter(member)->mJob == 12 && slot == 0) {
                                if ((i == 0 && mHasSlot) || (i == 1 && mSecondWeapon)) {
                                    if (i == 1) {
                                        MenuManager::GetInstance()->mUnk_EDD = 2;
                                    }
                                    MenuManager::GetInstance()->mUnk_E9C                   = 8;
                                    MenuManager::GetInstance()->GetMainMenu()->mNextMenuId = 21;
                                    MenuManager::GetInstance()->GetMainMenu()->vfunc_48();
                                    data_020ddbd8->PlaySound(0);
                                    return 1;
                                }
                            } else if (slot == i && mHasSlot) {
                                MenuManager::GetInstance()->mUnk_E9C                   = 8;
                                MenuManager::GetInstance()->GetMainMenu()->mNextMenuId = 21;
                                MenuManager::GetInstance()->GetMainMenu()->vfunc_48();
                                data_020ddbd8->PlaySound(0);
                                return 1;

                            } else {
                                data_020ddbd8->PlaySound(2);
                            }
                        } else if (slot == 6 && ((i == 6 && mHasSlot) || (i == 7 && mSecondAccessory))) {
                            if (i == 7) {
                                MenuManager::GetInstance()->mUnk_EDD = 1;
                            }
                            MenuManager::GetInstance()->GetCharacterSlot();
                            MenuManager::GetInstance()->mUnk_E9C                   = 8;
                            MenuManager::GetInstance()->GetMainMenu()->mNextMenuId = 21;
                            MenuManager::GetInstance()->GetMainMenu()->vfunc_48();
                            data_020ddbd8->PlaySound(0);
                            return 1;

                        } else {
                            data_020ddbd8->PlaySound(2);
                        }
                    } else if (this->IsPartyMenu()) {
                        if (MenuManager::GetInstance()->mUnk_EB0 != 21) {
                            this->OpenSlot(i);
                        } else {
                            data_020ddbd8->PlaySound(2);
                        }
                    }
                } else if (mCardMode) {
                    mSlot = i;
                    data_020ddbd8->PlaySound(0);
                } else {
                    this->SelectSlot(i);
                    if (MenuManager::GetInstance()->GetSubMenu()->mMenuId == 6) {
                        if (MenuManager::GetInstance()->mUnk_EDA[2]) {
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
    if (this->vfunc_60(touch, 0)) {
        if ((touch->flags & 1) && !(touch->flags & 2)) {
            MenuManager::GetInstance()->SetButtonState(0, 1, 1);
            MenuManager::GetInstance()->mPressedButton = 0;
            result                                     = 1;
        }
        if ((touch->flags & 4) && 0 == MenuManager::GetInstance()->mPressedButton) {
            MenuManager::GetInstance()->SetButtonState(0, 1, 0);
            MenuManager::GetInstance()->mUnk_E9C = 8;
            switch (MenuManager::GetInstance()->GetMode()) {
                case 16:
                    MenuManager::GetInstance()->GetMainMenu()->mNextMenuId = 27;
                    MenuManager::GetInstance()->GetMainMenu()->vfunc_48();
                    MenuManager::GetInstance()->func_0206170c(15);
                    break;
                case 22:
                    MenuManager::GetInstance()->GetMainMenu()->mNextMenuId = 27;
                    MenuManager::GetInstance()->GetMainMenu()->vfunc_48();
                    MenuManager::GetInstance()->func_0206170c(21);
                    break;
                case 35:
                    MenuManager::GetInstance()->GetMainMenu()->mNextMenuId = 27;
                    MenuManager::GetInstance()->GetMainMenu()->vfunc_48();
                    MenuManager::GetInstance()->func_0206170c(34);
                    break;

                default:
                    if (mCardMode) {
                        MenuManager::GetInstance()->mUnk_E9C                  = 8;
                        MenuManager::GetInstance()->GetSubMenu()->mNextMenuId = 6;
                        MenuManager::GetInstance()->GetSubMenu()->vfunc_48();
                        MenuManager::GetInstance()->GetMainMenu()->mNextMenuId = 20;
                        MenuManager::GetInstance()->GetMainMenu()->vfunc_48();

                        MenuManager::GetInstance()->mUnk_EEC = 0;
                        MenuManager::GetInstance()->mUnk_EDD = 0;
                    } else if (this->IsPartyMenu()) {
                        if (MenuManager::GetInstance()->GetSubMenu()->mMenuId != 1) {
                            MenuManager::GetInstance()->GetSubMenu()->mNextMenuId = 1;
                            MenuManager::GetInstance()->GetSubMenu()->vfunc_48();
                        }
                        MenuManager::GetInstance()->GetMainMenu()->mNextMenuId = 11;
                        MenuManager::GetInstance()->GetMainMenu()->vfunc_48();

                        MenuManager::GetInstance()->mUnk_EBB              = false;
                        MenuManager::GetInstance()->GetSubMenu()->mRedraw = true;
                        mSwitchSubMenu                                    = true;
                        MenuManager::GetInstance()->mUnk_EDA[2]           = 0;
                        MenuManager::GetInstance()->mEquipped             = false;
                    } else {
                        MenuManager::GetInstance()->GetMainMenu()->mNextMenuId = 27;
                        MenuManager::GetInstance()->GetMainMenu()->vfunc_48();
                    }
                    break;
            }
            data_020ddbd8->PlaySound(1);
        }
    }
    return result;
}

bool cMainEquip::vfunc_60(MenuTouch *touch, u8 index) {
    return HitMenuButton(sButtons, touch, index);
}

bool cMainEquip::vfunc_64(MenuTouch *touch, u8 index) {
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
    if (data_020ddb30->mPartyIds[member] != -1) {
        if (member == menu->GetCharacterSlot()) {
            return;
        }
        menu->SetCharacterSlot(member);
        MenuManager::GetInstance()->GetSubMenu()->mRedraw = true;
        menu->func_02061f24(true);
        this->CheckSlots();
        if (!mCardMode) {
            cCharacter *character = data_020ddb08->GetCharacter(member);
            bool available        = true;
            if (slot < 8) {
                s32 unit  = character->GetAppearance().mUnk_00;
                bool dual = character->mJob == 12;
                available = this->HasEquipment(unit, slot, dual, character->IsType4());
            }
            if (available) {
                menu->mUnk_EB0 = 0;
                menu->mUnk_EAC = 0;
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
        if (menu->mUnk_EDA[2]) {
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
            job  = data_020ddb30->GetUnit(unit)->mAppearance.mJob % 17;
            break;
        case 22:
            return;
        default: {
            u8 member = 0xff;
            if (MenuManager::GetInstance()->mPreviousMainMenuId == 27) {
                for (u32 i = 0; i < 3; i++) {
                    MenuManager *menu = MenuManager::GetInstance();
                    s32 id            = data_020ddb30->mPartyIds[(u8) i];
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
                job  = data_020ddb30->GetUnit(unit)->mAppearance.mJob % 17;
            } else {
                cCharacter *character = data_020ddb08->GetCharacter(member);
                unit                  = character->GetAppearance().mUnk_00;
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
    if (unit == 1 && data_020ddb30->mProgress < 1400) {
        mHelmetDisabled = true;
    }
}

void cMainEquip::OpenSlot(s32 slot) {
    if (slot == 0 && mRightDisabled) {
        data_020ddbd8->PlaySound(2);
        return;
    }
    if (slot == 1 && mLeftDisabled) {
        data_020ddbd8->PlaySound(2);
        return;
    }
    if (slot == 2 && mHelmetDisabled) {
        data_020ddbd8->PlaySound(2);
        return;
    }
    MenuManager::GetInstance()->ClearButtons();
    MenuManager::GetInstance()->mUnk_E9C                   = 8;
    MenuManager::GetInstance()->GetMainMenu()->mNextMenuId = 18;
    MenuManager::GetInstance()->GetMainMenu()->vfunc_48();
    data_020ddbd8->PlaySound(0);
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
            cCharacter *character = data_020ddb08->GetCharacter(menu->GetCharacterSlot());
            appearance            = character->GetAppearance();
            job                   = character->mJob;
            unit                  = appearance.mUnk_00;
            break;
        }
        case 1:
            appearance = data_020ddb30->GetUnit(menu->GetCharacterSlot())->mAppearance;
            job        = appearance.mJob % 17;
            unit       = appearance.mUnk_00;
            break;
        default:
            data_020ddbd8->PlaySound(0);
            return;
    }
    if (!mCardMode) {
        EquipSlot selected = (EquipSlot) MenuManager::GetInstance()->mEquipSlot;
        ItemType type;
        s32 id;
        s32 equipped = inventory->GetEquippedItem(unit, selected, &type, &id);
        bool dual    = job == 12;
        bool arrow   = appearance.mUnk_24 == 4;
        u8 count     = inventory->CountEquipment(1, selected, dual, arrow);
        if (count + equipped <= 0) {
            this->ShowEmpty(menu);
        } else if (!disabled) {
            if (this->HasEquipment(unit, selected, dual, arrow)) {
                if (!menu->HasMessage()) {
                    menu->mUnk_EB0 = 0;
                    menu->mUnk_EAC = 0;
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
    data_020ddbd8->PlaySound(0);
}

void cMainEquip::UpdateDetailsButton(s32 slot) {
    if (slot == 8) {
        MenuManager::GetInstance()->mUnk_EDA[2] = 0;
        return;
    }
    s32 enabled = 0;
    u8 member   = MenuManager::GetInstance()->GetCharacterSlot();
    s32 unit    = data_020ddb08->GetCharacter(member)->GetAppearance().mUnk_00;
    ItemType type;
    s32 id;
    if (Inventory::GetInstance()->GetEquippedItem(unit, (EquipSlot) slot, &type, &id)) {
        enabled = 1;
    }
    if (MenuManager::GetInstance()->mUnk_EDA[2] == 1) {
        if (enabled == 0) {
            mSwitchSubMenu = false;
            if (MenuManager::GetInstance()->GetSubMenu()->mMenuId == 6) {
                MenuManager::GetInstance()->ClearButtons();
                MenuManager::GetInstance()->SetButtonState(1, 1, 0);
                MenuManager::GetInstance()->GetMainMenu()->mState     = 10;
                MenuManager::GetInstance()->GetSubMenu()->mNextMenuId = 1;
                MenuManager::GetInstance()->GetSubMenu()->mState      = 8;
                MenuManager::GetInstance()->mUnk_E9C                  = 10;
                FadeManager::GetInstance()->FadeOut(false, true, 0, 2);
                mSwitchSubMenu = true;
            }
            MenuManager::GetInstance()->mUnk_EDA[2] = 0;
        }
    } else if (enabled == 1) {
        MenuManager::GetInstance()->mUnk_EDA[2] = 1;
    }
}

void cMainEquip::CheckCardSlots() {
    u8 member                        = MenuManager::GetInstance()->GetCharacterSlot();
    cCharacter *character            = data_020ddb08->GetCharacter(member);
    CharacterAppearance::UnitId unit = character->GetAppearance().mUnk_00;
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
    cFile::ChangeDir(data_020ddb30->Get2DPath("/up_menu/face"));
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
    CharacterAppearance::UnitId unit = data_020ddb08->GetCharacter(menu->GetCharacterSlot())->GetAppearance().mUnk_00;
    Equipment item;
    item = *Inventory::GetInstance()->GetEquippedData(unit, slot);
    u32 id;
    u32 type = item.mType;
    if (type < ITEM_KNIFE || type > ITEM_ACCESSORY) {
        for (u8 i = 0; i < 3; i++) {
            menu->mUnk_EC0[i] = 0;
            menu->mUnk_EC3[i] = 0;
            menu->mUnk_EC6[i] = 0;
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
        bool equipped     = Preview::IsEquipped(i, (ItemType) type, item.mId);
        menu->mUnk_EC0[i] = up;
        menu->mUnk_EC3[i] = down;
        menu->mUnk_EC6[i] = equipped;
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
    cCharacter *character = data_020ddb08->GetCharacter(index);
    if (!character) {
        return;
    }
    char path[512];
    CharacterAppearance appearance = character->GetAppearance();
    s32 gender                     = appearance.mUnk_08 / 23;
    char sex                       = gender == 0 ? 'm' : 'f';
    s32 face                       = appearance.mUnk_08 % 23;
    s32 id                         = 0x1600 + gender * 0x80 + face;

    sprintf(path, "sis%4x_%d_%c.NCGR", id, face + 1, sex);
    mChars.Load(path);
    u8 color = appearance.mUnk_0C % 8 + gender * 8;
    strcpy(path, data_020c4d54[color]);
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
