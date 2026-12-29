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

#include <stdio.h>

namespace ItemShop {

    static const MenuRect sButtons[] = {
        {224, 176, 255, 192}, {96, 152, 159, 169},  {176, 24, 207, 39}, {228, 24, 255, 43},   {0, 24, 27, 43},
        {64, 144, 112, 168},  {144, 144, 192, 168}, {192, 72, 224, 86}, {192, 104, 224, 120}, {8, 48, 247, 63},
        {8, 64, 247, 79},     {8, 80, 247, 95},     {8, 96, 247, 111},  {8, 112, 247, 127},   {8, 128, 247, 143},
    };

    class cItemShop : public cFieldMenuMode {
    public:
        struct Item {
            /* 00 */ ItemType mType;
            /* 04 */ u8 mId;
        /* 08 */
        };

        /* 0020 */ cItemShop *mSelf;
        /* 0024 */ bool mBackgroundLoaded;
        /* 0025 */ bool mDialog;
        /* 0026 */ bool mConfirmed;
        /* 0027 */ u8 mUnk_27;
        /* 0028 */ Item mItems[126];
        /* 0418 */ u8 mCount;
        /* 041A */ u16 mIndex;
        /* 041C */ u8 mListPage;
        /* 041D */ u8 mPageCount;
        /* 041E */ u8 mRow;
        /* 041F */ u8 mRows;
        /* 0420 */ u8 mUnk_420;
        /* 0421 */ s8 mQuantity;
        /* 0422 */ u16 mRepeatTimer;
        /* 0424 */ bool mRepeated;
        /* 0425 */ u8 mPaletteFrame;
        /* 0426 */ u16 mFrameTimer;
        /* 0428 */ cMessage mItemMessage;
        /* 0450 */ cBuffer mItemBuffer;
        /* 045C */ cNtrPltRamBlk mTextPalette;
        /* 047C */ cNtrBgChrVrmBlk mTextChars;
        /* 04A0 */ u8 mText[32 * 24 * 32];
        /* 64A0 */ cNtrObjChrVrmBlk mObjChars;
        /* 64C4 */ cNtrPltRamBlk mObjPalette;
        /* 64E4 */ MenuCells mCells;
        /* 64FC */ MenuAnimations mAnimations;
        /* 6514 */ cG2DCellAnim mIcon;
        /* 6580 */ cG2DCellAnim mNext;
        /* 65EC */ cG2DCellAnim mPrevious;
        /* 6658 */ cG2DCellAnim mUp;
        /* 66C4 */ cG2DCellAnim mDown;
        /* 6730 */ cNtrBgScrVrmBlk mBg1;
        /* 675C */ cNtrBgScrVrmBlk mBg2;
        /* 6788 */ cNtrBgScrVrmBlk mBg3;
        /* 67B4 */ cNtrBgChrVrmBlk mBgChars;
        /* 67D8 */ cNtrBgChrVrmBlk mBg2Chars;
        /* 67FC */ cNtrPltRamBlk mBgPalette;
        /* 681C */ MenuPalette mPalette;
        /* 6834 */ u16 *mPaletteAddress;
        /* 6838 */ u8 mCurrentPalette;
    /* 683C */

        cItemShop();
        virtual ~cItemShop();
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

        cFieldDetails *GetDetails() {
            return static_cast<cFieldDetails *>(MenuManager::GetInstance()->GetSubMenu());
        }
    };

    cItemShop::cItemShop() :
        mItemMessage(40 * data_020ddb30->GetTextCapacityMultiplier()),
        mItemBuffer(0) {
        mSelf                                = this;
        mMenuId                              = 40;
        mNextMenuId                          = 40;
        mState                               = 0;
        MenuManager::GetInstance()->mUnk_EB0 = 0;
        mFrameTimer                          = 0;
        mPaletteFrame                        = 0;
        mListPage                            = 0;
        mPageCount                           = 5;
        mRow                                 = 0xFF;
        mRows                                = 0;
        mUnk_420                             = 0;
        mBackgroundLoaded                    = false;
        mDialog                              = false;
        mUnk_27                              = 1;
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
        MenuManager::GetInstance()->SetDetailItem(type, id, 0);
        MenuManager::GetInstance()->mItemId         = 0;
        MenuManager::GetInstance()->mUnk_EA0        = 0;
        MenuManager::GetInstance()->mUnk_EBA        = false;
        MenuManager::GetInstance()->mShowCharacters = true;
        MenuManager::GetInstance()->mUnk_EAC        = 0;
    }

