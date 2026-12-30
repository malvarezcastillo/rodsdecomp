#include "045_MultiGameOver/GameOver.hpp"
#include "Menu/MenuSizes.hpp"

namespace MultiMenu {
    static const MenuRect sButtons[] = {{64, 144, 112, 168}, {144, 144, 192, 168}, {60, 64, 195, 86}, {60, 96, 195, 120}};

    class cMultiGameOverSingle : public cFieldMenuMode {
    public:
        /* 0020 */ cMessage mMessage;
        /* 0048 */ cBuffer mMessageBuffer;
        /* 0054 */ cNtrPltRamBlk mTextPalette;
        /* 0074 */ cNtrBgChrVrmBlk mTextChars;
        /* 0098 */ u8 mText[32 * 24 * 32];
        /* 6098 */ cNtrObjChrVrmBlk mObjChars;
        /* 60BC */ cNtrPltRamBlk mObjPalette;
        /* 60DC */ MenuPalette mPalette;
        /* 60F4 */ u8 mUnk_60F4[8];
        /* 60FC */ MenuCells mCells;
        /* 6114 */ MenuAnimations mAnimations;
        /* 612C */ cNtrPltRamBlk mBgPalette;
        /* 614C */ cNtrBgScrVrmBlk mBg1;
        /* 6178 */ cNtrBgChrVrmBlk mBg2Chars;
        /* 619C */ cNtrBgScrVrmBlk mBg2;
        /* 61C8 */ cNtrBgChrVrmBlk mBg3Chars;
        /* 61EC */ cNtrBgScrVrmBlk mBg3;
        /* 6218 */ u8 mPage;
        /* 6219 */ u8 mScreen;
        /* 621A */ u8 mLoadedScreen;
        /* 621B */ u8 mUnk_621B[5];
        /* 6220 */ MenuMotion mMotion;
        /* 64A0 */

        cMultiGameOverSingle();
        virtual ~cMultiGameOverSingle();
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
        void DrawOptions();
        void func_ov045_02154648();
        void DrawConfirm();
        void func_ov045_02154914();
        void ClearText();
        void LoadPalette(cNtrPltRamBlk *block, const char *path);
        bool CheckButton(MenuTouch *touch, u8 index, u8 *result);
        void SetPage(u8 page);
    };
    CHECK_MENU_SIZE(cMultiGameOverSingle);

    cMultiGameOverSingle::cMultiGameOverSingle() :
        mMessage(64 * gGameData->GetTextCapacityMultiplier()),
        mMessageBuffer(0) {
        mMenuId     = 59;
        mNextMenuId = 59;
        mState      = 0;
    }

    cMultiGameOverSingle::~cMultiGameOverSingle() {
        this->Release();
    }

    void cMultiGameOverSingle::Init() {
        if (mState != 0) {
            return;
        }
        this->InitGraphics();
        this->AllocateScreens();
        this->LoadGraphics();
        mState        = 6;
        mLoadedScreen = 1;
        if (MenuManager::GetInstance()->mPreviousMainMenuId == 26) {
            this->SetPage(3);
        } else if (MenuManager::GetInstance()->mPreviousMainMenuId == 25 ||
                   MenuManager::GetInstance()->mPreviousMainMenuId == 28) {
            this->SetPage(2);
        } else {
            this->SetPage(0);
        }
    }

    void cMultiGameOverSingle::InitGraphics() {
        InitMainGraphics(2);
        G2_SetBlendAlpha(0, GX_PLANEMASK_BG0 | GX_PLANEMASK_BG1 | GX_PLANEMASK_BG2 | GX_PLANEMASK_BG3, 13, 4);
    }

    void cMultiGameOverSingle::AllocateScreens() {
        AllocateMainScreens(*this);
    }

