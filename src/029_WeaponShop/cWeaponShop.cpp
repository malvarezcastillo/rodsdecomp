#include "053_FieldMenu/cFieldMenu.hpp"
#include "058_FieldDetails/cFieldDetails.hpp"
#include "Character/cCharacter.hpp"
#include "Graphics/FadeManager.hpp"
#include "Graphics/cG2DCellAnim.hpp"
#include "Item/Inventory.hpp"
#include "Menu/MenuGraphics.hpp"
#include "Menu/MenuInput.hpp"
#include "Script/LuaScript.hpp"
#include "Skill/cSkillDatabase.hpp"
#include "Sound/SoundManager.hpp"

#include "Menu/EquipmentPreview.hpp"
#include "Menu/MenuFace.hpp"
#include <nitro/fs.h>
#include <stdio.h>

extern u16 data_020c4cc0[4][5];

namespace WeaponShop {

    static const MenuRect sButtons[] = {
        {224, 176, 255, 192}, {158, 152, 221, 169}, {228, 24, 255, 43}, {0, 24, 27, 43},
        {108, 147, 123, 162}, {16, 147, 39, 170},   {48, 147, 71, 170}, {80, 147, 103, 170},
        {64, 144, 112, 168},  {144, 144, 192, 168}, {8, 48, 247, 63},   {8, 64, 247, 79},
        {8, 80, 247, 95},     {8, 96, 247, 111},    {8, 112, 247, 127}, {8, 128, 247, 143},
    };

    static const struct StockLevels {
        /* 00 */ s32 progress[5][2];
        /* 28 */
    } sStockLevels = {{{401, 500}, {419, 600}, {303, 454}, {700, 803}, {802, 900}}};

    class cWeaponShop : public cFieldMenuMode {
        typedef EquipmentPreview<cWeaponShop> Preview;

    public:
        struct Face {
            /* 00 */ cNtrObjChrVrmBlk mChars;
            /* 24 */ cNtrPltRamBlk mPalette;
            /* 44 */ MenuCells mCells;
            /* 5C */ MenuAnimations mAnimations;
            /* 74 */ bool mLoaded;
        /* 78 */
        };

        struct Item {
            /* 00 */ ItemType mType;
            /* 04 */ u8 mId;
        /* 08 */
        };

        /* 0020 */ cWeaponShop *mSelf;
        /* 0024 */ bool mBackgroundLoaded;
        /* 0025 */ bool mDialog;
        /* 0026 */ u8 mUnk_26;
        /* 0027 */ bool mSwitchSubMenu;
        /* 0028 */ bool mConfirmed;
        /* 002C */ Item mItems[126];
        /* 041C */ u8 mCount;
        /* 041E */ u16 mIndex;
        /* 0420 */ u8 mListPage;
        /* 0421 */ u8 mPageCount;
        /* 0422 */ u8 mRow;
        /* 0423 */ u8 mRows;
        /* 0424 */ u8 mUnk_424;
        /* 0425 */ u8 mPaletteFrame;
        /* 0426 */ u16 mFrameTimer;
        /* 0428 */ cNtrPltRamBlk mTextPalette;
        /* 0448 */ cNtrBgChrVrmBlk mTextChars;
        /* 046C */ u8 mText[32 * 24 * 32];
        /* 646C */ cNtrObjChrVrmBlk mObjChars;
        /* 6490 */ cNtrPltRamBlk mObjPalette;
        /* 64B0 */ MenuCells mCells;
        /* 64C8 */ MenuAnimations mAnimations;
        /* 64E0 */ cG2DCellAnim mNext;
        /* 654C */ cG2DCellAnim mPrevious;
        /* 65B8 */ cG2DCellAnim mIcon;
        /* 6624 */ cG2DCellAnim mToggle;
        /* 6690 */ cG2DCellAnim mCursor;
        /* 66FC */ Face mFaces[3];
        /* 6864 */ cNtrBgScrVrmBlk mBg1;
        /* 6890 */ cNtrBgScrVrmBlk mBg2;
        /* 68BC */ cNtrBgScrVrmBlk mBg3;
        /* 68E8 */ cNtrBgChrVrmBlk mBgChars;
        /* 690C */ cNtrBgChrVrmBlk mBg2Chars;
        /* 6930 */ cNtrPltRamBlk mBgPalette;
        /* 6950 */ MenuPalette mPalette;
        /* 6968 */ u16 *mPaletteAddress;
        /* 696C */ u8 mCurrentPalette;
        /* 6970 */ cMessage mItemMessage;
        /* 6998 */ cBuffer mItemBuffer;
        /* 69A4 */ s32 mButtonTimer;
        /* 69A8 */ u8 mPartyCount;
        /* 69A9 */ s8 mCharacterSlot;
        /* 69AC */

        cWeaponShop();
        virtual ~cWeaponShop();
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
        void Buy();
        void DrawDialogText();
        void DrawDialogButtons();
        void CloseDialog();
        void ClearText();
        void SetPaletteFrame(u8 frame);
        void InitPage();
        void UpdateDetails();
        void ResetPage();
        void UpdateSelection();
        s32 GetPrice(u16 index);
        void LoadItems();

