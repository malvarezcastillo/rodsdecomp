#include "045_MultiGameOver/GameOver.hpp"
#include "Menu/MenuSizes.hpp"

namespace MultiMenu {
    static const MenuRect sButtons[] = {{64, 144, 112, 168}, {144, 144, 192, 168}, {68, 64, 203, 86}, {68, 96, 203, 120}};

    class cMultiGameOver : public cFieldMenuMode {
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
        /* 6220 */ u8 mLocalId;
        /* 6222 */ u16 mPlayers;
        /* 6224 */ u16 mVoted;
        /* 6226 */ u16 mReady;
        /* 6228 */ u8 mChoices[3];
        /* 622C */ u16 mDelay;
        /* 622E */ MenuMotion mMotion;
        /* 64B0 */ OSTick mStartTime;
        /* 64B8 */

        cMultiGameOver();
        virtual ~cMultiGameOver();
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
        void func_ov045_021524e0();
        void DrawConfirm();
        void DrawTimer();
        void ClearText();
        void LoadPalette(cNtrPltRamBlk *block, const char *path);
        bool CheckButton(MenuTouch *touch, u8 index, u8 *result);
        void SetPage(u8 page);
        void LeaveGame();
        void UpdateTimer();
        void UpdateVotes();
        void ResolveVotes();
        void FinishVote();

        bool IsMode(s32 mode) const {
            bool active = false;
            if (Multiplayer::GetInstance()) {
                active = Multiplayer::GetInstance()->mMode == mode;
            }
            return active;
        }
        OSTick Elapsed() const {
            OSTick now = OS_GetTick();
            return mStartTime > now ? now + mStartTime : now - mStartTime;
        }
    };
    CHECK_MENU_SIZE(cMultiGameOver);

    cMultiGameOver::cMultiGameOver() :
        mMessage(64 * gGameData->GetTextCapacityMultiplier()),
        mMessageBuffer(0) {
        mStartTime  = OS_GetTick();
        mMenuId     = 59;
        mNextMenuId = 59;
        mState      = 0;
    }

    cMultiGameOver::~cMultiGameOver() {
        this->Release();
    }

    void cMultiGameOver::Init() {
        if (mState != 0) {
            return;
        }
        this->InitGraphics();
        this->AllocateScreens();
        this->LoadGraphics();
        mState        = 6;
        mLoadedScreen = 1;
        mPlayers      = Multiplayer::GetInstance()->GetAidBitmap();
        mVoted        = 0;
        mReady        = 0;
        for (u32 i = 0; i < 3; ++i) {
            mChoices[i] = 2;
        }
        mDelay = 501;
        if (MenuManager::GetInstance()->mPreviousMainMenuId == 25 || MenuManager::GetInstance()->mPreviousMainMenuId == 28) {
            this->SetPage(2);
        } else {
            mLocalId = Multiplayer::GetLocalPlayerId();
            if (MenuManager::GetInstance()->mTimeLimit == 0xffff) {
                MenuManager::GetInstance()->mTimeLimit = 301;
            }
            this->SetPage(0);
        }
    }

    void cMultiGameOver::InitGraphics() {
        InitMainGraphics();
        G2_SetBlendAlpha(0, GX_PLANEMASK_BG0 | GX_PLANEMASK_BG1 | GX_PLANEMASK_BG2 | GX_PLANEMASK_BG3, 13, 4);
    }

    void cMultiGameOver::AllocateScreens() {
        AllocateMainScreens(*this);
    }

    void cMultiGameOver::LoadGraphics() {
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

    s32 cMultiGameOver::Update(fx32 step) {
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
                switch (mPage) {
                    case 0:
                        this->UpdateTimer();
                        this->UpdateVotes();
                        break;
                    case 1:
                    case 2:
                    case 3:
                        break;
                }
                break;
        }
        return 59;
    }