    void cMultiGameOverSingle::LoadGraphics() {
        MI_CpuClear8((void *) HW_BG_PLTT, HW_BG_PLTT_SIZE);
        MenuManager::GetInstance()->GetMainBg()->AllocateTiles(&mTextChars, 2, 32 * 24);
        {
            MenuCharacters file;
            file.Load(gGameData->Get2DPath("/down_menu/cell/sis1505_icon.NCGR"));
            LoadObjChars(MenuManager::GetInstance()->GetMainObj(), &mObjChars, &file);
        }
        {
            MenuPalette file;
            file.Load(gGameData->Get2DPath("/down_menu/cell/sis1505_icon.NCLR"));
            LoadObjPalette(MenuManager::GetInstance()->GetMainObjPalette(), &mObjPalette, &file);
        }
        mCells.Load(gGameData->Get2DPath("/down_menu/cell/sis1505_icon.NCER"));
        mAnimations.Load(gGameData->Get2DPath("/down_menu/cell/sis1505_icon.NANR"));

        cBuffer buffer(0);
        {
            buffer.Load(gGameData->Get2DPath("/down_menu/bg/sis1506_menu_bg_ncl.bin"));
            cNcl file(buffer.mData);
            CopyMainBgPalette(mBgPalette, file);
        }
        {
            buffer.Load(gGameData->Get2DPath("/down_menu/bg/sis1506_menu_bg_ncg.bin"));
            cNcg file(buffer.mData);
            CopyMainBgChars(mBg2Chars, file, 4);
        }
        {
            buffer.Load(gGameData->Get2DPath("/down_menu/bg/sis1506_menu_bg2_ncg.bin"));
            cNcg file(buffer.mData);
            CopyMainBgChars(mBg3Chars, file, 8);
        }
        {
            buffer.Load(gGameData->Get2DPath("/down_menu/bg/sis1980_muts_bg1_nsc.bin"));
            cNsc file(buffer.mData);
            CopyBgScreen(file, mBg2, mBg2Chars, mBgPalette, 2);
        }
        {
            buffer.Load(gGameData->Get2DPath("/down_menu/bg/sis1506_menu_bg2_nsc.bin"));
            cNsc file(buffer.mData);
            CopyBgScreen(file, mBg3, mBg3Chars, mBgPalette, 3);
        }
        this->LoadPalette(&mTextPalette, gGameData->GetLocalizedPath("font.NCLR", 0));
        u16 *map = (u16 *) mBg1.GetAddress();
        u16 tile = mTextChars.GetTileOffset(1) | (mTextPalette.mFirstPalette << 12);
        for (u16 i = 0; i < 32 * 24; ++i) {
            map[i] = i + tile;
        }
        if (!mMessageBuffer.mData) {
            mMessageBuffer.LoadFile(gGameData->GetLocalizedPath("msg_multiPlay.msg", 0));
            mMessage.SetData(mMessageBuffer.mData);
            mMessage.SetMessage(0);
            mMessage.mLineSpacing = 4;
        }
    }

    s32 cMultiGameOverSingle::Update(fx32 step) {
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
        return 59;
    }

    u8 cMultiGameOverSingle::HandleTouch(MenuTouch *touch, u8 result) {
        if (FadeManager::GetInstance()->mFading) {
            return 0;
        }
        if (mMotion.mSlots[0].type == 4 || mMotion.mSlots[1].type == 4) {
            return 0;
        }
        if (mPage == 0 && this->CheckButton(touch, 2, &result)) {
            gGameData->mFloor                                      = 0;
            MenuManager::GetInstance()->mTransition                = 8;
            MenuManager::GetInstance()->GetMainMenu()->mNextMenuId = 46;
            MenuManager::GetInstance()->GetMainMenu()->Close();
            gSoundManager->PlaySound(0);
        }
        if (mPage == 0 && this->CheckButton(touch, 3, &result)) {
            gCharacterManager->RestoreParty(0);
            MenuManager::GetInstance()->RefreshFieldMenus();
            gGameData->mFloor = 127;
            this->SetPage(1);
            gSoundManager->PlaySound(0);
        }
        if (mPage == 2 && this->CheckButton(touch, 0, &result)) {
            this->SetPage(3);
            gSoundManager->PlaySound(0);
        }
        if (mPage == 2 && this->CheckButton(touch, 1, &result)) {
            this->SetPage(1);
            gSoundManager->PlaySound(1);
        }
        return result;
    }

