#include "Graphics/FadeManager.hpp"
#include "Graphics/cG2DCellAnim.hpp"
#include "Menu/MenuInput.hpp"
#include "Menu/MultiMenu.hpp"
#include "Network/Network.hpp"
#include "Script/CFlag.hpp"
#include "Sound/SoundManager.hpp"
#include "System/SaveManager.hpp"

extern "C" void func_0207b974();

namespace MultiMenu {
    struct LinkMessages {
        /* 00 */ s32 id[14];
        /* 38 */
    };
    static const LinkMessages sMessages = {{65, 68, 69, 74, 75, 77, 78, 71, 72, 66, 67, 70, 73, 76}};
    static const MenuRect sButtons[]    = {{64, 144, 112, 168}, {144, 144, 192, 168}};

    class cMultiWifiLink : public cFieldMenuMode {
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
        /* 610C */ cG2DCellAnim mNext;
        /* 6178 */ cG2DCellAnim mWaiting;
        /* 61E4 */ cNtrPltRamBlk mBgPalette;
        /* 6204 */ cNtrBgScrVrmBlk mBg1;
        /* 6230 */ cNtrBgChrVrmBlk mBg2Chars;
        /* 6254 */ cNtrBgScrVrmBlk mBg2;
        /* 6280 */ cNtrBgChrVrmBlk mBg3Chars;
        /* 62A4 */ cNtrBgScrVrmBlk mBg3;
        /* 62D0 */ u8 mStep;
        /* 62D1 */ u8 mSaveError;
        /* 62D4 */

        explicit cMultiWifiLink(s32 mode);
        virtual ~cMultiWifiLink();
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
        void DrawText();
        void DrawButtons();
        void ClearText();
        void LoadPalette(cNtrPltRamBlk *block, const char *path);
        bool CheckButton(MenuTouch *touch, u8 index, u8 *result);
        void SetStep(u8 step);
        void InitWifi();
        void CheckUserData();
        void CheckProfile();
        void CheckConsole();
        void ResetProfile();
        void WaitForLink();
        void WaitForDisconnect();
        void CheckName();
        void WaitForProfileSave();
        void WaitForFriendSave();
        void ShowSaveError();
        void Halt();

        static bool IsProfileDirty(DWCUserData *user) {
            return Multiplayer::GetInstance()->GetWifi()->IsDirty(user);
        }
        void StartSave() {
            data_020ddb30->SavePartyPositions();
            if (data_020ddb30->mSaveSlot == 0) {
                SaveManager::GetInstance()->Start(2);
            } else {
                SaveManager::GetInstance()->Start(4);
            }
        }
        void Connect() {
            this->SetStep(12);
            GameData *data     = data_020ddb30;
            Multiplayer *multi = Multiplayer::GetInstance();
            DWCUserData *user  = data->GetWifiUser();
            multi->ConnectWifi(user, data->GetFriends(), 20);
        }
    };

    cMultiWifiLink::cMultiWifiLink(s32 mode) :
        mMessage(200 * data_020ddb30->GetTextCapacityMultiplier()),
        mMessageBuffer(0) {
        if (mode == 0) {
            mStep = 0;
        } else if (mode == 1) {
            mStep = 22;
        } else if (mode == 2) {
            mStep = 14;
            Multiplayer::GetInstance()->CloseWifi();
        }
        mSaveError  = 0;
        mMenuId     = 55;
        mNextMenuId = 55;
        mState      = 0;
    }

    cMultiWifiLink::~cMultiWifiLink() {
        this->Release();
    }

    void cMultiWifiLink::Init() {
        if (mState != 0) {
            return;
        }
        this->InitGraphics();
        this->AllocateScreens();
        this->LoadGraphics();
        mState = 6;
        this->SetStep(mStep);
        MenuManager::GetInstance()->mShowLinkLevel = true;
    }

    void cMultiWifiLink::InitGraphics() {
        InitMainGraphics();
    }

    void cMultiWifiLink::AllocateScreens() {
        AllocateMainScreens(*this);
    }

