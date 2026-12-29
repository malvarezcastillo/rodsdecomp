#include "Graphics/FadeManager.hpp"
#include "Menu/MenuInput.hpp"
#include "Menu/MenuMotion.hpp"
#include "Menu/MultiMenu.hpp"
#include "Network/Network.hpp"
#include "Script/CFlag.hpp"
#include "Sound/SoundManager.hpp"

namespace MultiMenu {
    static const MenuRect sButtons[] = {
        {224, 176, 255, 192}, {60, 48, 195, 72}, {60, 80, 195, 104},
        {60, 112, 195, 136},  {60, 64, 195, 86}, {60, 96, 195, 120},
    };

    class cMultiLobbySingle : public cFieldMenuMode {
    public:
        /* 0020 */ cMessage mMessage;
        /* 0048 */ cBuffer mMessageBuffer;
        /* 0054 */ cNtrPltRamBlk mTextPalette;
        /* 0074 */ cNtrBgChrVrmBlk mTextChars;
        /* 0098 */ u8 mText[32 * 24 * 32];
        /* 6098 */ cNtrObjChrVrmBlk mObjChars;
        /* 60BC */ cNtrPltRamBlk mObjPalette;
        /* 60DC */ MenuCells mCells;
        /* 60F4 */ MenuAnimations mAnimations;
        /* 610C */ cNtrPltRamBlk mBgPalette;
        /* 612C */ cNtrBgScrVrmBlk mBg1;
        /* 6158 */ cNtrBgChrVrmBlk mBg2Chars;
        /* 617C */ cNtrBgScrVrmBlk mBg2;
        /* 61A8 */ cNtrBgChrVrmBlk mBg3Chars;
        /* 61CC */ cNtrBgScrVrmBlk mBg3;
        /* 61F8 */ u8 mPage;
        /* 61F9 */ u8 mUnk_61F9;
        /* 61FA */ u8 mLastFloorOption;
        /* 61FC */ MenuMotion mMotion;
        /* 647C */

        cMultiLobbySingle();
        virtual ~cMultiLobbySingle();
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
        void DrawText();
        void DrawButtons();
        void ClearText();
        void LoadPalette(cNtrPltRamBlk *block, const char *path);
        void SetPage(u8 page);
    };

    cMultiLobbySingle::cMultiLobbySingle() :
        mMessage(40 * data_020ddb30->GetTextCapacityMultiplier()),
        mMessageBuffer(0) {
        mMenuId     = 46;
        mNextMenuId = 46;
        mState      = 0;
    }

    cMultiLobbySingle::~cMultiLobbySingle() {
        this->vfunc_1C();
    }

    void cMultiLobbySingle::vfunc_08() {
        if (mState != 0) {
            return;
        }
        this->InitGraphics();
        this->vfunc_0C();
        this->vfunc_10();
        mLastFloorOption = data_020ddb30->GetLastFloorOption();
        mState           = 6;
        this->SetPage(0);
    }

    void cMultiLobbySingle::InitGraphics() {
        InitMainGraphics();
    }

    void cMultiLobbySingle::vfunc_0C() {
        AllocateMainScreens(*this);
    }

    void cMultiLobbySingle::vfunc_10() {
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
        }
        mCells.Load(data_020ddb30->Get2DPath("/down_menu/cell/sis1505_icon.NCER"));
        mAnimations.Load(data_020ddb30->Get2DPath("/down_menu/cell/sis1505_icon.NANR"));