    void cMultiGameOverSingle::SetPage(u8 page) {
        mPage                                             = page;
        MenuManager::GetInstance()->GetSubMenu()->mRedraw = true;
        switch (mPage) {
            case 0:
                mMotion.MoveY(4, -16, 6, 0, 0, true);
                mMotion.MoveY(4, -48, 6, 0, 1, true);
                MenuManager::GetInstance()->mFieldTextId = 36;
                mScreen                                  = 1;
                break;
            case 1:
                MenuManager::GetInstance()->mFieldTextId = 13;
                OpenSaveMenu(59);
                break;
            case 2:
                MenuManager::GetInstance()->mFieldTextId = 13;
                mScreen                                  = 0;
                break;
            case 3:
                gGameData->mFlags->Set(GameData::FLAG_RETURN_TO_TOWER_LOBBY);
                ReturnToFieldMenu();
                break;
        }
    }

    s32 cMultiGameOverSingle::Draw() {
        switch (mState) {
            case 8:
                return 1;
            case 4:
            case 5:
            case 6:
                this->ClearText();
                MenuManager::GetInstance()->GetMainOam()->Clear();
                switch (mPage) {
                    case 0:
                        this->DrawOptions();
                        break;
                    case 1:
                        this->func_ov045_02154648();
                        break;
                    case 2:
                        this->DrawConfirm();
                        break;
                    case 3:
                        break;
                }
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

    void cMultiGameOverSingle::DrawOptions() {
        this->func_ov045_02154914();
        mMessage.SetMessage(174);
        this->DrawMessage(mText, 32, 1, &mMessage, false, 10, 2, 0, 0);
        if (mMotion.mSlots[0].type != 4) {
            mMessage.SetMessage(175);
            this->DrawMessage(mText, 32, 0, &mMessage, false, 70, 70, 0, 0);
        }
        if (mMotion.mSlots[1].type != 4) {
            mMessage.SetMessage(176);
            this->DrawMessage(mText, 32, 0, &mMessage, false, 70, 102, 0, 0);
        }
        s16 y        = mMotion.mSlots[0].y + 64;
        s32 sequence = MenuManager::GetInstance()->GetButtonState(2) ? 113 : 112;
        DrawMainCell(&mCells, &mAnimations, 60, y, mObjChars, mObjPalette, 2, (u8) sequence, 0);
        y        = mMotion.mSlots[1].y + 96;
        sequence = MenuManager::GetInstance()->GetButtonState(3) ? 113 : 112;
        DrawMainCell(&mCells, &mAnimations, 60, y, mObjChars, mObjPalette, 2, (u8) sequence, 0);
        DrawMainCell(&mCells, &mAnimations, 224, 176, mObjChars, mObjPalette, 2, 121, 0);
    }

    void cMultiGameOverSingle::func_ov045_02154648() {}

    void cMultiGameOverSingle::DrawConfirm() {
        mMessage.SetMessage(174);
        this->DrawMessage(mText, 32, 1, &mMessage, false, 10, 2, 0, 0);
        mMessage.SetMessage(25);
        this->DrawMessage(mText, 32, 1, &mMessage, false, 29, 43, 0, 0);
        {
            s32 spacing = 24;
            s32 x       = 8;
            if (gGameData->mLanguage == 1) {
                spacing = 0;
                x       = 8;
            }
            mMessage.SetMessage(179);
            s32 y = MenuManager::GetInstance()->GetButtonState(0) ? 151 : 150;
            this->DrawMessage(mText, 32, 0, &mMessage, false, 70 + x, y, 0, spacing);
        }
        {
            s32 x = 0;
            if (gGameData->mLanguage == 1) {
                x = 12;
            }
            mMessage.SetMessage(180);
            s32 y = MenuManager::GetInstance()->GetButtonState(1) ? 151 : 150;
            this->DrawMessage(mText, 32, 0, &mMessage, false, 150 + x, y, 0, 0);
        }
        {
            u8 sequence = MenuManager::GetInstance()->GetButtonState(0) ? 18 : 17;
            u8 palette  = mObjPalette.mFirstPalette;
            u16 tile    = mObjChars.mTileOffset;
            s32 y       = MenuManager::GetInstance()->GetButtonState(0) ? 145 : 144;
            MenuManager::GetInstance()->GetMainOam()->DrawCell(&mCells, &mAnimations, 64, y, tile, palette, 2, sequence, 0);
        }
        {
            u8 palette;
            u8 sequence = MenuManager::GetInstance()->GetButtonState(1) ? 18 : 17;
            palette     = mObjPalette.mFirstPalette;
            u16 tile    = mObjChars.mTileOffset;
            s32 y       = MenuManager::GetInstance()->GetButtonState(1) ? 145 : 144;
            MenuManager::GetInstance()->GetMainOam()->DrawCell(&mCells, &mAnimations, 144, y, tile, palette, 2, sequence, 0);
        }
    }

    void cMultiGameOverSingle::func_ov045_02154914() {}

    void cMultiGameOverSingle::VBlank(s32 arg) {
        if (mState == 5 || mState == 6 || mState == 10) {
            MI_CpuCopyFast(MenuManager::GetInstance()->GetMainOam()->mObjects, (void *) HW_OAM, HW_OAM_SIZE);
            MI_CpuCopyFast(mText, mTextChars.GetAddress(), sizeof(mText));
        }
        if (mLoadedScreen == mScreen) {
            return;
        }
        cBuffer buffer(0);
        switch (mScreen) {
            case 0:
                buffer.Load(gGameData->Get2DPath("/down_menu/bg/sis151e_stka_bg1_nsc.bin"));
                break;
            case 1:
                buffer.Load(gGameData->Get2DPath("/down_menu/bg/sis1980_muts_bg1_nsc.bin"));
                break;
            default:
                return;
        }
        cNsc file(buffer.mData);
        CopyBgScreen(file, mBg2, mBg2Chars, mBgPalette, 2, false);
        mLoadedScreen = mScreen;
    }

    void cMultiGameOverSingle::Release() {
        this->FreeGraphics();
    }

    void cMultiGameOverSingle::FreeGraphics() {
        FreeMainGraphics(*this);
    }

    void cMultiGameOverSingle::ClearText() {
        MI_CpuClearFast(mText, sizeof(mText));
    }

    bool cMultiGameOverSingle::HitButton(MenuTouch *touch, u8 index) {
        return HitMenuButton(sButtons, touch, index);
    }

    bool cMultiGameOverSingle::CheckButton(MenuTouch *touch, u8 index, u8 *result) {
        return CheckMenuButton(*this, touch, index, result);
    }

    bool cMultiGameOverSingle::CancelButton(MenuTouch *touch, u8 index) {
        return CancelMenuButton(*this, sButtons, touch, index);
    }

    void cMultiGameOverSingle::LoadPalette(cNtrPltRamBlk *block, const char *path) {
        LoadMainPalette(block, path);
    }

    void cMultiGameOverSingle::ResetButtons() {
        if (MenuManager::GetInstance()->mButtonsEnabled) {
            MenuManager::GetInstance()->mPressedButton = 0xFF;
            MenuManager::GetInstance()->SetButtonState(2, 1, 0);
            MenuManager::GetInstance()->SetButtonState(3, 1, 0);
            MenuManager::GetInstance()->SetButtonState(0, 1, 0);
            MenuManager::GetInstance()->SetButtonState(1, 1, 0);
        }
    }

} // namespace MultiMenu