        void ChangeSubMenu(s32 id);
        void SelectCharacter();
        void PreviewEquipment();
        void CompareEquipment();
        void LoadFaces();
        void FreeFaces();

        cFieldDetails *GetDetails() {
            return static_cast<cFieldDetails *>(MenuManager::GetInstance()->GetSubMenu());
        }
    };

    cWeaponShop::cWeaponShop() :
        mItemMessage(40 * data_020ddb30->GetTextCapacityMultiplier()),
        mItemBuffer(0) {
        MenuManager *menu = MenuManager::GetInstance();
        mSelf             = this;
        mMenuId           = 42;
        mNextMenuId       = 42;
        mState            = 0;
        menu->mNotice     = 0;
        menu->SetCharacterSlot(0);
        mFrameTimer       = 0;
        mPaletteFrame     = 0;
        mListPage         = 0;
        mPageCount        = 5;
        mRow              = 0xFF;
        mRows             = 0;
        mUnk_424          = 0;
        mBackgroundLoaded = false;
        mDialog           = false;
        mSwitchSubMenu    = false;
        mButtonTimer      = 0;
        mPartyCount       = 0;
        for (u8 i = 0; i < 3 && data_020ddb30->mPartyIds[i] != -1; ++i) {
            ++mPartyCount;
        }
        mCharacterSlot = 0;
        this->LoadItems();
        mCount = 0;
        for (u16 i = 0; i < 125 && mItems[i].mType != 0xFF; ++i) {
            ++mCount;
        }
        mPageCount = (mCount - 1) / 6 + 1;
        mIndex     = 0;
        ItemType type;
        u8 id = mItems[mIndex].mId;
        type  = mItems[mIndex].mType;
        menu->SetDetailItem(type, id, 0);
        menu->mItemId                                 = 0;
        menu->mDetailCategory                         = 0;
        menu->mUnk_EBA                                = false;
        menu->mShowCharacters                         = true;
        menu->mCanSelectCharacter                     = true;
        menu->mNoticeTime                             = 0;
        menu->mEquipSlot                              = SLOT_ARROW;
        menu->mPartyEnabled[menu->GetCharacterSlot()] = 1;
    }

    cWeaponShop::~cWeaponShop() {
        this->Release();
    }

    void cWeaponShop::Init() {
        if (mState != 0) {
            return;
        }
        this->InitGraphics();
        this->AllocateScreens();
        this->LoadGraphics();
        mState                              = 6;
        MenuManager::GetInstance()->mItemId = 0;
        this->InitPage();
        this->UpdateDetails();
    }

