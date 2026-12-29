#include "053_FieldMenu/cFieldMenu.hpp"
#include "058_FieldDetails/cFieldDetails.hpp"
#include "Character/cCharacter.hpp"
#include "Graphics/FadeManager.hpp"
#include "Graphics/cG2DCellAnim.hpp"
#include "Item/Inventory.hpp"
#include "Menu/MenuGraphics.hpp"
#include "Menu/MenuInput.hpp"
#include "Menu/ShopDialog.hpp"
#include "Skill/cSkillDatabase.hpp"
#include "Sound/SoundManager.hpp"

#include "Menu/EquipmentPreview.hpp"
#include "Network/Network.hpp"
#include <stdio.h>

extern u16 data_020c4cc0[4][5];

namespace ItemShopSell {

    static const MenuRect sButtons[] = {
        {224, 176, 255, 192}, {96, 152, 159, 169}, {176, 24, 207, 39},   {228, 24, 255, 43},   {0, 24, 27, 43},
        {28, 24, 68, 43},     {69, 24, 109, 43},   {110, 24, 147, 43},   {176, 152, 239, 175}, {64, 144, 112, 168},
        {144, 144, 192, 168}, {191, 72, 224, 86},  {191, 104, 224, 120}, {8, 48, 247, 63},     {8, 64, 247, 79},
        {8, 80, 247, 95},     {8, 96, 247, 111},   {8, 112, 247, 127},   {8, 128, 247, 143},
    };

    static s32 GetRefineColor(s32 level) {
        return level == 0 ? 0 : 5;
    }

    class cItemShopSell : public cFieldMenuMode {
        typedef EquipmentPreview<cItemShopSell> Preview;

    public:
        /* 0020 */ cItemShopSell *mSelf;
        /* 0024 */ bool mBackgroundLoaded;
        /* 0025 */ bool mDialog;
        /* 0026 */ bool mConfirmed;
        /* 0027 */ bool mRepeated;
        /* 0028 */ bool mHasCard;
        /* 0029 */ bool mSwitchSubMenu;
        /* 002A */ u8 mListPage;
        /* 002B */ u8 mPageCount;
        /* 002C */ u16 mRow;
        /* 002E */ u16 mRows;
        /* 0030 */ s16 mCount;
        /* 0032 */ s8 mQuantity;
        /* 0034 */ u16 mRepeatTimer;
        /* 0038 */ s32 mButtonTimer;
        /* 003C */ u8 mPartyCount;
        /* 003D */ s8 mCharacterSlot;
        /* 0040 */ s32 mMode;
        /* 0044 */ u8 mCarried;
        /* 0045 */ u8 mPaletteFrame;
        /* 0046 */ u16 mFrameTimer;
        /* 0048 */ cMessage mItemMessage;
        /* 0070 */ cBuffer mItemBuffer;
        /* 007C */ cNtrPltRamBlk mTextPalette;
        /* 009C */ cNtrBgChrVrmBlk mTextChars;
        /* 00C0 */ u8 mText[32 * 24 * 32];
        /* 60C0 */ cNtrObjChrVrmBlk mObjChars;
        /* 60E4 */ cNtrPltRamBlk mObjPalette;
        /* 6104 */ MenuCells mCells;
        /* 611C */ MenuAnimations mAnimations;
        /* 6134 */ cG2DCellAnim mNext;
        /* 61A0 */ cG2DCellAnim mPrevious;
        /* 620C */ cG2DCellAnim mUp;
        /* 6278 */ cG2DCellAnim mDown;
        /* 62E4 */ cG2DCellAnim mIcon;
        /* 6350 */ cNtrBgScrVrmBlk mBg1;
        /* 637C */ cNtrBgScrVrmBlk mBg2;
        /* 63A8 */ cNtrBgScrVrmBlk mBg3;
        /* 63D4 */ cNtrBgChrVrmBlk mBgChars;
        /* 63F8 */ cNtrBgChrVrmBlk mBg2Chars;
        /* 641C */ cNtrPltRamBlk mBgPalette;
        /* 643C */ MenuPalette mPalette;
        /* 6454 */ u16 *mPaletteAddress;
        /* 6458 */ u8 mCurrentPalette;
        /* 645C */

        cItemShopSell(s32 mode);
        virtual ~cItemShopSell();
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
        void DrawInventory();
        void DrawItems();
        void DrawButtons();
        void OpenDialog();
        u8 HandleDialog(MenuTouch *touch, u8 result);
        void Sell();
        void DrawDialogText();
        void DrawEquipmentDialog();
        void DrawDialogButtons();
        void CloseDialog();
        void ClearText();
        void SetPaletteFrame(u8 frame);
        void ShowConsumables();
        void ShowEquipment();
        void ShowSundries();
        void UpdateDetails();
        void ResetPage();
        void UpdateSelection();
        void CheckCards();
        s32 GetPrice(u32 index);
        void GetItem(u8 index, ItemType *type, s32 *id, u8 *refine);
        void CycleCharacter(s32 direction);
        void ChangeSubMenu(s32 id);
        void SelectCharacter();
        static bool CanPreviewItem(const Equipment &item, ItemType &currentType) {
            MenuManager *current = MenuManager::GetInstance();
            currentType          = (ItemType) item.mType;
            return Preview::CanPreview(current->GetCharacterSlot(), currentType);
        }
        void PreviewEquipment();
        void CompareEquipment();

        cFieldDetails *GetDetails() {
            return static_cast<cFieldDetails *>(MenuManager::GetInstance()->GetSubMenu());
        }
        bool Carried() const {
            return mCarried;
        }
        s32 GetCount(s32 group) const {
            bool carried         = this->Carried();
            Inventory *inventory = Inventory::GetInstance();
            return carried ? inventory->mCounts[group] : inventory->mStorageCounts[group];
        }
    };

    cItemShopSell::cItemShopSell(s32 mode) :
        mItemMessage(40 * data_020ddb30->GetTextCapacityMultiplier()),
        mItemBuffer(0) {
        mSelf = this;
        switch (mode) {
            case 0:
                mMenuId     = 40;
                mNextMenuId = 40;
                break;
            case 1:
                mMenuId     = 42;
                mNextMenuId = 42;
                break;
            case 2:
                mMenuId     = 40;
                mNextMenuId = 40;
                break;
            case 3:
                mMenuId     = 30;
                mNextMenuId = 30;
                break;
        }
        mState                                 = 0;
        MenuManager::GetInstance()->mNotice    = 0;
        MenuManager::GetInstance()->mEquipped  = false;
        MenuManager::GetInstance()->mEquipSlot = SLOT_ARROW;
        mPaletteFrame                          = 0;
        mFrameTimer                            = 0;
        mRow                                   = 0xff;
        mRows                                  = 0;
        mBackgroundLoaded                      = false;
        mDialog                                = false;
        mButtonTimer                           = 0;
        mPartyCount                            = 0;
        mSwitchSubMenu                         = false;
        mCharacterSlot                         = 0;
        for (u8 i = 0; i < 3 && data_020ddb30->mPartyIds[i] != -1; ++i) {
            ++mPartyCount;
        }
        MenuManager *menu      = MenuManager::GetInstance();
        menu->mPartyEnabled[0] = 1;
        menu->mPartyEnabled[1] = 1;
        menu->mPartyEnabled[2] = 1;
        for (u8 i = 0; i < 3; ++i) {
            MenuManager::GetInstance()->mPartyStatsUp[i]   = 0;
            MenuManager::GetInstance()->mPartyStatsDown[i] = 0;
            MenuManager::GetInstance()->mPartyEquipped[i]  = 0;
        }
        mMode    = mode;
        mCarried = mode != 3;
        MenuManager::GetInstance()->SetCharacterSlot(0);
        MenuManager::GetInstance()->mUnk_EBA        = false;
        MenuManager::GetInstance()->mShowCharacters = true;
        MenuManager::GetInstance()->mNoticeTime     = 0;
    }

    cItemShopSell::~cItemShopSell() {
        this->Release();
    }

    void cItemShopSell::Init() {
        if (mState != 0) {
            return;
        }
        this->InitGraphics();
        this->AllocateScreens();
        this->LoadGraphics();
        mState = 6;
        if (MenuManager::GetInstance()->mPreviousMainMenuId != 21) {
            switch (mMode) {
                case 0:
                    this->ShowConsumables();
                    break;
                case 1:
                    this->ShowEquipment();
                    this->UpdateDetails();
                    break;
                case 2:
                    this->ShowSundries();
                    break;
                case 3:
                    this->ShowConsumables();
                    break;
            }
            this->CheckCards();
        } else {
            MenuManager::GetInstance()->mNoticeTime = 1;
            u8 index                                = MenuManager::GetInstance()->mItemId;
            this->ShowEquipment();
            mListPage                           = index / 6;
            mRow                                = index % 6;
            MenuManager::GetInstance()->mItemId = index;
            this->UpdateDetails();
            this->CheckCards();
        }
    }