    void cMultiWifiLink::LoadGraphics() {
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

        mNext.Init(mCells.mData, mAnimations.mData, NULL);
        mNext.SetSequence(52, true);
        mWaiting.Init(mCells.mData, mAnimations.mData, NULL);
        mWaiting.SetSequence(128, true);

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
            buffer.Load(data_020ddb30->Get2DPath("/down_menu/bg/sis151e_stka_bg1_nsc.bin"));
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
            mMessageBuffer.LoadFile(data_020ddb30->GetLocalizedPath("msg_multiPlay.msg", 0));
            mMessage.SetData(mMessageBuffer.mData);
            mMessage.SetMessage(0);
            mMessage.mLineSpacing = 4;
        }
    }

    s32 cMultiWifiLink::Update(fx32 step) {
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
                mNext.Tick(FX32_ONE);
                mWaiting.Tick(FX32_ONE);
                switch (mStep) {
                    case 0:
                        this->InitWifi();
                        break;
                    case 1:
                        this->CheckUserData();
                        break;
                    case 4:
                        this->WaitForProfileSave();
                        break;
                    case 2:
                        this->CheckProfile();
                        break;
                    case 3:
                        this->CheckConsole();
                        break;
                    case 12:
                        this->WaitForLink();
                        break;
                    case 14:
                        this->WaitForDisconnect();
                        break;
                    case 5:
                        this->CheckName();
                        break;
                    case 6:
                        this->WaitForFriendSave();
                        break;
                    case 7:
                        this->ShowSaveError();
                        break;
                    case 8:
                        this->Halt();
                        break;
                }
                break;
        }
        return 55;
    }

    u8 cMultiWifiLink::HandleTouch(MenuTouch *touch, u8 result) {
        bool check = true;
        if (FadeManager::GetInstance()->mFading) {
            return 0;
        }
        if (touch->flags & MenuTouch::Released) {
            switch (mStep) {
                case 9:
                    this->SetStep(1);
                    break;
                case 10:
                    this->SetStep(5);
                    break;
                case 11:
                    this->SetStep(20);
                    this->ResetButtons();
                    check = false;
                    break;
                case 13:
                    this->SetStep(14);
                    Multiplayer::GetInstance()->CloseWifi();
                    break;
                case 15:
                    if (Multiplayer::GetInstance()->GetWifi()->mChanged || IsProfileDirty(data_020ddb30->GetWifiUser())) {
                        this->SetStep(6);
                        this->StartSave();
                    } else {
                        ChangeMainMenu(51);
                    }
                    break;
                case 16:
                    this->SetStep(17);
                    break;
                case 17:
                    this->SetStep(21);
                    this->ResetButtons();
                    check = false;
                    break;
            }
        }
        if (check && (mStep == 18 || mStep == 19 || mStep == 20 || mStep == 21 || mStep == 22)) {
            if (this->CheckButton(touch, 0, &result)) {
                switch (mStep) {
                    case 21:
                        this->ResetProfile();
                        this->Connect();
                        break;
                    case 19:
                        data_020ddb30->SetWifiSavePending(true);
                        // Fall through.
                    case 18:
                        this->Connect();
                        break;
                    case 20:
                        this->SetStep(16);
                        break;
                    case 22:
                        this->SetStep(14);
                        Multiplayer::GetInstance()->CloseWifi();
                        break;
                }
                data_020ddbd8->PlaySound(0);
            }
            if (this->CheckButton(touch, 1, &result)) {
                switch (mStep) {
                    case 18:
                    case 19:
                    case 20:
                        ChangeMainMenu(51);
                        Multiplayer::GetInstance()->CloseWifi();
                        break;
                    case 21:
                        this->SetStep(11);
                        break;
                    case 22:
                        ChangeMainMenu(56);
                        break;
                }
                data_020ddbd8->PlaySound(1);
            }
        }
        return result;
    }

    s32 cMultiWifiLink::Draw() {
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

    void cMultiWifiLink::DrawText() {
        mMessage.SetMessage(185);
        this->DrawMessage(mText, 32, 1, &mMessage, false, 10, 2, 0, 0);
        LinkMessages messages = sMessages;
        switch (mStep) {
            case 0:
            case 1:
            case 2:
            case 3:
            case 5:
                break;
            case 18:
            case 19:
            case 20:
            case 21:
            case 22: {
                s32 spacing = 24;
                s32 x       = 8;
                if (data_020ddb30->mLanguage == 1) {
                    spacing = 0;
                    x       = 8;
                }
                mMessage.SetMessage(179);
                s32 y = MenuManager::GetInstance()->GetButtonState(0) ? 151 : 150;
                this->DrawMessage(mText, 32, 0, &mMessage, false, 70 + x, y, 0, spacing);
            }
                {
                    s32 x = 0;
                    if (data_020ddb30->mLanguage == 1) {
                        x = 12;
                    }
                    mMessage.SetMessage(180);
                    s32 y = MenuManager::GetInstance()->GetButtonState(1) ? 151 : 150;
                    this->DrawMessage(mText, 32, 0, &mMessage, false, 150 + x, y, 0, 0);
                }
            // Fall through.
            case 9:
            case 10:
            case 11:
            case 12:
            case 13:
            case 14:
            case 15:
            case 16:
            case 17:
                mMessage.SetMessage(messages.id[mStep - 9]);
                this->DrawMessage(mText, 32, 1, &mMessage, false, 27, 33, 0, 0);
                break;
            case 4:
            case 6:
                mMessage.SetMessage(79);
                this->DrawMessage(mText, 32, 1, &mMessage, false, 27, 43, 0, 0);
                break;
            case 7:
            case 8:
                mMessage.SetMessage(80);
                this->DrawMessage(mText, 32, 1, &mMessage, false, 27, 43, 0, 0);
                if (mSaveError == 0) {
                    mMessage.SetMessage(81);
                    this->DrawMessage(mText, 32, 1, &mMessage, false, 27, 67, 0, 0);
                } else if (mSaveError == 1) {
                    mMessage.SetMessage(82);
                    this->DrawMessage(mText, 32, 1, &mMessage, false, 27, 67, 0, 0);
                } else if (mSaveError == 2) {
                    mMessage.SetMessage(83);
                    this->DrawMessage(mText, 32, 1, &mMessage, false, 27, 67, 0, 0);
                }
        }
    }

    void cMultiWifiLink::DrawButtons() {
        switch (mStep) {
            case 0:
            case 1:
            case 2:
            case 3:
            case 7:
            case 8:
                break;
            case 4:
            case 5:
            case 6:
            case 12:
            case 14:
                DrawMainAnimation(mWaiting, 228, 160, mObjChars, mObjPalette, 2);
                break;
            case 9:
            case 10:
            case 11:
            case 13:
            case 15:
            case 16:
            case 17:
                DrawMainAnimation(mNext, 228, 160, mObjChars, mObjPalette, 2);
                break;
            case 18:
            case 19:
            case 20:
            case 21:
            case 22: {
                u16 sequence = MenuManager::GetInstance()->GetButtonState(0) ? 18 : 17;
                u8 palette   = mObjPalette.mFirstPalette;
                u16 tile     = mObjChars.mTileOffset;
                s32 y        = MenuManager::GetInstance()->GetButtonState(0) ? 145 : 144;
                MenuManager::GetInstance()->GetMainOam()->DrawCell(&mCells, &mAnimations, 64, y, tile, palette, 2, sequence,
                                                                   0);
            }
                {
                    u8 palette;
                    u16 sequence = MenuManager::GetInstance()->GetButtonState(1) ? 18 : 17;
                    palette      = mObjPalette.mFirstPalette;
                    u16 tile     = mObjChars.mTileOffset;
                    s32 y        = MenuManager::GetInstance()->GetButtonState(1) ? 145 : 144;
                    MenuManager::GetInstance()->GetMainOam()->DrawCell(&mCells, &mAnimations, 144, y, tile, palette, 2,
                                                                       sequence, 0);
                }
        }
    }

    void cMultiWifiLink::VBlank(s32 arg) {
        CopyMainGraphics(*this);
    }

    void cMultiWifiLink::Release() {
        this->FreeGraphics();
        DeleteCharacters();
    }

    void cMultiWifiLink::FreeGraphics() {
        FreeMainGraphics(*this);
    }

    void cMultiWifiLink::ClearText() {
        MI_CpuClearFast(mText, sizeof(mText));
    }

    bool cMultiWifiLink::HitButton(MenuTouch *touch, u8 index) {
        return HitMenuButton(sButtons, touch, index);
    }

    bool cMultiWifiLink::CheckButton(MenuTouch *touch, u8 index, u8 *result) {
        return CheckMenuButton(*this, touch, index, result);
    }

    bool cMultiWifiLink::CancelButton(MenuTouch *touch, u8 index) {
        return CancelMenuButton(*this, sButtons, touch, index);
    }

    void cMultiWifiLink::LoadPalette(cNtrPltRamBlk *block, const char *path) {
        LoadMainPalette(block, path);
    }

    void cMultiWifiLink::ResetButtons() {
        if (MenuManager::GetInstance()->mUnk_1013) {
            MenuManager::GetInstance()->mPressedButton = 0xFF;
            MenuManager::GetInstance()->SetButtonState(0, 1, 0);
            MenuManager::GetInstance()->SetButtonState(1, 1, 0);
        }
    }

    void cMultiWifiLink::SetStep(u8 step) {
        mStep = step;
    }

    void cMultiWifiLink::InitWifi() {
        Multiplayer::GetInstance()->InitWifi();
        switch (Multiplayer::GetInstance()->GetWifi()->mInitResult) {
            case DWC_INIT_RESULT_NOERROR:
            case DWC_INIT_RESULT_CREATE_USERID:
            case DWC_INIT_RESULT_DESTROY_USERID:
                this->SetStep(1);
                break;
            case DWC_INIT_RESULT_DESTROY_OTHER_SETTING:
                this->SetStep(9);
                break;
        }
    }

    void cMultiWifiLink::CheckUserData() {
        DWCUserData *user = data_020ddb30->GetWifiUser();
        if (!Multiplayer::GetInstance()->GetWifi()->CheckUserData(user)) {
            user = data_020ddb30->GetWifiUser();
            Multiplayer::GetInstance()->GetWifi()->CreateUserData(user);
        }
        user = data_020ddb30->GetWifiUser();
        Multiplayer::GetInstance()->GetWifi()->ReportUserData(user);
        this->SetStep(2);
    }

    void cMultiWifiLink::CheckProfile() {
        DWCUserData *user = data_020ddb30->GetWifiUser();
        if (Multiplayer::GetInstance()->GetWifi()->HasProfile(user)) {
            this->SetStep(3);
        } else {
            this->SetStep(19);
        }
    }

    void cMultiWifiLink::CheckConsole() {
        DWCUserData *user = data_020ddb30->GetWifiUser();
        if (Multiplayer::GetInstance()->GetWifi()->CheckValidConsole(user)) {
            this->SetStep(18);
        } else {
            this->SetStep(11);
            data_020ddb30->SetWifiSavePending(true);
        }
    }

    void cMultiWifiLink::ResetProfile() {
        DWCFriendData friends[20];
        MI_CpuCopy8(data_020ddb30->GetFriends(), friends, sizeof(friends));
        DWCUserData *user = data_020ddb30->GetWifiUser();
        Multiplayer::GetInstance()->GetWifi()->CreateUserData(user);
        user = data_020ddb30->GetWifiUser();
        Multiplayer::GetInstance()->GetWifi()->ReportUserData(user);
        MI_CpuCopy8(friends, data_020ddb30->GetFriends(), sizeof(friends));
        DWCFriendData *data = data_020ddb30->GetFriends();
        for (u32 i = 0; i < 20; ++i) {
            Multiplayer::GetInstance()->GetWifi()->ClearBuddyFlag(&data[i]);
        }
    }

    void cMultiWifiLink::WaitForLink() {
        if (Multiplayer::GetInstance()->GetWifi()->mLoggedIn) {
            if (data_020ddb30->IsWifiSavePending()) {
                data_020ddb30->SetWifiSavePending(false);
                this->SetStep(4);
                DWCUserData *user = data_020ddb30->GetWifiUser();
                Multiplayer::GetInstance()->GetWifi()->ClearDirtyFlag(user);
                this->StartSave();
            } else {
                this->SetStep(5);
            }
        }
    }

    void cMultiWifiLink::WaitForDisconnect() {
        if (!Multiplayer::GetInstance()->GetWifi()->mLoggedIn) {
            data_020ddb30->CompactFriends();
            this->SetStep(15);
        }
    }

    void cMultiWifiLink::CheckName() {
        switch (Multiplayer::GetInstance()->GetWifi()->mNameCheck) {
            case DWC_INGAMESN_NOT_CHECKED:
                break;
            case DWC_INGAMESN_VALID:
                ChangeMainMenu(56);
                break;
            case DWC_INGAMESN_INVALID:
                this->SetStep(13);
                break;
        }
    }

    void cMultiWifiLink::WaitForProfileSave() {
        SaveManager::GetInstance()->Update();
        if (SaveManager::GetInstance()->mOperation != SaveManager::IDLE) {
            return;
        }
        switch (SaveManager::GetInstance()->mResult) {
            case SaveManager::SUCCESS:
                this->SetStep(10);
                break;
            case SaveManager::FAILURE:
                mSaveError = 0;
                this->SetStep(7);
                break;
            case SaveManager::ERROR:
                mSaveError = 0;
                this->SetStep(7);
                break;
            case SaveManager::TIMEOUT:
                mSaveError = 1;
                this->SetStep(7);
                break;
            case SaveManager::NO_RESPONSE:
                mSaveError = 2;
                this->SetStep(7);
                break;
        }
    }

    void cMultiWifiLink::WaitForFriendSave() {
        SaveManager::GetInstance()->Update();
        if (SaveManager::GetInstance()->mOperation != SaveManager::IDLE) {
            return;
        }
        switch (SaveManager::GetInstance()->mResult) {
            case SaveManager::SUCCESS:
                ChangeMainMenu(51);
                break;
            case SaveManager::FAILURE:
                mSaveError = 0;
                this->SetStep(7);
                break;
            case SaveManager::ERROR:
                mSaveError = 0;
                this->SetStep(7);
                break;
            case SaveManager::TIMEOUT:
                mSaveError = 1;
                this->SetStep(7);
                break;
            case SaveManager::NO_RESPONSE:
                mSaveError = 2;
                this->SetStep(7);
                break;
        }
    }

    void cMultiWifiLink::ShowSaveError() {
        this->SetStep(8);
    }
    void cMultiWifiLink::Halt() {
        func_0207b974();
    }
} // namespace MultiMenu
