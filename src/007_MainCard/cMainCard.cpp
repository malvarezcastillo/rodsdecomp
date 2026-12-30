#include "058_FieldDetails/cFieldDetails.hpp"
#include "Character/SharedTables.hpp"
#include "Character/cCharacter.hpp"
#include "Character/cChrParam.hpp"
#include "Graphics/FadeManager.hpp"
#include "Item/Inventory.hpp"
#include "Item/cItemDatabase.hpp"
#include "Menu/MenuGraphics.hpp"
#include "Menu/MenuInput.hpp"
#include "Menu/MenuSizes.hpp"
#include "Network/Network.hpp"
#include "Sound/SoundManager.hpp"
#include "System/cFile.hpp"

#include <stdio.h>

static const MenuRect sButtons[] = {{224, 176, 255, 192}, {44, 152, 107, 175}, {148, 152, 211, 175}, {96, 152, 159, 175},
                                    {192, 152, 239, 169}, {228, 24, 255, 40},  {0, 24, 27, 40},      {190, 0, 207, 15},
                                    {232, 0, 249, 15},    {64, 144, 111, 167}, {144, 144, 191, 167}, {8, 48, 247, 63},
                                    {8, 64, 247, 79},     {8, 80, 247, 95},    {8, 96, 247, 111},    {8, 112, 247, 127},
                                    {8, 128, 247, 143}};
static const PaletteTiming sPaletteTiming = {{11, 9, 9, 9, 35, 9, 9, 9}};
static const u8 sCardCounts[]             = {17, 9, 8, 12, 5, 5, 10, 66};
static s32 GetRefineColor(s32 level) {
    return level == 0 ? 0 : 5;
}

class cMainCard : public cFieldMenuMode {
public:
    /* 0020 */ cMainCard *mSelf;
    /* 0024 */ bool mBackgroundLoaded;
    /* 0025 */ bool mEquipmentList;
    /* 0026 */ bool mHasCard;
    /* 0027 */ bool mFull;
    /* 0028 */ bool mDialog;
    /* 0029 */ bool mConfirmed;
    /* 002A */ bool mInsertOnExit;
    /* 002C */ s32 mTransition;
    /* 0030 */ s32 mTimer;
    /* 0034 */ u8 mUnk_34;
    /* 0035 */ u8 mListPage;
    /* 0036 */ u8 mPageCount;
    /* 0037 */ u8 mRow;
    /* 0038 */ u8 mRows;
    /* 003A */ u16 mCount;
    /* 003C */ bool mFiltered;
    /* 0040 */ s32 mCards[66];
    /* 0148 */ u8 mPaletteFrame;
    /* 014A */ u16 mFrameTimer;
    /* 014C */ cMessage mCardMessage;
    /* 0174 */ cBuffer mCardBuffer;
    /* 0180 */ cMessage mEquipmentMessage;
    /* 01A8 */ cBuffer mEquipmentBuffer;
    /* 01B4 */ cNtrPltRamBlk mTextPalette;
    /* 01D4 */ cNtrBgChrVrmBlk mTextChars;
    /* 01F8 */ u8 mText[32 * 24 * 32];
    /* 61F8 */ cNtrObjChrVrmBlk mObjChars;
    /* 621C */ cNtrPltRamBlk mObjPalette;
    /* 623C */ MenuCells mCells;
    /* 6254 */ MenuAnimations mAnimations;
    /* 626C */ cG2DCellAnim mNext;
    /* 62D8 */ cG2DCellAnim mPrevious;
    /* 6344 */ cG2DCellAnim mCursor;
    /* 63B0 */ cNtrBgScrVrmBlk mBg1;
    /* 63DC */ cNtrBgScrVrmBlk mBg2;
    /* 6408 */ cNtrBgScrVrmBlk mBg3;
    /* 6434 */ cNtrBgChrVrmBlk mBgChars;
    /* 6458 */ cNtrBgChrVrmBlk mBg2Chars;
    /* 647C */ cNtrPltRamBlk mBgPalette;
    /* 649C */ cNtrBgChrVrmBlk mUnk_649C;
    /* 64C0 */ cNtrPltRamBlk mUnk_64C0;
    /* 64E0 */ MenuPalette mPalette;
    /* 64F8 */ u16 *mPaletteAddress;
    /* 64FC */ u8 mCurrentPalette;
    /* 64FD */ u8 mButtonMode;
    /* 6500 */

    cMainCard();
    virtual ~cMainCard();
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

    void DrawCardText();
    void DrawEquipmentText();
    void DrawDialogText();
    void DrawDialogButtons();
    void DrawNotice();
    void DrawCardButtons();
    void DrawEquipmentButtons();
    void ClearText();
    u8 TouchDialog(MenuTouch *touch, u8 result);
    u8 TouchCards(MenuTouch *touch, u8 result);
    u8 TouchEquipment(MenuTouch *touch, u8 result);
    void BackToEquip();
    void BackToItems();
    void SetPaletteFrame(u8 frame);
    void InitCards();
    void InitEquipment();
    void ResetPage(bool equipment);
    void ShowCards();
    void UpdateCard();
    void UpdateEquipment();
    void ChooseCard();
    void LoadEquipment();
    void LoadCards();
    void ChooseEquipment();
    void Confirm();
    void InsertCard();
    void Cancel();
    void CheckCards();

    cFieldDetails *GetDetails() {
        return static_cast<cFieldDetails *>(MenuManager::GetInstance()->GetSubMenu());
    }
    void ShowCard() {
        if (MenuManager::GetInstance()->GetSubMenu()->mMenuId == 6) {
            s32 index = MenuManager::GetInstance()->mCardIndex;
            if (index == 0xff) {
                this->GetDetails()->ShowCard(66);
            } else {
                if (mFiltered) {
                    index = mCards[index];
                }
                s32 card = Inventory::GetInstance()->GetCardId(index);
                this->GetDetails()->ShowCard(card);
            }
        }
    }
    bool LoadDetails() {
        bool changed = false;
        if (MenuManager::GetInstance()->GetSubMenu()->mMenuId == 1) {
            MenuManager::GetInstance()->LoadMenu(true, 6);
            MenuManager::GetInstance()->GetSubMenu()->mState = 0;
            MenuManager::GetInstance()->GetSubMenu()->Init();
            MenuManager::GetInstance()->GetSubMenu()->mState = 5;
            changed                                          = true;
        }
        return changed;
    }
    void LoadSubMenu() {
        s32 next          = MenuManager::GetInstance()->GetSubMenu()->mNextMenuId;
        MenuManager *menu = MenuManager::GetInstance();
        menu->LoadMenu(true, next);
        MenuManager::GetInstance()->GetSubMenu()->mState = 0;
        MenuManager::GetInstance()->GetSubMenu()->Init();
        MenuManager::GetInstance()->GetSubMenu()->mState = 5;
    }
    void RestoreEquipment() {
        u8 index = MenuManager::GetInstance()->mItemId;
        this->LoadEquipment();
        MenuManager::GetInstance()->mItemId = index;
        mListPage                           = index / 6;
        this->ResetPage(true);
        mRow = index % 6;
        this->UpdateEquipment();
    }
    void FindSlot(s32 &slot, bool &dual) const {
        slot = MenuManager::GetInstance()->mEquipSlot;
        dual = false;
        if (MenuManager::GetInstance()->mCardMode == 1) {
            u8 member = MenuManager::GetInstance()->GetCharacterSlot();
            if (gCharacterManager->GetCharacter(member)->mJob == 12) {
                dual = true;
            }
        }
        if (MenuManager::GetInstance()->mSlotOverride == 1) {
            slot = 7;
        } else if (MenuManager::GetInstance()->mSlotOverride == 2) {
            dual = true;
        }
    }
    s32 FindEquipment() const {
        bool dual;
        s32 slot;
        this->FindSlot(slot, dual);
        u16 index = MenuManager::GetInstance()->mItemId;
        return Inventory::GetInstance()->FindEquipment(1, slot, index, dual, false);
    }
    void StartTransition(s32 next, bool sub) {
        MenuManager::GetInstance()->GetMainMenu()->mState = 10;
        MenuManager::GetInstance()->mTransition           = 10;
        MenuManager::GetInstance()->mUnk_EBA              = true;
        FadeManager::GetInstance()->FadeOut(true, sub, 0, 2);
        mTransition = next;
    }