    void cWeaponShop::InitGraphics() {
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

    void cWeaponShop::AllocateScreens() {
        MenuManager::GetInstance()->GetMainBg()->AllocateScreen(&mBg1, 1, 0, 24, 0, 0, 0, 0);
        MenuManager::GetInstance()->GetMainBg()->AllocateScreen(&mBg2, 2, 0, 24, 0, 0, 5, 1);
        MenuManager::GetInstance()->GetMainBg()->AllocateScreen(&mBg3, 3, 0, 24, 0, 0, 4, 2);
        MI_CpuClearFast(mText, sizeof(mText));
    }

    void cWeaponShop::LoadGraphics() {
        MI_CpuClear8((void *) HW_BG_PLTT, HW_BG_PLTT_SIZE);
        MenuManager::GetInstance()->GetMainBg()->AllocateTiles(&mTextChars, 2, 32 * 24);
        {
            MenuCharacters file;
            file.Load(data_020ddb30->Get2DPath("/down_menu/cell/sis1505_icon.NCGR"));
            LoadObjChars(MenuManager::GetInstance()->GetMainObj(), &mObjChars, &file);
        }
        {
            MenuPalette file;
            file.Load(data_020ddb30->Get2DPath("/down_menu/cell/sis1505_icon.NCLR"));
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
        mIcon.Init(mCells.mData, mAnimations.mData, NULL);
        mIcon.SetSequence(52, true);
        mToggle.Init(mCells.mData, mAnimations.mData, NULL);
        mToggle.SetSequence(149, true);
        mCursor.Init(mCells.mData, mAnimations.mData, NULL);
        mCursor.SetSequence(8, true);
        this->LoadFaces();
        cBuffer buffer(0);
        {
            buffer.Load(data_020ddb30->Get2DPath("/down_menu/bg/sis1506_menu_bg_ncl.bin"));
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
            buffer.Load(data_020ddb30->Get2DPath("/down_menu/bg/sis1903_buse_bg1_nsc.bin"));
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
            mItemBuffer.LoadFile(data_020ddb30->GetLocalizedPath("msg_equipment_name.msg", 0));
            mItemMessage.SetData(mItemBuffer.mData);
            this->ResetText();
            mItemMessage.mLineSpacing = 4;
        }
    }

    void cWeaponShop::LoadPalette(cNtrPltRamBlk *block, const char *path) {
        LoadMainPalette(block, path);
    }

    void cWeaponShop::ResetButtons() {
        if (MenuManager::GetInstance()->mUnk_1013) {
            MenuManager::GetInstance()->mPressedButton = 0xFF;
            MenuManager::GetInstance()->SetButtonState(1, 1, 0);
            MenuManager::GetInstance()->SetButtonState(2, 1, 0);
            MenuManager::GetInstance()->SetButtonState(3, 1, 0);
            MenuManager::GetInstance()->SetButtonState(4, 1, 0);
            MenuManager::GetInstance()->SetButtonState(8, 1, 0);
            MenuManager::GetInstance()->SetButtonState(5, 1, 0);
            MenuManager::GetInstance()->SetButtonState(6, 1, 0);
            MenuManager::GetInstance()->SetButtonState(7, 1, 0);
            MenuManager::GetInstance()->SetButtonState(9, 1, 0);
            MenuManager::GetInstance()->SetButtonState(0, 1, 0);
            MenuManager::GetInstance()->SetButtonState(16, 1, 0);
        }
    }

    s32 cWeaponShop::Update(fx32 step) {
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
                mIcon.Tick(FX32_ONE);
                mToggle.Tick(FX32_ONE);
                mCursor.Tick(FX32_ONE);

                if (mButtonTimer > 0 && --mButtonTimer == 0) {
                    MenuManager::GetInstance()->ClearButtons();
                }
                if (MenuManager::GetInstance()->HasMessage() && MenuManager::GetInstance()->TickMessage()) {
                    MenuManager::GetInstance()->mNotice = 0;
                }
                break;
            case 10: {
                if (!mSwitchSubMenu) {
                    mBackgroundLoaded = false;
                    mDialog ^= 1;
                    if (mDialog) {
                        MenuManager::GetInstance()->mCanSelectCharacter = false;
                    } else {
                        MenuManager::GetInstance()->mCanSelectCharacter = true;
                    }
                    s32 next          = MenuManager::GetInstance()->GetSubMenu()->mNextMenuId;
                    MenuManager *menu = MenuManager::GetInstance();
                    menu->LoadMenu(true, next);
                    MenuManager::GetInstance()->GetSubMenu()->mState = 0;
                    ItemType type;
                    u8 id = mItems[mIndex].mId;
                    type  = mItems[mIndex].mType;
                    MenuManager::GetInstance()->SetDetailItem(type, id, 0);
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
                    ItemType type;
                    u8 id = mItems[mIndex].mId;
                    type  = mItems[mIndex].mType;
                    MenuManager::GetInstance()->SetDetailItem(type, id, 0);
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
        return 42;
    }

    u8 cWeaponShop::HandleTouch(MenuTouch *touch, u8 result) {
        s32 i;
        MenuManager *menu = MenuManager::GetInstance();
        if (FadeManager::GetInstance()->mFading || mButtonTimer > 0) {
            return 0;
        }
        if (mDialog) {
            return this->HandleDialog(touch, result);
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
                menu->mTransition                                      = 7;
                MenuManager::GetInstance()->GetSubMenu()->mNextMenuId  = 0;
                MenuManager::GetInstance()->GetSubMenu()->mState       = 7;
                MenuManager::GetInstance()->GetMainMenu()->mNextMenuId = 10;
                MenuManager::GetInstance()->GetMainMenu()->mState      = 7;
                data_020ddbbc->SetMode(FieldController::MODE_FIELD);
                data_020ddb30->mMode = 7;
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
        if (this->HitButton(touch, 2)) {
            if ((touch->flags & 1) && !(touch->flags & 2)) {
                menu->SetButtonState(2, 1, 1);
                menu->mPressedButton = 2;
                result               = 1;
            }
            if ((touch->flags & 4) && menu->mPressedButton == 2) {
                menu->ClearButtons();
                menu->SetButtonState(2, 1, 0);
                mListPage = (mListPage + 1) % mPageCount;
                this->ResetPage();
                this->UpdateSelection();
                data_020ddbd8->PlaySound(0);
            }
        }
        if (this->HitButton(touch, 3)) {
            if ((touch->flags & 1) && !(touch->flags & 2)) {
                menu->SetButtonState(3, 1, 1);
                menu->mPressedButton = 3;
                result               = 1;
            }
            if ((touch->flags & 4) && menu->mPressedButton == 3) {
                menu->ClearButtons();
                menu->SetButtonState(3, 1, 0);
                mListPage = (mListPage + mPageCount - 1) % mPageCount;
                this->ResetPage();
                this->UpdateSelection();
                data_020ddbd8->PlaySound(0);
            }
        }
        for (i = 0; i < 6; ++i) {
            if (this->HitButton(touch, i + 10)) {
                if ((touch->flags & 1) && !(touch->flags & 2)) {
                    menu->mPressedButton = i + 10;
                    result               = 1;
                }
                if ((touch->flags & 4) && i + 10 == menu->mPressedButton) {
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
        if (this->HitButton(touch, 4)) {
            if ((touch->flags & 1) && !(touch->flags & 2)) {
                menu->SetButtonState(4, 1, 1);
                menu->mPressedButton = 4;
                result               = 1;
            }
            if ((touch->flags & 4) && menu->mPressedButton == 4) {
                menu->ClearButtons();
                menu->SetButtonState(4, 1, 0);
                if (mCharacterSlot) {
                    mCharacterSlot = 0;
                    this->ChangeSubMenu(6);
                } else {
                    mCharacterSlot = 1;
                    this->ChangeSubMenu(1);
                    this->SelectCharacter();
                    this->UpdateDetails();
                }
                data_020ddbd8->PlaySound(3);
                return 1;
            }
        }
        for (s32 i = 0; i < 3; ++i) {
            if (mFaces[i].mLoaded && this->HitButton(touch, i + 5)) {
                if ((touch->flags & 1) && !(touch->flags & 2)) {
                    menu->SetButtonState(i + 5, 1, 1);
                    menu->mPressedButton = i + 5;
                    result               = 1;
                }
                if ((touch->flags & 4) && i + 5 == menu->mPressedButton) {
                    menu->ClearButtons();
                    menu->SetButtonState(i + 5, 1, 0);
                    mCharacterSlot = i + 1;
                    this->ChangeSubMenu(1);
                    this->SelectCharacter();
                    this->UpdateDetails();
                    data_020ddbd8->PlaySound(3);
                    return 1;
                }
            }
        }
        return result;
    }

    s32 cWeaponShop::Draw() {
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

    void cWeaponShop::DrawText() {
        MenuManager::GetInstance()->SetMenuMessage(210);
        this->DrawMessage(mText, 32, 1, &MenuManager::GetInstance()->mMenuMessage, false, 10, 2, 0, 0);
        MenuManager::GetInstance()->SetMenuMessage(337);
        this->DrawMessage(mText, 32, 1, &MenuManager::GetInstance()->mMenuMessage, false, 43, 30, 0, 0);
        MenuManager::GetInstance()->SetMenuMessage(195);
        this->DrawMessage(mText, 32, 0, &MenuManager::GetInstance()->mMenuMessage, false, 162, 2, 0, 0);
        s32 spacing = 24;
        s32 x       = 0;
        if (data_020ddb30->mLanguage == 1) {
            spacing = 0;
            x       = 8;
        }
        MenuManager::GetInstance()->SetMenuMessage(334);
        s32 y = MenuManager::GetInstance()->GetButtonState(1) ? 157 : 156;
        this->DrawMessage(mText, 32, 0, &MenuManager::GetInstance()->mMenuMessage, false, 172 + x, y, 0, spacing);
        s32 color, id;
        switch (MenuManager::GetInstance()->mNotice) {
            case 2:
                color = 12;
                id    = 239;
                break;
            case 48:
                color = 12;
                id    = 356;
                break;
            case 49:
                color = 12;
                id    = 357;
                break;
            default:
                id    = 350;
                color = 0;
                break;
        }
        MenuManager::GetInstance()->SetMenuMessage(id);
        this->DrawMessage(mText, 32, color, &MenuManager::GetInstance()->mMenuMessage, false, 10, 178, 0, 0);
        this->DrawInventory();
        this->DrawItems();
    }

    void cWeaponShop::DrawInventory() {
        char text[12];
        sprintf(text, "%3d/100", 100 - Inventory::GetInstance()->ItemCount());
        this->DrawString(mText, 32, 0, text, 210, 3, 0, 0);
        sprintf(text, "%10dz", Inventory::GetInstance()->mZeny);
        this->DrawString(mText, 32, 1, text, 95, 31, 0, 8);
    }

    void cWeaponShop::DrawItems() {
        char text[64];
        sprintf(text, "%2d/%2d", mListPage + 1, mPageCount);
        this->DrawString(mText, 32, 1, text, 197, 27, 0, 0);
        for (s32 i = mListPage * 6; i < mListPage * 6 + mRows; ++i) {
            if (i >= mCount) {
                break;
            }
            ItemType type;
            u8 id                = mItems[i].mId;
            type                 = mItems[i].mType;
            Inventory *inventory = Inventory::GetInstance();
            mItemMessage.SetMessage(inventory->GetEquipmentNameId(type, id));
            this->DrawMessage(mText, 32, 0, &mItemMessage, false, 16, 51 + i % 6 * 16, 0, 0);
            u32 slots = Inventory::GetInstance()->GetCardSlotCount(type, id);
            if (slots) {
                u16 sequence = data_020c4cc0[slots - 1][0];
                DrawMainCell(&mCells, &mAnimations, 191, 48 + i % 6 * 16, mObjChars, mObjPalette, 1, sequence, 0);
            }
            sprintf(text, "%5dz", this->GetPrice(i));
            this->DrawString(mText, 32, 0, text, 207, 53 + i % 6 * 16, 1, 0);
        }
    }

    void cWeaponShop::DrawButtons() {
        {
            u8 sequence = MenuManager::GetInstance()->GetButtonState(1) ? 92 : 91;
            u8 palette  = mObjPalette.mFirstPalette;
            u16 tile    = mObjChars.mTileOffset;
            s32 y       = MenuManager::GetInstance()->GetButtonState(1) ? 153 : 152;
            MenuManager::GetInstance()->GetMainOam()->DrawCell(&mCells, &mAnimations, 158, y, tile, palette, 2, sequence, 0);
        }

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
        u8 y = mRow * 16 + 48;
        DrawMainCell(&mCells, &mAnimations, 24, y, mObjChars, mObjPalette, 0x402, 4, 0);
        for (s32 i = 0; i < 3; ++i) {
            cCharacter *character = data_020ddb08->GetCharacter(i);
            if (mFaces[i].mLoaded && character) {
                DrawMainCell(&mFaces[i].mCells, &mFaces[i].mAnimations, 12 + i * 32, 143, mFaces[i].mChars, mFaces[i].mPalette,
                             2, 0, 0);
                DrawMainCell(&mCells, &mAnimations, 16 + i * 32, 147, mObjChars, mObjPalette, 2, 72, 0);
            }
        }
        if (mCharacterSlot) {
            u8 palette        = mObjPalette.mFirstPalette;
            u16 tile          = mObjChars.mTileOffset;
            MenuManager *menu = MenuManager::GetInstance();
            menu->GetMainOam()->DrawAnimation(&mCursor, (mCharacterSlot - 1) * 32 + 16, 147, tile, palette, 0);
        }
        if (MenuManager::GetInstance()->GetButtonState(4)) {
            DrawMainCell(&mCells, &mAnimations, 108, 147, mObjChars, mObjPalette, 2, 150, 0);
        } else {
            DrawMainAnimation(mToggle, 108, 147, mObjChars, mObjPalette, 2);
        }
    }

    void cWeaponShop::VBlank(s32 arg) {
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
            MenuManager::GetInstance()->GetMainBg()->FreeChars(&mBgChars);
            {
                buffer.Load(data_020ddb30->Get2DPath("/down_menu/bg/sis1506_menu_bg_ncg.bin"));
                cNcg file(buffer.mData);
                CopyMainBgChars(mBgChars, file, 8);
            }
            {
                buffer.Load(data_020ddb30->Get2DPath("/down_menu/bg/sis1806_saka_bg1_nsc.bin"));
                cNsc file(buffer.mData);
                CopyBgScreen(file, mBg3, mBgChars, mBgPalette, 3, false);
            }
        } else {
            MenuManager::GetInstance()->GetMainBg()->FreeChars(&mBgChars);
            {
                buffer.Load(data_020ddb30->Get2DPath("/down_menu/bg/sis1901_buse_bg_ncg.bin"));
                cNcg file(buffer.mData);
                CopyMainBgChars(mBgChars, file, 8);
            }
            {
                buffer.Load(data_020ddb30->Get2DPath("/down_menu/bg/sis1903_buse_bg1_nsc.bin"));
                cNsc file(buffer.mData);
                CopyBgScreen(file, mBg3, mBgChars, mBgPalette, 3, false);
            }
        }
    }

    void cWeaponShop::Release() {
        if (mSelf != NULL) {
            this->FreeGraphics();
            mSelf = NULL;
        }
    }

    void cWeaponShop::FreeGraphics() {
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
        this->FreeFaces();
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

    void cWeaponShop::ChangeSubMenu(s32 id) {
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

    void cWeaponShop::SelectCharacter() {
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

    void cWeaponShop::UpdateDetails() {
        MenuManager *menu = MenuManager::GetInstance();
        menu->UpdateEquipEligibility((u8) mItems[mIndex].mType, mItems[mIndex].mId);
        if (MenuManager::GetInstance()->GetSubMenu()->mMenuId == 6) {
            MenuManager::GetInstance()->GetSubMenu()->mRedraw = true;
            ItemType type;
            u8 id = mItems[mIndex].mId;
            type  = mItems[mIndex].mType;
            MenuManager::GetInstance()->SetDetailItem(type, id, 0);
            this->GetDetails()->Refresh();
            this->CompareEquipment();
        } else if (MenuManager::GetInstance()->GetSubMenu()->mMenuId == 1) {
            MenuManager::GetInstance()->GetSubMenu()->mRedraw = true;
            this->PreviewEquipment();
        }
    }

    void cWeaponShop::PreviewEquipment() {
        u8 i;
        EquipmentSet set;
        Equipment item;
        MenuManager *menu     = MenuManager::GetInstance();
        s32 member            = menu->GetCharacterSlot();
        cCharacter *character = data_020ddb08->GetCharacter(member);
        for (i = 0; i < 8; ++i) {
            s32 id        = character->GetAppearance().mUnitId;
            set.mItems[i] = *Inventory::GetInstance()->GetEquippedData(id, i);
        }
        bool canEquip = false;
        if (menu->mItemId != 0xff) {
            u16 index = mIndex;
            u8 slot   = menu->GetCharacterSlot();
            canEquip  = Preview::CanEquip(slot, mItems[index].mType, mItems[index].mId);
        }
        item.Init(mItems[mIndex].mType, mItems[mIndex].mId);
        EquipSlot equip;
        if (canEquip && Preview::CanPreview(MenuManager::GetInstance()->GetCharacterSlot(), (ItemType) item.mType)) {
            equip = Preview::ChooseSlot(MenuManager::GetInstance()->GetCharacterSlot(), (ItemType) item.mType);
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

    void cWeaponShop::CompareEquipment() {
        u8 i;
        MenuManager *menu = MenuManager::GetInstance();
        if (menu->mItemId == 0xff) {
            for (u8 i = 0; i < 3; ++i) {
                menu->mPartyStatsUp[i]   = 0;
                menu->mPartyStatsDown[i] = 0;
                menu->mPartyEquipped[i]  = 0;
            }
            return;
        }
        Equipment item;
        item.Init(mItems[mIndex].mType, mItems[mIndex].mId);
        for (i = 0; i < 3; ++i) {
            bool up = false, down = false;
            EquipSlot equip = Preview::ChooseSlot(i, (ItemType) item.mType);
            if (menu->mItemId != 0xff && Preview::CanEquip(i, mItems[mIndex].mType, mItems[mIndex].mId)) {
                Preview::Compare(i, equip, item, &up, &down);
            }
            bool equipped            = Preview::IsEquipped(i, mItems[mIndex].mType, mItems[mIndex].mId);
            menu->mPartyStatsUp[i]   = up;
            menu->mPartyStatsDown[i] = down;
            menu->mPartyEquipped[i]  = equipped;
        }
    }

    void cWeaponShop::OpenDialog() {
        u16 index = mListPage * 6 + mRow;
        if (index >= mCount) {
            data_020ddbd8->PlaySound(2);
            MenuManager::GetInstance()->mNoticeTime = 1;
            return;
        }
        if (Inventory::GetInstance()->ItemCount() >= 100) {
            data_020ddbd8->PlaySound(2);
            MenuManager::GetInstance()->mNotice     = 49;
            MenuManager::GetInstance()->mNoticeTime = 120;
            return;
        }
        u32 money = Inventory::GetInstance()->mZeny;
        if (this->GetPrice(mIndex) > money) {
            data_020ddbd8->PlaySound(2);
            MenuManager::GetInstance()->mNotice     = 48;
            MenuManager::GetInstance()->mNoticeTime = 120;
            return;
        }
        data_020ddbd8->PlaySound(0);
        mConfirmed = false;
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

    u8 cWeaponShop::HandleDialog(MenuTouch *touch, u8 result) {
        if (mConfirmed) {
            if (touch->flags & 4) {
                this->Buy();
            }
            return result;
        }
        if (this->HitButton(touch, 8)) {
            if ((touch->flags & 1) && !(touch->flags & 2)) {
                MenuManager::GetInstance()->SetButtonState(8, 1, 1);
                MenuManager::GetInstance()->mPressedButton = 8;
                result                                     = 1;
            }
            if ((touch->flags & 4) && MenuManager::GetInstance()->mPressedButton == 8) {
                MenuManager::GetInstance()->ClearButtons();
                MenuManager::GetInstance()->SetButtonState(8, 1, 0);
                mConfirmed = true;
                data_020ddbd8->PlaySound(32);
            }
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
                this->CloseDialog();
                data_020ddbd8->PlaySound(1);
            }
        }
        return result;
    }

    void cWeaponShop::Buy() {
        s32 price = this->GetPrice(mIndex);
        Inventory::GetInstance()->SubtractMoney(price);
        Inventory *inventory = Inventory::GetInstance();
        inventory->AddEquipment(mItems[mIndex].mType, mItems[mIndex].mId, true);
        switch (data_020ddb30->mMapType) {
            case GameData::MAP_GEFFEN_WEAPON_SHOP:
                data_020ddb30->AddShopPoints(0, 1);
                break;
            case GameData::MAP_MOROCC_WEAPON_SHOP:
                data_020ddb30->AddShopPoints(1, price);
                break;
            case GameData::MAP_PRONTERA_WEAPON_SHOP:
                data_020ddb30->AddShopPoints(2, price);
                break;
            case GameData::MAP_JUNO_WEAPON_SHOP:
                data_020ddb30->AddShopPoints(3, 1);
                break;
            case GameData::MAP_LIGHTHALZEN_WEAPON_SHOP:
                data_020ddb30->AddShopPoints(4, price);
                break;
        }
        this->CloseDialog();
    }

    void cWeaponShop::DrawDialogText() {
        char text[12];
        MenuManager::GetInstance()->SetMenuMessage(210);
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
            x = 3;
        }
        MenuManager::GetInstance()->SetMenuMessage(338);
        this->DrawMessage(mText, 32, 0, &MenuManager::GetInstance()->mMenuMessage, false, 38 + x, 91, 0, 0);
        ItemType type        = mItems[mIndex].mType;
        u8 id                = mItems[mIndex].mId;
        Inventory *inventory = Inventory::GetInstance();
        mItemMessage.SetMessage(inventory->GetEquipmentNameId(type, id));
        this->DrawMessage(mText, 32, 1, &mItemMessage, false, 29, 42, 0, 0);
        if (!mConfirmed) {
            x = 0;
            if (data_020ddb30->mLanguage == 1) {
                x = 8;
            }
            MenuManager::GetInstance()->SetMenuMessage(134);
            s32 y = MenuManager::GetInstance()->GetButtonState(8) ? 151 : 150;
            this->DrawMessage(mText, 32, 0, &MenuManager::GetInstance()->mMenuMessage, false, 70 + x, y, 0, spacing);
            x = 0;
            if (data_020ddb30->mLanguage == 1) {
                x = 12;
            }
            MenuManager::GetInstance()->SetMenuMessage(135);
            y = MenuManager::GetInstance()->GetButtonState(9) ? 151 : 150;
            this->DrawMessage(mText, 32, 0, &MenuManager::GetInstance()->mMenuMessage, false, 150 + x, y, 0, 0);
            MenuManager::GetInstance()->SetMenuMessage(352);
            this->DrawMessage(mText, 32, 1, &MenuManager::GetInstance()->mMenuMessage, false, 33, 112, 0, 0);
        } else {
            MenuManager::GetInstance()->SetMenuMessage(354);
            this->DrawMessage(mText, 32, 1, &MenuManager::GetInstance()->mMenuMessage, false, 33, 112, 0, 0);
        }
        s32 price = this->GetPrice(mIndex);
        sprintf(text, "%10dz", price);
        this->DrawString(mText, 32, 1, text, 92, 75, 0, 10);
        u32 money = Inventory::GetInstance()->mZeny;
        if (!mConfirmed) {
            price = 0;
        }
        sprintf(text, "%10dz", money - price);
        this->DrawString(mText, 32, 1, text, 92, 91, 0, 10);
        MenuManager::GetInstance()->SetMenuMessage(195);
        this->DrawMessage(mText, 32, 0, &MenuManager::GetInstance()->mMenuMessage, false, 162, 2, 0, 0);
        sprintf(text, "%3d/100", 100 - Inventory::GetInstance()->ItemCount());
        this->DrawString(mText, 32, 0, text, 210, 3, 0, 0);
    }

    void cWeaponShop::DrawDialogButtons() {
        if (!mConfirmed) {
            {
                u8 sequence = MenuManager::GetInstance()->GetButtonState(8) ? 18 : 17;
                u8 palette  = mObjPalette.mFirstPalette;
                u16 tile    = mObjChars.mTileOffset;
                s32 y       = MenuManager::GetInstance()->GetButtonState(8) ? 145 : 144;
                MenuManager::GetInstance()->GetMainOam()->DrawCell(&mCells, &mAnimations, 64, y, tile, palette, 2, sequence,
                                                                   0);
            }
            {
                u8 palette;
                u8 sequence = MenuManager::GetInstance()->GetButtonState(9) ? 18 : 17;
                palette     = mObjPalette.mFirstPalette;
                u16 tile    = mObjChars.mTileOffset;
                s32 y       = MenuManager::GetInstance()->GetButtonState(9) ? 145 : 144;
                MenuManager::GetInstance()->GetMainOam()->DrawCell(&mCells, &mAnimations, 144, y, tile, palette, 2, sequence,
                                                                   0);
            }
        } else {
            DrawMainAnimation(mIcon, 228, 160, mObjChars, mObjPalette, 2);
        }
        ItemType type;
        u8 id                = mItems[mIndex].mId;
        type                 = mItems[mIndex].mType;
        Inventory *inventory = Inventory::GetInstance();
        u32 slots            = inventory->GetCardSlotCount(type, id);
        if (slots) {
            u16 sequence = (data_020c4cc0 - 1)[slots][0];
            DrawMainCell(&mCells, &mAnimations, 216, 40, mObjChars, mObjPalette, 2, sequence, 0);
        }
    }

    void cWeaponShop::CloseDialog() {
        if (!mCharacterSlot) {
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

    void cWeaponShop::ClearText() {
        MI_CpuClearFast(mText, sizeof(mText));
    }

    bool cWeaponShop::HitButton(MenuTouch *touch, u8 index) {
        return HitMenuButton(sButtons, touch, index);
    }

    bool cWeaponShop::CancelButton(MenuTouch *touch, u8 index) {
        return CancelMenuButton(*this, sButtons, touch, index);
    }

    void cWeaponShop::SetPaletteFrame(u8 frame) {
        if (mCurrentPalette != frame) {
            mCurrentPalette = frame;
            MI_CpuCopy8((u8 *) mPalette.mData->pRawData + mCurrentPalette * 32, mPaletteAddress, 18);
        }
    }

    void cWeaponShop::InitPage() {
        MenuManager::GetInstance()->mDetailCategory = 4;
        mListPage                                   = 0;
        this->ResetPage();
    }

    void cWeaponShop::ResetPage() {
        mRow  = 0;
        mRows = mListPage < mPageCount ? 6 : mCount % mPageCount;
    }

    void cWeaponShop::UpdateSelection() {
        MenuManager *menu = MenuManager::GetInstance();
        s32 index         = mListPage * 6 + mRow;
        if (index < mCount) {
            mIndex            = index;
            menu->mItemId     = 0;
            menu->mNoticeTime = 1;
        } else {
            menu->mItemId     = 0xFF;
            s32 timer         = mUnk_424 ? 1 : 0;
            menu->mNoticeTime = timer;
        }
        this->UpdateDetails();
    }

    s32 cWeaponShop::GetPrice(u16 index) {
        s32 price = 0;
        if (index < mCount) {
            ItemType type;
            u8 id                 = mItems[index].mId;
            type                  = mItems[index].mType;
            Inventory *inventory  = Inventory::GetInstance();
            price                 = inventory->GetPrice(type, id);
            cCharacter *character = data_020ddb08->GetCharacter(0);
            if (character) {
                s32 level = character->mAbilities.GetSkillLevel(109);
                if (level != 0xFF) {
                    s32 discount = cSkillDatabase::GetInstance()->GetSkill(109)->GetLevel(level - 1)->mValue;
                    price        = price * (100 - discount) / 100;
                }
            }
        }
        return price;
    }

    void cWeaponShop::LoadItems() {
        LuaScript lua;

        lua.Open();
        lua_settop(lua.mState, 0);
        s32 town;
        s32 stock;
        switch (data_020ddb30->mMapType) {
            case GameData::MAP_GEFFEN_WEAPON_SHOP:
                town = 0;
                break;
            case GameData::MAP_MOROCC_WEAPON_SHOP:
                town = 1;
                break;
            case GameData::MAP_PRONTERA_WEAPON_SHOP:
                town = 2;
                break;
            case GameData::MAP_JUNO_WEAPON_SHOP:
                town = 3;
                break;
            case GameData::MAP_LIGHTHALZEN_WEAPON_SHOP:
                town = 4;
                break;
            default:
                town = 0;
                break;
        }
        s8 shop            = MenuManager::GetInstance()->mShopTown;
        s32 level          = data_020ddb30->GetShopGoodwill(shop);
        StockLevels levels = sStockLevels;
        char path[64];
        if (data_020ddb30->mProgress < levels.progress[town][0]) {
            stock = 1;
        } else if (data_020ddb30->mProgress < levels.progress[town][1]) {
            stock = 2;
        } else {
            stock = 3;
        }
        sprintf(path, "/script/shop/shop%02d%d%d.lbn", town, level, stock);
        lua.RunFile(path);
        u16 count = lua.GetIntField("%s%s", "ShopTable", "Num");
        for (u16 i = 0; i < count; ++i) {
            mItems[i].mType = (ItemType) lua.GetIntField("%s%d%s", "ShopTable", i + 1, "ItemType");
            mItems[i].mId   = lua.GetIntField("%s%d%s", "ShopTable", i + 1, "ItemID");
        }
        mItems[count].mType = (ItemType) 0xFF;
        mItems[count].mId   = 0;
        lua.Close();
    }

    void cWeaponShop::LoadFaces() {
        for (s32 i = 0; i < 3; ++i) {
            char path[512]        = {0};
            cCharacter *character = data_020ddb08->GetCharacter(i);
            if (!character) {
                mFaces[i].mLoaded = false;
                continue;
            }
            CharacterAppearance appearance = character->GetAppearance();
            u8 gender                      = appearance.mHead / 23;
            u8 face                        = appearance.mHead % 23;
            u8 palette                     = appearance.mPalette % 8;
            u16 file                       = face + (0x1600 + gender * 128);
            FS_ChangeDir(data_020ddb30->Get2DPath("/up_menu/face"));
            sprintf(path, "sis%4x_%d_%c.NCGR", file, face + 1, gender == 0 ? 'm' : 'f');
            MenuCharacters chars;
            chars.Load(path);
            sprintf(path, "%s", data_020c4d54[palette]);
            MenuPalette colors;
            colors.Load(path);
            LoadObjChars(MenuManager::GetInstance()->GetMainObj(), &mFaces[i].mChars, &chars);
            LoadObjPalette(MenuManager::GetInstance()->GetMainObjPalette(), &mFaces[i].mPalette, &colors);
            sprintf(path, "sis%4x_%d_%c.NCER", file, face + 1, gender == 0 ? 'm' : 'f');
            mFaces[i].mCells.Load(path);
            sprintf(path, "sis%4x_%d_%c.NANR", file, face + 1, gender == 0 ? 'm' : 'f');
            mFaces[i].mAnimations.Load(path);
            mFaces[i].mLoaded = true;
        }
    }

    void cWeaponShop::FreeFaces() {
        for (s32 i = 0; i < 3; ++i) {
            if (mFaces[i].mLoaded) {
                MenuManager::GetInstance()->GetMainObj()->FreeChars(&mFaces[i].mChars);
                MenuManager::GetInstance()->GetMainObjPalette()->FreePalette(&mFaces[i].mPalette);
                mFaces[i].mCells.Free();
                mFaces[i].mAnimations.Free();
                mFaces[i].mLoaded = false;
            }
        }
    }

} // namespace WeaponShop
