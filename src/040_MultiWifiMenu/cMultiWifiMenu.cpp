#include "Graphics/FadeManager.hpp"
#include "Menu/MenuInput.hpp"
#include "Menu/MenuMotion.hpp"
#include "Menu/MultiMenu.hpp"
#include "Network/Network.hpp"
#include "Script/CFlag.hpp"
#include "Sound/SoundManager.hpp"

namespace MultiMenu {
    static const MenuRect sButtons[] = {
        {224, 176, 255, 192},
        {40, 48, 215, 72},
        {40, 80, 215, 104},
        {40, 112, 215, 136},
    };

    class cMultiWifiMenu : public cFieldMenuMode {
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
        /* 61FA */ MenuMotion mMotion;
        /* 647C */

        cMultiWifiMenu();
        virtual ~cMultiWifiMenu();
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
        bool CheckButton(MenuTouch *touch, u8 index, u8 *result);
        void SetPage(u8 page);
    };

    cMultiWifiMenu::cMultiWifiMenu() :
        mMessage(40 * data_020ddb30->GetTextCapacityMultiplier()),
        mMessageBuffer(0) {
        mMenuId     = 51;
        mNextMenuId = 51;
        mState      = 0;
    }

    cMultiWifiMenu::~cMultiWifiMenu() {
        this->vfunc_1C();
    }

    void cMultiWifiMenu::vfunc_08() {
        if (mState != 0) {
            return;
        }
        this->InitGraphics();
        this->vfunc_0C();
        this->vfunc_10();
        if (Multiplayer::CreateWifi()) {
            Multiplayer::GetInstance()->func_02080458(2);
            u16 id = 0;
            if (Multiplayer::GetInstance()) {
                id = Multiplayer::GetInstance()->GetLocalId();
            }
            Multiplayer *receiver = Multiplayer::GetInstance();
            Multiplayer *sender   = Multiplayer::GetInstance();
            Network::GetInstance()->Init(false, false, id, sender->GetSendBuffer(), receiver->GetReceiveBuffer(0));
        }
        GX_DispOn();
        GXS_DispOn();
        mState = 6;
        this->SetPage(0);
        MenuManager::GetInstance()->mUnk_ECF = true;
    }

    void cMultiWifiMenu::InitGraphics() {
        InitMainGraphics();
    }

    void cMultiWifiMenu::vfunc_0C() {
        AllocateMainScreens(*this);
    }