    bool EmptySelection() const {
        bool empty = false;
        if ((mEquipmentList ? MenuManager::GetInstance()->mItemId : MenuManager::GetInstance()->mCardIndex) == 0xff) {
            empty = true;
        }
        return empty;
    }
    s32 EquippedSlot() const {
        s32 slot = MenuManager::GetInstance()->mEquipSlot;
        if (MenuManager::GetInstance()->mSlotOverride == 1) {
            slot = 7;
        } else if (MenuManager::GetInstance()->mSlotOverride == 2) {
            slot = 1;
        }
        return slot;
    }
    void ResetSlot() {
        MenuManager::GetInstance()->mRestoreEquipment = false;
        MenuManager::GetInstance()->mEquipped         = false;
        MenuManager::GetInstance()->mEquipSlot        = 8;
        MenuManager::GetInstance()->mItemId           = 0xff;
    }
};
CHECK_MENU_SIZE(cMainCard);

cMainCard::cMainCard() :
    mCardMessage(40 * gGameData->GetTextCapacityMultiplier()),
    mCardBuffer(0),
    mEquipmentMessage(40 * gGameData->GetTextCapacityMultiplier()),
    mEquipmentBuffer(0) {
    mSelf                                       = this;
    mMenuId                                     = 20;
    mNextMenuId                                 = 20;
    mState                                      = 0;
    mTransition                                 = 0;
    mTimer                                      = 0;
    mFrameTimer                                 = 0;
    mPaletteFrame                               = 0;
    mListPage                                   = 0;
    mPageCount                                  = 11;
    mRow                                        = 0;
    mUnk_34                                     = 17;
    mBackgroundLoaded                           = false;
    mHasCard                                    = false;
    mFull                                       = false;
    mDialog                                     = false;
    mConfirmed                                  = false;
    mInsertOnExit                               = false;
    MenuManager::GetInstance()->mShowCharacters = false;
    MenuManager::GetInstance()->mDetailCategory = 5;
    mButtonMode                                 = 0;
}

cMainCard::~cMainCard() {
    this->Release();
}

void cMainCard::InitGraphics() {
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
    G2_SetBG2ControlText(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0x0800, GX_BG_CHARBASE_0x10000);
    G2_SetBG3Priority(2);
    G2_BG3Mosaic(FALSE);
    G2_SetBG3ControlText(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0x1000, GX_BG_CHARBASE_0x14000);
    G2_BlendNone();
    G2_SetBlendAlpha(0, GX_PLANEMASK_BG0 | GX_PLANEMASK_BG1 | GX_PLANEMASK_BG2 | GX_PLANEMASK_BG3, 13, 4);
}

void cMainCard::AllocateScreens() {
    MenuManager::GetInstance()->GetMainBg()->AllocateScreen(&mBg1, 1, 0, 24, 0, 0, 0, 0);
    MenuManager::GetInstance()->GetMainBg()->AllocateScreen(&mBg2, 2, 0, 24, 0, 0, 4, 1);
    MenuManager::GetInstance()->GetMainBg()->AllocateScreen(&mBg3, 3, 0, 24, 0, 0, 5, 2);
    MI_CpuClearFast(mText, sizeof(mText));
    mRedraw = true;
}

void cMainCard::LoadGraphics() {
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
    mNext.Init(mCells.mData, mAnimations.mData, NULL);
    mNext.SetSequence(19, true);
    mPrevious.Init(mCells.mData, mAnimations.mData, NULL);
    mPrevious.SetSequence(20, true);
    mCursor.Init(mCells.mData, mAnimations.mData, NULL);
    mCursor.SetSequence(52, true);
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
    {
        buffer.Load("sis1513_caic_bg1_nsc.bin");
        cNsc file(buffer.mData);
        CopyBgScreen(file, mBg3, mBgChars, mBgPalette, 3, false);
    }

    mBackgroundLoaded = true;
    this->LoadPalette(&mTextPalette, gGameData->GetLocalizedPath("font.NCLR", 0));

    if (!mCardBuffer.mData) {
        mCardBuffer.LoadFile(gGameData->GetLocalizedPath("msg_card.msg", 0));
        mCardMessage.SetData(mCardBuffer.mData);
        this->ResetText();
        mCardMessage.mLineSpacing = 4;
    }
    if (!mEquipmentBuffer.mData) {
        mEquipmentBuffer.LoadFile(gGameData->GetLocalizedPath("msg_equipment_name.msg", 0));
        mEquipmentMessage.SetData(mEquipmentBuffer.mData);
        this->ResetText();
        mEquipmentMessage.mLineSpacing = 4;
    }
    InitTextMap(mBg1, mTextChars, mTextPalette, 1);
}

void cMainCard::Init() {
    if (mState != 0) {
        return;
    }
    this->InitGraphics();
    this->AllocateScreens();
    this->LoadGraphics();
    mState = 6;
    MenuManager::GetInstance()->ResetTime();
    MenuManager::GetInstance()->mNewCard            = false;
    MenuManager::GetInstance()->mButtons[1].mOffset = -32;
    MenuManager::GetInstance()->mButtons[2].mOffset = -32;
    MenuManager::GetInstance()->mButtons[1].mTarget = 0;
    MenuManager::GetInstance()->mButtons[2].mTarget = 0;
    MenuManager::GetInstance()->mCanSelectCharacter = false;
    mFiltered                                       = false;
    switch (MenuManager::GetInstance()->mCardMode) {
        case 1:
            mFiltered                              = true;
            MenuManager::GetInstance()->mCardIndex = 0xff;
            mEquipmentList                         = false;
            this->InitCards();
            mButtonMode = 2;
            break;
        case 2:
            mFiltered                              = true;
            MenuManager::GetInstance()->mEquipped  = false;
            MenuManager::GetInstance()->mCardIndex = 0xff;
            mEquipmentList                         = false;
            this->InitCards();
            mButtonMode = 2;
            break;
        case 4:
            mBackgroundLoaded = false;
            mDialog           = true;
            break;
        case 0: {
            s32 previous = MenuManager::GetInstance()->mPreviousMainMenuId;
            if (previous != 21 && previous != 17) {
                this->ResetSlot();
                MenuManager::GetInstance()->mCardIndex = 0xff;
                mEquipmentList                         = false;
                this->InitCards();
                mButtonMode = 0;
            } else if (previous == 17) {
                mFiltered = false;
                this->LoadCards();
                mButtonMode       = 0;
                mBackgroundLoaded = false;
                mDialog           = false;
                this->ResetSlot();
            } else if (MenuManager::GetInstance()->mRestoreEquipment) {
                MenuManager::GetInstance()->mRestoreEquipment = false;
                this->RestoreEquipment();
                mBackgroundLoaded = false;
                mEquipmentList    = false;
                mDialog           = true;
                mButtonMode       = 0;
            } else {
                this->RestoreEquipment();
                mBackgroundLoaded = false;
                mButtonMode       = 1;
            }
            break;
        }
    }
}