    void cItemShopSell::InitGraphics() {
        GX_SetGraphicsMode(GX_DISPMODE_GRAPHICS, GX_BGMODE_0, GX_BG0_AS_3D);
        GX_SetVisibleWnd(GX_WNDMASK_NONE);
        GX_SetVisiblePlane(GX_PLANEMASK_BG1 | GX_PLANEMASK_BG2 | GX_PLANEMASK_BG3 | GX_PLANEMASK_OBJ);
        GX_SetOBJVRamModeChar(GX_OBJVRAMMODE_CHAR_1D_32K);
        G2_SetBG0Priority(0);
        G2_SetBG1Priority(0);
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

    void cItemShopSell::AllocateScreens() {
        MenuManager::GetInstance()->GetMainBg()->AllocateScreen(&mBg1, 1, 0, 24, 0, 0, 0, 0);
        MenuManager::GetInstance()->GetMainBg()->AllocateScreen(&mBg2, 2, 0, 24, 0, 0, 5, 1);
        MenuManager::GetInstance()->GetMainBg()->AllocateScreen(&mBg3, 3, 0, 24, 0, 0, 4, 2);
        MI_CpuClearFast(mText, sizeof(mText));
        mRedraw = true;
    }

    void cItemShopSell::LoadGraphics() {
        MI_CpuClear8((void *) HW_BG_PLTT, HW_BG_PLTT_SIZE);
        MenuManager::GetInstance()->GetMainBg()->AllocateTiles(&mTextChars, 2, 32 * 24);
        {
            MenuCharacters file;
            file.Load(data_020ddb30->Get2DPath("/down_menu/cell/sis1505_icon.NCGR"));
            LoadObjChars(MenuManager::GetInstance()->GetMainObj(), &mObjChars, &file);
        }
        {
            MenuPalette file;
            file.Load(mCarried ? data_020ddb30->Get2DPath("/down_menu/cell/sis1505_icon.NCLR")
                               : data_020ddb30->Get2DPath("/down_menu/cell/sis1505_giic.NCLR"));
            LoadObjPalette(MenuManager::GetInstance()->GetMainObjPalette(), &mObjPalette, &file);
            mPalette.Load(data_020ddb30->Get2DPath("/down_menu/cell/sis1505_anim.NCLR"));
            mPaletteAddress = (u16 *) HW_OBJ_PLTT;
            mPaletteAddress += (mObjPalette.mFirstPalette + 1) * 16;
            mCurrentPalette = 8;
        }
        mCells.Load(data_020ddb30->Get2DPath("/down_menu/cell/sis1505_icon.NCER"));
        mAnimations.Load(data_020ddb30->Get2DPath("/down_menu/cell/sis1505_icon.NANR"));
        mNext.Init(mCells.mData, mAnimations.mData, NULL);
        mNext.SetSequence(19, true);
        mPrevious.Init(mCells.mData, mAnimations.mData, NULL);
        mPrevious.SetSequence(20, true);
        mUp.Init(mCells.mData, mAnimations.mData, NULL);
        mUp.SetSequence(95, true);
        mDown.Init(mCells.mData, mAnimations.mData, NULL);
        mDown.SetSequence(97, true);
        mIcon.Init(mCells.mData, mAnimations.mData, NULL);
        mIcon.SetSequence(52, true);
        cBuffer buffer(0);
        {
            buffer.Load(mCarried ? data_020ddb30->Get2DPath("/down_menu/bg/sis1506_menu_bg_ncl.bin")
                                 : data_020ddb30->Get2DPath("/down_menu/bg/sis1801_gime_bg_ncl.bin"));
            cNcl file(buffer.mData);
            CopyMainBgPalette(mBgPalette, file);
        }
        {
            buffer.Load(data_020ddb30->Get2DPath("/down_menu/bg/sis1901_buse_bg_ncg.bin"));
            cNcg file(buffer.mData);
            s32 size = file.GetSize();
            MenuManager::GetInstance()->GetMainBg()->AllocateTiles(&mBgChars, 8, 32 * 32);
            MI_CpuCopyFast(file.GetTiles(), mBgChars.GetAddress(), size);
        }
        {
            buffer.Load(data_020ddb30->Get2DPath("/down_menu/bg/sis1506_menu_bg2_ncg.bin"));
            cNcg file(buffer.mData);
            CopyMainBgChars(mBg2Chars, file, 4);
        }
        {
            buffer.Load(data_020ddb30->Get2DPath("/down_menu/bg/sis1901_buse_bg2_nsc.bin"));
            cNsc file(buffer.mData);
            CopyBgScreen(file, mBg2, mBg2Chars, mBgPalette, 2, false);
        }
        {
            if (mMode == 0 || mMode == 2 || mMode == 3) {
                buffer.Load(data_020ddb30->Get2DPath("/down_menu/bg/sis1902_sail_bg1_nsc.bin"));
            } else {
                buffer.Load(data_020ddb30->Get2DPath("/down_menu/bg/sis1904_sail_bg1_nsc.bin"));
            }
            cNsc file(buffer.mData);
            CopyBgScreen(file, mBg3, mBgChars, mBgPalette, 3, false);
        }
        mBackgroundLoaded = true;
        this->LoadPalette(&mTextPalette, data_020ddb30->GetLocalizedPath("font.NCLR", 0));
        u16 *map = (u16 *) mBg1.GetAddress();
        u16 tile = mTextChars.GetTileOffset(1) | (mTextPalette.mFirstPalette << 12);
        for (u16 i = 0; i < 32 * 24; ++i) {
            map[i] = i + tile;
        }
        if (!mItemBuffer.mData) {
            mItemBuffer.LoadFile(data_020ddb30->GetLocalizedPath("msg_sundries.msg", 0));
            mItemMessage.SetData(mItemBuffer.mData);
            mItemMessage.SetMessage(0);
            mItemMessage.mLineSpacing = 4;
        }
    }

    void cItemShopSell::LoadPalette(cNtrPltRamBlk *block, const char *path) {
        LoadMainPalette(block, path);
    }

    s32 cItemShopSell::Update(fx32 step) {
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
                return 60;
            case 5:
                mNext.Tick(FX32_ONE);
                mPrevious.Tick(FX32_ONE);
                if (MenuManager::GetInstance()->HasMessage() && MenuManager::GetInstance()->TickMessage()) {
                    MenuManager::GetInstance()->mNotice = 0;
                }
                if (mButtonTimer > 0 && --mButtonTimer == 0) {
                    MenuManager::GetInstance()->ClearButtons();
                }
                if (mDialog) {
                    mUp.Tick(FX32_ONE);
                    mDown.Tick(FX32_ONE);
                    mIcon.Tick(FX32_ONE);
                    if (mRepeatTimer) {
                        --mRepeatTimer;
                    }
                }
                break;
            case 10: {
                if (!mSwitchSubMenu) {
                    mBackgroundLoaded = false;
                    mDialog ^= 1;
                    if (mDialog) {
                        mConfirmed                                      = false;
                        MenuManager::GetInstance()->mCanSelectCharacter = false;
                    } else if (MenuManager::GetInstance()->mDetailCategory == 1) {
                        MenuManager::GetInstance()->mCanSelectCharacter = true;
                    }
                    s32 next          = MenuManager::GetInstance()->GetSubMenu()->mNextMenuId;
                    MenuManager *menu = MenuManager::GetInstance();
                    menu->LoadMenu(true, next);
                    MenuManager::GetInstance()->GetSubMenu()->mState = 0;
                    MenuManager::GetInstance()->GetSubMenu()->Init();
                    MenuManager::GetInstance()->GetSubMenu()->mState = 5;
                    FadeManager::GetInstance()->FadeIn(true, true, 2);
                    this->UpdateDetails();
                    mState                                  = 5;
                    MenuManager::GetInstance()->mTransition = 5;
                } else {
                    s32 next          = MenuManager::GetInstance()->GetSubMenu()->mNextMenuId;
                    MenuManager *menu = MenuManager::GetInstance();
                    menu->LoadMenu(true, next);
                    MenuManager::GetInstance()->GetSubMenu()->mState = 0;
                    MenuManager::GetInstance()->GetSubMenu()->Init();
                    MenuManager::GetInstance()->GetSubMenu()->mState = 5;
                    FadeManager::GetInstance()->FadeIn(false, true, 2);
                    mState                                  = 5;
                    MenuManager::GetInstance()->mTransition = 5;
                    this->UpdateDetails();
                    mSwitchSubMenu = false;
                }
                break;
            }
        }
        if (mMode == 0 || mMode == 2) {
            return 40;
        }
        if (mMode == 3) {
            return 30;
        }
        return 42;
    }

