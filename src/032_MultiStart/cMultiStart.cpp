#include "Graphics/FadeManager.hpp"
#include "Menu/MenuInput.hpp"
#include "Menu/MenuMotion.hpp"
#include "Menu/MenuSizes.hpp"
#include "Menu/MultiStart.hpp"
#include "Script/CFlag.hpp"
#include "Sound/SoundManager.hpp"

namespace MultiMenu {
    static const MenuRect sButtons[] = {
        {224, 176, 255, 192}, {104, 148, 152, 172}, {60, 48, 195, 72},  {60, 80, 195, 104},
        {60, 112, 195, 136},  {60, 64, 195, 86},    {60, 96, 195, 120},
    };

    class cMultiStart : public cFieldMenuMode {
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
        /* 61F9 */ bool mStartRequested;
        /* 61FA */ bool mParent;
        /* 61FC */ u16 mPlayers;
        /* 61FE */ u16 mReceived;
        /* 6200 */ u16 mReady;
        /* 6204 */ u32 mBlink;
        /* 6208 */ u16 mDelay;
        /* 620A */ s16 mDotTimer;
        /* 620C */ MenuMotion mMotion;
        /* 648C */ OSTick mStartTime;
        /* 6494 */ u16 mLocalId;
        /* 6498 */

        cMultiStart();
        virtual ~cMultiStart();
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
        void UpdatePlayers();
        void SetPlayerName(u32 id, const char *name, bool connected);
        void ResetPlayers() {
            mPlayers  = 0;
            mReceived = 0;
            mReady    = 0;
            mBlink    = 0;
        }
        void ShowPlayers() {
            mMotion.MoveY(4, 0, 6, 0, 0, true);
            mMotion.MoveY(4, -32, 6, 0, 1, true);
            mMotion.MoveY(4, -64, 6, 0, 2, true);
        }
        void SetPage(u8 page);

        enum {
            MULTIPLAYER_LOBBY = false,
            APPEARANCE        = 4
        };
        OSTick Elapsed() const {
            OSTick now = OS_GetTick();
            return mStartTime > now ? now + mStartTime : now - mStartTime;
        }
        void SetLocalCharacter(u16 id) {
            LocalWireless::GetInstance()->mCharacter = id;
        }
    };
    CHECK_MENU_SIZE(cMultiStart);

    cMultiStart::cMultiStart() :
        mMessage(40 * gGameData->GetTextCapacityMultiplier()),
        mMessageBuffer(0) {
        mStartTime  = OS_GetTick();
        mMenuId     = 45;
        mNextMenuId = 45;
        mState      = 0;
    }

    cMultiStart::~cMultiStart() {
        this->Release();
    }

    void cMultiStart::Init() {
        if (mState != 0) {
            return;
        }
        this->InitGraphics();
        this->AllocateScreens();
        this->LoadGraphics();
        Multiplayer::CreateLocal();
        LocalWireless::GetInstance()->mCharacter = 0xFFFF;
        Multiplayer::GetInstance()->ClearBuffers(1);
        u16 id                = Multiplayer::GetLocalPlayerId();
        Multiplayer *receiver = Multiplayer::GetInstance();
        Multiplayer *sender   = Multiplayer::GetInstance();
        Network::GetInstance()->Init(false, true, id, sender->GetSendBuffer(), receiver->GetReceiveBuffer(0));
        mState          = 6;
        mStartRequested = false;
        this->ResetPlayers();
        mDotTimer = 0;
        mLocalId  = Multiplayer::GetLocalPlayerId();
        if (Multiplayer::GetInstance()->GetLocalError() == 1) {
            Multiplayer::GetInstance()->SetLocalError(0);
            MI_CpuClear8(gGameData->GetUnit(16), sizeof(cUnit));
            MI_CpuClear8(gGameData->GetUnit(17), sizeof(cUnit));
            MI_CpuClear8(gGameData->GetUnit(18), sizeof(cUnit));
            this->SetPage(0);
        } else {
            if (Multiplayer::GetInstance()->GetLocalError() == 2) {
                Multiplayer::GetInstance()->SetLocalError(0);
            }
            this->SetPage(0);
        }
        MenuManager::GetInstance()->mShowLinkLevel = true;
    }

