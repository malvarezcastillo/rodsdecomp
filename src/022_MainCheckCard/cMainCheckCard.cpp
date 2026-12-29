#include "058_FieldDetails/cFieldDetails.hpp"
#include "Character/cCharacter.hpp"
#include "Item/Inventory.hpp"
#include "Menu/MenuGraphics.hpp"
#include "Menu/MenuInput.hpp"
#include "Network/Network.hpp"
#include "Sound/SoundManager.hpp"
#include "System/cFile.hpp"

static const MenuRect sButtons[] = {
    {224, 176, 255, 192}, {96, 152, 159, 169}, {24, 48, 231, 63}, {24, 64, 231, 79}, {24, 80, 231, 95}, {24, 96, 231, 111},
};

static const PaletteTiming sPaletteTiming = {{11, 9, 9, 9, 35, 9, 9, 9}};

class cMainCheckCard : public cFieldMenuMode {
public:
    /* 0020 */ cMainCheckCard *mSelf;
    /* 0024 */ u8 mUnk_24[8];
    /* 002C */ u8 mSelection;
    /* 002D */ u8 mStorage;
    /* 002E */ bool mShowButton;
    /* 002F */ u8 mUnk_2F;
    /* 0030 */ bool mFull;
    /* 0031 */ bool mValidSelection;
    /* 0032 */ u8 mPaletteFrame;
    /* 0034 */ u16 mFrameTimer;
    /* 0038 */ cMessage mCardMessage;
    /* 0060 */ cBuffer mCardBuffer;
    /* 006C */ cMessage mEquipmentMessage;
    /* 0094 */ cBuffer mEquipmentBuffer;
    /* 00A0 */ cNtrPltRamBlk mTextPalette;
    /* 00C0 */ cNtrBgChrVrmBlk mTextChars;
    /* 00E4 */ u8 mText[32 * 24 * 32];
    /* 60E4 */ cNtrObjChrVrmBlk mObjChars;
    /* 6108 */ cNtrPltRamBlk mObjPalette;
    /* 6128 */ MenuCells mCells;
    /* 6140 */ MenuAnimations mAnimations;
    /* 6158 */ cNtrBgScrVrmBlk mBg1;
    /* 6184 */ cNtrBgScrVrmBlk mBg2;
    /* 61B0 */ cNtrBgScrVrmBlk mBg3;
    /* 61DC */ cNtrBgChrVrmBlk mBgChars;
    /* 6200 */ cNtrBgChrVrmBlk mBg2Chars;
    /* 6224 */ cNtrPltRamBlk mBgPalette;
    /* 6244 */ MenuPalette mPalette;
    /* 625C */ u16 *mPaletteAddress;
    /* 6260 */ u8 mCurrentPalette;
    /* 6262 */ s16 mSlot;
    /* 6264 */

    cMainCheckCard();
    virtual ~cMainCheckCard();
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
    void DrawButtons();
    void ClearText();
    void ConfirmSlot();
    void SetPaletteFrame(u8 frame);
    void UpdateSelection();

    s32 GetCharacterId() const {
        u8 slot                               = MenuManager::GetInstance()->GetCharacterSlot();
        const CharacterAppearance &appearance = data_020ddb08->GetCharacter(slot)->GetAppearance();
        return appearance.mUnk_00;
    }

    s32 GetEquipmentIndex() const {
        bool special = false;
        if (MenuManager::GetInstance()->mUnk_EEC != 0) {
            u8 slot = MenuManager::GetInstance()->GetCharacterSlot();
            if (data_020ddb08->GetCharacter(slot)->mJob == 12) {
                special = true;
            }
        }
        u16 id               = MenuManager::GetInstance()->mItemId;
        Inventory *inventory = Inventory::GetInstance();
        return inventory->FindEquipment(mStorage, mSlot, id, special, false);
    }

    s32 GetEquipment(ItemType *type, s32 *id) const {
        s32 index = 0;
        if (MenuManager::GetInstance()->mEquipped) {
            s32 character        = this->GetCharacterId();
            Inventory *inventory = Inventory::GetInstance();
            inventory->GetEquippedItem(character, static_cast<EquipSlot>(mSlot), type, id);
        } else {
            index = this->GetEquipmentIndex();
            Inventory::GetInstance()->GetEquipment(mStorage, index, type, id);
        }
        return index;
    }