    u8 cItemShopSell::HandleTouch(MenuTouch *touch, u8 result) {
        s32 i;
        MenuManager *menu = MenuManager::GetInstance();
        if (mDialog) {
            return this->HandleDialog(touch, result);
        }
        if (this->HitButton(touch, 5)) {
            if ((touch->flags & 1) && !(touch->flags & 2)) {
                menu->SetButtonState(5, 1, 1);
                menu->mPressedButton = 5;
                result               = 1;
            }
            if ((touch->flags & 4) && menu->mPressedButton == 5) {
                menu->ClearButtons();
                menu->SetButtonState(5, 1, 0);
                if (menu->mDetailCategory != 0) {
                    this->ChangeSubMenu(6);
                    this->ShowConsumables();
                    this->GetDetails()->LoadBackground(0);
                    this->CheckCards();
                    this->UpdateDetails();
                    data_020ddbd8->PlaySound(0);
                }
            }
        }
        if (this->HitButton(touch, 6)) {
            if ((touch->flags & 1) && !(touch->flags & 2)) {
                menu->SetButtonState(6, 1, 1);
                menu->mPressedButton = 6;
                result               = 1;
            }
            if ((touch->flags & 4) && menu->mPressedButton == 6) {
                menu->ClearButtons();
                menu->SetButtonState(6, 1, 0);
                if (menu->mDetailCategory != 1) {
                    this->CycleCharacter(0);
                    this->ShowEquipment();
                    this->GetDetails()->LoadBackground(1);
                    this->CheckCards();
                    this->UpdateDetails();
                    data_020ddbd8->PlaySound(0);
                }
            }
        }
        if (this->HitButton(touch, 7)) {
            if ((touch->flags & 1) && !(touch->flags & 2)) {
                menu->SetButtonState(7, 1, 1);
                menu->mPressedButton = 7;
                result               = 1;
            }
            if ((touch->flags & 4) && menu->mPressedButton == 7) {
                menu->ClearButtons();
                menu->SetButtonState(7, 1, 0);
                if (menu->mDetailCategory != 2) {
                    this->ChangeSubMenu(6);
                    this->ShowSundries();
                    this->GetDetails()->LoadBackground(2);
                    this->CheckCards();
                    this->UpdateDetails();
                }
                data_020ddbd8->PlaySound(0);
            }
        }
        if (this->HitButton(touch, 0)) {
            if ((touch->flags & 1) && !(touch->flags & 2)) {
                menu->SetButtonState(0, 1, 1);
                menu->mPressedButton = 0;
                result               = 1;
            }
            if ((touch->flags & 4) && menu->mPressedButton == 0) {

                menu->mPartyEnabled[menu->GetCharacterSlot()] = 1;
                menu->mCanSelectCharacter                     = false;
                menu->SetButtonState(0, 1, 0);
                if (mMode == 3) {
                    menu->mTransition                                      = 8;
                    MenuManager::GetInstance()->GetSubMenu()->mNextMenuId  = 5;
                    MenuManager::GetInstance()->GetMainMenu()->mNextMenuId = 24;
                    menu->ClearNotice();
                    menu->SetCharacterSlot(Multiplayer::GetLocalPlayerId());
                    MenuManager::GetInstance()->SetMode(1);
                } else {
                    menu->mTransition                                      = 7;
                    MenuManager::GetInstance()->GetSubMenu()->mNextMenuId  = 0;
                    MenuManager::GetInstance()->GetMainMenu()->mNextMenuId = 10;
                    data_020ddb30->mMode                                   = 7;
                    data_020ddbbc->SetMode(FieldController::MODE_FIELD);
                }
                MenuManager::GetInstance()->GetSubMenu()->mState  = 7;
                MenuManager::GetInstance()->GetMainMenu()->mState = 7;
                data_020ddbd8->PlaySound(1);
            }
        }
        if (this->HitButton(touch, 1)) {
            if ((touch->flags & 1) && !(touch->flags & 2)) {
                menu->SetButtonState(1, 1, 1);
                menu->mPressedButton = 1;
                result               = 1;
            }
            if ((touch->flags & 4) && menu->mPressedButton == 1) {
                menu->ClearButtons();
                menu->SetButtonState(1, 1, 0);
                this->OpenDialog();
            }
        }
        if (mPageCount > 1) {
            if (this->HitButton(touch, 3)) {
                if ((touch->flags & 1) && !(touch->flags & 2)) {
                    menu->SetButtonState(3, 1, 1);
                    menu->mPressedButton = 3;
                    result               = 1;
                }
                if ((touch->flags & 4) && menu->mPressedButton == 3) {
                    menu->ClearButtons();
                    menu->SetButtonState(3, 1, 0);
                    mListPage = (mListPage + 1) % mPageCount;
                    this->ResetPage();
                    this->UpdateSelection();
                    data_020ddbd8->PlaySound(0);
                }
            }
            if (this->HitButton(touch, 4)) {
                if ((touch->flags & 1) && !(touch->flags & 2)) {
                    menu->SetButtonState(4, 1, 1);
                    menu->mPressedButton = 4;
                    result               = 1;
                }
                if ((touch->flags & 4) && menu->mPressedButton == 4) {
                    menu->ClearButtons();
                    menu->SetButtonState(4, 1, 0);
                    mListPage = (mListPage + mPageCount - 1) % mPageCount;
                    this->ResetPage();
                    this->UpdateSelection();
                    data_020ddbd8->PlaySound(0);
                }
            }
        }
        for (i = 0; i < 6; ++i) {
            if (this->HitButton(touch, i + 13)) {
                if ((touch->flags & 1) && !(touch->flags & 2)) {
                    menu->mPressedButton = i + 13;
                    result               = 1;
                }
                if ((touch->flags & 4) && i + 13 == menu->mPressedButton) {
                    menu->ClearButtons();
                    if (mRow == i) {
                        this->OpenDialog();
                    } else {
                        mRow = i;
                        this->UpdateSelection();
                        data_020ddbd8->PlaySound(3);
                    }
                }
            }
        }
        if (mHasCard) {
            if (this->HitButton(touch, 8)) {
                if ((touch->flags & 1) && !(touch->flags & 2)) {
                    menu->SetButtonState(8, 1, 1);
                    menu->mPressedButton = 8;
                    result               = 1;
                }
                if ((touch->flags & 4) && menu->mPressedButton == 8) {
                    menu->ClearButtons();
                    menu->SetButtonState(8, 1, 0);
                    menu->mCardMode                                       = 5;
                    menu->mTransition                                     = 8;
                    MenuManager::GetInstance()->GetSubMenu()->mNextMenuId = 6;
                    MenuManager::GetInstance()->GetSubMenu()->Close();
                    MenuManager::GetInstance()->GetMainMenu()->mNextMenuId = 21;
                    MenuManager::GetInstance()->GetMainMenu()->Close();
                    data_020ddbd8->PlaySound(0);
                }
            }
        }
        return result;
    }

    s32 cItemShopSell::Draw() {
        switch (mState) {
            case 10:
                break;
            case 8:
                return 1;
            case 4:
            case 5:
            case 6:
                this->ClearText();
                MenuManager::GetInstance()->GetMainOam()->Clear();
                if (mDialog) {
                    this->DrawDialogText();
                    this->DrawDialogButtons();
                } else {
                    this->DrawText();
                    this->DrawButtons();
                }
                break;
        }
        return 0;
    }

    void cItemShopSell::DrawText() {
        s32 title = mCarried ? 336 : 413;
        MenuManager::GetInstance()->SetMenuMessage(title);
        this->DrawMessage(mText, 32, 1, &MenuManager::GetInstance()->mMenuMessage, false, 10, 2, 0, 0);
        s32 inventory = mCarried ? 195 : 419;
        MenuManager::GetInstance()->SetMenuMessage(inventory);
        this->DrawMessage(mText, 32, 0, &MenuManager::GetInstance()->mMenuMessage, false, 162, 2, 0, 0);
        MenuManager::GetInstance()->SetMenuMessage(127);
        this->DrawMessage(mText, 32, 0, &MenuManager::GetInstance()->mMenuMessage, false, 34, 28, 0, 0);
        MenuManager::GetInstance()->SetMenuMessage(128);
        this->DrawMessage(mText, 32, 0, &MenuManager::GetInstance()->mMenuMessage, false, 75, 28, 0, 0);
        MenuManager::GetInstance()->SetMenuMessage(129);
        this->DrawMessage(mText, 32, 0, &MenuManager::GetInstance()->mMenuMessage, false, 116, 28, 0, 0);
        s32 spacing = 24;
        s32 x       = 0;
        if (data_020ddb30->mLanguage == 1) {
            spacing = 0;
            x       = 8;
        }
        MenuManager::GetInstance()->SetMenuMessage(333);
        s32 y = MenuManager::GetInstance()->GetButtonState(1) ? 157 : 156;
        this->DrawMessage(mText, 32, 0, &MenuManager::GetInstance()->mMenuMessage, false, 110 + x, y, 0, spacing);
        if (mHasCard) {
            MenuManager::GetInstance()->SetMenuMessage(423);
            y = MenuManager::GetInstance()->GetButtonState(8) ? 157 : 156;
            this->DrawMessage(mText, 32, 0, &MenuManager::GetInstance()->mMenuMessage, false, 178, y, 0, 0);
        }
        s32 color, id;
        switch (MenuManager::GetInstance()->mNotice) {
            case 50:
                color = 12;
                id    = 358;
                break;
            case 51:
                color = 12;
                id    = 359;
                break;
            case 52:
                color = 12;
                id    = 360;
                break;
            case 1:
                color = 12;
                id    = 238;
                break;
            case 2:
                color = 12;
                id    = 239;
                break;
            case 3:
                color = 12;
                id    = 240;
                break;
            default:
                color = 0;
                if (MenuManager::GetInstance()->mDetailCategory == 0) {
                    id = 339;
                } else if (MenuManager::GetInstance()->mDetailCategory == 1) {
                    id = 349;
                } else if (MenuManager::GetInstance()->mDetailCategory == 2) {
                    id = 340;
                }
                break;
        }
        MenuManager::GetInstance()->SetMenuMessage(id);
        this->DrawMessage(mText, 32, color, &MenuManager::GetInstance()->mMenuMessage, false, 10, 178, 0, 0);
        this->DrawInventory();
        this->DrawItems();
    }