    cItemShop::~cItemShop() {
        this->vfunc_1C();
    }

    void cItemShop::vfunc_08() {
        if (mState != 0) {
            return;
        }
        this->InitGraphics();
        this->vfunc_0C();
        this->vfunc_10();
        mState                              = 6;
        MenuManager::GetInstance()->mItemId = 0;
        this->InitPage();
        MenuManager *menu = MenuManager::GetInstance();
        menu->mUnk_EBD[0] = 1;
        menu->mUnk_EBD[1] = 1;
        menu->mUnk_EBD[2] = 1;
        for (u8 i = 0; i < 3; ++i) {
            MenuManager::GetInstance()->mUnk_EC0[i] = 0;
            MenuManager::GetInstance()->mUnk_EC3[i] = 0;
            MenuManager::GetInstance()->mUnk_EC6[i] = 0;
        }
    }

    void cItemShop::InitGraphics() {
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

    void cItemShop::vfunc_0C() {
        MenuManager::GetInstance()->GetMainBg()->AllocateScreen(&mBg1, 1, 0, 24, 0, 0, 0, 0);
        MenuManager::GetInstance()->GetMainBg()->AllocateScreen(&mBg2, 2, 0, 24, 0, 0, 5, 1);
        MenuManager::GetInstance()->GetMainBg()->AllocateScreen(&mBg3, 3, 0, 24, 0, 0, 4, 2);
        MI_CpuClearFast(mText, sizeof(mText));
        mRedraw = true;
    }

    void cItemShop::vfunc_10() {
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
        mUp.Init(mCells.mData, mAnimations.mData, NULL);
        mUp.SetSequence(95, true);
        mDown.Init(mCells.mData, mAnimations.mData, NULL);
        mDown.SetSequence(97, true);
        mIcon.Init(mCells.mData, mAnimations.mData, NULL);
        mIcon.SetSequence(52, true);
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
            buffer.Load(data_020ddb30->Get2DPath("/down_menu/bg/sis1901_buse_bg1_nsc.bin"));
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
            mItemBuffer.func_02040528(data_020ddb30->GetLocalizedPath("msg_consumption.msg", 0));
            mItemMessage.SetData(mItemBuffer.mData);
            mItemMessage.SetMessage(0);
            mItemMessage.mLineSpacing = 4;
        }
    }

    void cItemShop::LoadPalette(cNtrPltRamBlk *block, const char *path) {
        LoadMainPalette(block, path);
    }