s32 cMainCard::Update(fx32 step) {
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
            if (MenuManager::GetInstance()->mPreviousMainMenuId != 21) {
                this->UpdateCard();
            } else {
                this->ShowCard();
            }
            break;
        case 7:
            mState = 8;
            break;
        case 8:
            if (mInsertOnExit && MenuManager::GetInstance()->mCardMode != 0) {
                this->InsertCard();
                MenuManager::GetInstance()->mCardMode = 0;
            }
            return 60;
        case 5:
            MenuManager::GetInstance()->UpdateTime();
            mNext.Tick(FX32_ONE);
            mPrevious.Tick(FX32_ONE);
            mCursor.Tick(FX32_ONE);
            if (MenuManager::GetInstance()->HasMessage() && MenuManager::GetInstance()->TickMessage()) {
                MenuManager::GetInstance()->mNotice = 0;
            }
            // Original bug: both can't be true, and nothing decrements the timer, so the automatic confirmation never happens.
            if (mTimer > 0) {
                if (mTimer <= 0) {
                    this->Confirm();
                }
            }
            MenuManager::GetInstance()->SlideButtons(4);
            break;
        case 10: {
            bool sub          = false;
            mBackgroundLoaded = false;
            switch (mTransition) {
                case 0:
                case 1:
                    this->LoadCards();
                    sub = this->LoadDetails();
                    FadeManager::GetInstance()->FadeIn(true, sub, 2);
                    if (!MenuManager::GetInstance()->mCardMode) {
                        MenuManager::GetInstance()->mEquipSlot = 8;
                    }
                    break;
                case 2:
                    this->LoadEquipment();
                    FadeManager::GetInstance()->FadeIn(true, false, 2);
                    break;
                case 3:
                    this->LoadCards();
                    FadeManager::GetInstance()->FadeIn(true, false, 2);
                    MenuManager::GetInstance()->mEquipSlot = 8;
                    break;
                case 4:
                    mBackgroundLoaded = false;
                    mDialog           = true;
                    sub               = this->LoadDetails();
                    FadeManager::GetInstance()->FadeIn(true, sub, 2);
                    this->ShowCard();
                    break;
                case 5: {
                    s32 index = MenuManager::GetInstance()->mCardIndex;
                    if (!MenuManager::GetInstance()->mCardMode) {
                        mFiltered = false;
                        this->LoadCards();
                        mButtonMode = 0;
                    } else {
                        mRow = MenuManager::GetInstance()->mCardIndex;
                        if (mRow == 0xff) {
                            mRow = 0;
                        } else {
                            mRow %= 6;
                        }
                        mListPage = index / 6;
                    }
                    mBackgroundLoaded = false;
                    mDialog           = false;
                    FadeManager::GetInstance()->FadeIn(true, false, 2);
                    break;
                }
                case 6:
                case 7:
                    this->LoadSubMenu();
                    FadeManager::GetInstance()->FadeIn(false, true, 2);
                    this->ResetButtons();
                    this->ShowCard();
                    break;
                case 8:
                    mBackgroundLoaded = false;
                    mDialog           = false;
                    mConfirmed        = false;
                    MenuManager::GetInstance();
                    this->InsertCard();
                    if (MenuManager::GetInstance()->mCardMode == 4) {
                        MenuManager::GetInstance()->mEquipped = false;
                    }
                    MenuManager::GetInstance()->mCardMode = 0;
                    FadeManager::GetInstance()->FadeIn(true, true, 2);
                    MenuManager::GetInstance()->mEquipSlot = 8;
                    break;
            }
            mState                                  = 5;
            MenuManager::GetInstance()->mTransition = 5;
            break;
        }
    }
    return 20;
}

s32 cMainCard::Draw() {
    switch (mState) {
        case 8:
            return 1;
        case 4:
        case 5:
        case 6:
        case 10: {
            this->ClearText();
            PaletteTiming timing = sPaletteTiming;
            if (++mFrameTimer >= timing.frames[mPaletteFrame]) {
                mFrameTimer = 0;
                if (++mPaletteFrame >= 8) {
                    mPaletteFrame = 0;
                }
            }
            this->SetPaletteFrame(mPaletteFrame);

            if (mDialog) {
                this->DrawDialogText();
                this->DrawDialogButtons();
            } else if (mEquipmentList) {
                this->DrawEquipmentText();
                this->DrawEquipmentButtons();
            } else {
                this->DrawCardText();
                this->DrawCardButtons();
            }
            break;
        }
    }
    return 0;
}

void cMainCard::LoadPalette(cNtrPltRamBlk *block, const char *path) {
    LoadMainPalette(block, path);
}

void cMainCard::DrawCardText() {
    char text[64];
    MenuManager::GetInstance()->SetMenuMessage(74);
    this->DrawMessage(mText, 32, 1, &MenuManager::GetInstance()->mMenuMessage, false, 10, 2, 0, 0);
    this->DrawNotice();
    MenuManager::GetInstance()->SetMenuMessage(131);
    this->DrawMessage(mText, 32, 1, &MenuManager::GetInstance()->mMenuMessage, false, 48, 30, 0, 0);

    sprintf(text, "%2d/%2d", mListPage + 1, mPageCount);
    this->DrawString(mText, 32, 1, text, 196, 27, 0, 0);
    MenuManager::GetInstance()->SetMenuMessage(420);
    this->DrawMessage(mText, 32, 0, &MenuManager::GetInstance()->mMenuMessage, false, 162, 2, 0, 0);

    s32 group;
    if (mFiltered) {
        switch (MenuManager::GetInstance()->mCardItemType) {
            case ITEM_KNIFE:
            case ITEM_1H_SWORD:
            case ITEM_2H_SWORD:
            case ITEM_1H_SPEAR:
            case ITEM_2H_SPEAR:
            case ITEM_1H_AX:
            case ITEM_2H_AX:
            case ITEM_CLUB:
            case ITEM_ROD:
            case ITEM_BOW:
            case ITEM_KATAR:
            case ITEM_BOOK:
            case ITEM_ARROW:
                group = 0;
                break;
            case ITEM_SHIELD:
                group = 1;
                break;
            case ITEM_HELMET:
                group = 2;
                break;
            case ITEM_ARMOR:
                group = 3;
                break;
            case ITEM_CLOAK:
                group = 4;
                break;
            case ITEM_SHOES:
            case ITEM_ACCESSORY:
                group = 6;
                break;
            default:
                group = 7;
                break;
        }
    } else {
        group = 7;
    }
    sprintf(text, "%2d/%2d", mCount, sCardCounts[group]);
    this->DrawString(mText, 32, 0, text, 222, 3, 0, 0);
    for (s32 i = mListPage * 6; i < (mListPage + 1) * 6; i++) {
        if (i >= mCount) {
            break;
        }
        s32 index = mFiltered ? mCards[i] : i;
        s32 id    = Inventory::GetInstance()->GetCardId(index);
        s32 count = Inventory::GetInstance()->GetCardCount(index);
        s32 max   = Inventory::GetInstance()->GetMaxQuantity(ITEM_CARD, id, 1);
        sprintf(text, "%2d", count);
        s32 color = MenuManager::GetInstance()->GetQuantityColor(count, max);
        this->DrawString(mText, 32, color, text, 231, 51 + i % 6 * 16, 0, 0);
        sprintf(text, "%02d", id + 1);
        this->DrawString(mText, 32, 0, text, 10, 51 + i % 6 * 16, 0, 0);
        mCardMessage.Format(cItemDatabase::GetInstance()->GetItem(ITEM_CARD, id)->GetName());
        this->DrawMessage(mText, 32, 0, &mCardMessage, false, 47, 51 + i % 6 * 16, 0, 0);
        s32 slot     = cItemDatabase::GetInstance()->GetItem(ITEM_CARD, id)->GetCardSlotType();
        u16 sequence = 0;
        switch (slot) {
            case 0:
                sequence = 45;
                break;
            case 1:
                sequence = 47;
                break;
            case 2:
                sequence = 37;
                break;
            case 3:
                sequence = 31;
                break;
            case 4:
                sequence = 39;
                break;
            case 5:
                sequence = 41;
                break;
            case 6:
                sequence = 43;
                break;
        }
        DrawMainCell(&mCells, &mAnimations, 25, 48 + i % 6 * 16, mObjChars, mObjPalette, 1, sequence, 0);
    }
    if (mButtonMode == 0) {
        if (MenuManager::GetInstance()->mButtons[1].mOffset == 0) {
            bool empty = this->EmptySelection();
            MenuManager::GetInstance()->SetMenuMessage(116);
            s32 y = MenuManager::GetInstance()->GetButtonState(1) && !empty ? 1 : 0;
            s32 x = 0;
            if (gGameData->mLanguage == 1) {
                x = 12;
            }
            this->DrawMessage(mText, 32, 0, &MenuManager::GetInstance()->mMenuMessage, false, 52 + x, 156 + y, 0, 0);
        }
        if (MenuManager::GetInstance()->mButtons[2].mOffset == 0) {
            bool empty = this->EmptySelection();
            MenuManager::GetInstance()->SetMenuMessage(119);
            s32 y       = MenuManager::GetInstance()->GetButtonState(2) && !empty ? 1 : 0;
            s32 spacing = 24, x = 0;
            if (gGameData->mLanguage == 1) {
                spacing = 0;
                x       = 3;
            }
            this->DrawMessage(mText, 32, 0, &MenuManager::GetInstance()->mMenuMessage, false, 162 + x, 156 + y, 0, spacing);
        }
    } else if (mButtonMode == 2) {
        if (MenuManager::GetInstance()->mButtons[3].mOffset == 0) {
            MenuManager::GetInstance()->SetMenuMessage(147);
            bool empty  = this->EmptySelection();
            s32 y       = MenuManager::GetInstance()->GetButtonState(3) && !empty ? 1 : 0;
            s32 spacing = 24, x = 0;
            if (gGameData->mLanguage == 1) {
                spacing = 0;
                x       = 4;
            }
            this->DrawMessage(mText, 32, 0, &MenuManager::GetInstance()->mMenuMessage, false, 110 + x, 156 + y, 0, spacing);
        }
    }
}

