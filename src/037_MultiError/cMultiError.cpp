#include "Character/cCharacter.hpp"
#include "Graphics/FadeManager.hpp"
#include "Graphics/cG2DCellAnim.hpp"
#include "Menu/MenuInput.hpp"
#include "Menu/MultiMenu.hpp"
#include "Network/Network.hpp"
#include "Sound/SoundManager.hpp"

#include <stdio.h>

namespace MultiMenu {
    struct MessageTable {
        /* 00 */ s32 ids[13];
        /* 34 */
    };
    static const MessageTable sErrorMessages = {{43, 44, 45, 46, 47, 48, 49, 50, 51, 52, 53, 54, 55}};

    class cMultiError : public cFieldMenuMode {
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
        /* 61F8 */ cG2DCellAnim mIcon;
    /* 6264 */

        cMultiError();
        virtual ~cMultiError();
        virtual void Init();
        virtual void AllocateScreens();
        virtual void LoadGraphics();
        virtual void FreeGraphics();
        virtual void Release();
        virtual void VBlank(s32 arg);
        virtual s32 Update(fx32 step);
        virtual s32 Draw();
        virtual u8 HandleTouch(MenuTouch *touch, u8 result);

        void InitGraphics();
        void DrawText();
        void DrawIcon();
        void ClearText();
        void LoadPalette(cNtrPltRamBlk *block, const char *path);
        bool GetErrorMessage(u8 index, s32 *id);
    };

    cMultiError::cMultiError() :
        mMessage(120 * data_020ddb30->GetTextCapacityMultiplier()),
        mMessageBuffer(0) {
        mMenuId     = 48;
        mNextMenuId = 48;
        mState      = 0;
    }

    cMultiError::~cMultiError() {
        this->Release();
    }

    void cMultiError::Init() {
        if (mState != 0) {
            return;
        }
        this->InitGraphics();
        this->AllocateScreens();
        this->LoadGraphics();
        mState                                            = 6;
        MenuManager::GetInstance()->mShowLinkLevel        = true;
        MenuManager::GetInstance()->GetSubMenu()->mRedraw = true;
        MenuManager::GetInstance()->mFieldTextId          = 16;
        MenuManager::GetInstance()->mFromLobby            = false;
        G2S_SetBG2Offset(0, 0);

        u16 slot = 0;
        switch (data_020ddb30->mMultiplayerMode) {
            case 0:
                break;
            case 1:
                slot                                     = LocalWireless::GetInstance()->mCharacter;
                LocalWireless::GetInstance()->mCharacter = 0xFFFF;
                break;
            case 2:
                slot                                      = WifiConnection::GetInstance()->mCharacter;
                WifiConnection::GetInstance()->mCharacter = 0xFFFF;
                break;
        }
        if (slot != 0xFFFF) {
            cCharacterManager *characters = data_020ddb08;
            cCharacter *character         = characters->GetCharacter(slot);
            if (character != NULL) {
                character->mStats.Refresh(0xFFFF, 0xFFFF);
                characters->SaveNetworkUnit(slot);
                characters->CopyToLeader(slot);
            }
        }
        if (data_020ddb30->GetDungeonSyncPhase()) {
            data_020ddb30->SetDungeonSyncPhase(GameData::DUNGEON_SYNC_NONE);
        }
    }

    void cMultiError::InitGraphics() {
        InitMainGraphics();
    }

    void cMultiError::AllocateScreens() {
        AllocateMainScreens(*this);
    }

    void cMultiError::LoadGraphics() {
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
        mIcon.Init(mCells.mData, mAnimations.mData, NULL);
        mIcon.SetSequence(52, true);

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
        InitTextMap(mBg1, mTextChars, mTextPalette, 1);
        if (!mMessageBuffer.mData) {
            mMessageBuffer.LoadFile(data_020ddb30->GetLocalizedPath("msg_multiPlay.msg", 0));
            mMessage.SetData(mMessageBuffer.mData);
            mMessage.SetMessage(0);
            mMessage.mLineSpacing = 4;
        }
    }