    s32 cItemShop::vfunc_2C(fx32 step) {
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
                return 60;
            case 5:
                mNext.Tick(FX32_ONE);
                mPrevious.Tick(FX32_ONE);
                if (MenuManager::GetInstance()->mUnk_EAC > 0 && MenuManager::GetInstance()->TickMessage()) {
                    MenuManager::GetInstance()->mUnk_EB0 = 0;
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
                mBackgroundLoaded = false;
                mDialog ^= 1;
                if (mDialog) {
                    mConfirmed = false;
                }
                s32 next          = MenuManager::GetInstance()->GetSubMenu()->mNextMenuId;
                MenuManager *menu = MenuManager::GetInstance();
                menu->LoadMenu(true, next);
                MenuManager::GetInstance()->GetSubMenu()->mState = 0;
                ItemType type;
                u8 id = mItems[mIndex].mId;
                type  = mItems[mIndex].mType;
                MenuManager::GetInstance()->SetDetailItem(type, id, 0);
                MenuManager::GetInstance()->GetSubMenu()->vfunc_08();
                MenuManager::GetInstance()->GetSubMenu()->mState = 5;
                FadeManager::GetInstance()->FadeIn(true, true, 2);
                this->UpdateDetails();
                mState                               = 5;
                MenuManager::GetInstance()->mUnk_E9C = 5;
                break;
            }
        }
        return 40;
    }

    u8 cItemShop::vfunc_5C(MenuTouch *touch, u8 result) {
        if (mDialog) {
            return this->HandleDialog(touch, result);
        }
        if (this->vfunc_60(touch, 0)) {
            if ((touch->flags & 1) && !(touch->flags & 2)) {
                MenuManager::GetInstance()->SetButtonState(0, 1, 1);
                MenuManager::GetInstance()->mPressedButton = 0;
                result                                     = 1;
            }
            if ((touch->flags & 4) && MenuManager::GetInstance()->mPressedButton == 0) {
                MenuManager::GetInstance()->SetButtonState(0, 1, 0);
                ReturnToFieldMenu();
                data_020ddbd8->PlaySound(1);
            }
        }
        if (this->vfunc_60(touch, 1)) {
            if ((touch->flags & 1) && !(touch->flags & 2)) {
                MenuManager::GetInstance()->SetButtonState(1, 1, 1);
                MenuManager::GetInstance()->mPressedButton = 1;
                result                                     = 1;
            }
            if ((touch->flags & 4) && MenuManager::GetInstance()->mPressedButton == 1) {
                MenuManager::GetInstance()->ClearButtons();
                MenuManager::GetInstance()->SetButtonState(1, 1, 0);
                this->OpenDialog();
            }
        }
        if (mPageCount > 1) {
            if (this->vfunc_60(touch, 3)) {
                if ((touch->flags & 1) && !(touch->flags & 2)) {
                    MenuManager::GetInstance()->SetButtonState(3, 1, 1);
                    MenuManager::GetInstance()->mPressedButton = 3;
                    result                                     = 1;
                }
                if ((touch->flags & 4) && MenuManager::GetInstance()->mPressedButton == 3) {
                    MenuManager::GetInstance()->ClearButtons();
                    MenuManager::GetInstance()->SetButtonState(3, 1, 0);
                    mListPage = (mListPage + 1) % mPageCount;
                    this->ResetPage();
                    this->UpdateSelection();
                    data_020ddbd8->PlaySound(0);
                }
            }
            if (this->vfunc_60(touch, 4)) {
                if ((touch->flags & 1) && !(touch->flags & 2)) {
                    MenuManager::GetInstance()->SetButtonState(4, 1, 1);
                    MenuManager::GetInstance()->mPressedButton = 4;
                    result                                     = 1;
                }
                if ((touch->flags & 4) && MenuManager::GetInstance()->mPressedButton == 4) {
                    MenuManager::GetInstance()->ClearButtons();
                    MenuManager::GetInstance()->SetButtonState(4, 1, 0);
                    mListPage = (mListPage + mPageCount - 1) % mPageCount;
                    this->ResetPage();
                    this->UpdateSelection();
                    data_020ddbd8->PlaySound(0);
                }
            }
        }
        for (s32 i = 0; i < 6; ++i) {
            if (this->vfunc_60(touch, i + 9)) {
                if ((touch->flags & 1) && !(touch->flags & 2)) {
                    MenuManager::GetInstance()->mPressedButton = i + 9;
                    result                                     = 1;
                }
                if ((touch->flags & 4) && MenuManager::GetInstance()->mPressedButton == i + 9) {
                    MenuManager::GetInstance()->ClearButtons();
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
        return result;
    }

    s32 cItemShop::vfunc_30() {
        switch (mState) {
            case 10:
                break;
            case 8:
                return 1;
            case 4:
            case 5:
            case 6:
                this->ClearText();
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

    void cItemShop::DrawText() {
        MenuManager::GetInstance()->SetMenuMessage(211);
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
        this->DrawMessage(mText, 32, 0, &MenuManager::GetInstance()->mMenuMessage, false, 110 + x, y, 0, spacing);
        s32 color, id;
        switch (MenuManager::GetInstance()->mUnk_EB0) {
            case 48:
                color = 12;
                id    = 356;
                break;
            case 49:
                color = 12;
                id    = 357;
                break;
            case 1:
                color = 12;
                id    = 238;
                break;
            case 3:
                color = 12;
                id    = 240;
                break;
            default:
                id    = 341;
                color = 0;
                break;
        }
        MenuManager::GetInstance()->SetMenuMessage(id);
        this->DrawMessage(mText, 32, color, &MenuManager::GetInstance()->mMenuMessage, false, 10, 178, 0, 0);
        this->DrawInventory();
        this->DrawItems();
    }

    void cItemShop::DrawInventory() {
        char text[12];
        sprintf(text, "%3d/100", 100 - Inventory::GetInstance()->ItemCount());
        this->DrawString(mText, 32, 0, text, 210, 3, 0, 0);
        sprintf(text, "%10dz", Inventory::GetInstance()->mZeny);
        this->DrawString(mText, 32, 1, text, 95, 31, 0, 8);
    }

    void cItemShop::DrawItems() {
        char text[64];
        sprintf(text, "%2d/%2d", mListPage + 1, mPageCount);
        this->DrawString(mText, 32, 1, text, 197, 27, 0, 0);
        for (s32 i = mListPage * 6; i < mListPage * 6 + mRows; ++i) {
            if (i >= mCount) {
                break;
            }
            u8 id         = mItems[i].mId;
            ItemType type = mItems[i].mType;
            mItemMessage.SetMessage(id);
            this->DrawMessage(mText, 32, 0, &mItemMessage, false, 29, 51 + i % 6 * 16, 0, 0);
            s32 count = Inventory::GetInstance()->GetQuantity(type, id, 1);
            s32 limit = Inventory::GetInstance()->mStackLimit;
            sprintf(text, "%2d", count);
            MenuManager *menu = MenuManager::GetInstance();
            s32 color         = menu->GetQuantityColor(count, (s16) limit);
            this->DrawString(mText, 32, color, text, 191, 51 + i % 6 * 16, 0, 0);
            sprintf(text, "%5dz", this->GetPrice(i));
            this->DrawString(mText, 32, 0, text, 207, 53 + i % 6 * 16, 1, 0);
        }
    }

    void cItemShop::DrawButtons() {
        {
            u8 sequence = MenuManager::GetInstance()->GetButtonState(1) ? 92 : 91;
            u8 palette  = mObjPalette.mFirstPalette;
            u16 tile    = mObjChars.mTileOffset;
            s32 y       = MenuManager::GetInstance()->GetButtonState(1) ? 153 : 152;
            MenuManager::GetInstance()->GetMainOam()->DrawCell(&mCells, &mAnimations, 96, y, tile, palette, 2, sequence, 0);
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
        u8 y = mRow * 16 + 48;
        DrawMainCell(&mCells, &mAnimations, 24, y, mObjChars, mObjPalette, 0x402, 4, 0);
    }

    void cItemShop::vfunc_20(s32 arg) {
        if (mState != 5 && mState != 6 && mState != 10) {
            return;
        }
        MI_CpuCopyFast(MenuManager::GetInstance()->GetMainOam()->mObjects, (void *) HW_OAM, HW_OAM_SIZE);
        MenuManager::GetInstance()->GetMainOam()->Clear();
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
                    buffer.Load(data_020ddb30->Get2DPath("/down_menu/bg/sis1900_shop_bg1_nsc.bin"));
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
                buffer.Load(data_020ddb30->Get2DPath("/down_menu/bg/sis1901_buse_bg1_nsc.bin"));
                cNsc file(buffer.mData);
                CopyBgScreen(file, mBg3, mBgChars, mBgPalette, 3, false);
            }
        }
    }

    void cItemShop::vfunc_1C() {
        if (mSelf != NULL) {
            this->vfunc_18();
            mSelf = NULL;
        }
    }

    void cItemShop::vfunc_18() {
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

    void cItemShop::OpenDialog() {
        u16 index = mListPage * 6 + mRow;
        if (index >= mCount) {
            data_020ddbd8->PlaySound(2);
            MenuManager::GetInstance()->mUnk_EAC = 1;
            return;
        }
        ItemType type;
        u8 id                = mItems[mIndex].mId;
        type                 = mItems[mIndex].mType;
        Inventory *inventory = Inventory::GetInstance();
        u16 count            = inventory->GetQuantity(type, id, 1);
        if ((u16) Inventory::GetInstance()->mStackLimit <= count || (Inventory::GetInstance()->IsFull(1) && count == 0)) {
            data_020ddbd8->PlaySound(2);
            MenuManager::GetInstance()->mUnk_EB0 = 49;
            MenuManager::GetInstance()->mUnk_EAC = 120;
            return;
        }
        u32 money = Inventory::GetInstance()->mZeny;
        if (this->GetPrice(mIndex) > money) {
            data_020ddbd8->PlaySound(2);
            MenuManager::GetInstance()->mUnk_EB0 = 48;
            MenuManager::GetInstance()->mUnk_EAC = 120;
            return;
        }
        data_020ddbd8->PlaySound(0);
        mConfirmed   = false;
        mQuantity    = 1;
        mRepeatTimer = 0;
        MenuManager::GetInstance()->GetSubMenu()->vfunc_48();
        MenuManager::GetInstance()->GetMainMenu()->mState = 10;
        MenuManager::GetInstance()->mUnk_E9C              = 10;
        MenuManager::GetInstance()->mUnk_EBA              = true;
        FadeManager::GetInstance()->FadeOut(true, true, false, 2);
    }

    u8 cItemShop::HandleDialog(MenuTouch *touch, u8 result) {
        if (mConfirmed) {
            if (touch->flags & 4) {
                this->Buy();
            }
            return result;
        }
        if (this->vfunc_60(touch, 5)) {
            if ((touch->flags & 1) && !(touch->flags & 2)) {
                MenuManager::GetInstance()->SetButtonState(5, 1, 1);
                MenuManager::GetInstance()->mPressedButton = 5;
                result                                     = 1;
            }
            if ((touch->flags & 4) && MenuManager::GetInstance()->mPressedButton == 5) {
                MenuManager::GetInstance()->ClearButtons();
                MenuManager::GetInstance()->SetButtonState(5, 1, 0);
                mBackgroundLoaded = false;
                mConfirmed        = true;
                data_020ddbd8->PlaySound(32);
            }
        }
        if (this->vfunc_60(touch, 6)) {
            if ((touch->flags & 1) && !(touch->flags & 2)) {
                MenuManager::GetInstance()->SetButtonState(6, 1, 1);
                MenuManager::GetInstance()->mPressedButton = 6;
                result                                     = 1;
            }
            if ((touch->flags & 4) && MenuManager::GetInstance()->mPressedButton == 6) {
                MenuManager::GetInstance()->ClearButtons();
                MenuManager::GetInstance()->SetButtonState(6, 1, 0);
                this->CloseDialog();
                data_020ddbd8->PlaySound(1);
            }
        }
        ItemType type;
        u8 id                = mItems[mIndex].mId;
        type                 = mItems[mIndex].mType;
        Inventory *inventory = Inventory::GetInstance();
        s32 count            = inventory->GetQuantity(type, id, 1);
        s32 remaining        = (s16) ((u16) Inventory::GetInstance()->mStackLimit - (u16) count);
        s32 price            = this->GetPrice(mIndex);
        u32 affordable       = Inventory::GetInstance()->mZeny / price;
        s16 limit            = affordable > remaining ? remaining : affordable;
        if (this->vfunc_60(touch, 7)) {
            if ((touch->flags & 1) && !(touch->flags & 2)) {
                MenuManager::GetInstance()->SetButtonState(7, 1, 1);
                MenuManager::GetInstance()->mPressedButton = 7;
                mRepeatTimer                               = 30;
                mRepeated                                  = false;
                result                                     = 1;
            }
            if (MenuManager::GetInstance()->mPressedButton == 7) {
                if ((touch->flags & 1) && !mRepeatTimer && limit > 1) {
                    mRepeatTimer = 6;
                    mRepeated    = true;
                    mQuantity    = mQuantity < limit ? mQuantity + 1 : 1;
                    data_020ddbd8->PlaySound(0);
                } else if (touch->flags & 4) {
                    MenuManager::GetInstance()->ClearButtons();
                    MenuManager::GetInstance()->SetButtonState(7, 1, 0);
                    if (!mRepeated) {
                        mQuantity = mQuantity < limit ? mQuantity + 1 : 1;
                        data_020ddbd8->PlaySound(0);
                    }
                }
            }
        }
        if (this->vfunc_60(touch, 8)) {
            if ((touch->flags & 1) && !(touch->flags & 2)) {
                MenuManager::GetInstance()->SetButtonState(8, 1, 1);
                MenuManager::GetInstance()->mPressedButton = 8;
                mRepeatTimer                               = 30;
                mRepeated                                  = false;
                result                                     = 1;
            }
            if (MenuManager::GetInstance()->mPressedButton == 8) {
                if ((touch->flags & 1) && !mRepeatTimer && limit > 1) {
                    mRepeatTimer = 6;
                    mRepeated    = true;
                    mQuantity    = mQuantity > 1 ? mQuantity - 1 : limit;
                    data_020ddbd8->PlaySound(0);
                }
                if (touch->flags & 4) {
                    MenuManager::GetInstance()->ClearButtons();
                    MenuManager::GetInstance()->SetButtonState(8, 1, 0);
                    if (!mRepeated) {
                        mQuantity = mQuantity > 1 ? mQuantity - 1 : limit;
                        data_020ddbd8->PlaySound(0);
                    }
                }
            }
        }
        return result;
    }

    void cItemShop::Buy() {
        s32 price = this->GetPrice(mIndex);
        s32 total = price * mQuantity;
        Inventory::GetInstance()->SubtractMoney(total);
        Inventory *inventory = Inventory::GetInstance();
        inventory->AddItem(mItems[mIndex].mType, mItems[mIndex].mId, mQuantity, true, 1);
        switch (data_020ddb30->mMapType) {
            case 37:
                data_020ddb30->AddShopSpending(0, total);
                break;
            case 83:
                data_020ddb30->AddShopSpending(1, total);
                break;
            case 44:
                data_020ddb30->AddShopSpending(2, total);
                break;
            case 48:
                data_020ddb30->AddShopSpending(3, total);
                break;
            case 52:
                data_020ddb30->AddShopSpending(4, total);
                break;
        }
        this->CloseDialog();
    }

    void cItemShop::DrawDialogText() {
        char text[12];
        MenuManager::GetInstance()->SetMenuMessage(211);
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
        ItemType type = mItems[mIndex].mType;
        u8 id         = mItems[mIndex].mId;
        mItemMessage.SetMessage(id);
        this->DrawMessage(mText, 32, 1, &mItemMessage, false, 29, 42, 0, 0);
        if (!mConfirmed) {
            MenuManager::GetInstance()->SetMenuMessage(136);
            s32 y = MenuManager::GetInstance()->GetButtonState(5) ? 151 : 150;
            this->DrawMessage(mText, 32, 0, &MenuManager::GetInstance()->mMenuMessage, false, 70, y, 0, spacing);
            MenuManager::GetInstance()->SetMenuMessage(137);
            y = MenuManager::GetInstance()->GetButtonState(6) ? 151 : 150;
            this->DrawMessage(mText, 32, 0, &MenuManager::GetInstance()->mMenuMessage, false, 150, y, 0, 0);
            MenuManager::GetInstance()->SetMenuMessage(343);
            this->DrawMessage(mText, 32, 1, &MenuManager::GetInstance()->mMenuMessage, false, 33, 112, 0, 0);
            sprintf(text, "%2d", (u16) Inventory::GetInstance()->GetQuantity(type, id, 1));
            this->DrawString(mText, 32, 1, text, 215, 43, 0, 0);
            text[1] = 0;
            text[0] = '0' + mQuantity / 10;
            this->DrawString(mText, 32, 0, text, 197, 91, 0, 0);
            text[0] = '0' + mQuantity % 10;
            this->DrawString(mText, 32, 0, text, 213, 91, 0, 0);
        } else {
            s32 message = type == ITEM_CONSUMPTION ? 346 : 347;
            MenuManager::GetInstance()->SetMenuMessage(message);
            this->DrawMessage(mText, 32, 1, &MenuManager::GetInstance()->mMenuMessage, false, 33, 112, 0, 0);
            u16 current = Inventory::GetInstance()->GetQuantity(type, id, 1);
            sprintf(text, "%2d", current + mQuantity);
            this->DrawString(mText, 32, 1, text, 215, 43, 0, 0);
        }
        s32 total = mQuantity * this->GetPrice(mIndex);
        sprintf(text, "%10dz", total);
        this->DrawString(mText, 32, 1, text, 92, 75, 0, 8);
        u32 money = Inventory::GetInstance()->mZeny;
        if (!mConfirmed) {
            total = 0;
        }
        sprintf(text, "%10dz", money - total);
        this->DrawString(mText, 32, 1, text, 92, 91, 0, 8);
        MenuManager::GetInstance()->SetMenuMessage(195);
        this->DrawMessage(mText, 32, 0, &MenuManager::GetInstance()->mMenuMessage, false, 162, 2, 0, 0);
        sprintf(text, "%3d/100", 100 - Inventory::GetInstance()->ItemCount());
        this->DrawString(mText, 32, 0, text, 210, 3, 0, 0);
    }

    void cItemShop::DrawDialogButtons() {
        if (!mConfirmed) {
            {
                u8 sequence = MenuManager::GetInstance()->GetButtonState(5) ? 18 : 17;
                u8 palette  = mObjPalette.mFirstPalette;
                u16 tile    = mObjChars.mTileOffset;
                s32 y       = MenuManager::GetInstance()->GetButtonState(5) ? 145 : 144;
                MenuManager::GetInstance()->GetMainOam()->DrawCell(&mCells, &mAnimations, 64, y, tile, palette, 2, sequence,
                                                                   0);
            }
            {
                u8 palette;
                u8 sequence = MenuManager::GetInstance()->GetButtonState(6) ? 18 : 17;
                palette     = mObjPalette.mFirstPalette;
                u16 tile    = mObjChars.mTileOffset;
                s32 y       = MenuManager::GetInstance()->GetButtonState(6) ? 145 : 144;
                MenuManager::GetInstance()->GetMainOam()->DrawCell(&mCells, &mAnimations, 144, y, tile, palette, 2, sequence,
                                                                   0);
            }
            if (MenuManager::GetInstance()->GetButtonState(7)) {
                DrawMainCell(&mCells, &mAnimations, 191, 72, mObjChars, mObjPalette, 2, 96, 0);
            } else {
                DrawMainAnimation(mUp, 191, 72, mObjChars, mObjPalette, 2);
            }
            if (MenuManager::GetInstance()->GetButtonState(8)) {
                DrawMainCell(&mCells, &mAnimations, 191, 104, mObjChars, mObjPalette, 2, 98, 0);
            } else {
                DrawMainAnimation(mDown, 191, 104, mObjChars, mObjPalette, 2);
            }
        } else {
            DrawMainAnimation(mIcon, 228, 160, mObjChars, mObjPalette, 2);
        }
    }

    void cItemShop::CloseDialog() {
        MenuManager::GetInstance()->GetSubMenu()->mNextMenuId = 6;
        MenuManager::GetInstance()->GetSubMenu()->vfunc_48();
        MenuManager::GetInstance()->GetMainMenu()->mState = 10;
        MenuManager::GetInstance()->mUnk_E9C              = 10;
        MenuManager::GetInstance()->mUnk_EBA              = false;
        FadeManager::GetInstance()->FadeOut(true, true, false, 2);
    }

    void cItemShop::ClearText() {
        MI_CpuClearFast(mText, sizeof(mText));
    }

    bool cItemShop::vfunc_60(MenuTouch *touch, u8 index) {
        return HitMenuButton(sButtons, touch, index);
    }

    bool cItemShop::vfunc_64(MenuTouch *touch, u8 index) {
        return CancelMenuButton(*this, sButtons, touch, index);
    }

    void cItemShop::SetPaletteFrame(u8 frame) {
        if (mCurrentPalette != frame) {
            mCurrentPalette = frame;
            MI_CpuCopy8((u8 *) mPalette.mData->pRawData + mCurrentPalette * 32, mPaletteAddress, 18);
        }
    }

    void cItemShop::vfunc_58() {
        if (MenuManager::GetInstance()->mUnk_1013) {
            MenuManager::GetInstance()->mPressedButton = 0xFF;
            MenuManager::GetInstance()->SetButtonState(1, 1, 0);
            MenuManager::GetInstance()->SetButtonState(2, 1, 0);
            MenuManager::GetInstance()->SetButtonState(3, 1, 0);
            MenuManager::GetInstance()->SetButtonState(4, 1, 0);
            MenuManager::GetInstance()->SetButtonState(5, 1, 0);
            MenuManager::GetInstance()->SetButtonState(6, 1, 0);
            MenuManager::GetInstance()->SetButtonState(0, 1, 0);
            MenuManager::GetInstance()->SetButtonState(15, 1, 0);
            MenuManager::GetInstance()->SetButtonState(7, 1, 0);
            MenuManager::GetInstance()->SetButtonState(8, 1, 0);
        }
    }

    void cItemShop::InitPage() {
        MenuManager::GetInstance()->mUnk_EA0 = 4;
        mListPage                            = 0;
        this->ResetPage();
    }

    void cItemShop::UpdateDetails() {
        MenuManager::GetInstance()->GetSubMenu()->mRedraw = true;
        ItemType type;
        u8 id = mItems[mIndex].mId;
        type  = mItems[mIndex].mType;
        MenuManager::GetInstance()->SetDetailItem(type, id, 0);
        this->GetDetails()->Refresh();
    }

    void cItemShop::ResetPage() {
        mRow  = 0;
        mRows = mListPage < mPageCount ? 6 : mCount % mPageCount;
    }

    void cItemShop::UpdateSelection() {
        s32 index = mListPage * 6 + mRow;
        if (index < mCount) {
            mIndex                               = index;
            MenuManager::GetInstance()->mItemId  = 0;
            MenuManager::GetInstance()->mUnk_EAC = 1;
        } else {
            MenuManager::GetInstance()->mItemId  = 0xFF;
            s32 timer                            = mUnk_420 ? 1 : 0;
            MenuManager::GetInstance()->mUnk_EAC = timer;
        }
        this->UpdateDetails();
    }

    s32 cItemShop::GetPrice(u16 index) {
        s32 price = 0;
        if (index < mCount) {
            Inventory *inventory  = Inventory::GetInstance();
            price                 = inventory->GetPrice(mItems[index].mType, mItems[index].mId);
            cCharacter *character = data_020ddb08->GetCharacter(0);
            if (character) {
                s32 level = character->mAbilities.GetSkillLevel(109);
                if (level != 0xFF) {
                    s32 discount = cSkillDatabase::GetInstance()->GetSkill(109)->GetLevel(level - 1)->mUnk_06;
                    price        = price * (100 - discount) / 100;
                }
            }
        }
        return price;
    }

    void cItemShop::LoadItems() {
        LuaScript lua;
        char path[64];
        lua.Open();
        lua_settop(lua.mState, 0);
        s32 town;
        switch (data_020ddb30->mMapType) {
            case 37:
                town = 0;
                break;
            case 83:
                town = 1;
                break;
            case 44:
                town = 2;
                break;
            case 48:
                town = 3;
                break;
            case 52:
                town = 4;
                break;
            default:
                town = 0;
                break;
        }
        s8 shop   = MenuManager::GetInstance()->mShopTown;
        s32 level = data_020ddb30->GetShopGoodwill2(shop);
        sprintf(path, "/script/shop/shop%02d%d%d.lbn", town, level, 0);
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

} // namespace ItemShop