    void cItemShopSell::DrawInventory() {
        char text[12];
        bool carried   = this->Carried();
        Inventory *bag = Inventory::GetInstance();
        s32 freeSlots  = carried ? 100 - bag->ItemCount() : 200 - bag->StorageCount();
        carried        = this->Carried();
        bag            = Inventory::GetInstance();
        sprintf(text, "%3d/%3d", freeSlots, bag->Capacity(carried));
        this->DrawString(mText, 32, 0, text, 210, 3, 0, 0);
    }

    void cItemShopSell::DrawItems() {
        char text[64];
        sprintf(text, "%2d/%2d", mListPage + 1, mPageCount);
        this->DrawString(mText, 32, 1, text, 197, 27, 0, 0);
        for (s32 i = mListPage * 6; i < mListPage * 6 + mRows; ++i) {
            if (i >= mCount) {
                break;
            }
            u32 index = i;
            ItemType type;
            s32 id;
            u8 refine = 0;
            this->GetItem(index, &type, &id, &refine);
            if (MenuManager::GetInstance()->mDetailCategory == 0) {
                mItemMessage.SetMessage(id);
                this->DrawMessage(mText, 32, 0, &mItemMessage, false, 29, 51 + i % 6 * 16, 0, 0);
                Inventory *inventory = Inventory::GetInstance();
                s32 count            = inventory->GetItemCount(type, index, this->Carried());
                bool carried         = this->Carried();
                s32 limit            = Inventory::GetInstance()->StackLimit(carried);
                sprintf(text, "%2d", count);
                MenuManager *menu = MenuManager::GetInstance();
                s32 color         = menu->GetQuantityColor(count, (s16) limit);
                this->DrawString(mText, 32, color, text, 191, 51 + i % 6 * 16, 0, 0);
            } else if (MenuManager::GetInstance()->mDetailCategory == 1) {
                ItemType equipmentType = ITEM_CONSUMPTION;
                s32 equipmentId        = 0;
                Inventory *inventory   = Inventory::GetInstance();
                inventory->GetEquipment(this->Carried(), index, &equipmentType, &equipmentId);
                mItemMessage.SetMessage(Inventory::GetInstance()->GetEquipmentNameId(equipmentType, equipmentId));
                s32 color = GetRefineColor(refine);
                this->DrawMessage(mText, 32, color, &mItemMessage, false, 16, 51 + i % 6 * 16, 0, 0);
                u32 slots = Inventory::GetInstance()->GetCardSlotCount(equipmentType, equipmentId);
                if (slots) {
                    inventory    = Inventory::GetInstance();
                    s32 count    = inventory->CountEquipmentCards(this->Carried(), index);
                    u16 sequence = data_020c4cc0[slots - 1][count];
                    DrawMainCell(&mCells, &mAnimations, 191, 48 + i % 6 * 16, mObjChars, mObjPalette, 1, sequence, 0);
                }
            } else if (MenuManager::GetInstance()->mDetailCategory == 2) {
                mItemMessage.SetMessage(id);
                this->DrawMessage(mText, 32, 0, &mItemMessage, false, 29, 51 + i % 6 * 16, 0, 0);
                Inventory *inventory = Inventory::GetInstance();
                s32 count            = inventory->GetItemCount(type, index, this->Carried());
                bool carried         = this->Carried();
                s32 limit            = Inventory::GetInstance()->StackLimit(carried);
                sprintf(text, "%2d", count);
                MenuManager *menu = MenuManager::GetInstance();
                s32 color         = menu->GetQuantityColor(count, (s16) limit);
                this->DrawString(mText, 32, color, text, 191, 51 + i % 6 * 16, 0, 0);
            }
            sprintf(text, "%5dz", this->GetPrice(index));
            this->DrawString(mText, 32, 0, text, 207, 53 + i % 6 * 16, 1, 0);
        }
    }

    void cItemShopSell::DrawButtons() {
        {
            u8 palette;
            u8 sequence  = MenuManager::GetInstance()->mDetailCategory == 0 ? 74 : 73;
            s32 priority = MenuManager::GetInstance()->mDetailCategory == 0 ? 1 : 2;
            palette      = mObjPalette.mFirstPalette;
            u16 tile     = mObjChars.mTileOffset;
            MenuManager::GetInstance()->GetMainOam()->DrawCell(&mCells, &mAnimations, 28, 24, tile, palette, priority,
                                                               sequence, 0);
        }
        {
            u8 palette;
            u8 sequence  = MenuManager::GetInstance()->mDetailCategory == 1 ? 74 : 73;
            s32 priority = MenuManager::GetInstance()->mDetailCategory == 1 ? 1 : 2;
            palette      = mObjPalette.mFirstPalette;
            u16 tile     = mObjChars.mTileOffset;
            MenuManager::GetInstance()->GetMainOam()->DrawCell(&mCells, &mAnimations, 69, 24, tile, palette, priority,
                                                               sequence, 0);
        }
        {
            u8 palette;
            u8 sequence  = MenuManager::GetInstance()->mDetailCategory == 2 ? 74 : 73;
            s32 priority = MenuManager::GetInstance()->mDetailCategory == 2 ? 1 : 2;
            palette      = mObjPalette.mFirstPalette;
            u16 tile     = mObjChars.mTileOffset;
            MenuManager::GetInstance()->GetMainOam()->DrawCell(&mCells, &mAnimations, 110, 24, tile, palette, priority,
                                                               sequence, 0);
        }
        {
            u8 palette;
            u8 sequence = MenuManager::GetInstance()->GetButtonState(1) ? 92 : 91;
            palette     = mObjPalette.mFirstPalette;
            u16 tile    = mObjChars.mTileOffset;
            s32 y       = MenuManager::GetInstance()->GetButtonState(1) ? 153 : 152;
            MenuManager::GetInstance()->GetMainOam()->DrawCell(&mCells, &mAnimations, 96, y, tile, palette, 2, sequence, 0);
        }
        if (mHasCard) {
            {
                u8 palette;
                u8 sequence = MenuManager::GetInstance()->GetButtonState(8) ? 92 : 91;
                palette     = mObjPalette.mFirstPalette;
                u16 tile    = mObjChars.mTileOffset;
                s32 y       = MenuManager::GetInstance()->GetButtonState(8) ? 153 : 152;
                MenuManager::GetInstance()->GetMainOam()->DrawCell(&mCells, &mAnimations, 176, y, tile, palette, 2, sequence,
                                                                   0);
            }
        }
        if (mPageCount > 1) {
            if (MenuManager::GetInstance()->GetButtonState(3)) {
                DrawMainCell(&mCells, &mAnimations, 228, 24, mObjChars, mObjPalette, 2, 22, 0);
            } else {
                DrawMainAnimation(mNext, 228, 24, mObjChars, mObjPalette, 2);
            }
            if (MenuManager::GetInstance()->GetButtonState(4)) {
                DrawMainCell(&mCells, &mAnimations, 4, 24, mObjChars, mObjPalette, 2, 21, 0);
            } else {
                DrawMainAnimation(mPrevious, 4, 24, mObjChars, mObjPalette, 2);
            }
        }
        DrawMainCell(&mCells, &mAnimations, 196, 25, mObjChars, mObjPalette, 2, 136, 0);
        s32 back = MenuManager::GetInstance()->GetButtonState(0);
        DrawMainCell(&mCells, &mAnimations, 224, 176, mObjChars, mObjPalette, 2, (u8) back, 0);
        if (++mFrameTimer >= 8) {
            mFrameTimer = 0;
            if (++mPaletteFrame >= 8) {
                mPaletteFrame = 0;
            }
        }
        this->SetPaletteFrame(mPaletteFrame);
        DrawMainCell(&mCells, &mAnimations, 24, mRow * 16 + 48, mObjChars, mObjPalette, 0x402, 4, 0);
    }

