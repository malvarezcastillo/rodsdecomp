#include "046_MainTextInput/TextKeyboard.hpp"
#include "Graphics/FadeManager.hpp"
#include "Menu/MenuInput.hpp"
#include "Menu/MenuSizes.hpp"
#include "Menu/MultiMenu.hpp"
#include "Network/Network.hpp"
#include "Sound/SoundManager.hpp"

namespace TextInput {
    static const MenuRect sButtons[] = {
        {224, 176, 255, 192},
        {192, 160, 239, 175},
    };

    class cMainTextInput : public cFieldMenuMode {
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
        /* 610C */ cNtrBgScrVrmBlk mBg1;
        /* 6138 */ cNtrBgScrVrmBlk mBg2;
        /* 6164 */ cNtrBgScrVrmBlk mBg3;
        /* 6190 */ cNtrBgChrVrmBlk mBgChars;
        /* 61B4 */ cNtrPltRamBlk mBgPalette;
        /* 61D4 */ u8 mPage;
        /* 61D8 */ TextKeyboard mKeyboard;
        /* 6350 */ char mTextInput[64];
        /* 6390 */

        enum Page {
            QUICK_MESSAGE,
            PLAYER_NAME,
            CHAT,
            PAGE_COUNT
        };

        cMainTextInput();
        virtual ~cMainTextInput();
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
        void SetPage(Page page);
    };
    CHECK_MENU_SIZE(cMainTextInput);

    cMainTextInput::cMainTextInput() :
        mMessage(40 * gGameData->GetTextCapacityMultiplier()),
        mMessageBuffer(0),
        mKeyboard(mTextInput, 14, "\0") {
        mMenuId     = 36;
        mNextMenuId = 36;
        mState      = 0;
    }

    cMainTextInput::~cMainTextInput() {
        this->Release();
    }

    void cMainTextInput::Init() {
        if (mState != 0) {
            return;
        }
        this->InitGraphics();
        this->AllocateScreens();
        this->LoadGraphics();
        if (MenuManager::GetInstance()->mEditMessage == 0) {
            s32 capacity = 8;
            if (gGameData->mLanguage == 1) {
                capacity = 14;
            }
            mKeyboard.Start(capacity, MenuManager::GetInstance()->mLoginName);
            this->SetPage(PLAYER_NAME);
        } else if (MenuManager::GetInstance()->mEditMessage >= 1 && MenuManager::GetInstance()->mEditMessage <= 12) {
            s32 capacity = 11;
            if (gGameData->mLanguage == 1) {
                capacity = 22;
            }
            mKeyboard.Start(capacity, gGameData->mQuickMessages[MenuManager::GetInstance()->mEditMessage - 1]);
            this->SetPage(QUICK_MESSAGE);
        } else if (MenuManager::GetInstance()->mEditMessage == 13) {
            mKeyboard.Start(11, "\0");
            mKeyboard.mChat = true;
            this->SetPage(CHAT);
        }
        mState = 6;
    }

    void cMainTextInput::InitGraphics() {
        GX_SetGraphicsMode(GX_DISPMODE_GRAPHICS, GX_BGMODE_0, GX_BG0_AS_3D);
        GX_SetVisibleWnd(GX_WNDMASK_NONE);
        GX_SetVisiblePlane(GX_PLANEMASK_BG1 | GX_PLANEMASK_BG2 | GX_PLANEMASK_BG3 | GX_PLANEMASK_OBJ);
        GX_SetOBJVRamModeChar(GX_OBJVRAMMODE_CHAR_1D_32K);
        G2_SetBG0Priority(0);
        G2_SetBG1Priority(1);
        G2_BG1Mosaic(FALSE);
        G2_SetBG1Control(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0x0000, GX_BG_CHARBASE_0x08000,
                         GX_BG_EXTPLTT_23);
        G2_SetBG1Offset(0, 0);
        G2_SetBG2Priority(3);
        G2_BG2Mosaic(FALSE);
        G2_SetBG2ControlText(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0x0800, GX_BG_CHARBASE_0x00000);
        G2_SetBG3Priority(2);
        G2_BG3Mosaic(FALSE);
        G2_SetBG3ControlText(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0x1000, GX_BG_CHARBASE_0x00000);
        G2_BlendNone();
    }

    void cMainTextInput::AllocateScreens() {
        MenuManager::GetInstance()->GetMainBg()->AllocateScreen(&mBg1, 1, 0, 24, 0, 0, 2, 0);
        MenuManager::GetInstance()->GetMainBg()->AllocateScreen(&mBg2, 2, 0, 24, 0, 0, 0, 1);
        MenuManager::GetInstance()->GetMainBg()->AllocateScreen(&mBg3, 3, 0, 24, 0, 0, 0, 2);
        MI_CpuClearFast(mText, sizeof(mText));
    }

