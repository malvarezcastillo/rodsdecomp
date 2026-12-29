#include "058_FieldDetails/cFieldDetails.hpp"
#include "Character/JobData.hpp"
#include "Character/cCharacter.hpp"
#include "Graphics/FadeManager.hpp"
#include "Item/Inventory.hpp"
#include "Item/cItemDatabase.hpp"
#include "Menu/EquipmentPreview.hpp"
#include "Menu/MenuGraphics.hpp"
#include "Menu/MenuInput.hpp"
#include "Network/Network.hpp"
#include "Sound/SoundManager.hpp"
#include "System/cFile.hpp"

#include <stdio.h>

extern u16 data_020c4cc0[4][5];

static const MenuRect sButtons[] = {{224, 176, 255, 192}, {176, 24, 207, 39}, {44, 152, 107, 173}, {148, 152, 211, 173},
                                    {228, 24, 251, 39},   {4, 24, 27, 39},    {224, 0, 255, 15},   {8, 48, 247, 63},
                                    {8, 64, 247, 79},     {8, 80, 247, 95},   {8, 96, 247, 111},   {8, 112, 247, 127},
                                    {8, 128, 247, 143}};
static const PaletteTiming sPaletteTiming = {{11, 9, 9, 9, 35, 9, 9, 9}};
static const u8 sSlotIcons[]              = {99, 100, 103, 101, 102, 104, 105, 106};

static s32 GetRefineColor(s32 level) {
    return level == 0 ? 0 : 5;
}

class cMainEquipSelect : public cFieldMenuMode {
    enum WeaponType {
        BOW = 4
    };
    enum Job {
        DUAL_WIELD = 12
    };
    typedef EquipmentPreview<cMainEquipSelect> Preview;

public:
    /* 0020 */ cMainEquipSelect *mSelf;
    /* 0024 */ bool mBackgroundLoaded;
    /* 0025 */ bool mHasCard;
    /* 0026 */ bool mHasEquipment;
    /* 0027 */ u8 mCanEquip;
    /* 0028 */ bool mPending;
    /* 0029 */ bool mSwitchSubMenu;
    /* 002A */ bool mHasSlots;
    /* 002B */ EquipmentSet mEquipment;
    /* 0064 */ ItemType mType;
    /* 0068 */ s32 mId;
    /* 006C */ u8 mUnk_6C[2];
    /* 006E */ u8 mUnk_6E;
    /* 006F */ u8 mListPage;
    /* 0070 */ u8 mPageCount;
    /* 0071 */ u8 mIndex;
    /* 0072 */ u8 mRows;
    /* 0073 */ u8 mCount;
    /* 0074 */ u8 mPaletteFrame;
    /* 0076 */ u16 mFrameTimer;
    /* 0078 */ u8 mUnk_78[8];
    /* 0080 */ cNtrPltRamBlk mTextPalette;
    /* 00A0 */ cNtrBgChrVrmBlk mTextChars;
    /* 00C4 */ u8 mText[32 * 24 * 32];
    /* 60C4 */ cNtrObjChrVrmBlk mObjChars;
    /* 60E8 */ cNtrPltRamBlk mObjPalette;
    /* 6108 */ MenuCells mCells;
    /* 6120 */ MenuAnimations mAnimations;
    /* 6138 */ cG2DCellAnim mNext;
    /* 61A4 */ cG2DCellAnim mPrevious;
    /* 6210 */ cNtrBgScrVrmBlk mBg1;
    /* 623C */ cNtrBgScrVrmBlk mBg2;
    /* 6268 */ cNtrBgScrVrmBlk mBg3;
    /* 6294 */ cNtrBgChrVrmBlk mBgChars;
    /* 62B8 */ cNtrBgChrVrmBlk mBg2Chars;
    /* 62DC */ cNtrPltRamBlk mBgPalette;
    /* 62FC */ MenuPalette mPalette;
    /* 6314 */ u16 *mPaletteAddress;
    /* 6318 */ u8 mCurrentPalette;
    /* 631C */