void cMainCard::DrawEquipmentText() {
    char text[64];
    MenuManager *menu = MenuManager::GetInstance();
    menu->SetMenuMessage(74);
    this->DrawMessage(mText, 32, 1, &MenuManager::GetInstance()->mMenuMessage, false, 10, 2, 0, 0);
    this->DrawNotice();
    menu = MenuManager::GetInstance();
    menu->SetMenuMessage(132);
    this->DrawMessage(mText, 32, 1, &MenuManager::GetInstance()->mMenuMessage, false, 44, 30, 0, 0);

    sprintf(text, "%2d/%2d", mListPage + 1, mPageCount);
    this->DrawString(mText, 32, 1, text, 196, 27, 0, 0);

    for (s32 i = mListPage * 6; i < mListPage * 6 + mRows; i++) {
        if (i >= mCount) {
            break;
        }
        ItemType type = ITEM_CONSUMPTION;
        s32 id        = 0;
        s32 slot;
        bool dual;
        this->FindSlot(slot, dual);
        Inventory *items = Inventory::GetInstance();
        u32 index        = items->FindEquipment(1, slot, i, dual, false);
        items            = Inventory::GetInstance();
        items->GetEquipment(1, index, &type, &id);
        Inventory *names = Inventory::GetInstance();
        mEquipmentMessage.SetMessage(names->GetEquipmentNameId(type, id));
        names     = Inventory::GetInstance();
        s32 color = GetRefineColor(names->GetRefine(1, index));
        this->DrawMessage(mText, 32, color, &mEquipmentMessage, false, 29, 51 + i % 6 * 16, 0, 0);
        u32 slots = Inventory::GetInstance()->GetCardSlotCount(type, id);
        if (slots) {
            s32 count    = Inventory::GetInstance()->CountEquipmentCards(1, index);
            u16 sequence = gCardSlotSequences[slots - 1][count];
            DrawMainCell(&mCells, &mAnimations, 216, 48 + i % 6 * 16, mObjChars, mObjPalette, 1, sequence, 0);
        }
    }
    s32 spacing = 24;
    if (gGameData->mLanguage == 1) {
        spacing = 0;
    }
    MenuManager::GetInstance()->SetMenuMessage(136);
    s32 y = MenuManager::GetInstance()->GetButtonState(3) ? 157 : 156;
    this->DrawMessage(mText, 32, 0, &MenuManager::GetInstance()->mMenuMessage, false, 110, y, 0, spacing);
}

void cMainCard::DrawDialogText() {
    MenuManager::GetInstance()->SetMenuMessage(74);
    this->DrawMessage(mText, 32, 1, &MenuManager::GetInstance()->mMenuMessage, false, 10, 2, 0, 0);

    if (mConfirmed) {
        MenuManager::GetInstance()->SetMenuMessage(32);
    } else {
        MenuManager::GetInstance()->SetMenuMessage(31);
    }
    this->DrawMessage(mText, 32, 1, &MenuManager::GetInstance()->mMenuMessage, false, 26, 66, 0, 0);

    ItemType type = ITEM_CONSUMPTION;
    s32 id        = 0;
    if (MenuManager::GetInstance()->mEquipped) {
        u8 member             = MenuManager::GetInstance()->GetCharacterSlot();
        cCharacter *character = gCharacterManager->GetCharacter(member);
        s32 slot              = this->EquippedSlot();
        s32 unit              = character->GetAppearance().mUnitId;
        Equipment item;
        item = *Inventory::GetInstance()->GetEquippedData(unit, slot);
        type = (ItemType) item.mType;
        id   = item.mId;
    } else {
        s32 index = this->FindEquipment();
        Inventory::GetInstance()->GetEquipment(1, index, &type, &id);
    }
    mEquipmentMessage.SetMessage(Inventory::GetInstance()->GetEquipmentNameId(type, id));
    this->DrawMessage(mText, 32, 1, &mEquipmentMessage, false, 29, 42, 0, 0);
    if (!mConfirmed) {
        s32 spacing = 24, x = 0;
        if (gGameData->mLanguage == 1) {
            spacing = 0;
            x       = 8;
        }
        MenuManager::GetInstance()->SetMenuMessage(134);
        s32 y = MenuManager::GetInstance()->GetButtonState(9) ? 151 : 150;
        this->DrawMessage(mText, 32, 0, &MenuManager::GetInstance()->mMenuMessage, false, 70 + x, y, 0, spacing);

        x = 0;
        if (gGameData->mLanguage == 1) {
            x = 12;
        }
        MenuManager::GetInstance()->SetMenuMessage(135);
        y = MenuManager::GetInstance()->GetButtonState(10) ? 151 : 150;
        this->DrawMessage(mText, 32, 0, &MenuManager::GetInstance()->mMenuMessage, false, 150 + x, y, 0, 0);
    }
}

void cMainCard::DrawDialogButtons() {
    u32 slots;
    s32 index;
    u8 unit;
    u8 seq;
    if (!mConfirmed) {
        {
            seq        = MenuManager::GetInstance()->GetButtonState(9) ? DIALOG_BUTTON_DOWN : DIALOG_BUTTON;
            u8 palette = mObjPalette.mFirstPalette;
            u16 tile   = mObjChars.mTileOffset;
            s32 y      = MenuManager::GetInstance()->GetButtonState(9) ? 145 : 144;
            MenuManager::GetInstance()->GetMainOam()->DrawCell(&mCells, &mAnimations, 64, y, tile, palette, 2, seq, 0);
        }

        {
            seq        = MenuManager::GetInstance()->GetButtonState(10) ? DIALOG_BUTTON_DOWN : DIALOG_BUTTON;
            u8 palette = mObjPalette.mFirstPalette;
            u16 tile   = mObjChars.mTileOffset;
            s32 y      = MenuManager::GetInstance()->GetButtonState(10) ? 145 : 144;
            MenuManager::GetInstance()->GetMainOam()->DrawCell(&mCells, &mAnimations, 144, y, tile, palette, 2, seq, 0);
        }
    } else {
        DrawMainAnimation(mCursor, 228, 160, mObjChars, mObjPalette, 2);
    }

    ItemType type = ITEM_CONSUMPTION;
    s32 id        = 0;

    if (MenuManager::GetInstance()->mEquipped) {
        u8 member = MenuManager::GetInstance()->GetCharacterSlot();
        unit      = gCharacterManager->GetCharacter(member)->GetAppearance().mUnitId;
        s32 slot  = this->EquippedSlot();
        Equipment item;
        item = *Inventory::GetInstance()->GetEquippedData(unit, slot);
        type = (ItemType) item.mType;
        id   = item.mId;
    } else {
        index = this->FindEquipment();
        Inventory::GetInstance()->GetEquipment(1, index, &type, &id);
    }
    slots = Inventory::GetInstance()->GetCardSlotCount(type, id);
    if (slots) {
        s32 count;
        if (MenuManager::GetInstance()->mEquipped) {
            s32 slot = this->EquippedSlot();
            count    = Inventory::GetInstance()->CountEquippedCards(unit, slot);
        } else {
            count = Inventory::GetInstance()->CountEquipmentCards(1, index);
        }
        if (mConfirmed) {
            count++;
        }
        u16 sequence = (*(gCardSlotSequences + slots - 1))[count];
        DrawMainCell(&mCells, &mAnimations, 216, 40, mObjChars, mObjPalette, 1, sequence, 0);
    }
}