    void cItemShopSell::VBlank(s32 arg) {
        if (mState != 5 && mState != 6 && mState != 10) {
            return;
        }
        MI_CpuCopyFast(MenuManager::GetInstance()->GetMainOam()->mObjects, (void *) HW_OAM, HW_OAM_SIZE);
        MI_CpuCopyFast(mText, mTextChars.GetAddress(), sizeof(mText));
        if (mBackgroundLoaded) {
            return;
        }
        mBackgroundLoaded = true;
        cBuffer buffer(0);
        if (mDialog) {
            if (mConfirmed) {
                buffer.Load(data_020ddb30->Get2DPath("/down_menu/bg/sis1806_saka_bg1_nsc.bin"));
                cNsc file(buffer.mData);
                CopyBgScreen(file, mBg3, mBgChars, mBgPalette, 3, false);
            } else {
                MenuManager::GetInstance()->GetMainBg()->FreeChars(&mBgChars);
                {
                    buffer.Load(data_020ddb30->Get2DPath("/down_menu/bg/sis1506_menu_bg_ncg.bin"));
                    cNcg file(buffer.mData);
                    CopyMainBgChars(mBgChars, file, 8);
                }
                {
                    if (MenuManager::GetInstance()->mDetailCategory == 1) {
                        buffer.Load(data_020ddb30->Get2DPath("/down_menu/bg/sis1806_saka_bg1_nsc.bin"));
                    } else {
                        buffer.Load(data_020ddb30->Get2DPath("/down_menu/bg/sis1900_shop_bg1_nsc.bin"));
                    }
                    cNsc file(buffer.mData);
                    CopyBgScreen(file, mBg3, mBgChars, mBgPalette, 3, false);
                }
            }
        } else {
            MenuManager::GetInstance()->GetMainBg()->FreeChars(&mBgChars);
            {
                buffer.Load(data_020ddb30->Get2DPath("/down_menu/bg/sis1901_buse_bg_ncg.bin"));
                cNcg file(buffer.mData);
                CopyMainBgChars(mBgChars, file, 8);
            }
            {
                if (mMode == 0 || mMode == 2 || mMode == 3) {
                    buffer.Load(data_020ddb30->Get2DPath("/down_menu/bg/sis1902_sail_bg1_nsc.bin"));
                } else {
                    buffer.Load(data_020ddb30->Get2DPath("/down_menu/bg/sis1904_sail_bg1_nsc.bin"));
                }
                cNsc file(buffer.mData);
                CopyBgScreen(file, mBg3, mBgChars, mBgPalette, 3, false);
            }
        }
    }

    void cItemShopSell::Release() {
        if (mSelf != NULL) {
            this->FreeGraphics();
            mSelf = NULL;
        }
    }