    s32 GetCard(s32 index, s32 cardSlot) const {
        if (MenuManager::GetInstance()->mEquipped) {
            s32 character        = this->GetCharacterId();
            Inventory *inventory = Inventory::GetInstance();
            return inventory->GetEquippedCard(character, mSlot, cardSlot);
        }
        return Inventory::GetInstance()->GetEquipmentCard(mStorage, index, cardSlot);
    }
};

cMainCheckCard::cMainCheckCard() :
    mCardMessage(40 * data_020ddb30->GetTextCapacityMultiplier()),
    mCardBuffer(0),
    mEquipmentMessage(40 * data_020ddb30->GetTextCapacityMultiplier()),
    mEquipmentBuffer(0) {
    mSelf                                = this;
    mMenuId                              = 21;
    mNextMenuId                          = 21;
    mState                               = 0;
    MenuManager::GetInstance()->mUnk_EB0 = 0;
    mSelection                           = 0;
    switch (MenuManager::GetInstance()->GetMode()) {
        case 4:
        case 6:
            mStorage = 0;
            break;
        case 2:
        default:
            mStorage = 1;
            break;
    }
    mPaletteFrame                               = 0;
    mFrameTimer                                 = 0;
    MenuManager::GetInstance()->mUnk_EA0        = 5;
    MenuManager::GetInstance()->mUnk_EBA        = false;
    MenuManager::GetInstance()->mShowCharacters = false;
    MenuManager::GetInstance()->mUnk_EAC        = 0;
    MenuManager::GetInstance()->mUnk_EBB        = false;
    mValidSelection                             = false;
    mSlot                                       = 0;
}

cMainCheckCard::~cMainCheckCard() {
    this->vfunc_1C();
}