void cMainCard::DrawNotice() {
    s32 color   = 0;
    s32 message = 270;
    switch (MenuManager::GetInstance()->mNotice) {
        case 2:
            color   = 12;
            message = 239;
            break;
        case 5:
            color   = 12;
            message = 242;
            break;
        case 13:
            color   = 12;
            message = 264;
            break;
        case 41:
            color   = 3;
            message = 248;
            break;
        default:
            if (mEquipmentList) {
                message = 247;
            }
            break;
    }
    MenuManager::GetInstance()->SetMenuMessage(message);
    this->DrawMessage(mText, 32, color, &MenuManager::GetInstance()->mMenuMessage, false, 10, 178, 0, 0);
}

void cMainCard::DrawCardButtons() {
    if (mButtonMode == 0) {
        u16 sequence;
        s32 y;
        bool empty = false;
        if ((mEquipmentList ? MenuManager::GetInstance()->mItemId : MenuManager::GetInstance()->mCardIndex) == 0xff) {
            empty = true;
        }

        {
            if (empty) {
                sequence = 145;
                y        = 0;
            } else if (MenuManager::GetInstance()->GetButtonState(1)) {
                sequence = 92;
                y        = 1;
            } else {
                sequence = 91;
                y        = 0;
            }
            u8 palette = mObjPalette.mFirstPalette;
            u16 tile   = mObjChars.mTileOffset;
            s16 offset = MenuManager::GetInstance()->mButtons[1].mOffset;
            MenuManager::GetInstance()->GetMainOam()->DrawCell(&mCells, &mAnimations, 44, 152 + y + offset, tile, palette, 3,
                                                               sequence, 0);
        }

        {
            if (empty) {
                sequence = 145;
                y        = 0;
            } else if (MenuManager::GetInstance()->GetButtonState(2)) {
                sequence = 92;
                y        = 1;
            } else {
                sequence = 91;
                y        = 0;
            }
            u8 palette = mObjPalette.mFirstPalette;
            u16 tile   = mObjChars.mTileOffset;
            s16 offset = MenuManager::GetInstance()->mButtons[2].mOffset;
            MenuManager::GetInstance()->GetMainOam()->DrawCell(&mCells, &mAnimations, 148, 152 + y + offset, tile, palette, 3,
                                                               sequence, 0);
        }
    } else if (mButtonMode == 2) {
        u8 palette;
        u16 sequence;
        s32 y;
        bool empty = false;
        if ((mEquipmentList ? MenuManager::GetInstance()->mItemId : MenuManager::GetInstance()->mCardIndex) == 0xff) {
            empty = true;
        }

        {
            if (empty) {
                sequence = 145;
                y        = 0;
            } else if (MenuManager::GetInstance()->GetButtonState(3)) {
                sequence = 92;
                y        = 1;
            } else {
                sequence = 91;
                y        = 0;
            }
            palette  = mObjPalette.mFirstPalette;
            u16 tile = mObjChars.mTileOffset;

            MenuManager::GetInstance()->GetMainOam()->DrawCell(&mCells, &mAnimations, 96, 152 + y, tile, palette, 3, sequence,
                                                               0);
        }
    }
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
    s32 back = MenuManager::GetInstance()->GetButtonState(0);
    DrawMainCell(&mCells, &mAnimations, 224, 176, mObjChars, mObjPalette, 1, (u8) back, 0);
    u8 y = 48 + mRow * 16;
    DrawMainCell(&mCells, &mAnimations, 24, y, mObjChars, mObjPalette, 0x402, 4, 0);
}

void cMainCard::DrawEquipmentButtons() {
    {
        u8 seq;
        seq        = MenuManager::GetInstance()->GetButtonState(3) ? ACTION_BUTTON_DOWN : ACTION_BUTTON;
        u8 palette = mObjPalette.mFirstPalette;
        u16 tile   = mObjChars.mTileOffset;
        s32 y      = MenuManager::GetInstance()->GetButtonState(3) ? 153 : 152;
        MenuManager::GetInstance()->GetMainOam()->DrawCell(&mCells, &mAnimations, 96, y, tile, palette, 2, seq, 0);
    }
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
    s32 back = MenuManager::GetInstance()->GetButtonState(0);
    DrawMainCell(&mCells, &mAnimations, 224, 176, mObjChars, mObjPalette, 1, (u8) back, 0);
    if (++mFrameTimer >= 8) {
        mFrameTimer = 0;
        if (++mPaletteFrame >= 8) {
            mPaletteFrame = 0;
        }
    }
    this->SetPaletteFrame(mPaletteFrame);
    u8 y = 48 + mRow * 16;
    DrawMainCell(&mCells, &mAnimations, 24, y, mObjChars, mObjPalette, 0x402, 4, 0);
}

void cMainCard::ClearText() {
    MI_CpuClearFast(mText, sizeof(mText));
}

void cMainCard::VBlank(s32 arg) {
    if (mState != 5 && mState != 6 && mState != 10) {
        return;
    }
    MI_CpuCopyFast(MenuManager::GetInstance()->GetMainOam()->mObjects, (void *) HW_OAM, HW_OAM_SIZE);
    MI_CpuCopyFast(mText, mTextChars.GetAddress(), sizeof(mText));
    MenuManager::GetInstance()->GetMainOam()->Clear();
    if (mBackgroundLoaded) {
        return;
    }
    cBuffer buffer(0);
    if (mDialog) {
        buffer.Load(gGameData->Get2DPath("/down_menu/bg/sis150b_shih_bg1_nsc.bin"));
    } else if (mEquipmentList) {
        buffer.Load(gGameData->Get2DPath("/down_menu/bg/sis1510_sose_bg1_nsc.bin"));
    } else {
        buffer.Load(gGameData->Get2DPath("/down_menu/bg/sis1513_caic_bg1_nsc.bin"));
    }
    cNsc file(buffer.mData);
    CopyBgScreen(file, mBg3, mBgChars, mBgPalette, 3, false);
    mBackgroundLoaded = true;
}

void cMainCard::FreeGraphics() {
    if (!mObjChars.IsAllocated()) {
        return;
    }
    this->ClearText();
    MI_CpuCopyFast(mText, mTextChars.GetAddress(), sizeof(mText));
    mCardBuffer.Free();
    mEquipmentBuffer.Free();
    MenuManager::GetInstance()->GetMainOam()->Clear();
    MI_CpuCopyFast(MenuManager::GetInstance()->GetMainOam()->mObjects, (void *) HW_OAM, HW_OAM_SIZE);
    mCells.Free();
    mAnimations.Free();
    MenuManager::GetInstance()->GetMainObj()->FreeChars(&mObjChars);
    MenuManager::GetInstance()->GetMainObjPalette()->FreePalette(&mObjPalette);
    MenuManager::GetInstance()->GetMainBg()->FreeChars(&mTextChars);
    MenuManager::GetInstance()->GetMainBg()->FreeChars(&mBgChars);
    MenuManager::GetInstance()->GetMainBg()->FreeChars(&mBg2Chars);
    MenuManager::GetInstance()->GetMainBg()->FreeChars(&mUnk_649C);
    MenuManager::GetInstance()->GetMainBgPalette()->FreePalette(&mTextPalette);
    MenuManager::GetInstance()->GetMainBgPalette()->FreePalette(&mBgPalette);
    MenuManager::GetInstance()->GetMainBgPalette()->FreePalette(&mUnk_64C0);
    MenuManager::GetInstance()->GetMainBg()->FreeScreen(&mBg1);
    MenuManager::GetInstance()->GetMainBg()->FreeScreen(&mBg2);
    MenuManager::GetInstance()->GetMainBg()->FreeScreen(&mBg3);
    mPalette.Free();
    GX_SetVisiblePlane(GX_PLANEMASK_NONE);
}

