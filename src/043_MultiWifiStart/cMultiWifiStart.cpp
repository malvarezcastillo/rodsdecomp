#include "Graphics/FadeManager.hpp"
#include "Menu/MenuInput.hpp"
#include "Menu/MenuMotion.hpp"
#include "Menu/MenuSizes.hpp"
#include "Menu/MultiStart.hpp"
#include "Sound/SoundManager.hpp"

namespace MultiMenu {
    static const MenuRect sButtons[] = {
        {224, 176, 255, 192}, {60, 48, 195, 72}, {60, 80, 195, 104},
        {60, 112, 195, 136},  {60, 64, 195, 86}, {60, 96, 195, 120},
    };

    class cMultiWifiStart : public cFieldMenuMode {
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
        /* 61F9 */ u8 mBackground;
        /* 61FA */ u8 mLoadedBackground;
        /* 61FB */ u8 mUnk_61FB;
        /* 61FC */ u16 mUnk_61FC;
        /* 61FE */ u16 mPlayers;
        /* 6200 */ u16 mReceived;
        /* 6202 */ u16 mReady;
        /* 6204 */ u16 mDelay;
        /* 6208 */ OSTick mStartTime;
        /* 6210 */ s16 mDotTimer;
        /* 6212 */ MenuMotion mMotion;
        /* 6494 */

        cMultiWifiStart();
        virtual ~cMultiWifiStart();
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
        void SetPage(u8 page);

        enum {
            MULTIPLAYER_LOBBY = false,
            APPEARANCE        = 3
        };
        OSTick Elapsed() const {
            return OS_GetTick() - mStartTime;
        }
        void SetLocalCharacter(u16 id) {
            WifiConnection::GetInstance()->mCharacter = id;
            Multiplayer::GetInstance()->mMode         = Multiplayer::MODE_WIFI;
        }
    };
    CHECK_MENU_SIZE(cMultiWifiStart);

    cMultiWifiStart::cMultiWifiStart() :
        mMessage(40 * gGameData->GetTextCapacityMultiplier()),
        mMessageBuffer(0) {
        mMenuId     = 56;
        mNextMenuId = 56;
        mState      = 0;
    }

    cMultiWifiStart::~cMultiWifiStart() {
        this->Release();
    }

    void cMultiWifiStart::Init() {
        if (mState != 0) {
            return;
        }
        WifiConnection::GetInstance()->mCharacter = 0xFFFF;
        this->InitGraphics();
        this->AllocateScreens();
        this->LoadGraphics();
        mLoadedBackground = 0;
        mUnk_61FB         = 0;
        mUnk_61FC         = 180;
        mDotTimer         = 0;
        mState            = 6;
        this->SetPage(0);
        MenuManager::GetInstance()->mShowLinkLevel = true;
    }

    typedef cMultiWifiStart StartMenu;
} // namespace MultiMenu

#include "Menu/MultiStartGraphics.hpp"