    void cMainTextInput::LoadGraphics() {
        MI_CpuClear8((void *) HW_BG_PLTT, HW_BG_PLTT_SIZE);
        MenuManager::GetInstance()->GetMainBg()->AllocateTiles(&mTextChars, 2, 32 * 24);
        {
            MenuCharacters file;
            file.Load(gGameData->Get2DPath("/nameEntry/obj/sis15b0_name_obj.NCGR"));
            LoadObjChars(MenuManager::GetInstance()->GetMainObj(), &mObjChars, &file);
        }
        {
            MenuPalette file;
            file.Load(gGameData->Get2DPath("/nameEntry/obj/sis15b0_name_obj.NCLR"));
            LoadObjPalette(MenuManager::GetInstance()->GetMainObjPalette(), &mObjPalette, &file);
        }
        mCells.Load(gGameData->Get2DPath("/nameEntry/obj/sis15b0_name_obj.NCER"));
        mAnimations.Load(gGameData->Get2DPath("/nameEntry/obj/sis15b0_name_obj.NANR"));

        cBuffer buffer(0);
        {
            buffer.Load(gGameData->Get2DPath("/nameEntry/bg/sis15a0_name_bg_ncl.bin"));
            cNcl file(buffer.mData);
            CopyMainBgPalette(mBgPalette, file);
        }
        {
            buffer.Load(gGameData->Get2DPath("/nameEntry/bg/sis15a0_name_bg_ncg.bin"));
            cNcg file(buffer.mData);
            CopyMainBgChars(mBgChars, file, 12);
        }
        {
            buffer.Load(gGameData->Get2DPath("/nameEntry/bg/sis15a0_name_bg2_nsc.bin"));
            cNsc file(buffer.mData);
            CopyBgScreen(file, mBg2, mBgChars, mBgPalette, 2);
        }
        {
            buffer.Load(gGameData->Get2DPath("/nameEntry/bg/sis15a0_name_bg1_nsc.bin"));
            cNsc file(buffer.mData);
            CopyBgScreen(file, mBg3, mBgChars, mBgPalette, 3);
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

    s32 cMainTextInput::Update(fx32 step) {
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
                switch (mPage) {
                    case QUICK_MESSAGE:
                    case PLAYER_NAME:
                        mKeyboard.Update(step);
                        break;
                    case CHAT: {
                        mKeyboard.Update(step);
                        Network *network   = Network::GetInstance();
                        Multiplayer *multi = Multiplayer::GetInstance();
                        u16 sender         = multi->GetLocalId();
                        network->SendMessageCounters(sender, multi->GetCounters());
                        gFieldController->ReceivePackets();
                        break;
                    }
                    case PAGE_COUNT:
                        break;
                }
                break;
        }
        return 36;
    }

    u8 cMainTextInput::HandleTouch(MenuTouch *touch, u8 result) {
        Multiplayer *multi = Multiplayer::GetInstance();
        if (FadeManager::GetInstance()->mFading) {
            return 0;
        }
        if (mKeyboard.mDone) {
            switch (mPage) {
                case QUICK_MESSAGE:
                    strcpy(gGameData->mQuickMessages[MenuManager::GetInstance()->mEditMessage - 1], mTextInput);
                    ChangeMainMenu(50);
                    break;
                case PLAYER_NAME:
                    strcpy(MenuManager::GetInstance()->mLoginName, mTextInput);
                    ChangeMainMenu(49);
                    break;
                case CHAT: {
                    multi->SetMessage(mTextInput);
                    u8 sender        = gCharacterManager->GetCharacter(Multiplayer::GetLocalPlayerId())->GetId();
                    Network *network = Network::GetInstance();
                    network->SendMessage(sender, true, multi->IncrementCounter(), mTextInput);
                    mKeyboard.SetText("\0");
                    break;
                }
                case PAGE_COUNT:
                    break;
            }
        }
        if (mPage == QUICK_MESSAGE && this->CheckButton(touch, 1, &result)) {
            mKeyboard.SetText(gGameData->GetDefaultMessage(MenuManager::GetInstance()->mEditMessage - 1));
            gSoundManager->PlaySound(0);
            return result;
        }
        if (mPage == PLAYER_NAME && this->CheckButton(touch, 0, &result)) {
            ChangeMainMenu(49);
            gSoundManager->PlaySound(1);
            return result;
        }
        if (mPage == CHAT && this->CheckButton(touch, 0, &result)) {
            MenuManager::GetInstance()->mTransition                = 7;
            MenuManager::GetInstance()->GetMainMenu()->mNextMenuId = 10;
            MenuManager::GetInstance()->GetMainMenu()->mState      = 7;
            gFieldController->SetMode(FieldController::MODE_FIELD);
            gGameData->mMode = 7;
            gSoundManager->PlaySound(1);
            return result;
        }
        return result;
    }

    s32 cMainTextInput::Draw() {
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

    void cMainTextInput::DrawText() {
        switch (mPage) {
            case QUICK_MESSAGE: {
                mMessage.SetMessage(115);
                this->DrawMessage(mText, 32, 1, &mMessage, false, 10, 2, 0, 0);
                mMessage.SetMessage(118);
                s32 y = MenuManager::GetInstance()->GetButtonState(1) ? 164 : 163;
                this->DrawMessage(mText, 32, 0, &mMessage, false, 198, y, 0, 0);
                break;
            }
            case PLAYER_NAME:
                mMessage.SetMessage(128);
                this->DrawMessage(mText, 32, 1, &mMessage, false, 10, 2, 0, 0);
                break;
            case CHAT:
                mMessage.SetMessage(115);
                this->DrawMessage(mText, 32, 1, &mMessage, false, 10, 2, 0, 0);
                break;
            case PAGE_COUNT:
                break;
        }
        mKeyboard.DrawText(mText);
    }
    void cMainTextInput::DrawButtons() {
        mKeyboard.DrawObjects();
        if (mPage == QUICK_MESSAGE) {
            u8 sequence = MenuManager::GetInstance()->GetButtonState(1);
            u8 palette  = mObjPalette.mFirstPalette;
            u16 tile    = mObjChars.mTileOffset;
            s32 y       = MenuManager::GetInstance()->GetButtonState(1) ? 161 : 160;
            MenuManager::GetInstance()->GetMainOam()->DrawCell(&mCells, &mAnimations, 192, y, tile, palette, 2, sequence, 0);
        }
        if (mPage == PLAYER_NAME || mPage == CHAT) {
            s32 sequence = MenuManager::GetInstance()->GetButtonState(0) ? 13 : 12;
            DrawMainCell(&mCells, &mAnimations, 224, 176, mObjChars, mObjPalette, 2, (u8) sequence, 0);
        }
    }

    void cMainTextInput::VBlank(s32 arg) {
        MultiMenu::CopyMainGraphics(*this);
    }

    void cMainTextInput::Release() {
        this->FreeGraphics();
        MultiMenu::DeleteCharacters();
    }

    void cMainTextInput::FreeGraphics() {
        if (!mObjChars.IsAllocated()) {
            return;
        }
        this->ClearText();
        MI_CpuCopyFast(mText, mTextChars.GetAddress(), sizeof(mText));
        mMessageBuffer.Free();
        MenuManager::GetInstance()->GetMainOam()->Clear();
        MI_CpuCopyFast(MenuManager::GetInstance()->GetMainOam()->mObjects, (void *) HW_OAM, HW_OAM_SIZE);
        mCells.Free();
        mAnimations.Free();
        MenuManager::GetInstance()->GetMainObj()->FreeChars(&mObjChars);
        MenuManager::GetInstance()->GetMainObjPalette()->FreePalette(&mObjPalette);
        MenuManager::GetInstance()->GetMainBg()->FreeChars(&mTextChars);
        MenuManager::GetInstance()->GetMainBg()->FreeChars(&mBgChars);
        MenuManager::GetInstance()->GetMainBgPalette()->FreePalette(&mTextPalette);
        MenuManager::GetInstance()->GetMainBgPalette()->FreePalette(&mBgPalette);
        MenuManager::GetInstance()->GetMainBg()->FreeScreen(&mBg1);
        MenuManager::GetInstance()->GetMainBg()->FreeScreen(&mBg2);
        MenuManager::GetInstance()->GetMainBg()->FreeScreen(&mBg3);
        GX_SetVisiblePlane(GX_PLANEMASK_NONE);
    }

    void cMainTextInput::ClearText() {
        MI_CpuClearFast(mText, sizeof(mText));
    }

    bool cMainTextInput::HitButton(MenuTouch *touch, u8 index) {
        return HitMenuButton(sButtons, touch, index);
    }

    bool cMainTextInput::CheckButton(MenuTouch *touch, u8 index, u8 *result) {
        return CheckMenuButton(*this, touch, index, result);
    }

    bool cMainTextInput::CancelButton(MenuTouch *touch, u8 index) {
        return CancelMenuButton(*this, sButtons, touch, index);
    }

    void cMainTextInput::LoadPalette(cNtrPltRamBlk *block, const char *path) {
        LoadMainPalette(block, path);
    }

    void cMainTextInput::ResetButtons() {
        if (MenuManager::GetInstance()->mButtonsEnabled) {
            MenuManager::GetInstance()->mPressedButton = 0xFF;
            MenuManager::GetInstance()->SetButtonState(1, 1, 0);
            MenuManager::GetInstance()->SetButtonState(0, 1, 0);
        }
    }
    void cMainTextInput::SetPage(Page page) {
        mPage = page;
        switch (mPage) {
            case QUICK_MESSAGE:
                MenuManager::GetInstance()->GetSubMenu()->mRedraw = true;
                MenuManager::GetInstance()->mFieldTextId          = 30;
                break;
            case PLAYER_NAME:
                MenuManager::GetInstance()->GetSubMenu()->mRedraw = true;
                MenuManager::GetInstance()->mFieldTextId          = 32;
                break;
            case CHAT:
            case PAGE_COUNT:
                break;
        }
    }
} // namespace TextInput