void cMainCard::Release() {
    if (mSelf) {
        this->FreeGraphics();
        mSelf = NULL;
    }
}

void cMainCard::ResetButtons() {
    if (MenuManager::GetInstance()->mButtonsEnabled) {
        MenuManager::GetInstance()->mPressedButton = 0xff;
        EnableMenuButton(0);
        EnableMenuButton(1);
        EnableMenuButton(2);
        EnableMenuButton(3);
        EnableMenuButton(4);
        EnableMenuButton(5);
        EnableMenuButton(6);
        EnableMenuButton(7);
        EnableMenuButton(8);
        EnableMenuButton(9);
        EnableMenuButton(10);
        EnableMenuButton(17);
    }
}

u8 cMainCard::HandleTouch(MenuTouch *touch, u8 result) {
    if (FadeManager::GetInstance()->mFading) {
        return 0;
    }
    if (Multiplayer::IsActive() && MenuManager::GetInstance()->mTimeLeft == 0) {
        MenuManager::GetInstance()->ReturnToLobby();
        return result;
    }

    if (mDialog) {
        return this->TouchDialog(touch, result);
    }
    if (mEquipmentList) {
        result = this->TouchEquipment(touch, result);
    } else if (mButtonMode == 0) {
        result = this->TouchCards(touch, result);
    } else if (mButtonMode == 2) {
        result = this->TouchEquipment(touch, result);
    }

    if (this->HitButton(touch, 0)) {
        if ((touch->flags & 1) && !(touch->flags & 2)) {
            MenuManager::GetInstance()->SetButtonState(0, 1, 1);
            MenuManager::GetInstance()->mPressedButton = 0;
            result                                     = 1;
        }
        if ((touch->flags & 4) && MenuManager::GetInstance()->mPressedButton == 0) {
            if (mEquipmentList) {
                EnableMenuButton(0);
                this->ShowCards();
                mButtonMode = 0;
            } else {
                switch (MenuManager::GetInstance()->mCardMode) {
                    case 0:
                        EnableMenuButton(0);
                        MenuManager::GetInstance()->mTransition                = 8;
                        MenuManager::GetInstance()->GetMainMenu()->mNextMenuId = 11;
                        MenuManager::GetInstance()->GetMainMenu()->Close();

                        if (MenuManager::GetInstance()->GetSubMenu()->mMenuId != 1) {
                            MenuManager::GetInstance()->GetSubMenu()->mNextMenuId = 1;
                            MenuManager::GetInstance()->GetSubMenu()->Close();
                        }
                        MenuManager::GetInstance()->GetSubMenu()->mRedraw = true;
                        break;
                    case 1:
                    case 2:
                        this->ResetButtons();
                        EnableMenuButton(0);
                        MenuManager::GetInstance()->mTransition                = 8;
                        MenuManager::GetInstance()->GetMainMenu()->mNextMenuId = 21;
                        MenuManager::GetInstance()->GetMainMenu()->Close();
                        MenuManager::GetInstance()->GetSubMenu()->mNextMenuId = 6;
                        MenuManager::GetInstance()->GetSubMenu()->Close();

                        MenuManager::GetInstance()->GetSubMenu()->mRedraw = true;
                        break;
                }
            }
            gSoundManager->PlaySound(1);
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
                this->ResetButtons();
                MenuManager::GetInstance()->SetButtonState(5, 1, 0);

                mListPage = (mListPage + 1) % mPageCount;
                if (mEquipmentList) {
                    this->ResetPage(true);
                    this->UpdateEquipment();
                } else {
                    this->ResetPage(false);
                    this->UpdateCard();
                }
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
                this->ResetButtons();
                MenuManager::GetInstance()->SetButtonState(6, 1, 0);

                mListPage = (mListPage + mPageCount - 1) % mPageCount;
                if (mEquipmentList) {
                    this->ResetPage(true);
                    this->UpdateEquipment();
                } else {
                    this->ResetPage(false);
                    this->UpdateCard();
                }
                gSoundManager->PlaySound(0);
            }
        }
    }
    for (s32 i = 0; i < 6; i++) {
        if (this->HitButton(touch, i + 11)) {
            if ((touch->flags & 1) && !(touch->flags & 2)) {
                MenuManager::GetInstance()->mPressedButton = i + 11;
                result                                     = 1;
            }
            if ((touch->flags & 4) && i + 11 == MenuManager::GetInstance()->mPressedButton) {
                this->ResetButtons();
                if (mRow == i) {
                    switch (MenuManager::GetInstance()->mCardMode) {
                        case 0:
                            if (mEquipmentList) {
                                this->ChooseEquipment();
                                return result;
                            } else {
                                this->ChooseCard();
                            }
                            return result;
                        case 1:
                        case 2: {
                            if ((mEquipmentList ? MenuManager::GetInstance()->mItemId
                                                : MenuManager::GetInstance()->mCardIndex) == 0xff) {
                                gSoundManager->PlaySound(2);
                                return result;
                            }

                            s32 index = MenuManager::GetInstance()->mCardIndex;
                            mListPage = index / 6;
                            this->ResetPage(false);
                            mRow                                   = index % 6;
                            MenuManager::GetInstance()->mCardIndex = index;
                            mBackgroundLoaded                      = false;
                            mEquipmentList                         = false;
                            mDialog                                = true;

                            break;
                        }
                    }
                } else {
                    mRow = i;
                    if (mEquipmentList) {
                        this->UpdateEquipment();
                    } else {
                        this->UpdateCard();
                    }
                }
                gSoundManager->PlaySound(0);
            }
        }
    }
    return result;
}

u8 cMainCard::TouchDialog(MenuTouch *touch, u8 result) {
    if (mConfirmed && (touch->flags & 1) && !(touch->flags & 2)) {
        mTimer = 0;
        switch (MenuManager::GetInstance()->mCardMode) {
            case 0:
            case 4:
                this->Confirm();
                break;
            case 1:
                this->BackToEquip();
                mInsertOnExit = true;
                break;
            case 2:
                this->BackToItems();
                mInsertOnExit = true;
                break;
        }
    }

    if (this->HitButton(touch, 9)) {
        if ((touch->flags & 1) && !(touch->flags & 2)) {
            MenuManager::GetInstance()->SetButtonState(9, 1, 1);
            MenuManager::GetInstance()->mPressedButton = 9;
            result                                     = 1;
        }
        if ((touch->flags & 4) && MenuManager::GetInstance()->mPressedButton == 9) {
            this->ResetButtons();
            MenuManager::GetInstance()->SetButtonState(9, 1, 0);

            mTimer     = 120;
            mConfirmed = true;
            gSoundManager->PlaySound(0);
        }
    }

    if (this->HitButton(touch, 10)) {
        if ((touch->flags & 1) && !(touch->flags & 2)) {
            MenuManager::GetInstance()->SetButtonState(10, 1, 1);
            MenuManager::GetInstance()->mPressedButton = 10;
            result                                     = 1;
        }
        if ((touch->flags & 4) && MenuManager::GetInstance()->mPressedButton == 10) {
            if (MenuManager::GetInstance()->mCardMode == 4) {
                MenuManager::GetInstance()->mTransition                = 8;
                MenuManager::GetInstance()->GetMainMenu()->mNextMenuId = 21;
                MenuManager::GetInstance()->GetMainMenu()->Close();
            } else {
                this->ResetButtons();
                MenuManager::GetInstance()->SetButtonState(10, 1, 0);

                this->Cancel();
            }
            gSoundManager->PlaySound(1);
        }
    }

    return result;
}