namespace MultiMenu {
    s32 cMultiWifiStart::Update(fx32 step) {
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
                    case 8:
                        break;
                    case 1:
                    case 2:
                        if (Multiplayer::GetInstance()->GetWifi()->mConnected) {
                            u16 id;
                            GameData *game     = gGameData;
                            Network *network   = Network::GetInstance();
                            Multiplayer *multi = Multiplayer::GetInstance();
                            SetPage(APPEARANCE);
                            id = 0;
                            if (Multiplayer::GetInstance()) {
                                id = Multiplayer::GetInstance()->GetLocalId();
                            }
                            network->SetLocalId(id);
                            MI_CpuClear8(game->GetUnit(16), sizeof(cUnit));
                            MI_CpuClear8(game->GetUnit(17), sizeof(cUnit));
                            MI_CpuClear8(game->GetUnit(18), sizeof(cUnit));
                            mPlayers = multi->GetAidBitmap();
                            ResetExchange(*this);
                            mStartTime = 0;
                        }
                        break;
                    case APPEARANCE:
                        ExchangeAppearance(*this);
                        break;
                    case 4:
                        ExchangeStats(*this);
                        break;
                    case 5:
                        ExchangeAbilities(*this);
                        break;
                    case 6:
                        ExchangeEquipment<cMultiWifiStart, 0>(*this);
                        break;
                    case 7:
                        ExchangeEquipment<cMultiWifiStart, 4>(*this);
                        break;
                }
                break;
        }
        return 56;
    }

    u8 cMultiWifiStart::HandleTouch(MenuTouch *touch, u8 result) {
        GameData *game     = gGameData;
        Multiplayer *multi = Multiplayer::GetInstance();
        if (FadeManager::GetInstance()->mFading) {
            return 0;
        }
        if (mMotion.mSlots[0].type == 4 || mMotion.mSlots[1].type == 4 || mMotion.mSlots[2].type == 4) {
            return 0;
        }
        if (this->CheckButton(touch, 0, &result)) {
            WifiConnection::GetInstance()->mCharacter = 0xFFFF;
            if (mPage == 0) {
                ChangeMainMenu(53);
            } else {
                this->SetPage(0);
                multi->DisconnectWifi();
            }
            gSoundManager->PlaySound(1);
            return result;
        }
        if (mPage == 0 && this->CheckButton(touch, 4, &result)) {
            WifiConnection::GetInstance()->mCharacter = 0xFFFF;
            this->SetPage(1);
            multi->StartWifiMatching(0);
            gSoundManager->PlaySound(0);
            return result;
        }
        if (mPage == 0 && game->GetFriendCount() && this->CheckButton(touch, 5, &result)) {
            WifiConnection::GetInstance()->mCharacter = 0xFFFF;
            this->SetPage(2);
            multi->StartWifiMatching(1);
            gSoundManager->PlaySound(0);
            return result;
        }
        return result;
    }

    s32 cMultiWifiStart::Draw() {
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

    void cMultiWifiStart::DrawText() {
        mMessage.SetMessage(185);
        this->DrawMessage(mText, 32, 1, &mMessage, false, 10, 2, 0, 0);
        if (mPage == 0) {
            if (mMotion.mSlots[0].type != 4) {
                mMessage.SetMessage(89);
                this->DrawMessage(mText, 32, 0, &mMessage, false, 70, 70, 0, 0);
            }
            if (mMotion.mSlots[1].type != 4) {
                mMessage.SetMessage(90);
                this->DrawMessage(mText, 32, 0, &mMessage, false, 70, 102, 0, 0);
            }
        } else {
            mMessage.Format(gGameData->mLoginName);
            this->DrawMessage(mText, 32, 0, &mMessage, false, 64, 54, 0, 0);
            s16 y;
            u8 i;
            s32 count = Multiplayer::GetInstance()->GetWifi()->GetNumConnectionHost();
            mDotTimer = (mDotTimer + 1) % 120;
            for (i = 1; i < 3; ++i) {
                y = 54 + 32 * i;
                if (i < count) {
                    mMessage.SetMessage(86);
                    this->DrawMessage(mText, 32, 0, &mMessage, false, 64, y, 0, 0);
                } else {
                    mMessage.SetMessage(84);
                    this->DrawMessage(mText, 32, 0, &mMessage, false, 64, y, 0, 0);
                    mMessage.SetMessage(85);
                    if (mDotTimer > 30) {
                        this->DrawMessage(mText, 32, 0, &mMessage, false, 128, y, 0, 0);
                    }
                    if (mDotTimer > 60) {
                        this->DrawMessage(mText, 32, 0, &mMessage, false, 144, y, 0, 0);
                    }
                    if (mDotTimer > 90) {
                        this->DrawMessage(mText, 32, 0, &mMessage, false, 160, y, 0, 0);
                    }
                }
            }
        }
    }

    void cMultiWifiStart::DrawButtons() {
        s32 sequence = MenuManager::GetInstance()->GetButtonState(0);
        DrawMainCell(&mCells, &mAnimations, 224, 176, mObjChars, mObjPalette, 2, (u8) sequence, 0);
        if (mPage == 0) {
            s16 y    = mMotion.mSlots[0].y + 64;
            sequence = MenuManager::GetInstance()->GetButtonState(4) ? 113 : 112;
            DrawMainCell(&mCells, &mAnimations, 60, y, mObjChars, mObjPalette, 2, (u8) sequence, 0);
            y = mMotion.mSlots[1].y + 96;
            if (gGameData->GetFriendCount() == 0) {
                sequence = 114;
            } else {
                sequence = MenuManager::GetInstance()->GetButtonState(5) ? 113 : 112;
            }
            DrawMainCell(&mCells, &mAnimations, 60, y, mObjChars, mObjPalette, 2, (u8) sequence, 0);
        }
    }

    void cMultiWifiStart::VBlank(s32 arg) {
        CopyMainGraphics(*this);
        if (mLoadedBackground != mBackground) {
            cBuffer buffer(0);
            switch (mBackground) {
                case 0:
                    buffer.Load(gGameData->Get2DPath("/down_menu/bg/sis1980_muts_bg1_nsc.bin"));
                    break;
                case 1:
                    buffer.Load(gGameData->Get2DPath("/down_menu/bg/sis1987_nabo_bg1_nsc.bin"));
                    break;
                default:
                    return;
            }
            cNsc file(buffer.mData);
            CopyBgScreen(file, mBg2, mBg2Chars, mBgPalette, 2, false);
            mLoadedBackground = mBackground;
        }
    }

    void cMultiWifiStart::Release() {
        this->FreeGraphics();
        DeleteCharacters();
    }

    void cMultiWifiStart::FreeGraphics() {
        FreeMainGraphics(*this);
    }

    void cMultiWifiStart::ClearText() {
        MI_CpuClearFast(mText, sizeof(mText));
    }

    bool cMultiWifiStart::HitButton(MenuTouch *touch, u8 index) {
        return HitMenuButton(sButtons, touch, index);
    }

    bool cMultiWifiStart::CheckButton(MenuTouch *touch, u8 index, u8 *result) {
        return CheckMenuButton(*this, touch, index, result);
    }

    bool cMultiWifiStart::CancelButton(MenuTouch *touch, u8 index) {
        return CancelMenuButton(*this, sButtons, touch, index);
    }

    void cMultiWifiStart::LoadPalette(cNtrPltRamBlk *block, const char *path) {
        LoadMainPalette(block, path);
    }

    void cMultiWifiStart::ResetButtons() {
        if (MenuManager::GetInstance()->mButtonsEnabled) {
            MenuManager::GetInstance()->mPressedButton = 0xFF;
            MenuManager::GetInstance()->SetButtonState(0, 1, 0);
            MenuManager::GetInstance()->SetButtonState(1, 1, 0);
            MenuManager::GetInstance()->SetButtonState(2, 1, 0);
            MenuManager::GetInstance()->SetButtonState(3, 1, 0);
            MenuManager::GetInstance()->SetButtonState(4, 1, 0);
            MenuManager::GetInstance()->SetButtonState(5, 1, 0);
        }
    }

    void cMultiWifiStart::SetPage(u8 page) {
        mPage                                             = page;
        MenuManager::GetInstance()->GetSubMenu()->mRedraw = true;
        switch (mPage) {
            case 0:
                mMotion.MoveY(4, -16, 6, 0, 0, true);
                mMotion.MoveY(4, -48, 6, 0, 1, true);
                MenuManager::GetInstance()->mFieldTextId = 27;
                mBackground                              = 0;
                break;
            case 1:
                MenuManager::GetInstance()->mFieldTextId = 28;
                mBackground                              = 1;
                break;
            case 2:
                MenuManager::GetInstance()->mFieldTextId = 28;
                mBackground                              = 1;
                break;
            case 3:
            case 4:
            case 5:
            case 6:
            case 7:
            case 8:
                break;
        }
    }

} // namespace MultiMenu

#include "Menu/MultiExchange.hpp"

namespace MultiMenu {
    template void ExchangeAppearance(cMultiWifiStart &);
    template void ExchangeStats(cMultiWifiStart &);
    template void ExchangeAbilities(cMultiWifiStart &);
    template void ExchangeEquipment<cMultiWifiStart, 0>(cMultiWifiStart &);
    template void ExchangeEquipment<cMultiWifiStart, 4>(cMultiWifiStart &);
} // namespace MultiMenu