    cMainEquipSelect();
    virtual ~cMainEquipSelect();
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
        if (MenuManager::GetInstance()->GetButtonState(6) || mSwitchSubMenu ||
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
    void InitList();
    void ResetPage();
    void CheckEquipment();
    void SetEquipped();
    void UpdateSelection();
    void UpdateDetailsButton();
    void Confirm();
    void ApplyEquipment();
    void CheckCards();
    void UpdateDetails();
    void Back();
    void ReadEquipment();
    void RefreshCharacter(bool party, bool skipStats);
    void PreviewEquipment();
    void CompareEquipment();
    void UpdateConditions();

    cFieldDetails *GetDetails() {
        return static_cast<cFieldDetails *>(MenuManager::GetInstance()->GetSubMenu());
    }
    void ShowFull() {
        MenuManager::GetInstance()->mUnk_EB0 = 15;
        MenuManager::GetInstance()->mUnk_EAC = 120;
        data_020ddbd8->PlaySound(2);
    }
    void CountEquipment(cCharacter *character) {
        s32 slot;
        bool arrow     = character->IsType4();
        s32 job        = character->mJob;
        slot           = MenuManager::GetInstance()->mEquipSlot;
        Inventory *inv = Inventory::GetInstance();
        mCount         = inv->CountEquipment(1, slot, job == DUAL_WIELD, arrow);
    }
    void LoadSubMenu() {
        s32 next          = MenuManager::GetInstance()->GetSubMenu()->mNextMenuId;
        MenuManager *menu = MenuManager::GetInstance();
        menu->LoadMenu(true, next);
        MenuManager::GetInstance()->GetSubMenu()->mState = 0;
        MenuManager::GetInstance()->GetSubMenu()->vfunc_08();
        MenuManager::GetInstance()->GetSubMenu()->mState = 5;
    }
};

cMainEquipSelect::cMainEquipSelect() {
    MenuManager *menu      = MenuManager::GetInstance();
    mSelf                  = this;
    mMenuId                = 18;
    mNextMenuId            = 18;
    mState                 = 0;
    mFrameTimer            = 0;
    mPaletteFrame          = 0;
    mListPage              = 0;
    mPageCount             = 8;
    mIndex                 = 0;
    mRows                  = 0;
    mCount                 = 0;
    mType                  = ITEM_CONSUMPTION;
    mId                    = 0;
    mUnk_6E                = 0xff;
    mBackgroundLoaded      = false;
    mHasCard               = false;
    mHasSlots              = false;
    mHasEquipment          = 0;
    mCanEquip              = 0;
    mPending               = false;
    mSwitchSubMenu         = false;
    menu->mShowCharacters  = false;
    menu->mUnk_EBB         = true;
    menu->mUnk_EA0         = 1;
    menu->mPartyEnabled[0] = 1;
    menu->mPartyEnabled[1] = 1;
    menu->mPartyEnabled[2] = 1;
}

cMainEquipSelect::~cMainEquipSelect() {
    this->vfunc_1C();
}

void cMainEquipSelect::InitGraphics() {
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

void cMainEquipSelect::vfunc_0C() {
    MenuManager::GetInstance()->GetMainBg()->AllocateScreen(&mBg1, 1, 0, 24, 0, 0, 0, 0);
    MenuManager::GetInstance()->GetMainBg()->AllocateScreen(&mBg2, 2, 0, 24, 0, 0, 5, 1);
    MenuManager::GetInstance()->GetMainBg()->AllocateScreen(&mBg3, 3, 0, 24, 0, 0, 4, 2);
    MI_CpuClearFast(mText, sizeof(mText));
    mRedraw = true;
}

void cMainEquipSelect::vfunc_10() {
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
    mNext.Init(mCells.mData, mAnimations.mData, NULL);
    mNext.SetSequence(19, true);
    mPrevious.Init(mCells.mData, mAnimations.mData, NULL);
    mPrevious.SetSequence(20, true);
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
        buffer.Load("sis1510_sose_bg1_nsc.bin");
        cNsc file(buffer.mData);
        CopyBgScreen(file, mBg3, mBgChars, mBgPalette, 3, false);
    }
    mBackgroundLoaded = true;
    this->LoadPalette(&mTextPalette, data_020ddb30->GetLocalizedPath("font.NCLR", 0));

    InitTextMap(mBg1, mTextChars, mTextPalette, 1);
}

void cMainEquipSelect::vfunc_08() {
    if (mState != 0) {
        return;
    }
    this->InitGraphics();
    this->vfunc_0C();
    this->vfunc_10();
    MenuManager::GetInstance()->func_02062994();
    mState                           = 6;
    u8 member                        = MenuManager::GetInstance()->GetCharacterSlot();
    CharacterAppearance::UnitId unit = data_020ddb08->GetCharacter(member)->GetAppearance().mUnk_00;
    EquipSlot slot                   = (EquipSlot) MenuManager::GetInstance()->mEquipSlot;
    Inventory *inv                   = Inventory::GetInstance();
    mHasEquipment                    = inv->GetEquippedItem(unit, slot, &mType, &mId);
    this->ReadEquipment();
    MenuManager::GetInstance()->mUnk_ECA = false;
    if (MenuManager::GetInstance()->mPreviousMainMenuId != 21) {
        MenuManager::GetInstance()->mItemId = 0;
        this->InitList();
    } else {
        s32 equipped = mHasEquipment;
        u8 index     = MenuManager::GetInstance()->mItemId + equipped;
        this->InitList();
        mListPage = index / 6;
        this->ResetPage();
        MenuManager::GetInstance()->mItemId = index - equipped;
        mIndex                              = index;
        this->CheckEquipment();
        this->SetEquipped();
        this->UpdateDetails();
    }
    this->CompareEquipment();
    MenuManager::GetInstance()->GetSubMenu()->mRedraw = true;
}

s32 cMainEquipSelect::vfunc_2C(fx32 step) {
    switch (mState) {
        case 0:
            this->vfunc_08();
            MenuManager::GetInstance()->ClearNotice();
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
            return 60;
        case 5:
            MenuManager::GetInstance()->func_020629ec();
            mNext.Tick(FX32_ONE);
            mPrevious.Tick(FX32_ONE);
            if (MenuManager::GetInstance()->HasMessage() && MenuManager::GetInstance()->TickMessage()) {
                MenuManager::GetInstance()->mUnk_EB0              = 0;
                MenuManager::GetInstance()->GetSubMenu()->mRedraw = true;
            }
            break;
        case 10:
            this->LoadSubMenu();
            FadeManager::GetInstance()->FadeIn(false, true, 2);
            this->vfunc_58();
            this->UpdateDetails();
            mState                               = 5;
            MenuManager::GetInstance()->mUnk_E9C = 5;
            if (mSwitchSubMenu) {
                this->LoadSubMenu();
                MenuManager::GetInstance()->GetMainMenu()->mState = 5;
                MenuManager::GetInstance()->mUnk_E9C              = 5;
                FadeManager::GetInstance()->FadeIn(false, true, 2);
                mSwitchSubMenu = false;
            }
            break;
    }
    return 18;
}

s32 cMainEquipSelect::vfunc_30() {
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

void cMainEquipSelect::LoadPalette(cNtrPltRamBlk *block, const char *path) {
    LoadMainPalette(block, path);
}

void cMainEquipSelect::DrawText() {
    char text[64];
    s32 equipped = 0;
    MenuManager::GetInstance()->SetMenuMessage(76);
    this->DrawMessage(mText, 32, 1, &MenuManager::GetInstance()->mMenuMessage, false, 10, 2, 0, 0);
    MenuManager::GetInstance()->SetMenuMessage(132);
    this->DrawMessage(mText, 32, 1, &MenuManager::GetInstance()->mMenuMessage, false, 44, 30, 0, 0);

    this->DrawNotice();
    s32 offset;
    if (mHasSlots) {
        MenuButtonSequence sequence = GetButtonSequence(3, ACTION_BUTTON, ACTION_BUTTON_DOWN);
        offset                      = MenuManager::GetInstance()->GetButtonState(3);
        DrawMainCell(&mCells, &mAnimations, 148, 152 + offset, mObjChars, mObjPalette, 3, sequence, 0);
    } else {
        offset = 0;
        DrawMainCell(&mCells, &mAnimations, 148, 152, mObjChars, mObjPalette, 3, 145, 0);
    }
    MenuManager::GetInstance()->SetMenuMessage(423);
    this->DrawMessage(mText, 32, 0, &MenuManager::GetInstance()->mMenuMessage, false, 150, 156 + offset, 0, 0);

    if (mHasEquipment) {
        if (!mListPage) {
            Inventory *inventory = Inventory::GetInstance();
            MenuManager *menu    = MenuManager::GetInstance();
            menu->mMenuMessage.Format(inventory->GetItemName(mType, mId));
            this->DrawMessage(mText, 32, 3, &MenuManager::GetInstance()->mMenuMessage, false, 29, 51, 0, 0);

            u32 slots = Inventory::GetInstance()->GetCardSlotCount(mType, mId);
            u8 member = MenuManager::GetInstance()->GetCharacterSlot();
            s32 unit  = data_020ddb08->GetCharacter(member)->GetAppearance().mUnk_00;
            if (slots) {
                s32 slot     = MenuManager::GetInstance()->mEquipSlot;
                inventory    = Inventory::GetInstance();
                s32 count    = inventory->CountEquippedCards(unit, slot);
                u16 sequence = (*(data_020c4cc0 + slots - 1))[count];
                DrawMainCell(&mCells, &mAnimations, 216, 48, mObjChars, mObjPalette, 1, sequence, 0);
            }
            DrawMainCell(&mCells, &mAnimations, 10, 48, mObjChars, mObjPalette, 1, 51, 0);
        }
        equipped = 1;
    }
    for (s32 i = mListPage * 6; i < (mListPage + 1) * 6; i++) {
        if (i - equipped < 0) {
            continue;
        }
        if (i >= mCount + equipped) {
            break;
        }
        ItemType type         = ITEM_CONSUMPTION;
        s32 id                = 0;
        u8 member             = MenuManager::GetInstance()->GetCharacterSlot();
        cCharacter *character = data_020ddb08->GetCharacter(member);
        s32 job               = character->mJob;
        WeaponType kind       = (WeaponType) character->GetAppearance().mUnk_24;
        s32 color;
        MenuManager *menu;
        Inventory *names;
        s32 slot = MenuManager::GetInstance()->mEquipSlot;
        u32 index;
        Inventory *inventory = Inventory::GetInstance();
        index                = inventory->FindEquipment(1, slot, i - equipped, job == DUAL_WIELD, kind == BOW);
        Inventory::GetInstance()->GetEquipment(1, index, &type, &id);
        names = Inventory::GetInstance();
        menu  = MenuManager::GetInstance();
        menu->mMenuMessage.Format(names->GetItemName(type, id));
        color    = 2;
        u32 mask = 0xffffffff;
        if (type != ITEM_ARROW) {
            ItemType itemType    = type;
            s32 itemId           = id;
            cItemDatabase *items = cItemDatabase::GetInstance();
            mask                 = items->GetItem(itemType, itemId)->GetJobMask();
        }
        if (mask & (1 << job)) {
            color = GetRefineColor(Inventory::GetInstance()->GetRefine(1, index));
        }
        menu = MenuManager::GetInstance();
        this->DrawMessage(mText, 32, color, &menu->mMenuMessage, false, 29, 51 + i % 6 * 16, 0, 0);
        u32 slots = Inventory::GetInstance()->GetCardSlotCount(type, id);
        if (slots) {
            s32 count    = Inventory::GetInstance()->CountEquipmentCards(1, index);
            u16 sequence = data_020c4cc0[slots - 1][count];
            DrawMainCell(&mCells, &mAnimations, 216, 48 + i % 6 * 16, mObjChars, mObjPalette, 1, sequence, 0);
        }
    }
    if (!MenuManager::GetInstance()->GetButtonState(6) && !mSwitchSubMenu) {
        MenuManager::GetInstance();
    }
    MenuManager::GetInstance()->SetMenuMessage(156);
    this->DrawMessage(mText, 32, 0, &MenuManager::GetInstance()->mMenuMessage, false, 231, 2, 0, 0);

    s32 spacing, pressed = 0;
    spacing = 24;
    s32 x   = 0;
    if (mHasEquipment && !mIndex) {
        MenuManager::GetInstance()->SetMenuMessage(149);
        spacing = 0;
    } else {
        MenuManager::GetInstance()->SetMenuMessage(119);
        if (data_020ddb30->mLanguage == 1) {
            spacing = 0;
            x       = 3;
        }
    }
    if (MenuManager::GetInstance()->mItemId == 0xff || !mCanEquip) {
        pressed = 0;
    } else if (MenuManager::GetInstance()->GetButtonState(2)) {
        pressed = 1;
    }
    this->DrawMessage(mText, 32, 0, &MenuManager::GetInstance()->mMenuMessage, false, 58 + x, 156 + pressed, 0, spacing);

    sprintf(text, "%d/%d", mListPage + 1, mPageCount);
    this->DrawString(mText, 32, 1, text, 204, 27, 0, 0);
}

void cMainEquipSelect::DrawNotice() {
    s32 message;
    MenuManager *menu = MenuManager::GetInstance();
    s32 color         = 0;
    message           = 262;
    switch (menu->mUnk_EB0) {
        case 0:
            if (!menu->mPartyEnabled[menu->GetCharacterSlot()]) {
                color   = 12;
                message = 265;
            }
            break;
        case 2:
            color   = 12;
            message = 239;
            break;
        case 14:
            color   = 12;
            message = 265;
            break;
        case 15:
            color   = 12;
            message = 266;
            break;
    }
    menu->SetMenuMessage(message);
    this->DrawMessage(mText, 32, color, &menu->mMenuMessage, false, 10, 178, 0, 0);
}

void cMainEquipSelect::DrawButtons() {
    if (MenuManager::GetInstance()->mItemId != 0xff && mCanEquip) {
        MenuButtonSequence sequence = GetButtonSequence(2, ACTION_BUTTON, ACTION_BUTTON_DOWN);
        s32 y                       = MenuManager::GetInstance()->GetButtonState(2);
        DrawMainCell(&mCells, &mAnimations, 44, 152 + y, mObjChars, mObjPalette, 3, sequence, 0);
    } else {
        DrawMainCell(&mCells, &mAnimations, 44, 152, mObjChars, mObjPalette, 3, 145, 0);
    }
    this->DrawDetailsButton();
    if (mPageCount > 1) {
        if (MenuManager::GetInstance()->GetButtonState(4)) {
            DrawMainCell(&mCells, &mAnimations, 228, 24, mObjChars, mObjPalette, 2, 22, 0);
        } else {
            DrawMainAnimation(mNext, 228, 24, mObjChars, mObjPalette, 2);
        }
        if (MenuManager::GetInstance()->GetButtonState(5)) {
            DrawMainCell(&mCells, &mAnimations, 4, 24, mObjChars, mObjPalette, 2, 21, 0);
        } else {
            DrawMainAnimation(mPrevious, 4, 24, mObjChars, mObjPalette, 2);
        }
    }
    u8 icon = sSlotIcons[MenuManager::GetInstance()->mEquipSlot];
    DrawMainCell(&mCells, &mAnimations, 168, 27, mObjChars, mObjPalette, 2, icon, 0);
    DrawMainCell(&mCells, &mAnimations, 196, 25, mObjChars, mObjPalette, 2, 136, 0);
    s32 back = MenuManager::GetInstance()->GetButtonState(0);
    DrawMainCell(&mCells, &mAnimations, 224, 176, mObjChars, mObjPalette, 1, (u8) back, 0);
    PaletteTiming timing = sPaletteTiming;
    if (++mFrameTimer >= timing.frames[mPaletteFrame]) {
        mFrameTimer = 0;
        if (++mPaletteFrame >= 8) {
            mPaletteFrame = 0;
        }
    }
    this->SetPaletteFrame(mPaletteFrame);
    u8 y = 48 + mIndex % 6 * 16;
    DrawMainCell(&mCells, &mAnimations, 24, y, mObjChars, mObjPalette, 0x402, 4, 0);
}

void cMainEquipSelect::ClearText() {
    MI_CpuClearFast(mText, sizeof(mText));
}

void cMainEquipSelect::vfunc_20(s32 arg) {
    if (mState != 5 && mState != 6 && mState != 10) {
        return;
    }
    MI_CpuCopyFast(MenuManager::GetInstance()->GetMainOam()->mObjects, (void *) HW_OAM, HW_OAM_SIZE);
    MenuManager::GetInstance()->GetMainOam()->Clear();
    MI_CpuCopyFast(mText, mTextChars.GetAddress(), sizeof(mText));
}

void cMainEquipSelect::vfunc_18() {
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
    mPalette.Free();
    GX_SetVisiblePlane(GX_PLANEMASK_NONE);
}

void cMainEquipSelect::vfunc_1C() {
    if (mSelf) {
        this->vfunc_18();
        mSelf = NULL;
    }
}
void cMainEquipSelect::vfunc_58() {
    if (MenuManager::GetInstance()->mUnk_1013) {
        MenuManager::GetInstance()->mPressedButton = 0xff;
        MenuManager::GetInstance()->SetButtonState(1, 1, 0);
        MenuManager::GetInstance()->SetButtonState(2, 1, 0);
        MenuManager::GetInstance()->SetButtonState(3, 1, 0);
        MenuManager::GetInstance()->SetButtonState(4, 1, 0);
        MenuManager::GetInstance()->SetButtonState(5, 1, 0);
        MenuManager::GetInstance()->SetButtonState(6, 1, 0);
        MenuManager::GetInstance()->SetButtonState(0, 1, 0);
        MenuManager::GetInstance()->SetButtonState(13, 1, 0);
    }
}

u8 cMainEquipSelect::vfunc_5C(MenuTouch *touch, u8 result) {
    if (FadeManager::GetInstance()->mFading) {
        return 0;
    }
    if (Multiplayer::IsActive() && MenuManager::GetInstance()->mUnk_EF8 == 0) {
        MenuManager::GetInstance()->func_02062be8();
        return result;
    }

    if (this->vfunc_60(touch, 6) && MenuManager::GetInstance()->mUnk_EDA[2]) {
        if ((touch->flags & 1) && !(touch->flags & 2)) {
            MenuManager::GetInstance()->SetButtonState(6, 1, 1);
            MenuManager::GetInstance()->mPressedButton = 6;
            result                                     = 1;
        }
        if ((touch->flags & 4) && MenuManager::GetInstance()->mPressedButton == 6) {
            MenuManager::GetInstance()->ClearButtons();
            MenuManager::GetInstance()->SetButtonState(6, 1, 0);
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

    if (this->vfunc_60(touch, 0)) {
        if ((touch->flags & 1) && !(touch->flags & 2)) {
            MenuManager::GetInstance()->SetButtonState(0, 1, 1);
            MenuManager::GetInstance()->mPressedButton = 0;
            result                                     = 1;
        }
        if ((touch->flags & 4) && MenuManager::GetInstance()->mPressedButton == 0) {
            this->Back();
            this->RefreshCharacter(true, true);
            data_020ddbd8->PlaySound(1);
        }
    }

    if (this->vfunc_60(touch, 2)) {
        if ((touch->flags & 1) && !(touch->flags & 2)) {
            MenuManager::GetInstance()->SetButtonState(2, 1, 1);
            MenuManager::GetInstance()->mPressedButton = 2;
            result                                     = 1;
        }
        if ((touch->flags & 4) && MenuManager::GetInstance()->mPressedButton == 2) {
            this->vfunc_58();
            MenuManager::GetInstance()->SetButtonState(2, 1, 0);
            this->Confirm();
        }
    }

    if (this->vfunc_60(touch, 3)) {
        if ((touch->flags & 1) && !(touch->flags & 2)) {
            MenuManager::GetInstance()->SetButtonState(3, 1, 1);
            MenuManager::GetInstance()->mPressedButton = 3;
            result                                     = 1;
        }
        if ((touch->flags & 4) && MenuManager::GetInstance()->mPressedButton == 3) {
            this->vfunc_58();
            MenuManager::GetInstance()->SetButtonState(3, 1, 0);
            if (mHasSlots) {
                this->CheckCards();
                data_020ddbd8->PlaySound(0);
            } else {
                data_020ddbd8->PlaySound(2);
            }
        }
    }
    if (mPageCount > 1) {
        if (this->vfunc_60(touch, 4)) {
            if ((touch->flags & 1) && !(touch->flags & 2)) {
                MenuManager::GetInstance()->SetButtonState(4, 1, 1);
                MenuManager::GetInstance()->mPressedButton = 4;
                result                                     = 1;
            }
            if ((touch->flags & 4) && MenuManager::GetInstance()->mPressedButton == 4) {
                this->vfunc_58();
                MenuManager::GetInstance()->SetButtonState(4, 1, 0);
                mListPage = (mListPage + 1) % mPageCount;
                this->ResetPage();
                this->UpdateSelection();
                data_020ddbd8->PlaySound(0);
            }
        }

        if (this->vfunc_60(touch, 5)) {
            if ((touch->flags & 1) && !(touch->flags & 2)) {
                MenuManager::GetInstance()->SetButtonState(5, 1, 1);
                MenuManager::GetInstance()->mPressedButton = 5;
                result                                     = 1;
            }
            if ((touch->flags & 4) && MenuManager::GetInstance()->mPressedButton == 5) {
                this->vfunc_58();
                MenuManager::GetInstance()->SetButtonState(5, 1, 0);
                mListPage = (mListPage + mPageCount - 1) % mPageCount;
                this->ResetPage();
                this->UpdateSelection();
                data_020ddbd8->PlaySound(0);
            }
        }
    }
    for (s32 i = 0; i < 6; ++i) {
        if (this->vfunc_60(touch, i + 7)) {
            if ((touch->flags & 1) && !(touch->flags & 2)) {
                MenuManager::GetInstance()->mPressedButton = i + 7;
                result                                     = 1;
            }
            if ((touch->flags & 4) && i + 7 == MenuManager::GetInstance()->mPressedButton) {
                this->vfunc_58();
                if (mIndex % 6 == i) {
                    this->Confirm();
                } else {
                    mIndex = mListPage * 6 + i;
                    this->UpdateSelection();
                    data_020ddbd8->PlaySound(3);
                }
            }
        }
    }
    return result;
}

bool cMainEquipSelect::vfunc_60(MenuTouch *touch, u8 index) {
    return HitMenuButton(sButtons, touch, index);
}

bool cMainEquipSelect::vfunc_64(MenuTouch *touch, u8 index) {
    return CancelMenuButton(*this, sButtons, touch, index);
}

void cMainEquipSelect::SetPaletteFrame(u8 frame) {
    if (mCurrentPalette != frame) {
        mCurrentPalette = frame;
        MI_CpuCopy8((u8 *) mPalette.mData->pRawData + mCurrentPalette * 32, mPaletteAddress, 18);
    }
}

void cMainEquipSelect::InitList() {
    u8 member             = MenuManager::GetInstance()->GetCharacterSlot();
    cCharacter *character = data_020ddb08->GetCharacter(member);

    s32 equipped = mHasEquipment;
    this->CountEquipment(character);
    mPageCount = (mCount + equipped - 1) / 6 + 1;
    mListPage  = 0;
    this->ResetPage();
    this->UpdateSelection();
    if (mCount + mHasEquipment <= 0) {
        MenuManager::GetInstance()->mUnk_EB0 = 21;
        MenuManager::GetInstance()->mUnk_EAC = 60;
    }
}

void cMainEquipSelect::ResetPage() {
    mIndex                              = mListPage * 6;
    mRows                               = 0;
    MenuManager::GetInstance()->mItemId = 0;
    s32 equipped                        = mHasEquipment;
    for (s32 i = mListPage * 6; i < (mListPage + 1) * 6; i++) {
        if (mHasEquipment && i == 0) {
            continue;
        }
        if (mRows >= mCount || i >= mCount + equipped) {
            break;
        }
        ++mRows;
    }
    if (!mRows) {
        MenuManager::GetInstance()->mItemId = 0xff;
    }
}

void cMainEquipSelect::CheckEquipment() {
    s32 equipped;
    u8 member;
    u32 index;
    cCharacter *character;
    MenuManager *menu      = MenuManager::GetInstance();
    Inventory *inv         = Inventory::GetInstance();
    menu->mPartyEnabled[0] = 1;
    menu->mPartyEnabled[1] = 1;
    menu->mPartyEnabled[2] = 1;
    mHasCard               = false;
    mCanEquip              = 0;
    mHasSlots              = false;
    if (mHasEquipment && !mIndex) {
        menu->mPartyEnabled[menu->GetCharacterSlot()] = 1;
        mCanEquip                                     = 1;
        s32 unit = data_020ddb08->GetCharacter(menu->GetCharacterSlot())->GetAppearance().mUnk_00;
        if (inv->GetEquippedCard(unit, menu->mEquipSlot, 0) != 66) {
            mHasCard = true;
        }
        ItemType type;
        s32 id;
        inv->GetEquippedItem(unit, (EquipSlot) menu->mEquipSlot, &type, &id);
        menu->UpdateEquipEligibility((u8) type, (u8) id);
        if (Inventory::GetInstance()->GetCardSlotCount(type, id)) {
            mHasSlots = true;
        }
        return;
    }
    if (menu->mItemId == 0xff) {
        menu->mPartyEnabled[menu->GetCharacterSlot()] = 1;
        return;
    }
    ItemType type   = ITEM_CONSUMPTION;
    s32 id          = 0;
    equipped        = mHasEquipment;
    member          = menu->GetCharacterSlot();
    character       = data_020ddb08->GetCharacter(member);
    Job job         = (Job) character->mJob;
    WeaponType kind = (WeaponType) character->GetAppearance().mUnk_24;
    index           = inv->FindEquipment(1, menu->mEquipSlot, mIndex - equipped, job == DUAL_WIELD, kind == BOW);
    inv->GetEquipment(1, index, &type, &id);
    s32 canEquip = Preview::CanEquip(menu->GetCharacterSlot(), type, id);
    if (character->GetAppearance().mUnk_00 == 1 && type == ITEM_HELMET && data_020ddb30->mProgress < 1400) {
        canEquip = 0;
    }
    mCanEquip = canEquip;
    if (!mCanEquip) {
        menu->mPartyEnabled[menu->GetCharacterSlot()] = 0;
    } else {
        menu->mPartyEnabled[menu->GetCharacterSlot()] = 1;
    }
    menu->UpdateEquipEligibility((u8) type, (u8) id);
    if (Inventory::GetInstance()->GetCardSlotCount(type, id)) {
        mHasSlots = true;
    }
    if (inv->GetEquipmentCard(1, index, 0) != 66) {
        mHasCard = true;
    }
}

void cMainEquipSelect::SetEquipped() {
    MenuManager::GetInstance()->mEquipped = false;
    if (mHasEquipment && !mIndex) {
        MenuManager::GetInstance()->mEquipped = true;
    }
}

void cMainEquipSelect::UpdateSelection() {
    s32 equipped                          = mHasEquipment;
    MenuManager::GetInstance()->mEquipped = false;
    if (mIndex < mCount + equipped) {
        MenuManager::GetInstance()->mItemId  = mIndex - equipped;
        MenuManager::GetInstance()->mUnk_EAC = 1;
        this->SetEquipped();
    } else {
        MenuManager::GetInstance()->mItemId  = 255;
        s32 timer                            = mCount + equipped > 0 ? 1 : 0;
        MenuManager::GetInstance()->mUnk_EAC = timer;
    }
    this->CheckEquipment();
    this->UpdateDetails();
    this->CompareEquipment();
    this->UpdateDetailsButton();
}

void cMainEquipSelect::UpdateDetailsButton() {
    s32 enabled = 0;
    if (MenuManager::GetInstance()->mItemId != 255) {
        enabled = 1;
    }
    if (MenuManager::GetInstance()->mUnk_EDA[2] == 1) {
        if (enabled == 0) {
            mSwitchSubMenu = false;
            if (MenuManager::GetInstance()->GetSubMenu()->mMenuId == 6) {
                MenuManager::GetInstance()->ClearButtons();
                MenuManager::GetInstance()->SetButtonState(6, 1, 0);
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

void cMainEquipSelect::Confirm() {
    if (mCanEquip) {
        if (mHasEquipment && !mIndex && Inventory::GetInstance()->ItemCount() >= 100) {
            this->ShowFull();
            return;
        }
        ItemType type = ITEM_CONSUMPTION;
        s32 id        = 0;
        s32 equipped  = mHasEquipment;
        if (mIndex - equipped >= 0) {
            u8 member             = MenuManager::GetInstance()->GetCharacterSlot();
            cCharacter *character = data_020ddb08->GetCharacter(member);
            s32 unit              = character->GetAppearance().mUnk_00;

            s32 job         = character->mJob;
            WeaponType kind = (WeaponType) character->GetAppearance().mUnk_24;
            s32 slot        = MenuManager::GetInstance()->mEquipSlot;
            Inventory *inv  = Inventory::GetInstance();
            s32 index       = inv->FindEquipment(1, slot, mIndex - equipped, job == DUAL_WIELD, kind == BOW);
            if (Inventory::GetInstance()->GetEquipment(1, index, &type, &id) &&
                (type == ITEM_2H_SWORD || type == ITEM_2H_SPEAR || type == ITEM_2H_AX || type == ITEM_BOW ||
                 type == ITEM_KATAR)) {
                ItemType right = ITEM_CONSUMPTION, left = ITEM_CONSUMPTION;
                s32 free  = 100 - Inventory::GetInstance()->ItemCount();
                s32 count = 0;
                if (Inventory::GetInstance()->GetEquippedItem(unit, SLOT_RIGHT_HAND, &right, NULL)) {
                    ++count;
                }
                if (Inventory::GetInstance()->GetEquippedItem(unit, SLOT_LEFT_HAND, &left, NULL) &&
                    !(right == ITEM_BOW && left == ITEM_ARROW)) {
                    ++count;
                }
                if (count > free + 1) {
                    this->ShowFull();
                    return;
                }
            }
        }
        mPending = true;
        this->ApplyEquipment();
        data_020ddbd8->PlaySound(0);
    } else {
        MenuManager::GetInstance();
        data_020ddbd8->PlaySound(2);
    }
}

void cMainEquipSelect::ApplyEquipment() {
    if (!mPending) {
        return;
    }
    bool removing  = false;
    bool clearLeft = false;
    EquipSlot slot;

    u8 member                        = MenuManager::GetInstance()->GetCharacterSlot();
    cCharacter *character            = data_020ddb08->GetCharacter(member);
    CharacterAppearance::UnitId unit = character->GetAppearance().mUnk_00;

    slot          = (EquipSlot) MenuManager::GetInstance()->mEquipSlot;
    Equipment old = *Inventory::GetInstance()->GetEquippedData(unit, 0);
    if (mHasEquipment && !mIndex) {
        Inventory::GetInstance()->Unequip(unit, slot);
        if (slot == 0 && old.mType == ITEM_BOW) {
            clearLeft = true;
        }
        removing = true;
    }
    if (!removing) {
        bool arrow    = character->IsType4();
        Job job       = (Job) character->mJob;
        u16 selection = MenuManager::GetInstance()->mItemId;
        s32 index     = Inventory::GetInstance()->FindEquipment(1, slot, selection, job == DUAL_WIELD, arrow);

        job            = (Job) character->mJob;
        Inventory *inv = Inventory::GetInstance();
        inv->Equip(unit, slot, job, index);
        if (slot == 0) {
            Equipment current = *Inventory::GetInstance()->GetEquippedData(unit, 0);
            if (old.mType == ITEM_BOW) {
                if (current.mType != ITEM_BOW) {
                    clearLeft = true;
                }
            } else if (current.mType == ITEM_2H_SWORD || current.mType == ITEM_2H_SPEAR || current.mType == ITEM_2H_AX ||
                       current.mType == ITEM_BOW || current.mType == ITEM_KATAR) {
                clearLeft = true;
            }
        }
    }
    if (clearLeft) {
        Inventory::GetInstance()->Unequip(unit, 1);
    }
    switch (slot) {
        case SLOT_RIGHT_HAND:
        case SLOT_LEFT_HAND: {
            CharacterAppearance appearance = character->GetAppearance();
            ItemType right;
            s32 rightId;
            ItemType left;
            s32 leftId;
            Inventory::GetInstance()->GetEquippedItem(unit, SLOT_RIGHT_HAND, &right, &rightId);
            Inventory::GetInstance()->GetEquippedItem(unit, SLOT_LEFT_HAND, &left, &leftId);
            gJobData.SetWeaponAppearance(appearance.mJob, left, leftId, right, &appearance);
            character->SetAppearance(appearance);
            character->LoadParts(appearance.mUnk_10, 4);
            character->LoadParts(appearance.mUnk_14, 3);
            break;
        }
        case SLOT_HELMET: {
            CharacterAppearance appearance = character->GetAppearance();
            appearance.mUnk_18             = 65535;
            ItemType type;
            s32 id;
            if (!removing && Inventory::GetInstance()->GetEquippedItem(unit, SLOT_HELMET, &type, &id)) {
                appearance.mUnk_18 = gJobData.func_02084e90(id);
            }
            character->LoadParts(appearance.mUnk_18, 2);
            break;
        }
    }
    this->UpdateConditions();
    this->RefreshCharacter(true, false);
    MenuManager *menu        = MenuManager::GetInstance();
    cCharacterManager *chars = data_020ddb08;
    chars->func_020559c8(menu->GetCharacterSlot());
    s32 notice = 46;
    if (removing) {
        notice = 47;
    }
    MenuManager::GetInstance()->mUnk_EB0 = notice;
    MenuManager::GetInstance()->mUnk_EAC = 60;
    this->Back();
    EquipSlot selected = (EquipSlot) MenuManager::GetInstance()->mEquipSlot;
    mHasEquipment      = Inventory::GetInstance()->GetEquippedItem(unit, selected, &mType, &mId);
    s32 equipped       = mHasEquipment;
    this->CountEquipment(character);
    mPageCount = (mCount + (u8) equipped - 1) / 6 + 1;
    mListPage  = 0;
    mIndex     = 0;
    this->UpdateDetailsButton();
}

void cMainEquipSelect::CheckCards() {
    MenuManager::GetInstance()->mUnk_EA0 = 5;
    this->SetEquipped();

    u8 member             = MenuManager::GetInstance()->GetCharacterSlot();
    cCharacter *character = data_020ddb08->GetCharacter(member);

    s32 slot = MenuManager::GetInstance()->mEquipSlot;
    if (slot == 1 && character->mJob == DUAL_WIELD) {
        if (MenuManager::GetInstance()->mEquipped) {
            if (mType >= ITEM_KNIFE && mType <= ITEM_BOOK) {
                MenuManager::GetInstance()->mUnk_EDD = 2;
            }
        } else {
            s32 equipped  = mHasEquipment;
            ItemType type = ITEM_CONSUMPTION;
            s32 index     = Inventory::GetInstance()->FindEquipment(1, slot, mIndex - equipped, true, false);
            Inventory::GetInstance()->GetEquipment(1, index, &type, NULL);
            if (type >= ITEM_KNIFE && type <= ITEM_BOOK) {
                MenuManager::GetInstance()->mUnk_EDD = 2;
            }
        }
    }
    MenuManager::GetInstance()->mUnk_E9C                  = 8;
    MenuManager::GetInstance()->GetSubMenu()->mNextMenuId = 6;
    MenuManager::GetInstance()->GetSubMenu()->vfunc_48();
    MenuManager::GetInstance()->GetMainMenu()->mNextMenuId = 21;
    MenuManager::GetInstance()->GetMainMenu()->vfunc_48();
    MenuManager::GetInstance()->mUnk_EEC = 1;
    this->RefreshCharacter(true, true);
}

void cMainEquipSelect::UpdateDetails() {
    if (MenuManager::GetInstance()->GetSubMenu()->mMenuId == 6) {
        MenuManager::GetInstance()->GetSubMenu()->mRedraw = true;
        this->GetDetails()->Refresh();
    } else if (MenuManager::GetInstance()->GetSubMenu()->mMenuId == 1) {
        MenuManager::GetInstance()->GetSubMenu()->mRedraw = true;
        this->PreviewEquipment();
    }
}

void cMainEquipSelect::Back() {
    MenuManager *menu      = MenuManager::GetInstance();
    menu->mPartyEnabled[0] = 1;
    menu->mPartyEnabled[1] = 1;
    menu->mPartyEnabled[2] = 1;
    menu->SetButtonState(0, 1, 0);
    menu->mUnk_E9C                                         = 8;
    MenuManager::GetInstance()->GetMainMenu()->mNextMenuId = 17;
    MenuManager::GetInstance()->GetMainMenu()->vfunc_48();
    if (MenuManager::GetInstance()->GetSubMenu()->mMenuId != 1) {
        MenuManager::GetInstance()->GetSubMenu()->mNextMenuId = 1;
        MenuManager::GetInstance()->GetSubMenu()->vfunc_48();
    }
    menu->mEquipped = false;
}

void cMainEquipSelect::ReadEquipment() {
    s32 i;
    MenuManager::GetInstance()->func_02061f24(false);

    u8 member             = MenuManager::GetInstance()->GetCharacterSlot();
    cCharacter *character = data_020ddb08->GetCharacter(member);
    s32 unit              = character->GetAppearance().mUnk_00;

    for (i = 0; i < 8; i++) {
        Equipment item       = *Inventory::GetInstance()->GetEquippedData(unit, i);
        mEquipment.mItems[i] = item;
    }
}

void cMainEquipSelect::RefreshCharacter(bool party, bool skipStats) {
    u8 member             = MenuManager::GetInstance()->GetCharacterSlot();
    cCharacter *character = data_020ddb08->GetCharacter(member);

    if (!skipStats) {
        s32 unit = character->GetAppearance().mUnk_00;
        Inventory::GetInstance()->func_02094860(unit, NULL);
        MenuManager::GetInstance()->RecalculateStats(party);
        character->mStats.mConditions.RefreshStats();
    }
    MenuManager::GetInstance()->func_02061f24(party);
    MenuManager::GetInstance()->GetSubMenu()->mRedraw = true;
}

void cMainEquipSelect::PreviewEquipment() {
    EquipSlot slot = (EquipSlot) MenuManager::GetInstance()->mEquipSlot;

    u8 member             = MenuManager::GetInstance()->GetCharacterSlot();
    cCharacter *character = data_020ddb08->GetCharacter(member);
    s32 unit              = character->GetAppearance().mUnk_00;

    Equipment item;
    if (MenuManager::GetInstance()->mEquipped || !mCanEquip) {
        item = *Inventory::GetInstance()->GetEquippedData(unit, slot);
    } else {
        bool arrow    = character->IsType4();
        s32 job       = character->mJob;
        u16 selection = MenuManager::GetInstance()->mItemId;
        s32 index     = Inventory::GetInstance()->FindEquipment(1, slot, selection, job == DUAL_WIELD, arrow);
        item          = *Inventory::GetInstance()->GetEquipmentData(1, index);
    }
    Preview::Preview(MenuManager::GetInstance()->GetCharacterSlot(), slot, item, &mEquipment);
    mEquipment.mItems[slot] = item;
}

void cMainEquipSelect::CompareEquipment() {
    u8 i;
    MenuManager *menu = MenuManager::GetInstance();
    if (menu->mItemId == 0xff) {
        for (u8 i = 0; i < 3; i++) {
            menu->mUnk_EC0[i] = 0;
            menu->mUnk_EC3[i] = 0;
            menu->mUnk_EC6[i] = 0;
        }
        menu->mPartyEnabled[0] = 0;
        menu->mPartyEnabled[1] = 0;
        menu->mPartyEnabled[2] = 0;
        return;
    }
    EquipSlot slot = (EquipSlot) menu->mEquipSlot;

    u8 member             = MenuManager::GetInstance()->GetCharacterSlot();
    cCharacter *character = data_020ddb08->GetCharacter(member);

    Equipment item;
    if (menu->mEquipped) {
        CharacterAppearance::UnitId unit = character->GetAppearance().mUnk_00;
        item                             = *Inventory::GetInstance()->GetEquippedData(unit, slot);
    } else {
        bool arrow     = character->IsType4();
        Job job        = (Job) character->mJob;
        u16 selection  = menu->mItemId;
        Inventory *inv = Inventory::GetInstance();
        s32 index      = inv->FindEquipment(1, slot, selection, job == DUAL_WIELD, arrow);
        item           = *Inventory::GetInstance()->GetEquipmentData(1, index);
    }

    u32 type = item.mType;
    for (i = 0; i < 3; ++i) {
        bool up = false, down = false;
        EquipSlot equip = Preview::ChooseSlot(i, (ItemType) type);
        if (menu->mItemId != 0xff && Preview::CanEquip(i, (ItemType) type, item.mId)) {
            Preview::Compare(i, equip, item, &up, &down);
        }
        bool equipped     = Preview::IsEquipped(i, (ItemType) type, item.mId);
        menu->mUnk_EC0[i] = up;
        menu->mUnk_EC3[i] = down;
        menu->mUnk_EC6[i] = equipped;
    }
    menu->UpdateEquipEligibility(item.mType, item.mId);
}

void cMainEquipSelect::UpdateConditions() {
    u8 member             = MenuManager::GetInstance()->GetCharacterSlot();
    cCharacter *character = data_020ddb08->GetCharacter(member);

    if (!character) {
        return;
    }
    ItemType type = ITEM_CONSUMPTION;
    s32 unit      = character->GetAppearance().mUnk_00;
    Inventory::GetInstance()->GetEquippedItem(unit, SLOT_RIGHT_HAND, &type, NULL);
    if (character->mStats.mConditions.IsActive(14) && type != ITEM_1H_SWORD) {
        character->mStats.mConditions.Remove(14);
    }
    if (character->mStats.mConditions.IsActive(15) && type != ITEM_2H_SWORD) {
        character->mStats.mConditions.Remove(15);
    }
    if (character->mStats.mConditions.IsActive(27) && type != ITEM_1H_AX && type != ITEM_2H_AX && type != ITEM_CLUB) {
        character->mStats.mConditions.Remove(27);
    }
    if (character->mStats.mConditions.IsActive(29) && type != ITEM_1H_AX && type != ITEM_2H_AX && type != ITEM_CLUB) {
        character->mStats.mConditions.Remove(29);
    }
}