u8 cMainCard::TouchCards(MenuTouch *touch, u8 result) {
    if (this->HitButton(touch, 1)) {
        if ((touch->flags & 1) && !(touch->flags & 2)) {
            MenuManager::GetInstance()->SetButtonState(1, 1, 1);
            MenuManager::GetInstance()->mPressedButton = 1;
            result                                     = 1;
        }
        if ((touch->flags & 4) && MenuManager::GetInstance()->mPressedButton == 1) {
            if ((mEquipmentList ? MenuManager::GetInstance()->mItemId : MenuManager::GetInstance()->mCardIndex) == 0xff) {
                gSoundManager->PlaySound(2);
                return result;
            }
            this->ResetButtons();
            MenuManager::GetInstance()->SetButtonState(1, 1, 0);
            this->ChooseCard();
        }
    }

    if (this->HitButton(touch, 2)) {
        if ((touch->flags & 1) && !(touch->flags & 2)) {
            MenuManager::GetInstance()->SetButtonState(2, 1, 1);
            MenuManager::GetInstance()->mPressedButton = 2;
            result                                     = 1;
        }
        if ((touch->flags & 4) && MenuManager::GetInstance()->mPressedButton == 2) {
            if ((mEquipmentList ? MenuManager::GetInstance()->mItemId : MenuManager::GetInstance()->mCardIndex) == 0xff) {
                gSoundManager->PlaySound(2);
                return result;
            }
            this->ResetButtons();
            MenuManager::GetInstance()->SetButtonState(2, 1, 0);

            MenuManager *menu                                      = MenuManager::GetInstance();
            menu->mPartyEnabled[0]                                 = 1;
            menu->mPartyEnabled[1]                                 = 1;
            menu->mPartyEnabled[2]                                 = 1;
            MenuManager::GetInstance()->mTransition                = 8;
            MenuManager::GetInstance()->GetMainMenu()->mNextMenuId = 17;
            MenuManager::GetInstance()->GetMainMenu()->Close();

            MenuManager::GetInstance()->mEquipped = true;
            MenuManager::GetInstance()->mCardMode = 4;
            gSoundManager->PlaySound(0);
        }
    }

    return result;
}

u8 cMainCard::TouchEquipment(MenuTouch *touch, u8 result) {
    if (this->HitButton(touch, 3)) {
        if ((touch->flags & 1) && !(touch->flags & 2)) {
            MenuManager::GetInstance()->SetButtonState(3, 1, 1);
            MenuManager::GetInstance()->mPressedButton = 3;
            result                                     = 1;
        }
        if ((touch->flags & 4) && MenuManager::GetInstance()->mPressedButton == 3) {
            this->ResetButtons();
            MenuManager::GetInstance()->SetButtonState(3, 1, 0);

            switch (MenuManager::GetInstance()->mCardMode) {
                case 1:
                case 2: {
                    if ((mEquipmentList ? MenuManager::GetInstance()->mItemId : MenuManager::GetInstance()->mCardIndex) ==
                        0xff) {
                        gSoundManager->PlaySound(2);
                        return result;
                    }

                    s32 index = MenuManager::GetInstance()->mCardIndex;
                    mListPage = index / 6;
                    this->ResetPage(false);
                    mRow                                   = index % 6;
                    MenuManager::GetInstance()->mCardIndex = index;
                    mBackgroundLoaded                      = false;
                    mEquipmentList                         = false;
                    mDialog                                = true;

                    break;
                }
                case 0:
                    this->ChooseEquipment();
                    return result;
            }
            gSoundManager->PlaySound(0);
        }
    }

    return result;
}

void cMainCard::BackToEquip() {
    MenuManager *menu                                      = MenuManager::GetInstance();
    menu->mPartyEnabled[0]                                 = 1;
    menu->mPartyEnabled[1]                                 = 1;
    menu->mPartyEnabled[2]                                 = 1;
    menu->mTransition                                      = 8;
    MenuManager::GetInstance()->GetMainMenu()->mNextMenuId = 17;
    MenuManager::GetInstance()->GetMainMenu()->Close();

    if (MenuManager::GetInstance()->GetSubMenu()->mMenuId != 1) {
        MenuManager::GetInstance()->GetSubMenu()->mNextMenuId = 1;
        MenuManager::GetInstance()->GetSubMenu()->Close();
    }
}

void cMainCard::BackToItems() {
    MenuManager *menu                                      = MenuManager::GetInstance();
    menu->mPartyEnabled[0]                                 = 1;
    menu->mPartyEnabled[1]                                 = 1;
    menu->mPartyEnabled[2]                                 = 1;
    menu->mTransition                                      = 8;
    MenuManager::GetInstance()->GetMainMenu()->mNextMenuId = 13;
    MenuManager::GetInstance()->GetMainMenu()->Close();
    MenuManager::GetInstance()->GetSubMenu()->mNextMenuId = 6;
    MenuManager::GetInstance()->GetSubMenu()->Close();

    menu->mEquipped = false;
}

bool cMainCard::HitButton(MenuTouch *touch, u8 index) {
    return HitMenuButton(sButtons, touch, index);
}

bool cMainCard::CancelButton(MenuTouch *touch, u8 index) {
    return CancelMenuButton(*this, sButtons, touch, index);
}

void cMainCard::SetPaletteFrame(u8 frame) {
    if (mCurrentPalette != frame) {
        mCurrentPalette = frame;
        MI_CpuCopy8((u8 *) mPalette.mData->pRawData + mCurrentPalette * 32, mPaletteAddress, 18);
    }
}

void cMainCard::InitCards() {
    MenuManager::GetInstance()->mDetailCategory = 5;
    if (mFiltered) {
        ItemType type = MenuManager::GetInstance()->mCardItemType;
        mCount        = Inventory::GetInstance()->ListCompatibleCards(type, mCards);
    } else {
        mCount = Inventory::GetInstance()->mCounts[3];
    }
    mPageCount = (mCount - 1) / 6 + 1;
    mListPage  = 0;
    this->ResetPage(false);
    if (!mCount) {
        MenuManager::GetInstance()->mNotice     = 5;
        MenuManager::GetInstance()->mNoticeTime = 0;
    }
}

void cMainCard::InitEquipment() {
    MenuManager::GetInstance()->mDetailCategory = 5;
    s32 slot;
    bool dual;
    this->FindSlot(slot, dual);
    mCount     = Inventory::GetInstance()->CountEquipment(1, slot, dual, false);
    mPageCount = (mCount - 1) / 6 + 1;
    mListPage  = 0;
    this->ResetPage(true);
    if (!mCount) {
        MenuManager::GetInstance()->mNotice     = 2;
        MenuManager::GetInstance()->mNoticeTime = 0;
    }
}

void cMainCard::ResetPage(bool equipment) {
    mRow = 0;
    if (equipment) {
        MenuManager::GetInstance()->mItemId = 0;
    } else {
        MenuManager::GetInstance()->mCardIndex = 0;
    }
    mRows = 0;
    for (s32 i = mListPage * 6; i < (mListPage + 1) * 6; i++) {
        if (mRows >= mCount || i >= mCount) {
            break;
        }
        ++mRows;
    }
    if (!mRows) {
        if (equipment) {
            MenuManager::GetInstance()->mItemId = 0xff;
        } else {
            MenuManager::GetInstance()->mCardIndex = 0xff;
        }
    }
}