    void cItemShopSell::FreeGraphics() {
        if (!mObjChars.IsAllocated()) {
            return;
        }
        this->ClearText();
        MI_CpuCopyFast(mText, mTextChars.GetAddress(), sizeof(mText));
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

    void cItemShopSell::CycleCharacter(s32 direction) {
        if (direction == 1) {
            s32 slot       = mCharacterSlot - 1;
            mCharacterSlot = slot < 0 ? mPartyCount : slot;
        } else if (direction == 2) {
            mCharacterSlot = (mCharacterSlot + 1) % (mPartyCount + 1);
        }
        if (!mCharacterSlot) {
            this->ChangeSubMenu(6);
        } else {
            this->ChangeSubMenu(1);
            this->SelectCharacter();
            this->UpdateDetails();
        }
    }

    void cItemShopSell::ChangeSubMenu(s32 id) {
        if (MenuManager::GetInstance()->GetSubMenu()->mMenuId == id) {
            return;
        }
        MenuManager::GetInstance()->GetSubMenu()->mState      = 8;
        MenuManager::GetInstance()->GetSubMenu()->mNextMenuId = id;
        MenuManager::GetInstance()->GetMainMenu()->mState     = 10;
        MenuManager::GetInstance()->mTransition               = 10;
        MenuManager::GetInstance()->mUnk_EBA                  = true;
        FadeManager::GetInstance()->FadeOut(false, true, false, 2);
        mSwitchSubMenu = true;
    }

    void cItemShopSell::SelectCharacter() {
        u8 slot           = mCharacterSlot - 1;
        MenuManager *menu = MenuManager::GetInstance();
        menu->SetCharacterSlot(slot);
        MenuManager::GetInstance()->GetSubMenu()->mRedraw = true;
        MenuManager::GetInstance()->ReadBaseStats();
        MenuManager::GetInstance()->ReadBonuses();
        if (MenuManager::GetInstance()->GetSubMenu()->mMenuId == 1) {
            cFieldMenu *field = dynamic_cast<cFieldMenu *>(MenuManager::GetInstance()->GetSubMenu());
            if (field) {
                field->UploadFace();
            }
        }
    }

    void cItemShopSell::UpdateDetails() {
        if (MenuManager::GetInstance()->GetSubMenu()->mMenuId == 6) {
            MenuManager::GetInstance()->GetSubMenu()->mRedraw = true;
            this->GetDetails()->Refresh();
            if (MenuManager::GetInstance()->mDetailCategory == 1) {
                ItemType type = ITEM_TYPE_COUNT;
                s32 id        = 0;
                if (MenuManager::GetInstance()->mItemId != 0xff) {
                    u16 index            = MenuManager::GetInstance()->mItemId;
                    Inventory *inventory = Inventory::GetInstance();
                    inventory->GetEquipment(this->Carried(), index, &type, &id);
                }
                MenuManager::GetInstance()->UpdateEquipEligibility((u8) type, (u8) id);
                this->CompareEquipment();
            } else {
                MenuManager *menu      = MenuManager::GetInstance();
                menu->mPartyEnabled[0] = 1;
                menu->mPartyEnabled[1] = 1;
                menu->mPartyEnabled[2] = 1;
                for (u8 i = 0; i < 3; ++i) {
                    MenuManager::GetInstance()->mPartyStatsUp[i]   = 0;
                    MenuManager::GetInstance()->mPartyStatsDown[i] = 0;
                    MenuManager::GetInstance()->mPartyEquipped[i]  = 0;
                }
            }
        } else if (MenuManager::GetInstance()->GetSubMenu()->mMenuId == 1) {
            MenuManager::GetInstance()->GetSubMenu()->mRedraw = true;
            this->PreviewEquipment();
        }
    }

    void cItemShopSell::PreviewEquipment() {
        s32 index;
        u8 i;
        EquipmentSet set;
        Equipment item;
        ItemType type;
        s32 id;
        MenuManager *menu     = MenuManager::GetInstance();
        cCharacter *character = data_020ddb08->GetCharacter(menu->GetCharacterSlot());
        index                 = menu->mItemId;
        for (i = 0; i < 8; ++i) {
            s32 unit      = character->GetAppearance().mUnitId;
            set.mItems[i] = *Inventory::GetInstance()->GetEquippedData(unit, i);
        }
        bool canEquip = false;
        if (index != 0xff) {
            this->GetItem(index, &type, &id, NULL);
            canEquip             = Preview::CanEquip(menu->GetCharacterSlot(), type, id);
            Inventory *inventory = Inventory::GetInstance();
            item                 = *inventory->GetEquipmentData(this->Carried(), index);
        }
        EquipSlot equip;
        ItemType currentType;
        if (canEquip && CanPreviewItem(item, currentType)) {
            equip = Preview::ChooseSlot(MenuManager::GetInstance()->GetCharacterSlot(), currentType);
        } else {
            item  = set.mItems[0];
            equip = SLOT_RIGHT_HAND;
        }
        Preview::Preview(menu->GetCharacterSlot(), equip, item, &set);
        if (canEquip) {
            menu->mPartyEnabled[menu->GetCharacterSlot()] = 1;
        } else {
            menu->mPartyEnabled[menu->GetCharacterSlot()] = 0;
        }
    }

    void cItemShopSell::CompareEquipment() {
        u8 i;
        MenuManager *menu = MenuManager::GetInstance();
        u16 index         = menu->mItemId;
        if (index == 0xff) {
            for (u8 i = 0; i < 3; ++i) {
                menu->mPartyStatsUp[i]   = 0;
                menu->mPartyStatsDown[i] = 0;
                menu->mPartyEquipped[i]  = 0;
            }
            return;
        }
        Inventory *inventory = Inventory::GetInstance();
        Equipment item       = *inventory->GetEquipmentData(this->Carried(), index);
        ItemType type        = (ItemType) item.mType;
        u8 id                = item.mId;
        for (i = 0; i < 3; ++i) {
            bool up = false, down = false;
            EquipSlot equip = Preview::ChooseSlot(i, type);
            if (menu->mItemId != 0xff && Preview::CanEquip(i, type, id)) {
                Preview::Compare(i, equip, item, &up, &down);
            }
            bool equipped            = Preview::IsEquipped(i, type, id);
            menu->mPartyStatsUp[i]   = up;
            menu->mPartyStatsDown[i] = down;
            menu->mPartyEquipped[i]  = equipped;
        }
    }

    void cItemShopSell::OpenDialog() {
        u16 index = mListPage * 6 + mRow;
        if (index >= mCount) {
            data_020ddbd8->PlaySound(2);
            s32 timer                               = mCount > 0 ? 1 : 0;
            MenuManager::GetInstance()->mNoticeTime = timer;
            return;
        }
        if (this->GetPrice(index) == 0) {
            data_020ddbd8->PlaySound(2);
            if (MenuManager::GetInstance()->mDetailCategory == 0) {
                MenuManager::GetInstance()->mNotice = 50;
            } else if (MenuManager::GetInstance()->mDetailCategory == 1) {
                MenuManager::GetInstance()->mNotice = 51;
            } else if (MenuManager::GetInstance()->mDetailCategory == 2) {
                MenuManager::GetInstance()->mNotice = 52;
            }
            MenuManager::GetInstance()->mNoticeTime = 120;
            return;
        }
        data_020ddbd8->PlaySound(0);
        mConfirmed   = false;
        mQuantity    = 1;
        mRepeatTimer = 0;
        if (MenuManager::GetInstance()->GetSubMenu()->mMenuId != 6) {
            MenuManager::GetInstance()->GetSubMenu()->mState      = 8;
            MenuManager::GetInstance()->GetSubMenu()->mNextMenuId = 6;
        }
        MenuManager::GetInstance()->GetSubMenu()->Close();
        MenuManager::GetInstance()->GetMainMenu()->mState = 10;
        MenuManager::GetInstance()->mTransition           = 10;
        MenuManager::GetInstance()->mUnk_EBA              = true;
        FadeManager::GetInstance()->FadeOut(true, true, false, 2);
    }

    u8 cItemShopSell::HandleDialog(MenuTouch *touch, u8 result) {
        if (mConfirmed) {
            if (touch->flags & 4) {
                this->Sell();
            }
            return result;
        }
        if (this->HitButton(touch, 9)) {
            if ((touch->flags & 1) && !(touch->flags & 2)) {
                MenuManager::GetInstance()->SetButtonState(9, 1, 1);
                MenuManager::GetInstance()->mPressedButton = 9;
                result                                     = 1;
            }
            if ((touch->flags & 4) && MenuManager::GetInstance()->mPressedButton == 9) {
                MenuManager::GetInstance()->ClearButtons();
                MenuManager::GetInstance()->SetButtonState(9, 1, 0);
                mBackgroundLoaded = false;
                mConfirmed        = true;
                data_020ddbd8->PlaySound(32);
            }
        }
        if (this->HitButton(touch, 10)) {
            if ((touch->flags & 1) && !(touch->flags & 2)) {
                MenuManager::GetInstance()->SetButtonState(10, 1, 1);
                MenuManager::GetInstance()->mPressedButton = 10;
                result                                     = 1;
            }
            if ((touch->flags & 4) && MenuManager::GetInstance()->mPressedButton == 10) {
                MenuManager::GetInstance()->ClearButtons();
                MenuManager::GetInstance()->SetButtonState(10, 1, 0);
                this->CloseDialog();
                data_020ddbd8->PlaySound(1);
            }
        }
        if (MenuManager::GetInstance()->mDetailCategory == 1) {
            return result;
        }
        ItemType type;
        s32 id;
        this->GetItem(MenuManager::GetInstance()->mItemId, &type, &id, NULL);
        u16 index            = MenuManager::GetInstance()->mItemId;
        Inventory *inventory = Inventory::GetInstance();
        s16 limit            = inventory->GetItemCount(type, index, this->Carried());
        if (this->HitButton(touch, 11)) {
            if ((touch->flags & 1) && !(touch->flags & 2)) {
                MenuManager::GetInstance()->SetButtonState(11, 1, 1);
                MenuManager::GetInstance()->mPressedButton = 11;
                mRepeatTimer                               = 30;
                mRepeated                                  = false;
                result                                     = 1;
            }
            if (MenuManager::GetInstance()->mPressedButton == 11) {
                if ((touch->flags & 1) && !mRepeatTimer && limit > 1) {
                    mRepeatTimer = 6;
                    mRepeated    = true;
                    mQuantity    = mQuantity < limit ? mQuantity + 1 : 1;
                    data_020ddbd8->PlaySound(0);
                } else if (touch->flags & 4) {
                    MenuManager::GetInstance()->ClearButtons();
                    MenuManager::GetInstance()->SetButtonState(11, 1, 0);
                    if (!mRepeated) {
                        mQuantity = mQuantity < limit ? mQuantity + 1 : 1;
                        data_020ddbd8->PlaySound(0);
                    }
                }
            }
        }
        if (this->HitButton(touch, 12)) {
            if ((touch->flags & 1) && !(touch->flags & 2)) {
                MenuManager::GetInstance()->SetButtonState(12, 1, 1);
                MenuManager::GetInstance()->mPressedButton = 12;
                mRepeatTimer                               = 30;
                mRepeated                                  = false;
                result                                     = 1;
            }
            if (MenuManager::GetInstance()->mPressedButton == 12) {
                if ((touch->flags & 1) && !mRepeatTimer && limit > 1) {
                    mRepeatTimer = 6;
                    mRepeated    = true;
                    mQuantity    = mQuantity > 1 ? mQuantity - 1 : limit;
                    data_020ddbd8->PlaySound(0);
                }
                if (touch->flags & 4) {
                    MenuManager::GetInstance()->ClearButtons();
                    MenuManager::GetInstance()->SetButtonState(12, 1, 0);
                    if (!mRepeated) {
                        mQuantity = mQuantity > 1 ? mQuantity - 1 : limit;
                        data_020ddbd8->PlaySound(0);
                    }
                }
            }
        }
        return result;
    }

    void cItemShopSell::Sell() {
        ItemType type;
        s32 id;
        this->GetItem(MenuManager::GetInstance()->mItemId, &type, &id, NULL);
        if (MenuManager::GetInstance()->mDetailCategory == 1) {
            s32 price = this->GetPrice(MenuManager::GetInstance()->mItemId);
            Inventory::GetInstance()->AddMoney(price);
            u16 index            = MenuManager::GetInstance()->mItemId;
            Inventory *inventory = Inventory::GetInstance();
            inventory->RemoveEquipment(this->Carried(), index);
            mCount            = this->GetCount(InventoryEntry::EQUIPMENT);
            mPageCount        = (mCount - 1) / 6 + 1;
            MenuManager *menu = MenuManager::GetInstance();
            if (menu->mItemId >= mCount) {
                if (mCount <= 0) {
                    MenuManager::GetInstance()->mNotice     = 2;
                    MenuManager::GetInstance()->mNoticeTime = 0;
                    mPageCount                              = 1;
                    mListPage                               = 0;
                    this->ResetPage();
                } else {
                    u8 last   = mCount - 1;
                    mListPage = last / 6;
                    this->ResetPage();
                    mRow                                = last % 6;
                    MenuManager::GetInstance()->mItemId = last;
                }
            }
            this->CheckCards();
        } else {
            s32 price            = this->GetPrice(MenuManager::GetInstance()->mItemId);
            Inventory *inventory = Inventory::GetInstance();
            inventory->AddMoney(price * mQuantity);
            inventory = Inventory::GetInstance();
            inventory->RemoveItem(type, id, mQuantity, this->Carried());
            if (MenuManager::GetInstance()->mDetailCategory == 0) {
                mCount = this->GetCount(InventoryEntry::CONSUMPTION);
            } else if (MenuManager::GetInstance()->mDetailCategory == 2) {
                mCount = this->GetCount(InventoryEntry::SUNDRIES);
            }
            mPageCount        = (mCount - 1) / 6 + 1;
            MenuManager *menu = MenuManager::GetInstance();
            if (mCount <= menu->mItemId) {
                if (mCount <= 0) {
                    s32 notice                              = MenuManager::GetInstance()->mDetailCategory == 0 ? 1 : 3;
                    MenuManager::GetInstance()->mNotice     = notice;
                    MenuManager::GetInstance()->mNoticeTime = 0;
                    mPageCount                              = 1;
                    mListPage                               = 0;
                    this->ResetPage();
                } else {
                    u8 last   = mCount - 1;
                    mListPage = last / 6;
                    this->ResetPage();
                    mRow                                = last % 6;
                    MenuManager::GetInstance()->mItemId = last;
                }
            }
        }
        this->CloseDialog();
    }

    void cItemShopSell::DrawDialogText() {
        if (MenuManager::GetInstance()->mDetailCategory == 1) {
            this->DrawEquipmentDialog();
            return;
        }
        char text[12];
        ItemType type;
        s32 id;
        this->GetItem(MenuManager::GetInstance()->mItemId, &type, &id, NULL);
        s32 title = mCarried ? 336 : 413;
        MenuManager::GetInstance()->SetMenuMessage(title);
        this->DrawMessage(mText, 32, 1, &MenuManager::GetInstance()->mMenuMessage, false, 10, 2, 0, 0);
        s32 spacing = 24;
        s32 x       = 0;
        if (data_020ddb30->mLanguage == 1) {
            spacing = 0;
            x       = 5;
        }
        MenuManager::GetInstance()->SetMenuMessage(332);
        this->DrawMessage(mText, 32, 0, &MenuManager::GetInstance()->mMenuMessage, false, 38 + x, 75, 0, spacing);
        x = 0;
        if (data_020ddb30->mLanguage == 1) {
            spacing = 0;
            x       = 3;
        }
        MenuManager::GetInstance()->SetMenuMessage(338);
        this->DrawMessage(mText, 32, 0, &MenuManager::GetInstance()->mMenuMessage, false, 38 + x, 91, 0, 0);
        mItemMessage.SetMessage(id);
        this->DrawMessage(mText, 32, 1, &mItemMessage, false, 29, 42, 0, 0);
        if (!mConfirmed) {
            DrawShopPrompt(*this, mText, spacing, 9, 10, 342);
            Inventory *inventory = Inventory::GetInstance();
            sprintf(text, "%2d", (u16) inventory->GetQuantity(type, id, this->Carried()));
            this->DrawString(mText, 32, 1, text, 215, 43, 0, 0);
            DrawShopQuantity(*this, mText, text, mQuantity);
        } else {
            if (MenuManager::GetInstance()->mDetailCategory == 0) {
                MenuManager::GetInstance()->SetMenuMessage(344);
            } else if (MenuManager::GetInstance()->mDetailCategory == 2) {
                MenuManager::GetInstance()->SetMenuMessage(345);
            }
            this->DrawMessage(mText, 32, 1, &MenuManager::GetInstance()->mMenuMessage, false, 33, 112, 0, 0);
            Inventory *inventory = Inventory::GetInstance();
            u16 current          = inventory->GetQuantity(type, id, this->Carried());
            sprintf(text, "%2d", current - mQuantity);
            this->DrawString(mText, 32, 1, text, 215, 43, 0, 0);
        }
        s32 total = mQuantity * this->GetPrice(MenuManager::GetInstance()->mItemId);
        sprintf(text, "%10dz", total);
        this->DrawString(mText, 32, 1, text, 92, 75, 0, 8);
        u32 money = Inventory::GetInstance()->mZeny;
        if (!mConfirmed) {
            total = 0;
        }
        money += total;
        if (money > 999999999) {
            money = 999999999;
        }
        sprintf(text, "%10dz", money);
        this->DrawString(mText, 32, 1, text, 92, 91, 0, 8);
        s32 label = mCarried ? 195 : 419;
        MenuManager::GetInstance()->SetMenuMessage(label);
        this->DrawMessage(mText, 32, 0, &MenuManager::GetInstance()->mMenuMessage, false, 162, 2, 0, 0);
        bool carried   = this->Carried();
        Inventory *bag = Inventory::GetInstance();
        s32 freeSlots  = carried ? 100 - bag->ItemCount() : 200 - bag->StorageCount();
        carried        = this->Carried();
        bag            = Inventory::GetInstance();
        sprintf(text, "%3d/%3d", freeSlots, bag->Capacity(carried));
        this->DrawString(mText, 32, 0, text, 210, 3, 0, 0);
    }

    void cItemShopSell::DrawEquipmentDialog() {
        char text[12];
        ItemType type;
        s32 id;
        this->GetItem(MenuManager::GetInstance()->mItemId, &type, &id, NULL);
        s32 title = mCarried ? 336 : 413;
        MenuManager::GetInstance()->SetMenuMessage(title);
        this->DrawMessage(mText, 32, 1, &MenuManager::GetInstance()->mMenuMessage, false, 10, 2, 0, 0);
        s32 spacing = 24;
        s32 x       = 8;
        if (data_020ddb30->mLanguage == 1) {
            spacing = 0;
            x       = 5;
        }
        MenuManager::GetInstance()->SetMenuMessage(332);
        this->DrawMessage(mText, 32, 0, &MenuManager::GetInstance()->mMenuMessage, false, 38 + x, 75, 0, spacing);
        x = 0;
        if (data_020ddb30->mLanguage == 1) {
            spacing = 0;
            x       = 3;
        }
        MenuManager::GetInstance()->SetMenuMessage(338);
        this->DrawMessage(mText, 32, 0, &MenuManager::GetInstance()->mMenuMessage, false, 38 + x, 91, 0, 0);
        mItemMessage.SetMessage(Inventory::GetInstance()->GetEquipmentNameId(type, id));
        this->DrawMessage(mText, 32, 1, &MenuManager::GetInstance()->mMenuMessage, false, 29, 42, 0, 0);
        if (!mConfirmed) {
            x = 0;
            if (data_020ddb30->mLanguage == 1) {
                spacing = 0;
                x       = 8;
            }
            MenuManager::GetInstance()->SetMenuMessage(134);
            s32 y = MenuManager::GetInstance()->GetButtonState(9) ? 151 : 150;
            this->DrawMessage(mText, 32, 0, &MenuManager::GetInstance()->mMenuMessage, false, 70 + x, y, 0, spacing);
            x = 0;
            if (data_020ddb30->mLanguage == 1) {
                x = 12;
            }
            MenuManager::GetInstance()->SetMenuMessage(135);
            y = MenuManager::GetInstance()->GetButtonState(10) ? 151 : 150;
            this->DrawMessage(mText, 32, 0, &MenuManager::GetInstance()->mMenuMessage, false, 150 + x, y, 0, 0);
            MenuManager::GetInstance()->SetMenuMessage(351);
            y = mHasCard ? 108 : 112;
            this->DrawMessage(mText, 32, 1, &MenuManager::GetInstance()->mMenuMessage, false, 33, y, 0, 0);
            if (mHasCard) {
                MenuManager::GetInstance()->SetMenuMessage(355);
                this->DrawMessage(mText, 32, 12, &MenuManager::GetInstance()->mMenuMessage, false, 33, 123, 0, 0);
            }
        } else {
            MenuManager::GetInstance()->SetMenuMessage(353);
            this->DrawMessage(mText, 32, 1, &MenuManager::GetInstance()->mMenuMessage, false, 33, 112, 0, 0);
        }
        s32 price = this->GetPrice(MenuManager::GetInstance()->mItemId);
        sprintf(text, "%10dz", price);
        this->DrawString(mText, 32, 1, text, 92, 75, 0, 10);
        u32 money = Inventory::GetInstance()->mZeny;
        if (!mConfirmed) {
            price = 0;
        }
        money += price;
        if (money > 999999999) {
            money = 999999999;
        }
        sprintf(text, "%10dz", money);
        this->DrawString(mText, 32, 1, text, 92, 91, 0, 10);
        s32 label = mCarried ? 195 : 419;
        MenuManager::GetInstance()->SetMenuMessage(label);
        this->DrawMessage(mText, 32, 0, &MenuManager::GetInstance()->mMenuMessage, false, 162, 2, 0, 0);
        bool carried   = this->Carried();
        Inventory *bag = Inventory::GetInstance();
        s32 freeSlots  = carried ? 100 - bag->ItemCount() : 200 - bag->StorageCount();
        carried        = this->Carried();
        bag            = Inventory::GetInstance();
        sprintf(text, "%3d/%3d", freeSlots, bag->Capacity(carried));
        this->DrawString(mText, 32, 0, text, 210, 3, 0, 0);
    }

    void cItemShopSell::DrawDialogButtons() {
        if (!mConfirmed) {
            {
                u8 sequence = MenuManager::GetInstance()->GetButtonState(9) ? 18 : 17;
                u8 palette  = mObjPalette.mFirstPalette;
                u16 tile    = mObjChars.mTileOffset;
                s32 y       = MenuManager::GetInstance()->GetButtonState(9) ? 145 : 144;
                MenuManager::GetInstance()->GetMainOam()->DrawCell(&mCells, &mAnimations, 64, y, tile, palette, 2, sequence,
                                                                   0);
            }
            {
                u8 palette;
                u8 sequence = MenuManager::GetInstance()->GetButtonState(10) ? 18 : 17;
                palette     = mObjPalette.mFirstPalette;
                u16 tile    = mObjChars.mTileOffset;
                s32 y       = MenuManager::GetInstance()->GetButtonState(10) ? 145 : 144;
                MenuManager::GetInstance()->GetMainOam()->DrawCell(&mCells, &mAnimations, 144, y, tile, palette, 2, sequence,
                                                                   0);
            }
            if (MenuManager::GetInstance()->mDetailCategory == 1) {
                return;
            }
            if (MenuManager::GetInstance()->GetButtonState(11)) {
                DrawMainCell(&mCells, &mAnimations, 191, 72, mObjChars, mObjPalette, 2, 96, 0);
            } else {
                DrawMainAnimation(mUp, 191, 72, mObjChars, mObjPalette, 2);
            }
            if (MenuManager::GetInstance()->GetButtonState(12)) {
                DrawMainCell(&mCells, &mAnimations, 191, 104, mObjChars, mObjPalette, 2, 98, 0);
            } else {
                DrawMainAnimation(mDown, 191, 104, mObjChars, mObjPalette, 2);
            }
        } else {
            DrawMainAnimation(mIcon, 228, 160, mObjChars, mObjPalette, 2);
        }
    }

    void cItemShopSell::CloseDialog() {
        if (!mCharacterSlot || MenuManager::GetInstance()->mDetailCategory != 1) {
            MenuManager::GetInstance()->GetSubMenu()->mNextMenuId = 6;
        } else {
            MenuManager::GetInstance()->GetSubMenu()->mNextMenuId = 1;
            this->SelectCharacter();
        }
        MenuManager::GetInstance()->GetSubMenu()->Close();
        MenuManager::GetInstance()->GetMainMenu()->mState = 10;
        MenuManager::GetInstance()->mTransition           = 10;
        MenuManager::GetInstance()->mUnk_EBA              = false;
        FadeManager::GetInstance()->FadeOut(true, true, false, 2);
    }

    void cItemShopSell::ClearText() {
        MI_CpuClearFast(mText, sizeof(mText));
    }

    bool cItemShopSell::HitButton(MenuTouch *touch, u8 index) {
        return HitMenuButton(sButtons, touch, index);
    }

    bool cItemShopSell::CancelButton(MenuTouch *touch, u8 index) {
        return CancelMenuButton(*this, sButtons, touch, index);
    }

    void cItemShopSell::SetPaletteFrame(u8 frame) {
        if (mCurrentPalette != frame) {
            mCurrentPalette = frame;
            MI_CpuCopy8((u8 *) mPalette.mData->pRawData + mCurrentPalette * 32, mPaletteAddress, 18);
        }
    }

    void cItemShopSell::ResetButtons() {
        if (MenuManager::GetInstance()->mUnk_1013) {
            MenuManager::GetInstance()->mPressedButton = 0xFF;
            EnableMenuButton(1);
            EnableMenuButton(2);
            EnableMenuButton(8);
            EnableMenuButton(5);
            EnableMenuButton(6);
            EnableMenuButton(7);
            EnableMenuButton(3);
            EnableMenuButton(4);
            EnableMenuButton(9);
            EnableMenuButton(10);
            EnableMenuButton(0);
            EnableMenuButton(19);
            EnableMenuButton(11);
            EnableMenuButton(12);
        }
    }

    void cItemShopSell::ShowConsumables() {
        MenuManager::GetInstance()->mDetailCategory     = 0;
        MenuManager::GetInstance()->mCanSelectCharacter = false;
        mCount                                          = this->GetCount(InventoryEntry::CONSUMPTION);
        mPageCount                                      = (mCount - 1) / 6 + 1;
        mListPage                                       = 0;
        this->ResetPage();
        MenuManager::GetInstance()->ClearNotice();
        if (mCount <= 0) {
            MenuManager::GetInstance()->mNotice     = 1;
            MenuManager::GetInstance()->mNoticeTime = 0;
        }
        mItemBuffer.Free();
        mItemBuffer.LoadFile(data_020ddb30->GetLocalizedPath("msg_consumption.msg", 0));
        mItemMessage.SetData(mItemBuffer.mData);
        mItemMessage.SetMessage(0);
    }

    void cItemShopSell::ShowEquipment() {
        MenuManager::GetInstance()->mDetailCategory     = 1;
        MenuManager::GetInstance()->mCanSelectCharacter = true;
        mCount                                          = this->GetCount(InventoryEntry::EQUIPMENT);
        mPageCount                                      = (mCount - 1) / 6 + 1;
        mListPage                                       = 0;
        this->ResetPage();
        MenuManager::GetInstance()->ClearNotice();
        if (mCount <= 0) {
            MenuManager::GetInstance()->mNotice     = 2;
            MenuManager::GetInstance()->mNoticeTime = 0;
        }
        mItemBuffer.Free();
        mItemBuffer.LoadFile(data_020ddb30->GetLocalizedPath("msg_equipment_name.msg", 0));
        mItemMessage.SetData(mItemBuffer.mData);
        mItemMessage.SetMessage(0);
    }

    void cItemShopSell::ShowSundries() {
        MenuManager::GetInstance()->mDetailCategory     = 2;
        MenuManager::GetInstance()->mCanSelectCharacter = false;
        mCount                                          = this->GetCount(InventoryEntry::SUNDRIES);
        mPageCount                                      = (mCount - 1) / 6 + 1;
        mListPage                                       = 0;
        this->ResetPage();
        MenuManager::GetInstance()->ClearNotice();
        if (mCount <= 0) {
            MenuManager::GetInstance()->mNotice     = 3;
            MenuManager::GetInstance()->mNoticeTime = 0;
        }
        mItemBuffer.Free();
        mItemBuffer.LoadFile(data_020ddb30->GetLocalizedPath("msg_sundries.msg", 0));
        mItemMessage.SetData(mItemBuffer.mData);
        mItemMessage.SetMessage(0);
    }

    void cItemShopSell::ResetPage() {
        mRow                                = 0;
        MenuManager::GetInstance()->mItemId = 0;
        mRows                               = 0;
        for (s32 i = mListPage * 6; i < (mListPage + 1) * 6; ++i) {
            if (mRows >= mCount || i >= mCount) {
                break;
            }
            ++mRows;
        }
        if (!mRows) {
            MenuManager::GetInstance()->mItemId = 0xff;
        }
    }

    void cItemShopSell::UpdateSelection() {
        s32 index = mListPage * 6 + mRow;
        if (index < mCount) {
            MenuManager::GetInstance()->mItemId     = index;
            MenuManager::GetInstance()->mNoticeTime = 1;
        } else {
            MenuManager::GetInstance()->mItemId     = 0xFF;
            s32 timer                               = mCount > 0 ? 1 : 0;
            MenuManager::GetInstance()->mNoticeTime = timer;
        }
        this->CheckCards();
        this->UpdateDetails();
    }

    void cItemShopSell::CheckCards() {
        mHasCard = false;
        if (MenuManager::GetInstance()->mItemId == 0xff || MenuManager::GetInstance()->mDetailCategory == 0 ||
            MenuManager::GetInstance()->mDetailCategory == 2) {
            return;
        }
        if (!mPageCount) {
            return;
        }
        u16 index            = MenuManager::GetInstance()->mItemId;
        Inventory *inventory = Inventory::GetInstance();
        if (inventory->GetEquipmentCard(this->Carried(), index, 0) != 66) {
            mHasCard = true;
        }
    }

    s32 cItemShopSell::GetPrice(u32 index) {
        s32 price = 0;
        if (index < mCount) {
            ItemType type;
            s32 id;
            this->GetItem(index, &type, &id, NULL);
            price                 = Inventory::GetInstance()->GetSellPrice(type, id);
            cCharacter *character = data_020ddb08->GetCharacter(0);
            if (character) {
                s32 level = character->mAbilities.GetSkillLevel(110);
                if (level != 0xFF) {
                    s32 bonus = cSkillDatabase::GetInstance()->GetSkill(110)->GetLevel(level - 1)->mValue;
                    price     = price * (100 + bonus) / 100;
                }
            }
        }
        return price;
    }

    void cItemShopSell::GetItem(u8 index, ItemType *type, s32 *id, u8 *refine) {
        ItemType itemType;
        s32 itemId;
        switch (MenuManager::GetInstance()->mDetailCategory) {
            case 0: {
                itemType             = ITEM_CONSUMPTION;
                Inventory *inventory = Inventory::GetInstance();
                itemId               = inventory->GetItemId(itemType, index, this->Carried());
                break;
            }
            case 1: {
                Inventory *inventory = Inventory::GetInstance();
                inventory->GetEquipment(this->Carried(), index, &itemType, &itemId);
                if (refine) {
                    inventory = Inventory::GetInstance();
                    *refine   = inventory->GetRefine(this->Carried(), index);
                }
                break;
            }
            case 2: {
                itemType             = ITEM_SUNDRIES;
                Inventory *inventory = Inventory::GetInstance();
                itemId               = inventory->GetItemId(itemType, index, this->Carried());
                break;
            }
        }
        *type = itemType;
        *id   = itemId;
    }

} // namespace ItemShopSell