    void cMultiWifiMenu::vfunc_10() {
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
            buffer.Load(data_020ddb30->Get2DPath("/down_menu/bg/sis1991_wifi_bg1_nsc.bin"));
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

    s32 cMultiWifiMenu::vfunc_2C(fx32 step) {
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
        return 51;
    }

    u8 cMultiWifiMenu::vfunc_5C(MenuTouch *touch, u8 result) {
        if (FadeManager::GetInstance()->mFading) {
            return 0;
        }
        if (mMotion.mSlots[0].type == 4 || mMotion.mSlots[1].type == 4 || mMotion.mSlots[2].type == 4) {
            return 0;
        }
        if (mPage == 0 && this->CheckButton(touch, 0, &result)) {
            MenuManager::GetInstance()->mUnk_ECF = false;
            ReturnToFieldMenu();
            data_020ddbd8->PlaySound(1);
            data_020ddb30->mUnk_14 = 0;
            Multiplayer::DestroyWifi();
            Network::GetInstance()->Init(true, false, 0, NULL, NULL);
            data_020ddb30->mFlags->Set(91);
        }
        if (mPage == 0 && this->CheckButton(touch, 1, &result)) {
            ChangeMainMenu(52);
            data_020ddbd8->PlaySound(0);
        }
        if (mPage == 0 && this->CheckButton(touch, 2, &result)) {
            ChangeMainMenu(57);
            data_020ddbd8->PlaySound(0);
        }
        if (mPage == 0 && this->CheckButton(touch, 3, &result)) {
            MenuManager::GetInstance()->mUnk_E9C                   = 9;
            MenuManager::GetInstance()->GetMainMenu()->mNextMenuId = 58;
            MenuManager::GetInstance()->GetMainMenu()->mState      = 7;
            MenuManager::GetInstance()->GetSubMenu()->mState       = 7;
            data_020ddbd8->PlaySound(0);
        }
        return result;
    }

    s32 cMultiWifiMenu::vfunc_30() {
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

    void cMultiWifiMenu::DrawText() {
        mMessage.SetMessage(184);
        this->DrawMessage(mText, 32, 1, &mMessage, false, 10, 2, 0, 0);
        if (mMotion.mSlots[0].type != 4) {
            mMessage.SetMessage(60);
            this->DrawMessage(mText, 32, 0, &mMessage, false, 68, 54, 0, 0);
        }
        if (mMotion.mSlots[1].type != 4) {
            mMessage.SetMessage(61);
            this->DrawMessage(mText, 32, 0, &mMessage, false, 50, 86, 0, 0);
        }
        if (mMotion.mSlots[2].type != 4) {
            mMessage.SetMessage(62);
            this->DrawMessage(mText, 32, 0, &mMessage, false, 68, 118, 0, 0);
        }
    }

    void cMultiWifiMenu::DrawButtons() {
        s32 sequence = MenuManager::GetInstance()->GetButtonState(0);
        DrawMainCell(&mCells, &mAnimations, 224, 176, mObjChars, mObjPalette, 2, (u8) sequence, 0);
        s16 y = mMotion.mSlots[0].y + 48;
        DrawMainCell(&mCells, &mAnimations, 43, y, mObjChars, mObjPalette, 2, 120, 0);
        y = mMotion.mSlots[2].y + 112;
        DrawMainCell(&mCells, &mAnimations, 43, y, mObjChars, mObjPalette, 2, 120, 0);
        y        = mMotion.mSlots[0].y + 48;
        sequence = MenuManager::GetInstance()->GetButtonState(1) ? 152 : 151;
        DrawMainCell(&mCells, &mAnimations, 40, y, mObjChars, mObjPalette, 2, (u8) sequence, 0);
        y        = mMotion.mSlots[1].y + 80;
        sequence = MenuManager::GetInstance()->GetButtonState(2) ? 152 : 151;
        DrawMainCell(&mCells, &mAnimations, 40, y, mObjChars, mObjPalette, 2, (u8) sequence, 0);
        y        = mMotion.mSlots[2].y + 112;
        sequence = MenuManager::GetInstance()->GetButtonState(3) ? 152 : 151;
        DrawMainCell(&mCells, &mAnimations, 40, y, mObjChars, mObjPalette, 2, (u8) sequence, 0);
    }

    void cMultiWifiMenu::vfunc_20(s32 arg) {
        CopyMainGraphics(*this);
    }

    void cMultiWifiMenu::vfunc_1C() {
        this->vfunc_18();
        DeleteCharacters();
    }

    void cMultiWifiMenu::vfunc_18() {
        FreeMainGraphics(*this);
    }

    void cMultiWifiMenu::ClearText() {
        MI_CpuClearFast(mText, sizeof(mText));
    }

    bool cMultiWifiMenu::vfunc_60(MenuTouch *touch, u8 index) {
        if (index != 0xFF && touch->x >= sButtons[index].left && touch->x <= sButtons[index].right &&
            touch->y >= sButtons[index].top && touch->y <= sButtons[index].bottom) {
            return true;
        }
        return false;
    }

    bool cMultiWifiMenu::vfunc_64(MenuTouch *touch, u8 index) {
        if (index != 0xFF && (touch->flags & 2) &&
            (touch->x < sButtons[index].left || touch->x > sButtons[index].right || touch->y < sButtons[index].top ||
             touch->y > sButtons[index].bottom)) {
            this->vfunc_58();
            return true;
        }
        return false;
    }

    bool cMultiWifiMenu::CheckButton(MenuTouch *touch, u8 index, u8 *result) {
        return CheckMenuButton(*this, touch, index, result);
    }

    void cMultiWifiMenu::LoadPalette(cNtrPltRamBlk *block, const char *path) {
        LoadMainPalette(block, path);
    }

    void cMultiWifiMenu::vfunc_58() {
        if (MenuManager::GetInstance()->mUnk_1013) {
            MenuManager::GetInstance()->mPressedButton = 0xFF;
            MenuManager::GetInstance()->SetButtonState(0, 1, 0);
            MenuManager::GetInstance()->SetButtonState(1, 1, 0);
            MenuManager::GetInstance()->SetButtonState(2, 1, 0);
            MenuManager::GetInstance()->SetButtonState(3, 1, 0);
        }
    }

    void cMultiWifiMenu::SetPage(u8 page) {
        mPage                                             = page;
        MenuManager::GetInstance()->GetSubMenu()->mRedraw = true;
        switch (mPage) {
            case 0:
                mMotion.MoveY(4, 0, 6, 0, 0, true);
                mMotion.MoveY(4, -32, 6, 0, 1, true);
                mMotion.MoveY(4, -64, 6, 0, 2, true);
                MenuManager::GetInstance()->mUnk_ECE = 18;
                break;
            case 1:
                break;
        }
    }
} // namespace MultiMenu