void cMainCard::ShowCards() {
    bool sub = false;
    if (MenuManager::GetInstance()->GetSubMenu()->mMenuId == 1) {
        MenuManager::GetInstance()->GetSubMenu()->mState      = 8;
        MenuManager::GetInstance()->GetSubMenu()->mNextMenuId = 6;
        sub                                                   = true;
    }
    this->StartTransition(0, sub);
}

void cMainCard::UpdateCard() {
    s32 index = mListPage * 6 + mRow;
    s32 card  = 66;
    if (index < mCount) {
        if (mFiltered) {
            index = mCards[index];
        }
        card                                    = Inventory::GetInstance()->GetCardId(index);
        MenuManager::GetInstance()->mNoticeTime = 1;
    } else {
        MenuManager::GetInstance()->mCardIndex  = 0xff;
        s32 timer                               = mCount > 0 ? 1 : 0;
        MenuManager::GetInstance()->mNoticeTime = timer;
    }
    if (MenuManager::GetInstance()->GetSubMenu()->mMenuId == 6) {
        this->GetDetails()->ShowCard(card);
    }
    if (card < 66) {
        s32 selected                           = mListPage * 6 + mRow;
        MenuManager::GetInstance()->mCardIndex = selected;
    } else {
        MenuManager::GetInstance()->mCardIndex = 0xff;
    }
}

void cMainCard::UpdateEquipment() {
    s32 index = mListPage * 6 + mRow;
    if (index < mCount) {
        MenuManager::GetInstance()->mItemId     = index;
        MenuManager::GetInstance()->mNoticeTime = 1;
    } else {
        MenuManager::GetInstance()->mItemId     = 0xff;
        s32 timer                               = mCount > 0 ? 1 : 0;
        MenuManager::GetInstance()->mNoticeTime = timer;
    }
    this->CheckCards();
    MenuManager::GetInstance()->GetSubMenu()->mRedraw = true;
}

void cMainCard::ChooseCard() {
    if (MenuManager::GetInstance()->mCardIndex != 0xff) {
        this->StartTransition(2, false);
        s32 index = MenuManager::GetInstance()->mCardIndex;
        if (mFiltered) {
            index = mCards[index];
        }
        s32 card                               = Inventory::GetInstance()->GetCardId(index);
        cItemDatabase *items                   = cItemDatabase::GetInstance();
        s32 slot                               = items->GetItem(ITEM_CARD, card)->GetCardSlotType();
        MenuManager::GetInstance()->mEquipSlot = slot;
        gSoundManager->PlaySound(0);
    } else {
        gSoundManager->PlaySound(2);
    }
}

void cMainCard::LoadEquipment() {
    mEquipmentList                          = true;
    MenuManager::GetInstance()->mNoticeTime = 1;
    this->InitEquipment();
    this->CheckCards();
    MenuManager::GetInstance()->GetSubMenu()->mRedraw = true;
}

void cMainCard::LoadCards() {
    mEquipmentList                          = false;
    MenuManager::GetInstance()->mNoticeTime = 1;
    u8 index                                = MenuManager::GetInstance()->mCardIndex;
    this->InitCards();
    MenuManager::GetInstance()->mCardIndex = index;
    if (index == 0xff) {
        mListPage = 0;
        mRow      = 0;
    } else {
        mListPage = index / 6;
        mRow      = index % 6;
    }
    MenuManager::GetInstance()->GetSubMenu()->mRedraw = true;
}

void cMainCard::ChooseEquipment() {
    s32 slot;
    bool dual;
    s32 index = MenuManager::GetInstance()->mItemId;
    if (index != 0xff) {
        s32 slots;
        if (MenuManager::GetInstance()->mEquipped) {
            u8 member = MenuManager::GetInstance()->GetCharacterSlot();
            u8 unit   = gCharacterManager->GetCharacter(member)->GetAppearance().mUnitId;
            s32 slot  = MenuManager::GetInstance()->mEquipSlot;
            if (MenuManager::GetInstance()->mSlotOverride == 1) {
                slot = 7;
            }
            slots = Inventory::GetInstance()->HasEmptyEquippedSlot(unit, slot);
        } else {
            this->FindSlot(slot, dual);
            s32 item = Inventory::GetInstance()->FindEquipment(1, slot, index, dual, false);
            slots    = Inventory::GetInstance()->GetEquipmentSlotCount(1, item);
        }
        if (slots <= 0) {
            mFull                                   = true;
            MenuManager::GetInstance()->mNotice     = 13;
            MenuManager::GetInstance()->mNoticeTime = 120;
            gSoundManager->PlaySound(2);
            return;
        }
        mFull                                                 = false;
        MenuManager::GetInstance()->mNoticeTime               = 1;
        MenuManager::GetInstance()->mTransition               = 8;
        MenuManager::GetInstance()->GetSubMenu()->mNextMenuId = 6;
        MenuManager::GetInstance()->GetSubMenu()->Close();
        MenuManager::GetInstance()->GetMainMenu()->mNextMenuId = 21;
        MenuManager::GetInstance()->GetMainMenu()->Close();

        gSoundManager->PlaySound(0);
    } else {
        gSoundManager->PlaySound(2);
    }
}

void cMainCard::Confirm() {
    this->StartTransition(8, true);
}

void cMainCard::InsertCard() {
    s32 card;
    CharacterAppearance::UnitId unit;
    s32 slot;
    s32 index = MenuManager::GetInstance()->mCardIndex;
    if (index == 0xff) {
        mEquipmentList = false;
        mHasCard       = false;
        mFull          = false;
        this->InitCards();
        this->UpdateCard();
        return;
    }
    if (mFiltered) {
        index = mCards[index];
    }
    card = Inventory::GetInstance()->GetCardId(index);
    if (MenuManager::GetInstance()->mEquipped) {
        u8 member             = MenuManager::GetInstance()->GetCharacterSlot();
        cCharacter *character = gCharacterManager->GetCharacter(member);
        unit                  = character->GetAppearance().mUnitId;
        slot                  = MenuManager::GetInstance()->mEquipSlot;
        if (MenuManager::GetInstance()->mSlotOverride == 1) {
            slot = 7;
        } else if (MenuManager::GetInstance()->mSlotOverride == 2) {
            slot = 1;
        }
        Inventory::GetInstance()->InsertEquippedCard(unit, slot, index);
        Inventory::GetInstance()->UpdateBonuses(unit, NULL);
        UnitStats base;
        StatModifiers bonuses, rates;
        character->mStats.GetBase(&base);
        s32 id = character->GetId();
        cChrParam *params;
        params = cChrParam::GetInstance();
        params->CalcBonuses(&bonuses, id, NULL, true, false, true);
        id     = character->GetId();
        params = cChrParam::GetInstance();
        params->CalcRates(&rates, id, NULL, true);
        bool arrow = character->UsesBow();
        id         = character->GetId();
        params     = cChrParam::GetInstance();
        params->CalcCharacterStats(&base, &bonuses, &rates, id, arrow, false);
        gCharacterManager->SaveUnit(character->GetId());
        MenuManager::GetInstance()->CalculateStats(true);
    } else {
        s32 item = this->FindEquipment();
        Inventory::GetInstance()->InsertStoredCard(index, item);
    }
    mEquipmentList = false;
    mHasCard       = false;
    mFull          = false;
    s32 remaining  = Inventory::GetInstance()->GetCardIndex(card);
    this->InitCards();
    if (remaining != 66) {
        mListPage                              = index / 6;
        mRow                                   = index % 6;
        MenuManager::GetInstance()->mCardIndex = index;
    } else {
        this->UpdateCard();
    }
    MenuManager::GetInstance()->mSlotOverride = 0;
}

void cMainCard::Cancel() {
    this->StartTransition(5, false);
}

void cMainCard::CheckCards() {
    mHasCard = false;
    if (MenuManager::GetInstance()->mItemId == 0xff || !mEquipmentList) {
        return;
    }
    s32 item = this->FindEquipment();
    if (mPageCount && Inventory::GetInstance()->GetEquipmentCard(1, item, 0) != 66) {
        mHasCard = true;
    }
}