void cMainCheckCard::InitGraphics() {
    GX_SetGraphicsMode(GX_DISPMODE_GRAPHICS, GX_BGMODE_0, GX_BG0_AS_3D);
    GX_SetVisibleWnd(GX_WNDMASK_NONE);
    GX_SetVisiblePlane(GX_PLANEMASK_BG1 | GX_PLANEMASK_BG2 | GX_PLANEMASK_BG3 | GX_PLANEMASK_OBJ);
    GX_SetOBJVRamModeChar(GX_OBJVRAMMODE_CHAR_1D_32K);
    G2_SetBG0Priority(0);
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

void cMainCheckCard::vfunc_0C() {
    MenuManager::GetInstance()->GetMainBg()->AllocateScreen(&mBg1, 1, 0, 24, 0, 0, 0, 0);
    MenuManager::GetInstance()->GetMainBg()->AllocateScreen(&mBg2, 2, 0, 24, 0, 0, 5, 1);
    MenuManager::GetInstance()->GetMainBg()->AllocateScreen(&mBg3, 3, 0, 24, 0, 0, 4, 2);
    MI_CpuClearFast(mText, sizeof(mText));
    mRedraw = true;
}

void cMainCheckCard::vfunc_10() {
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
    cFile::ChangeDir(data_020ddb30->Get2DPath("/down_menu/bg"));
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
    {
        buffer.Load("sis150e_cak1_bg1_nsc.bin");
        cNsc file(buffer.mData);
        CopyBgScreen(file, mBg3, mBgChars, mBgPalette, 3, false);
    }
    this->LoadPalette(&mTextPalette, data_020ddb30->GetLocalizedPath("font.NCLR", 0));
    u16 *map = (u16 *) mBg1.GetAddress();
    u16 tile = mTextChars.GetTileOffset(1) | (mTextPalette.mFirstPalette << 12);
    for (u16 i = 0; i < 32 * 24; ++i) {
        map[i] = i + tile;
    }
    if (!mCardBuffer.mData) {
        mCardBuffer.func_02040528(data_020ddb30->GetLocalizedPath("msg_card.msg", 0));
        mCardMessage.SetData(mCardBuffer.mData);
        mCardMessage.SetMessage(0);
        mCardMessage.mLineSpacing = 4;
    }
    if (!mEquipmentBuffer.mData) {
        mEquipmentBuffer.func_02040528(data_020ddb30->GetLocalizedPath("msg_equipment_name.msg", 0));
        mEquipmentMessage.SetData(mEquipmentBuffer.mData);
        mEquipmentMessage.SetMessage(0);
        mEquipmentMessage.mLineSpacing = 4;
    }
}

void cMainCheckCard::vfunc_08() {
    if (mState != 0) {
        return;
    }
    this->InitGraphics();
    this->vfunc_0C();
    this->vfunc_10();
    mSlot = MenuManager::GetInstance()->mEquipSlot;
    if (mSlot == 6 && MenuManager::GetInstance()->mUnk_EDD == 1) {
        mSlot = 7;
    } else if (mSlot == 0 && MenuManager::GetInstance()->mUnk_EDD == 2) {
        mSlot = 1;
    }
    mFull = false;
    if (MenuManager::GetInstance()->mEquipped) {
        s32 character        = this->GetCharacterId();
        Inventory *inventory = Inventory::GetInstance();
        if (!inventory->HasEmptyEquippedSlot(character, mSlot)) {
            mFull = true;
        }
        if (Inventory::GetInstance()->GetEquippedCard(character, mSlot, 0) == 66) {
            mValidSelection = true;
        }
    } else {
        s32 index = this->GetEquipmentIndex();
        if (!Inventory::GetInstance()->HasEmptySlot(mStorage, index)) {
            mFull = true;
        }
        if (Inventory::GetInstance()->GetEquipmentCard(mStorage, index, 0) == 66) {
            mValidSelection = true;
        }
    }
    MenuManager::GetInstance()->func_02062994();
    switch (MenuManager::GetInstance()->mUnk_EEC) {
        case 3:
        case 5:
            mShowButton = false;
            break;
        default:
            mShowButton = true;
            break;
    }
    mState = 6;
}

s32 cMainCheckCard::vfunc_2C(fx32 step) {
    switch (mState) {
        case 0:
            this->vfunc_08();
            break;
        case 1:
        case 2:
        case 3:
        case 4:
        case 9:
        case 10:
            break;
        case 6:
            this->UpdateSelection();
            break;
        case 7:
            mState = 8;
            break;
        case 8:
            return 60;
        case 5:
            MenuManager::GetInstance()->func_020629ec();
            break;
    }
    return 21;
}

s32 cMainCheckCard::vfunc_30() {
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

void cMainCheckCard::LoadPalette(cNtrPltRamBlk *block, const char *path) {
    LoadMainPalette(block, path);
}

// Fake match: the default optimizer moves the appearance ID loads past the inventory calls in both draw methods.
#pragma push
#pragma opt_dead_assignments off
void cMainCheckCard::DrawText() {
    s32 title = 71;
    switch (MenuManager::GetInstance()->mPreviousMainMenuId) {
        case 13:
            break;
        case 20:
            title = 74;
            break;
        case 18:
            title = 76;
            break;
        case 40:
        case 42:
            title = 336;
            break;
        case 30:
            title = 413;
            break;
    }
    MenuManager::GetInstance()->SetMenuMessage(title);
    this->DrawMessage(mText, 32, 1, &MenuManager::GetInstance()->mMenuMessage, false, 10, 2, 0, 0);

    ItemType type = ITEM_CONSUMPTION;
    s32 id        = 0;
    s32 index     = this->GetEquipment(&type, &id);
    mEquipmentMessage.SetMessage(Inventory::GetInstance()->GetEquipmentNameId(type, id));
    this->DrawMessage(mText, 32, 1, &mEquipmentMessage, false, 32, 29, 0, 0);
    MenuManager::GetInstance()->SetMenuMessage(146);
    this->DrawMessage(mText, 32, 1, &MenuManager::GetInstance()->mMenuMessage, false, 37, 127, 0, 0);

    u32 count = Inventory::GetInstance()->GetCardSlotCount(type, id);
    for (u32 i = 0; i < count; ++i) {
        s32 card = this->GetCard(index, i);
        if (card == 66) {
            break;
        }
        // The original also fetches the inventory before using the card ID directly.
        Inventory::GetInstance();
        mCardMessage.SetMessage(card);
        this->DrawMessage(mText, 32, 0, &mCardMessage, false, 31, 51 + i * 16, 0, 0);
    }

    if (mShowButton) {
        s32 x       = 110;
        u8 spacing  = 24;
        s32 offset  = 0;
        s32 message = 147;
        switch (MenuManager::GetInstance()->mUnk_EEC) {
            case 1:
            case 2:
                message = 424;
                x       = 98;
                spacing = 0;
                break;
            case 3:
                break;
            case 0:
            case 4:
            default:
                if (data_020ddb30->mLanguage == 1) {
                    spacing = 0;
                    offset  = 4;
                }
                break;
        }
        MenuManager::GetInstance()->SetMenuMessage(message);
        s32 y = 0;
        if (!mFull && MenuManager::GetInstance()->GetButtonState(1)) {
            y = 1;
        }
        this->DrawMessage(mText, 32, 0, &MenuManager::GetInstance()->mMenuMessage, false, x + offset, 156 + y, 0, spacing);
        if (mFull) {
            MenuManager::GetInstance()->SetMenuMessage(283);
            this->DrawMessage(mText, 32, 12, &MenuManager::GetInstance()->mMenuMessage, false, 10, 178, 0, 0);
            return;
        }
    }
    MenuManager::GetInstance()->SetMenuMessage(249);
    this->DrawMessage(mText, 32, 0, &MenuManager::GetInstance()->mMenuMessage, false, 10, 178, 0, 0);
}

void cMainCheckCard::DrawButtons() {
    if (mShowButton) {
        u16 sequence;
        s32 y = 0;
        if (mFull) {
            sequence = 145;
        } else if (MenuManager::GetInstance()->GetButtonState(1)) {
            sequence = 92;
            y        = 1;
        } else {
            sequence = 91;
        }
        u8 palette = mObjPalette.mFirstPalette;
        u16 tile   = mObjChars.mTileOffset;
        MenuManager::GetInstance()->GetMainOam()->DrawCell(&mCells, &mAnimations, 96, 152 + y, tile, palette, 2, sequence, 0);
    }
    s32 sequence = MenuManager::GetInstance()->GetButtonState(0);
    DrawMainCell(&mCells, &mAnimations, 224, 176, mObjChars, mObjPalette, 2, (u8) sequence, 0);

    PaletteTiming timing = sPaletteTiming;
    if (++mFrameTimer >= timing.frames[mPaletteFrame]) {
        mFrameTimer = 0;
        if (++mPaletteFrame >= 8) {
            mPaletteFrame = 0;
        }
    }
    this->SetPaletteFrame(mPaletteFrame);
    u8 cursor = mSelection * 16 + 48;
    DrawMainCell(&mCells, &mAnimations, 24, cursor, mObjChars, mObjPalette, 0x402, 137, 0);
    {
        ItemType type = ITEM_CONSUMPTION;
        s32 id        = 0;
        this->GetEquipment(&type, &id);
        u32 unused = 4 - Inventory::GetInstance()->GetCardSlotCount(type, id);
        for (u32 i = 0; i < unused; ++i) {
            u8 palette = mObjPalette.mFirstPalette;
            u16 tile   = mObjChars.mTileOffset;
            MenuManager::GetInstance()->GetMainOam()->DrawCell(&mCells, &mAnimations, 24, 96 - i * 16, tile, palette, 0x402,
                                                               147, 0);
        }
    }
    {
        ItemType type = ITEM_CONSUMPTION;
        s32 id        = 0;
        s32 index     = this->GetEquipment(&type, &id);
        u32 count     = Inventory::GetInstance()->GetCardSlotCount(type, id);
        for (u32 i = 0; i < count; ++i) {
            u8 seq = this->GetCard(index, i) < 66 ? 49 : 50;
            DrawMainCell(&mCells, &mAnimations, 144 + i * 18, 124, mObjChars, mObjPalette, 2, seq, 0);
        }
    }
}
#pragma pop

void cMainCheckCard::ClearText() {
    MI_CpuClearFast(mText, sizeof(mText));
}

void cMainCheckCard::vfunc_20(s32 arg) {
    if (mState == 5 || mState == 6 || mState == 10) {
        MI_CpuCopyFast(MenuManager::GetInstance()->GetMainOam()->mObjects, (void *) HW_OAM, HW_OAM_SIZE);
        MenuManager::GetInstance()->GetMainOam()->Clear();
        MI_CpuCopyFast(mText, mTextChars.GetAddress(), sizeof(mText));
    }
}

void cMainCheckCard::vfunc_18() {
    if (!mObjChars.IsAllocated()) {
        return;
    }
    this->ClearText();
    MI_CpuCopyFast(mText, mTextChars.GetAddress(), sizeof(mText));
    MenuManager::GetInstance()->GetMainOam()->Clear();
    MI_CpuCopyFast(MenuManager::GetInstance()->GetMainOam()->mObjects, (void *) HW_OAM, HW_OAM_SIZE);
    mCardBuffer.Free();
    mEquipmentBuffer.Free();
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

void cMainCheckCard::vfunc_1C() {
    if (mSelf != NULL) {
        this->vfunc_18();
        mSelf = NULL;
    }
}

void cMainCheckCard::vfunc_58() {
    if (MenuManager::GetInstance()->mUnk_1013) {
        MenuManager::GetInstance()->mPressedButton = 0xFF;
        MenuManager::GetInstance()->SetButtonState(0, 1, 0);
        MenuManager::GetInstance()->SetButtonState(1, 1, 0);
        MenuManager::GetInstance()->SetButtonState(6, 1, 0);
    }
}

u8 cMainCheckCard::vfunc_5C(MenuTouch *touch, u8 result) {
    bool multi = false;
    if (Multiplayer::GetInstance()) {
        multi = true;
        if (Multiplayer::GetInstance()->mMode != 1 && Multiplayer::GetInstance()->mMode != 2) {
            multi = false;
        }
    }
    if (multi && MenuManager::GetInstance()->mUnk_EF8 == 0) {
        MenuManager::GetInstance()->func_02062be8();
        return result;
    }

    if (this->vfunc_60(touch, 0)) {
        if ((touch->flags & 1) && !(touch->flags & 2)) {
            MenuManager::GetInstance()->SetButtonState(0, 1, 1);
            MenuManager::GetInstance()->mPressedButton = 0;
            result                                     = 1;
        }
        if ((touch->flags & 4) && MenuManager::GetInstance()->mPressedButton == 0) {
            // The original assumes a return mode in the range 0 through 5.
            s32 mainMenu, subMenu;
            s32 mode     = 0;
            bool keepSub = false;
            switch (MenuManager::GetInstance()->mUnk_EEC) {
                case 0:
                    mainMenu = 20;
                    subMenu  = 6;
                    break;
                case 1:
                    mainMenu                             = 18;
                    subMenu                              = 1;
                    MenuManager::GetInstance()->mUnk_EDD = 0;
                    break;
                case 2:
                case 3:
                    mainMenu = 13;
                    subMenu  = 6;
                    break;
                case 4:
                    mainMenu = 17;
                    subMenu  = 6;
                    mode     = 4;
                    keepSub  = true;
                    break;
                case 5:
                    mainMenu = MenuManager::GetInstance()->mPreviousMainMenuId;
                    subMenu  = 6;
                    break;
            }
            MenuManager::GetInstance()->mUnk_EEC = mode;
            MenuManager::GetInstance()->ClearButtons();
            MenuManager::GetInstance()->mUnk_E9C = 8;
            if (!keepSub) {
                MenuManager::GetInstance()->GetSubMenu()->mNextMenuId = subMenu;
                MenuManager::GetInstance()->GetSubMenu()->vfunc_48();
            }
            MenuManager::GetInstance()->GetMainMenu()->mNextMenuId = mainMenu;
            MenuManager::GetInstance()->GetMainMenu()->vfunc_48();
            data_020ddbd8->PlaySound(1);
        }
    }
    for (s32 i = 0; i < 4; ++i) {
        if (this->vfunc_60(touch, i + 2)) {
            if ((touch->flags & 1) && !(touch->flags & 2)) {
                MenuManager::GetInstance()->mPressedButton = i + 2;
                result                                     = 1;
            }
            if ((touch->flags & 4) && i + 2 == MenuManager::GetInstance()->mPressedButton) {
                MenuManager::GetInstance()->ClearButtons();
                u8 previous = mSelection;
                if (previous == i) {
                    if (mShowButton) {
                        this->ConfirmSlot();
                    }
                } else {
                    mSelection = i;
                    this->UpdateSelection();
                    if (!mValidSelection) {
                        mSelection = previous;
                        data_020ddbd8->PlaySound(2);
                        mValidSelection = true;
                    } else {
                        data_020ddbd8->PlaySound(3);
                    }
                }
            }
        }
    }
    if (mShowButton && this->vfunc_60(touch, 1)) {
        if ((touch->flags & 1) && !(touch->flags & 2)) {
            MenuManager::GetInstance()->SetButtonState(1, 1, 1);
            MenuManager::GetInstance()->mPressedButton = 1;
            result                                     = 1;
        }
        if ((touch->flags & 4) && MenuManager::GetInstance()->mPressedButton == 1) {
            this->vfunc_58();
            MenuManager::GetInstance()->SetButtonState(1, 1, 0);
            this->ConfirmSlot();
        }
    }
    return result;
}

bool cMainCheckCard::vfunc_60(MenuTouch *touch, u8 index) {
    return HitMenuButton(sButtons, touch, index);
}

bool cMainCheckCard::vfunc_64(MenuTouch *touch, u8 index) {
    return CancelMenuButton(*this, sButtons, touch, index);
}

// Fake match: the original reads the character ID before each inventory lookup.
#pragma push
#pragma opt_dead_assignments off
void cMainCheckCard::ConfirmSlot() {
    if (mFull) {
        data_020ddbd8->PlaySound(2);
        return;
    }
    if (MenuManager::GetInstance()->mEquipped) {
        s32 character        = this->GetCharacterId();
        Inventory *inventory = Inventory::GetInstance();
        if (inventory->GetEquippedCard(character, mSlot, mSelection) != 66) {
            data_020ddbd8->PlaySound(2);
            return;
        }
    } else {
        s32 index = this->GetEquipmentIndex();
        if (Inventory::GetInstance()->GetEquipmentCard(mStorage, index, mSelection) != 66) {
            data_020ddbd8->PlaySound(2);
            return;
        }
    }

    data_020ddbd8->PlaySound(0);
    switch (MenuManager::GetInstance()->mUnk_EEC) {
        case 0:
            MenuManager::GetInstance()->mUnk_EEA = true;
            break;
        case 4:
            MenuManager::GetInstance()->ClearButtons();
            MenuManager::GetInstance()->mUnk_E9C               = 8;
            MenuManager::GetInstance()->mMainMenu->mNextMenuId = 20;
            MenuManager::GetInstance()->mMainMenu->vfunc_48();
            return;
        case 1:
        case 2: {
            ItemType type = ITEM_CONSUMPTION;
            s32 id        = 0;
            if (MenuManager::GetInstance()->mEquipped) {
                s32 character        = this->GetCharacterId();
                Inventory *inventory = Inventory::GetInstance();
                inventory->GetEquippedItem(character, static_cast<EquipSlot>(mSlot), &type, &id);
            } else {
                u8 slot              = MenuManager::GetInstance()->GetCharacterSlot();
                s32 job              = data_020ddb08->GetCharacter(slot)->mJob;
                u16 item             = MenuManager::GetInstance()->mItemId;
                Inventory *inventory = Inventory::GetInstance();
                s32 index            = inventory->FindEquipment(mStorage, mSlot, item, job == 12, false);
                Inventory::GetInstance()->GetEquipment(mStorage, index, &type, &id);
            }
            ItemType selected = type;
            MenuManager *menu = MenuManager::GetInstance();
            menu->mUnk_EF0    = selected;
            break;
        }
    }
    MenuManager::GetInstance()->ClearButtons();
    MenuManager::GetInstance()->mUnk_E9C              = 8;
    MenuManager::GetInstance()->mSubMenu->mNextMenuId = 6;
    MenuManager::GetInstance()->mSubMenu->vfunc_48();
    MenuManager::GetInstance()->mMainMenu->mNextMenuId = 20;
    MenuManager::GetInstance()->mMainMenu->vfunc_48();
}
#pragma pop

void cMainCheckCard::SetPaletteFrame(u8 frame) {
    if (mCurrentPalette != frame) {
        mCurrentPalette = frame;
        MI_CpuCopy8((u8 *) mPalette.mData->pRawData + mCurrentPalette * 32, mPaletteAddress, 18);
    }
}

// Fake match: the original keeps the ID in r6 across the inventory lookup and copies the appearance with ip and lr.
#pragma push
#pragma opt_dead_assignments off
void cMainCheckCard::UpdateSelection() {
    ItemType type = ITEM_CONSUMPTION;
    s32 id        = 0;
    s32 index     = this->GetEquipment(&type, &id);
    u32 count     = Inventory::GetInstance()->GetCardSlotCount(type, id);
    if (mSelection < count) {
        s32 card;
        if (MenuManager::GetInstance()->mEquipped) {
            s32 character        = this->GetCharacterId();
            Inventory *inventory = Inventory::GetInstance();
            card                 = inventory->GetEquippedCard(character, mSlot, mSelection);
        } else {
            card = Inventory::GetInstance()->GetEquipmentCard(mStorage, index, mSelection);
        }
        mValidSelection = true;
        if (MenuManager::GetInstance()->mUnk_EEC == 4) {
            return;
        }
        if (MenuManager::GetInstance()->GetSubMenu()->mMenuId == 6) {
            static_cast<cFieldDetails *>(MenuManager::GetInstance()->GetSubMenu())->ShowCard(card);
        }
    } else {
        mValidSelection = false;
    }
}
#pragma pop