    typedef cMultiStart StartMenu;
} // namespace MultiMenu

#include "Menu/MultiStartGraphics.hpp"

namespace MultiMenu {
    s32 cMultiStart::Update(fx32 step) {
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
                    case 9:
                        break;
                    case 1:
                        if (Multiplayer::GetInstance()->GetLocal()->IsSharing()) {
                            if (Multiplayer::GetInstance()->GetAidBitmap() & ~1) {
                                this->SetPage(3);
                                mLocalId = Multiplayer::GetLocalPlayerId();
                            }
                        } else {
                            u16 info[42] = {};
                            MI_CpuCopy8(gGameData->mLoginName, info, 28);
                            Multiplayer::GetInstance()->StartLocal(mParent, info);
                        }
                        mBlink = (mBlink + 1) % 60;
                        break;
                    case 2:
                        if (Multiplayer::GetInstance()->GetLocal()->IsSharing()) {
                            this->SetPage(3);
                            mLocalId = Multiplayer::GetLocalPlayerId();
                        } else if (Multiplayer::GetInstance()->GetLocal()->IsStopped()) {
                            this->SetPage(0);
                            this->ResetPlayers();
                        } else {
                            Multiplayer::GetInstance()->StartLocal(mParent, NULL);
                        }
                        break;
                    case 3:
                        this->UpdatePlayers();
                        break;
                    case APPEARANCE:
                        ExchangeAppearance(*this);
                        break;
                    case 5:
                        ExchangeStats(*this);
                        break;
                    case 6:
                        ExchangeAbilities(*this);
                        break;
                    case 7:
                        ExchangeEquipment<cMultiStart, 0>(*this);
                        break;
                    case 8:
                        ExchangeEquipment<cMultiStart, 4>(*this);
                        break;
                }
                break;
        }
        return 45;
    }

    u8 cMultiStart::HandleTouch(MenuTouch *touch, u8 result) {
        char name[27]               = {};
        u8 ssid[WM_SIZE_CHILD_SSID] = {};
        GameData *game              = GetGameData();
        if (FadeManager::GetInstance()->mFading) {
            return 0;
        }
        if (mMotion.mSlots[0].type == 4 || mMotion.mSlots[1].type == 4 || mMotion.mSlots[2].type == 4) {
            return 0;
        }
        if (this->HitButton(touch, 0)) {
            if ((touch->flags & MenuTouch::Down) && !(touch->flags & MenuTouch::Held)) {
                MenuManager::GetInstance()->SetButtonState(0, 1, 1);
                MenuManager::GetInstance()->mPressedButton = 0;
                result                                     = 1;
            }
            if ((touch->flags & MenuTouch::Released) && MenuManager::GetInstance()->mPressedButton == 0) {
                switch (mPage) {
                    case 0:
                    case 9:
                        MenuManager::GetInstance()->mShowLinkLevel = false;
                        MenuManager::GetInstance()->SetButtonState(0, 1, 0);
                        MenuManager::GetInstance()->mTransition                = 7;
                        MenuManager::GetInstance()->GetSubMenu()->mNextMenuId  = 0;
                        MenuManager::GetInstance()->GetSubMenu()->mState       = 7;
                        MenuManager::GetInstance()->GetMainMenu()->mNextMenuId = 10;
                        MenuManager::GetInstance()->GetMainMenu()->mState      = 7;
                        gFieldController->SetMode(FieldController::MODE_FIELD);
                        game->mMode            = 7;
                        game->mMultiplayerMode = Multiplayer::MODE_NONE;
                        Multiplayer::DestroyLocal();
                        Network::GetInstance()->Init(true, false, 0, NULL, NULL);
                        game->mFlags->Set(GameData::FLAG_RETURN_TO_TOWER_LOBBY);
                        gSoundManager->PlaySound(1);
                        break;
                    case 1:
                    case 2:
                    case 3:
                        if (mPage < 3) {
                            Multiplayer::GetInstance()->mMode = Multiplayer::MODE_NONE;
                            Multiplayer::GetInstance()->StopLocal(0);
                            EnableMenuButton(0);
                            this->SetPage(0);
                            this->ResetPlayers();
                            gSoundManager->PlaySound(1);
                        }
                        break;
                    case 4:
                    case 5:
                    case 6:
                    case 7:
                    case 8:
                        break;
                }
            }
        }
        if (mPage == 0) {
            for (s32 i = 0; i < 2; ++i) {
                if (this->HitButton(touch, i + 5)) {
                    if ((touch->flags & MenuTouch::Down) && !(touch->flags & MenuTouch::Held)) {
                        MenuManager::GetInstance()->mPressedButton = i + 5;
                        MenuManager::GetInstance()->SetButtonState(i + 5, 1, 1);
                        result = 1;
                    }
                    if ((touch->flags & MenuTouch::Released) && MenuManager::GetInstance()->mPressedButton == i + 5) {
                        LocalWireless::GetInstance()->mCharacter = 0xFFFF;
                        MenuManager::GetInstance()->SetButtonState(i + 5, 1, 0);
                        mParent  = false;
                        s32 page = 2;
                        MI_CpuClear8(game->GetUnit(16), sizeof(cUnit));
                        MI_CpuClear8(game->GetUnit(17), sizeof(cUnit));
                        MI_CpuClear8(game->GetUnit(18), sizeof(cUnit));
                        if (i == 0) {
                            mParent = true;
                            page    = 1;
                            this->SetPlayerName(0, game->mLoginName, true);
                        }
                        Multiplayer::GetInstance()->InitLocal();
                        Multiplayer::GetInstance()->mMode = Multiplayer::MODE_LOCAL;
                        this->SetPage(page);
                        gSoundManager->PlaySound(0);
                    }
                }
            }
        } else if (mPage == 2) {
            if (!mParent) {
                for (s32 i = 0; i < 3; ++i) {
                    if (this->HitButton(touch, i + 2)) {
                        if ((touch->flags & MenuTouch::Down) && !(touch->flags & MenuTouch::Held)) {
                            MenuManager::GetInstance()->mPressedButton = i + 2;
                            MenuManager::GetInstance()->SetButtonState(i + 2, 1, 1);
                            result = 1;
                        }
                        if ((touch->flags & MenuTouch::Released) && MenuManager::GetInstance()->mPressedButton == i + 2) {
                            MenuManager::GetInstance()->SetButtonState(i + 2, 1, 0);
                            if (Multiplayer::GetInstance()->GetLocal()->IsParentFound(i)) {
                                MI_CpuCopy8(game->mLoginName, ssid, 4);
                                Multiplayer::GetInstance()->ConnectLocal(i, ssid);
                                WMBssDesc *parent = Multiplayer::GetInstance()->GetLocal()->GetParent(i);
                                MI_CpuClear8(name, sizeof(name));
                                if (parent->gameInfo.userGameInfo[0]) {
                                    MI_CpuCopy8(parent->gameInfo.userGameInfo, name, sizeof(name));
                                }
                                strcpy(game->GetUnit(16)->mName, name);
                                gSoundManager->PlaySound(0);
                            } else {
                                gSoundManager->PlaySound(2);
                            }
                        }
                    }
                }
            }
        } else if (mPage == 3 && Multiplayer::GetLocalPlayerId() == 0 && Multiplayer::GetInstance()->GetLinkLevel()) {
            if (this->HitButton(touch, 1)) {
                if ((touch->flags & MenuTouch::Down) && !(touch->flags & MenuTouch::Held)) {
                    MenuManager::GetInstance()->mPressedButton = 1;
                    MenuManager::GetInstance()->SetButtonState(1, 1, 1);
                    result = 1;
                }
                if (touch->flags & MenuTouch::Released) {
                    MenuManager::GetInstance()->SetButtonState(1, 1, 0);
                    mStartRequested = true;
                    gSoundManager->PlaySound(0);
                }
            }
        }
        return result;
    }

    s32 cMultiStart::Draw() {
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

    void cMultiStart::DrawText() {
        s16 x, y;
        char name[27] = {};
        mMessage.SetMessage(183);
        this->DrawMessage(mText, 32, 1, &mMessage, false, 10, 2, 0, 0);
        switch (mPage) {
            case 0:
                if (mMotion.mSlots[0].type != 4) {
                    mMessage.SetMessage(4);
                    this->DrawMessage(mText, 32, 0, &mMessage, false, 88, 70, 0, 0);
                }
                if (mMotion.mSlots[1].type != 4) {
                    mMessage.SetMessage(5);
                    this->DrawMessage(mText, 32, 0, &mMessage, false, 88, 102, 0, 0);
                }
                break;
            case 1:
                if (mMotion.mSlots[0].type != 4) {
                    mMessage.Format(gGameData->mLoginName);
                    this->DrawMessage(mText, 32, 0, &mMessage, false, 70, 54, 0, 0);
                }
                if (mParent) {
                    s32 spacing = 24;
                    if (gGameData->mLanguage == 1) {
                        spacing = 0;
                    }
                    mMessage.SetMessage(6);
                    this->DrawMessage(mText, 32, 0, &mMessage, false, 110, 154, 0, spacing);
                }
                break;
            case 2:
                mDotTimer = (mDotTimer + 1) % 120;
                for (u32 i = 0; i < 3; ++i) {
                    if (mMotion.mSlots[(s16) i].type != 4) {
                        x = sButtons[i + 2].left + 10;
                        y = sButtons[i + 2].top + 6;
                        if (Multiplayer::GetInstance()->GetLocal()->IsParentFound(i)) {
                            WMBssDesc *parent = Multiplayer::GetInstance()->GetLocal()->GetParent(i);
                            MI_CpuCopy8(parent->gameInfo.userGameInfo, name, sizeof(name));
                            mMessage.Format(name);
                            this->DrawMessage(mText, 32, 0, &mMessage, false, x, y, 0, 0);
                        } else {
                            mMessage.SetMessage(84);
                            this->DrawMessage(mText, 32, 0, &mMessage, false, x, y, 0, 0);
                            mMessage.SetMessage(85);
                            if (mDotTimer > 30) {
                                this->DrawMessage(mText, 32, 0, &mMessage, false, x + 64, y, 0, 0);
                            }
                            if (mDotTimer > 60) {
                                this->DrawMessage(mText, 32, 0, &mMessage, false, x + 80, y, 0, 0);
                            }
                            if (mDotTimer > 90) {
                                this->DrawMessage(mText, 32, 0, &mMessage, false, x + 96, y, 0, 0);
                            }
                        }
                    }
                }
                break;
            case 3:
            case 4:
            case 5:
            case 6:
            case 7:
            case 8:
                for (u32 i = 0; i < 3; ++i) {
                    if (mMotion.mSlots[(s16) i].type != 4) {
                        mMessage.Format(gGameData->GetUnit(i + 16)->mName);
                        this->DrawMessage(mText, 32, 0, &mMessage, false, (s16) (sButtons[i + 2].left + 10),
                                          (s16) (sButtons[i + 2].top + 6), 0, 0);
                    }
                }
                if (mParent) {
                    s32 spacing = 24;
                    if (gGameData->mLanguage == 1) {
                        spacing = 0;
                    }
                    mMessage.SetMessage(6);
                    s32 y = MenuManager::GetInstance()->GetButtonState(1) ? 155 : 154;
                    this->DrawMessage(mText, 32, 0, &mMessage, false, 110, y, 0, spacing);
                }
                break;
            case 9:
                break;
        }
        if (mPage != 0 && mPage != 2 && mPage != 9) {
            s32 offset = 0;
            if (gGameData->mLanguage == 1) {
                offset = 8;
            }
            s32 index = mLocalId + 2;
            mMessage.SetMessage(187);
            this->DrawMessage(mText, 32, 0, &mMessage, false, (s16) (sButtons[index].left - 52 + offset),
                              (s16) (sButtons[index].top + 6), 0, 0);
        }
    }

    void cMultiStart::DrawButtons() {
        u8 sequence = MenuManager::GetInstance()->GetButtonState(0);
        if (mPage >= 3) {
            sequence = 121;
        }
        DrawMainCell(&mCells, &mAnimations, 224, 176, mObjChars, mObjPalette, 2, sequence, 0);
        if (mPage == 0) {
            s16 y = mMotion.mSlots[0].y + 64;
            DrawMainCell(&mCells, &mAnimations, 63, y, mObjChars, mObjPalette, 2, 119, 0);
            y = mMotion.mSlots[1].y + 96;
            DrawMainCell(&mCells, &mAnimations, 63, y, mObjChars, mObjPalette, 2, 119, 0);
            y        = mMotion.mSlots[0].y + 64;
            sequence = MenuManager::GetInstance()->GetButtonState(5) ? 113 : 112;
            DrawMainCell(&mCells, &mAnimations, 60, y, mObjChars, mObjPalette, 2, sequence, 0);
            y        = mMotion.mSlots[1].y + 96;
            sequence = MenuManager::GetInstance()->GetButtonState(6) ? 113 : 112;
            DrawMainCell(&mCells, &mAnimations, 60, y, mObjChars, mObjPalette, 2, sequence, 0);
        } else {
            for (s32 i = 0; i < 3; ++i) {
                u8 palette;
                u16 tile;
                u8 button;
                s16 x = sButtons[i + 2].left;
                s16 y = sButtons[i + 2].top + mMotion.mSlots[(s16) i].y;
                if ((mPage == 1 || mPage == 3) && i == Multiplayer::GetLocalPlayerId()) {
                    button = mBlink > 30 ? 113 : 112;
                } else if (mPage == 2) {
                    bool pressed = false;
                    if (MenuManager::GetInstance()->GetButtonState(i + 2) &&
                        Multiplayer::GetInstance()->GetLocal()->IsParentFound(i)) {
                        pressed = true;
                    }
                    button = pressed ? 113 : 112;
                } else {
                    button = Multiplayer::GetInstance()->IsConnected(i) ? 112 : 114;
                }
                palette = mObjPalette.mFirstPalette;
                tile    = mObjChars.mTileOffset;
                MenuManager::GetInstance()->GetMainOam()->DrawCell(&mCells, &mAnimations, x, y, tile, palette, 2, button, 0);
            }
            if (mParent) {
                u8 palette;
                u8 start = mPage < 3 ? 129 : (MenuManager::GetInstance()->GetButtonState(1) ? 18 : 17);
                palette  = mObjPalette.mFirstPalette;
                u16 tile = mObjChars.mTileOffset;
                s32 y    = MenuManager::GetInstance()->GetButtonState(1) ? 149 : 148;
                MenuManager::GetInstance()->GetMainOam()->DrawCell(&mCells, &mAnimations, 104, y, tile, palette, 2, start, 0);
            }
        }
        if (mPage != 0 && mPage != 2 && mPage != 9) {
            u8 palette = mObjPalette.mFirstPalette;
            u16 tile   = mObjChars.mTileOffset;
            s32 index  = mLocalId + 2;
            MenuManager::GetInstance()->GetMainOam()->DrawCell(&mCells, &mAnimations, sButtons[index].left - 58,
                                                               sButtons[index].top, tile, palette, 2, 130, 0);
        }
    }

    void cMultiStart::VBlank(s32 arg) {
        CopyMainGraphics(*this);
    }

    void cMultiStart::Release() {
        this->FreeGraphics();
        DeleteCharacters();
    }

    void cMultiStart::FreeGraphics() {
        FreeMainGraphics(*this);
    }

    void cMultiStart::ClearText() {
        MI_CpuClearFast(mText, sizeof(mText));
    }

    bool cMultiStart::HitButton(MenuTouch *touch, u8 index) {
        return HitMenuButton(sButtons, touch, index);
    }

    bool cMultiStart::CancelButton(MenuTouch *touch, u8 index) {
        return CancelMenuButton(*this, sButtons, touch, index);
    }

    void cMultiStart::LoadPalette(cNtrPltRamBlk *block, const char *path) {
        LoadMainPalette(block, path);
    }

    void cMultiStart::ResetButtons() {
        if (MenuManager::GetInstance()->mButtonsEnabled) {
            MenuManager::GetInstance()->mPressedButton = 0xFF;
            EnableMenuButton(1);
            EnableMenuButton(0);
            EnableMenuButton(2);
            EnableMenuButton(3);
            EnableMenuButton(4);
            EnableMenuButton(5);
            EnableMenuButton(6);
        }
    }

    void cMultiStart::SetPage(u8 page) {
        mPage                                             = page;
        MenuManager::GetInstance()->GetSubMenu()->mRedraw = true;
        switch (mPage) {
            case 0:
                mMotion.MoveY(4, -16, 6, 0, 0, true);
                mMotion.MoveY(4, -48, 6, 0, 1, true);
                MenuManager::GetInstance()->mFieldTextId = 0;
                break;
            case 1:
                this->ShowPlayers();
                MenuManager::GetInstance()->mFieldTextId = 1;
                break;
            case 2:
                this->ShowPlayers();
                MenuManager::GetInstance()->mFieldTextId = 3;
                break;
            case 3:
                if (mParent) {
                    MenuManager::GetInstance()->mFieldTextId = 2;
                } else {
                    this->ShowPlayers();
                    MenuManager::GetInstance()->mFieldTextId = 4;
                }
                break;
            case 4:
            case 5:
            case 6:
            case 7:
            case 8:
            case 9:
                break;
        }
    }

    void cMultiStart::UpdatePlayers() {
        u32 offset;
        mBlink = (mBlink + 1) % 60;
        for (u32 i = 0; i < 3; ++i) {
            offset = Network::GetInstance()->FindPacket(i, Network::PACKET_PLAYER, NULL);
            if (Multiplayer::GetInstance()->IsConnected(i)) {
                if (offset) {
                    if (i == 0) {
                        if (Network::GetInstance()->ReadStartRequested(offset)) {
                            this->SetPage(APPEARANCE);
                            Multiplayer::GetInstance()->SetLocalEntry(false);
                            u16 id = Multiplayer::GetLocalPlayerId();
                            Network::GetInstance()->SetLocalId(id);
                            mPlayers = Multiplayer::GetInstance()->GetAidBitmap();
                            ResetExchange(*this);
                            return;
                        }
                        if (Multiplayer::GetLocalPlayerId() != 0) {
                            u16 players = Network::GetInstance()->ReadAidBitmap(offset);
                            if (players != Multiplayer::GetInstance()->GetAidBitmap()) {
                                Multiplayer::GetInstance()->GetLocal()->SetAidBitmap(players);
                            }
                        }
                    } else if (i == Multiplayer::GetLocalPlayerId()) {
                        if (STD_CompareString(gGameData->GetUnit(i + 16)->mName, gGameData->mLoginName)) {
                            this->SetPlayerName(i, gGameData->mLoginName, true);
                        }
                    } else {
                        char name[27];
                        Network::GetInstance()->ReadPlayerName(offset, name);
                        if (STD_CompareString(gGameData->GetUnit(i + 16)->mName, name)) {
                            this->SetPlayerName(i, name, true);
                        }
                    }
                }
            } else if (i != 0 && (mReceived & (1 << i))) {
                this->SetPlayerName(i, NULL, false);
            }
        }
        u16 id             = Multiplayer::GetLocalPlayerId();
        Multiplayer *multi = Multiplayer::GetInstance();
        char *name         = gGameData->mLoginName;
        Network::GetInstance()->SendPlayer(id, name, multi->GetAidBitmap(), mStartRequested);
    }
} // namespace MultiMenu

#include "Menu/MultiExchange.hpp"

namespace MultiMenu {
    template void ExchangeAppearance(cMultiStart &);
    template void ExchangeStats(cMultiStart &);
    template void ExchangeAbilities(cMultiStart &);
    template void ExchangeEquipment<cMultiStart, 0>(cMultiStart &);
    template void ExchangeEquipment<cMultiStart, 4>(cMultiStart &);

    void cMultiStart::SetPlayerName(u32 id, const char *name, bool connected) {
        cUnit *player = gGameData->GetUnit(id + 16);
        if (connected == true) {
            if (name) {
                strcpy(player->mName, name);
                mReceived |= 1 << id;
            }
        } else {
            MI_CpuClear8(player, sizeof(cUnit));
            mReceived &= ~(1 << id);
        }
    }
} // namespace MultiMenu