        cBuffer buffer(0);
        {
            buffer.Load(data_020ddb30->Get2DPath("/down_menu/bg/sis1506_menu_bg_ncl.bin"));
            cNcl file(buffer.mData);
            CopyMainBgPalette(mBgPalette, file);
        }
        {
            buffer.Load(data_020ddb30->Get2DPath("/down_menu/bg/sis1506_menu_bg_ncg.bin"));
            cNcg file(buffer.mData);
            CopyMainBgChars(mBg2Chars, file, 4);
        }
        {
            buffer.Load(data_020ddb30->Get2DPath("/down_menu/bg/sis1506_menu_bg2_ncg.bin"));
            cNcg file(buffer.mData);
            CopyMainBgChars(mBg3Chars, file, 8);
        }
        {
            buffer.Load(data_020ddb30->Get2DPath("/down_menu/bg/sis1980_muts_bg1_nsc.bin"));
            cNsc file(buffer.mData);
            CopyBgScreen(file, mBg2, mBg2Chars, mBgPalette, 2);
        }
        {
            buffer.Load(data_020ddb30->Get2DPath("/down_menu/bg/sis1506_menu_bg2_nsc.bin"));
            cNsc file(buffer.mData);
            CopyBgScreen(file, mBg3, mBg3Chars, mBgPalette, 3);
        }
        this->LoadPalette(&mTextPalette, data_020ddb30->GetLocalizedPath("font.NCLR", 0));
        u16 *map = (u16 *) mBg1.GetAddress();
        u16 tile = mTextChars.GetTileOffset(1) | (mTextPalette.mFirstPalette << 12);
        for (u16 i = 0; i < 32 * 24; ++i) {
            map[i] = i + tile;
        }
        if (!mMessageBuffer.mData) {
            mMessageBuffer.func_02040528(data_020ddb30->GetLocalizedPath("msg_multiPlay.msg", 0));
            mMessage.SetData(mMessageBuffer.mData);
            mMessage.SetMessage(0);
            mMessage.mLineSpacing = 4;
        }
    }

    s32 cMultiLobbySingle::vfunc_2C(fx32 step) {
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
            case 10:
                break;
            case 7:
                mState = 8;
                break;
            case 8:
                return 60;
            case 5:
                mMotion.Update(FX32_ONE);
                break;
        }
        return 46;
    }

    u8 cMultiLobbySingle::vfunc_5C(MenuTouch *touch, u8 result) {
        if (FadeManager::GetInstance()->mFading) {
            return 0;
        }
        if (mMotion.mSlots[0].type == 4 || mMotion.mSlots[1].type == 4 || mMotion.mSlots[2].type == 4) {
            return 0;
        }
        if (mPage == 0) {
            for (s32 i = 0; i < 2; ++i) {
                if (this->vfunc_60(touch, i + 4)) {
                    if ((touch->flags & MenuTouch::Down) && !(touch->flags & MenuTouch::Held)) {
                        MenuManager::GetInstance()->mPressedButton = i + 4;
                        MenuManager::GetInstance()->SetButtonState(i + 4, 1, 1);
                        result = 1;
                    }
                    if ((touch->flags & MenuTouch::Released) && MenuManager::GetInstance()->mPressedButton == i + 4) {
                        MenuManager::GetInstance()->SetButtonState(i + 4, 1, 0);
                        if (i == 0) {
                            MenuManager::GetInstance()->mUnk_EB9                  = true;
                            MenuManager::GetInstance()->mUnk_E9C                  = 8;
                            MenuManager::GetInstance()->GetSubMenu()->mNextMenuId = 1;
                            MenuManager::GetInstance()->GetSubMenu()->vfunc_48();
                            MenuManager::GetInstance()->GetMainMenu()->mNextMenuId = 11;
                            MenuManager::GetInstance()->GetMainMenu()->vfunc_48();
                            MenuManager::GetInstance()->ClearButtons();
                            MenuManager::GetInstance()->ClearNotice();
                            MenuManager::GetInstance()->SetCharacterSlot(Multiplayer::GetLocalPlayerId());
                            MenuManager::GetInstance()->SetMainPage(0);
                        } else if (i == 1) {
                            if (data_020ddb30->mFloor == 0) {
                                this->SetPage(1);
                            } else {
                                this->SetPage(5);
                            }
                            data_020ddb08->func_020559c8(Multiplayer::GetLocalPlayerId());
                            data_020ddb08->func_02055148(Multiplayer::GetLocalPlayerId());
                        }
                        data_020ddbd8->PlaySound(0);
                    }
                }
            }
            if (data_020ddb30->mMapType == 70 && this->vfunc_60(touch, 0)) {
                if ((touch->flags & MenuTouch::Down) && !(touch->flags & MenuTouch::Held)) {
                    MenuManager::GetInstance()->SetButtonState(0, 1, 1);
                    MenuManager::GetInstance()->mPressedButton = 0;
                    result                                     = 1;
                }
                if ((touch->flags & MenuTouch::Released) && MenuManager::GetInstance()->mPressedButton == 0) {
                    MenuManager::GetInstance()->SetButtonState(0, 1, 0);
                    ReturnToFieldMenu();
                    data_020ddbd8->PlaySound(1);
                    data_020ddb30->mFlags->Set(91);
                }
            }
        } else {
            if (this->vfunc_60(touch, 0)) {
                if ((touch->flags & MenuTouch::Down) && !(touch->flags & MenuTouch::Held)) {
                    MenuManager::GetInstance()->SetButtonState(0, 1, 1);
                    MenuManager::GetInstance()->mPressedButton = 0;
                    result                                     = 1;
                }
                if ((touch->flags & MenuTouch::Released) && MenuManager::GetInstance()->mPressedButton == 0) {
                    MenuManager::GetInstance()->SetButtonState(0, 1, 0);
                    this->SetPage(0);
                    data_020ddbd8->PlaySound(1);
                }
            }
            u8 count = mLastFloorOption + 1;
            for (s32 i = 0; i < count; ++i) {
                if (this->vfunc_60(touch, i + 1)) {
                    if ((touch->flags & MenuTouch::Down) && !(touch->flags & MenuTouch::Held)) {
                        MenuManager::GetInstance()->mPressedButton = i + 1;
                        MenuManager::GetInstance()->SetButtonState(i + 1, 1, 1);
                        result = 1;
                    }
                    if ((touch->flags & MenuTouch::Released) && MenuManager::GetInstance()->mPressedButton == i + 1) {
                        MenuManager::GetInstance()->SetButtonState(i + 1, 1, 0);
                        switch (i) {
                            case 0:
                                data_020ddb30->mFloor = 0;
                                break;
                            case 1:
                                data_020ddb30->mFloor = 15;
                                break;
                            case 2:
                                data_020ddb30->mFloor = 30;
                                break;
                        }
                        this->SetPage(5);
                        data_020ddbd8->PlaySound(0);
                    }
                }
            }
        }
        return result;
    }

    s32 cMultiLobbySingle::vfunc_30() {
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
            case 0:
            case 1:
            case 2:
            case 3:
            case 7:
            case 9:
            case 10:
                break;
        }
        return 0;
    }

    void cMultiLobbySingle::DrawText() {
        mMessage.SetMessage(10);
        this->DrawMessage(mText, 32, 1, &mMessage, false, 10, 2, 0, 0);
        switch (mPage) {
            case 0:
                if (mMotion.mSlots[0].type != 4) {
                    mMessage.SetMessage(14);
                    this->DrawMessage(mText, 32, 0, &mMessage, false, 70, 70, 0, 0);
                }
                if (mMotion.mSlots[1].type != 4) {
                    mMessage.SetMessage(15);
                    this->DrawMessage(mText, 32, 0, &mMessage, false, 70, 102, 0, 0);
                }
                break;
            case 1:
                if (mMotion.mSlots[0].type != 4) {
                    mMessage.SetMessage(11);
                    this->DrawMessage(mText, 32, 0, &mMessage, false, 70, 54, 0, 0);
                }
                if (mMotion.mSlots[1].type != 4) {
                    mMessage.SetMessage(12);
                    this->DrawMessage(mText, 32, 0, &mMessage, false, 70, 86, 0, 0);
                }
                if (mMotion.mSlots[2].type != 4) {
                    mMessage.SetMessage(13);
                    this->DrawMessage(mText, 32, 0, &mMessage, false, 70, 118, 0, 0);
                }
                break;
            case 5:
                break;
        }
    }

    void cMultiLobbySingle::DrawButtons() {
        s32 sequence;
        if (!mPage) {
            s16 y    = mMotion.mSlots[0].y + 64;
            sequence = MenuManager::GetInstance()->GetButtonState(4) ? 113 : 112;
            DrawMainCell(&mCells, &mAnimations, 60, y, mObjChars, mObjPalette, 2, (u8) sequence, 0);
            y        = mMotion.mSlots[1].y + 96;
            sequence = MenuManager::GetInstance()->GetButtonState(5) ? 113 : 112;
            DrawMainCell(&mCells, &mAnimations, 60, y, mObjChars, mObjPalette, 2, (u8) sequence, 0);
        } else {
            for (s32 i = 0; i < 3; ++i) {
                u8 palette;
                u16 tile;
                s16 x = sButtons[i + 1].left;
                s16 y = sButtons[i + 1].top + mMotion.mSlots[(s16) i].y;
                s32 seq;
                if (MenuManager::GetInstance()->GetButtonState(i + 1)) {
                    seq = 113;
                } else if (mLastFloorOption < i) {
                    seq = 114;
                } else {
                    seq = 112;
                }
                palette = mObjPalette.mFirstPalette;
                tile    = mObjChars.mTileOffset;
                MenuManager::GetInstance()->GetMainOam()->DrawCell(&mCells, &mAnimations, x, y, tile, palette, 2, (u8) seq, 0);
            }
        }
        if (data_020ddb30->mMapType == 70 || mPage == 1) {
            sequence = MenuManager::GetInstance()->GetButtonState(0);
            DrawMainCell(&mCells, &mAnimations, 224, 176, mObjChars, mObjPalette, 2, (u8) sequence, 0);
        } else {
            DrawMainCell(&mCells, &mAnimations, 224, 176, mObjChars, mObjPalette, 2, 121, 0);
        }
    }

    void cMultiLobbySingle::vfunc_20(s32 arg) {
        CopyMainGraphics(*this);
    }

    void cMultiLobbySingle::vfunc_1C() {
        if (data_020ddb30->mFlags->Test(91)) {
            data_020ddb08->func_020558bc(0);
            MenuManager::GetInstance()->func_02061738();
        }
        this->vfunc_18();
    }

    void cMultiLobbySingle::vfunc_18() {
        FreeMainGraphics(*this);
    }

    void cMultiLobbySingle::ClearText() {
        MI_CpuClearFast(mText, sizeof(mText));
    }

    bool cMultiLobbySingle::vfunc_60(MenuTouch *touch, u8 index) {
        return HitMenuButton(sButtons, touch, index);
    }

    bool cMultiLobbySingle::vfunc_64(MenuTouch *touch, u8 index) {
        return CancelMenuButton(*this, sButtons, touch, index);
    }

    void cMultiLobbySingle::LoadPalette(cNtrPltRamBlk *block, const char *path) {
        LoadMainPalette(block, path);
    }

    void cMultiLobbySingle::vfunc_58() {
        if (MenuManager::GetInstance()->mUnk_1013) {
            MenuManager::GetInstance()->mPressedButton = 0xFF;
            MenuManager::GetInstance()->SetButtonState(0, 1, 0);
            MenuManager::GetInstance()->SetButtonState(1, 1, 0);
            MenuManager::GetInstance()->SetButtonState(2, 1, 0);
            MenuManager::GetInstance()->SetButtonState(3, 1, 0);
            MenuManager::GetInstance()->SetButtonState(4, 1, 0);
            MenuManager::GetInstance()->SetButtonState(5, 1, 0);
        }
    }

    void cMultiLobbySingle::SetPage(u8 page) {
        mPage                                             = page;
        MenuManager::GetInstance()->GetSubMenu()->mRedraw = true;
        switch (mPage) {
            case 0:
                mMotion.MoveY(4, -16, 6, 0, 0, true);
                mMotion.MoveY(4, -48, 6, 0, 1, true);
                MenuManager::GetInstance()->mFieldTextId = 5;
                break;
            case 1:
                mMotion.MoveY(4, 0, 6, 0, 0, true);
                mMotion.MoveY(4, -32, 6, 0, 1, true);
                mMotion.MoveY(4, -64, 6, 0, 2, true);
                MenuManager::GetInstance()->mFieldTextId = 6;
                break;
            case 5:
                ReturnToFieldMenu();
                data_020ddb30->mMapType = data_020ddb30->mDungeonType;
                data_020ddb30->mMapNo   = data_020ddb30->mAreas[data_020ddb30->mDungeonNo];
                data_020ddb30->mUnk_3A  = 0;
                break;
        }
    }
} // namespace MultiMenu