    s32 cMultiError::Update(fx32 step) {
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
                NNS_G2dTickCellAnimation(&mIcon.mAnimation, FX32_ONE);
                break;
        }
        return 48;
    }

    u8 cMultiError::HandleTouch(MenuTouch *touch, u8 result) {
        s32 i;
        GameData *game = data_020ddb30;
        Multiplayer *multi;
        cCharacterManager *characters = data_020ddb08;
        multi                         = Multiplayer::GetInstance();
        if (FadeManager::GetInstance()->mFading) {
            return 0;
        }
        if (game->mMultiplayerMode == Multiplayer::MODE_WIFI && WifiConnection::GetInstance()->HasFatalError()) {
            data_020ddbd8->StopBgm(0);
            data_020ddbd8->StopSound(0, -1);
            for (i = 0; i < 20; ++i) {
                data_020ddbd8->Update();
                OS_Sleep(16);
            }
            OS_Terminate();
        }

        if (touch->flags & 4) {
            if (game->mMultiplayerMode == Multiplayer::MODE_LOCAL) {
                ChangeMainMenu(45);
            } else if (game->mMultiplayerMode == Multiplayer::MODE_WIFI) {
                if (WifiConnection::GetInstance()->HasTimedOut()) {
                    WifiConnection::GetInstance()->UpdateTimeouts(0, false);
                    ChangeMainMenu(56);
                } else {
                    if (WifiConnection::GetInstance()->HasFatalError()) {
                        return result;
                    }
                    ChangeMainMenu(54);
                    WifiConnection::GetInstance()->mIgnoreErrors = true;
                }
                multi->DisconnectWifi();
                WifiConnection::GetInstance()->ClearError();
            }
            for (u32 i = 0; i < 3; ++i) {
                cCharacter *character = characters->GetCharacter(i);
                if (character != NULL) {
                    character->mStats.Refresh(0xFFFF, 0xFFFF);
                }
            }
            characters->RestoreParty(0);
            MenuManager::GetInstance()->RefreshFieldMenus();
            game->mFloor          = 0;
            multi->mErrorReported = false;
        }
        return result;
    }

    s32 cMultiError::Draw() {
        switch (mState) {
            case 8:
                return 1;
            case 4:
            case 5:
            case 6:
                this->ClearText();
                this->DrawText();
                this->DrawIcon();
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

    void cMultiError::DrawText() {
        if (data_020ddb30->mMultiplayerMode == Multiplayer::MODE_LOCAL) {
            mMessage.SetMessage(183);
            this->DrawMessage(mText, 32, 1, &mMessage, false, 10, 2, 0, 0);
            if (Multiplayer::GetInstance()->GetLocalError() == 1) {
                mMessage.SetMessage(57);
                this->DrawMessage(mText, 32, 1, &mMessage, false, 29, 43, 0, 0);
            } else if (Multiplayer::GetInstance()->GetLocalError() == 2) {
                mMessage.SetMessage(56);
                this->DrawMessage(mText, 32, 1, &mMessage, false, 29, 43, 0, 0);
            }
        } else if (data_020ddb30->mMultiplayerMode == Multiplayer::MODE_WIFI) {
            mMessage.SetMessage(184);
            this->DrawMessage(mText, 32, 1, &mMessage, false, 10, 2, 0, 0);
            if (Multiplayer::GetInstance()->GetWifi()->HasTimedOut()) {
                mMessage.SetMessage(54);
                this->DrawMessage(mText, 32, 1, &mMessage, false, 29, 43, 0, 0);
            } else {
                s32 id = 0;
                if (this->GetErrorMessage(Multiplayer::GetInstance()->GetWifi()->mErrorIndex, &id)) {
                    char text[16] = {};
                    sprintf(text, "%d", Multiplayer::GetInstance()->GetWifi()->mErrorCode);
                    mMessage.Format(text);
                    this->DrawMessage(mText, 32, 1, &mMessage, false, 120, 147, 0, 12);
                    mMessage.SetMessage(id);
                    this->DrawMessage(mText, 32, 1, &mMessage, false, 29, 43, 0, 0);
                    mMessage.SetMessage(42);
                    this->DrawMessage(mText, 32, 1, &mMessage, false, 29, 147, 0, 0);
                }
            }
        }
    }

    void cMultiError::DrawIcon() {
        bool visible = true;
        if (data_020ddb30->mMultiplayerMode == Multiplayer::MODE_WIFI &&
            Multiplayer::GetInstance()->GetWifi()->HasFatalError()) {
            visible = false;
        }
        if (visible) {
            DrawMainAnimation(mIcon, 228, 160, mObjChars, mObjPalette, 2);
        }
    }

    void cMultiError::VBlank(s32 arg) {
        CopyMainGraphics(*this);
    }

    void cMultiError::Release() {
        this->FreeGraphics();
        DeleteCharacters();
    }

    void cMultiError::FreeGraphics() {
        FreeMainGraphics(*this);
    }

    void cMultiError::ClearText() {
        MI_CpuClearFast(mText, sizeof(mText));
    }

    void cMultiError::LoadPalette(cNtrPltRamBlk *block, const char *path) {
        LoadMainPalette(block, path);
    }

    bool cMultiError::GetErrorMessage(u8 index, s32 *id) {
        bool found            = false;
        MessageTable messages = sErrorMessages;
        if (index < 13) {
            found = true;
            if (id) {
                *id = messages.ids[index];
            }
        }
        return found;
    }
} // namespace MultiMenu