    u8 cMultiGameOver::HandleTouch(MenuTouch *touch, u8 result) {
        if (FadeManager::GetInstance()->mFading) {
            return 0;
        }
        if (mMotion.mSlots[0].type == 4 || mMotion.mSlots[1].type == 4) {
            return 0;
        }
        if (mPage == 0 && this->CheckButton(touch, 2, &result)) {
            mChoices[mLocalId] = 0;
            mVoted |= 1 << mLocalId;
            gSoundManager->PlaySound(0);
        }
        if (mPage == 0 && this->CheckButton(touch, 3, &result)) {
            mChoices[mLocalId] = 1;
            mVoted |= 1 << mLocalId;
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

    void cMultiGameOver::SetPage(u8 page) {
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
                if (gGameData->mMultiplayerMode == Multiplayer::MODE_LOCAL) {
                    ChangeMainMenu(45);
                } else if (this->IsMode(Multiplayer::MODE_WIFI)) {
                    ChangeMainMenu(56);
                }
                break;
        }
    }

    s32 cMultiGameOver::Draw() {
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
                        this->func_ov045_021524e0();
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

    void cMultiGameOver::DrawOptions() {
        this->DrawTimer();
        mMessage.SetMessage(174);
        this->DrawMessage(mText, 32, 1, &mMessage, false, 10, 2, 0, 0);
        if (mMotion.mSlots[0].type != 4) {
            mMessage.SetMessage(175);
            this->DrawMessage(mText, 32, 0, &mMessage, false, 78, 70, 0, 0);
        }
        if (mMotion.mSlots[1].type != 4) {
            mMessage.SetMessage(176);
            this->DrawMessage(mText, 32, 0, &mMessage, false, 78, 102, 0, 0);
        }
        s16 y        = mMotion.mSlots[0].y + 64;
        s32 sequence = MenuManager::GetInstance()->GetButtonState(2) ? 113 : 112;
        DrawMainCell(&mCells, &mAnimations, 68, y, mObjChars, mObjPalette, 2, (u8) sequence, 0);
        y        = mMotion.mSlots[1].y + 96;
        sequence = MenuManager::GetInstance()->GetButtonState(3) ? 113 : 112;
        DrawMainCell(&mCells, &mAnimations, 68, y, mObjChars, mObjPalette, 2, (u8) sequence, 0);
        for (u32 i = 0; i < 3; ++i) {
            u8 palette;
            u16 tile;
            u8 choice = mChoices[i];
            if (choice != 2) {
                palette = mObjPalette.mFirstPalette;
                tile    = mObjChars.mTileOffset;
                MenuManager::GetInstance()->GetMainOam()->DrawCell(&mCells, &mAnimations, sButtons[choice + 2].left - 8,
                                                                   sButtons[choice + 2].top, tile, palette, 2, 115 + i, 0);
            }
        }
        DrawMainCell(&mCells, &mAnimations, 224, 176, mObjChars, mObjPalette, 2, 121, 0);
    }

    void cMultiGameOver::func_ov045_021524e0() {}

    void cMultiGameOver::DrawConfirm() {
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

    void cMultiGameOver::DrawTimer() {
        MenuManager::GetInstance()->DrawTime(&mMessage, mText, 32);
        DrawMainCell(&mCells, &mAnimations, 190, 0, mObjChars, mObjPalette, 2, 135, 0);
    }

    void cMultiGameOver::VBlank(s32 arg) {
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

    void cMultiGameOver::Release() {
        this->FreeGraphics();
    }

    void cMultiGameOver::FreeGraphics() {
        FreeMainGraphics(*this);
    }

    void cMultiGameOver::ClearText() {
        MI_CpuClearFast(mText, sizeof(mText));
    }

    bool cMultiGameOver::HitButton(MenuTouch *touch, u8 index) {
        return HitMenuButton(sButtons, touch, index);
    }

    bool cMultiGameOver::CheckButton(MenuTouch *touch, u8 index, u8 *result) {
        return CheckMenuButton(*this, touch, index, result);
    }

    bool cMultiGameOver::CancelButton(MenuTouch *touch, u8 index) {
        return CancelMenuButton(*this, sButtons, touch, index);
    }

    void cMultiGameOver::LoadPalette(cNtrPltRamBlk *block, const char *path) {
        LoadMainPalette(block, path);
    }

    void cMultiGameOver::ResetButtons() {
        if (MenuManager::GetInstance()->mButtonsEnabled) {
            MenuManager::GetInstance()->mPressedButton = 0xFF;
            MenuManager::GetInstance()->SetButtonState(2, 1, 0);
            MenuManager::GetInstance()->SetButtonState(3, 1, 0);
            MenuManager::GetInstance()->SetButtonState(0, 1, 0);
            MenuManager::GetInstance()->SetButtonState(1, 1, 0);
        }
    }

    void cMultiGameOver::LeaveGame() {
        gGameData->mFloor = 0;
        gCharacterManager->RestoreParty(mLocalId);
        MenuManager::GetInstance()->RefreshFieldMenus();
        if (this->IsMode(Multiplayer::MODE_LOCAL)) {
            Multiplayer::GetInstance()->mMode = Multiplayer::MODE_NONE;
            Multiplayer::GetInstance()->StopLocal(0);
        } else if (this->IsMode(Multiplayer::MODE_WIFI)) {
            Multiplayer::GetInstance()->DisconnectWifi();
        }
    }

    void cMultiGameOver::UpdateTimer() {
        MenuManager::GetInstance()->UpdateTime();
    }

    void cMultiGameOver::UpdateVotes() {
        if (MenuManager::GetInstance()->mTimeLeft == 0) {
            switch (mPage) {
                case 0:
                    mDelay = 0;
                    break;
            }
        }
        if (!mLocalId) {
            if (!(mReady & 1) && mVoted == mPlayers) {
                mReady |= 1;
            }
            for (u32 i = 1; i < 3; ++i) {
                if (Multiplayer::GetInstance()->IsConnected(i) && !(mReady & (1 << i))) {
                    u32 packet = Network::GetInstance()->FindPacket(i, Network::PACKET_VOTE, NULL);
                    if (packet && Network::GetInstance()->ReadVoteReady(packet)) {
                        mReady |= 1 << i;
                    }
                }
            }
            if (mDelay == 501 && mReady == mPlayers) {
                mDelay     = 500;
                mStartTime = OS_GetTick();
                this->ResolveVotes();
            }
            if (mDelay < 501) {
                OSTick elapsed = this->Elapsed();
                Network::GetInstance()->SendCountdown(0, 500 - OS_TicksToMilliSeconds(elapsed));
            }
        } else if ((mVoted & (1 << mLocalId)) && mDelay == 501) {
            u32 packet = Network::GetInstance()->FindPacket(0, Network::PACKET_COUNTDOWN, NULL);
            if (packet) {
                mDelay     = Network::GetInstance()->ReadCountdown(packet);
                mStartTime = OS_GetTick();
                this->ResolveVotes();
            }
        }
        for (u32 i = 0; i < 3; ++i) {
            if (Multiplayer::GetInstance()->IsConnected(i) && i != mLocalId) {
                u32 packet = Network::GetInstance()->FindPacket(i, Network::PACKET_VOTE, NULL);
                if (packet) {
                    mChoices[i] = Network::GetInstance()->ReadVote(packet);
                    if (!(mVoted & (1 << i))) {
                        mVoted |= 1 << i;
                    }
                }
            }
        }
        if (mChoices[mLocalId] != 2) {
            Network *network = Network::GetInstance();
            network->SendVote(mLocalId, mChoices[mLocalId], mVoted == mPlayers);
        }
        if (mDelay < 501) {
            if (mDelay < OS_TicksToMilliSeconds(this->Elapsed())) {
                this->FinishVote();
            }
        }
    }

    void cMultiGameOver::ResolveVotes() {
        u16 retry = 0;
        for (u32 i = 0; i < 3; ++i) {
            if (Multiplayer::GetInstance()->IsConnected(i) && mChoices[i] == 0) {
                retry |= 1 << i;
            }
        }
        for (u32 i = 0; i < 3; ++i) {
            if (Multiplayer::GetInstance()->IsConnected(i)) {
                if (retry == mPlayers) {
                    mChoices[i] = 0;
                } else {
                    mChoices[i] = 1;
                }
            }
        }
    }

    void cMultiGameOver::FinishVote() {
        if (mChoices[mLocalId] == 0) {
            gGameData->mFloor                                      = 0;
            MenuManager::GetInstance()->mTransition                = 8;
            MenuManager::GetInstance()->GetMainMenu()->mNextMenuId = 46;
            MenuManager::GetInstance()->GetMainMenu()->Close();
        } else {
            this->LeaveGame();
            this->SetPage(1);
        }
        MenuManager::GetInstance()->mTimeLimit = 0xffff;
        MenuManager::GetInstance()->ResetTime();
        mVoted = 0;
        mReady = 0;
        mDelay = 501;
    }
} // namespace MultiMenu
