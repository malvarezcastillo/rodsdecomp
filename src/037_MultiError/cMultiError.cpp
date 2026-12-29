#include "Character/cCharacter.hpp"
#include "Character/cCharacterManager.hpp"
#include "Graphics/FadeManager.hpp"
#include "Graphics/cG2DCellAnim.hpp"
#include "Menu/MenuGraphics.hpp"
#include "Menu/cFieldMenuMode.hpp"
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
        virtual void vfunc_08();
        virtual void vfunc_0C();
        virtual void vfunc_10();
        virtual void vfunc_18();
        virtual void vfunc_1C();
        virtual void vfunc_20(s32 arg);
        virtual s32 vfunc_2C(fx32 step);
        virtual s32 vfunc_30();
        virtual s32 vfunc_5C(MenuTouch *touch, s32 result);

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
        this->vfunc_1C();
    }

    void cMultiError::vfunc_08() {
        if (mState != 0) {
            return;
        }
        this->InitGraphics();
        this->vfunc_0C();
        this->vfunc_10();
        mState                                            = 6;
        MenuManager::GetInstance()->mUnk_ECF              = true;
        MenuManager::GetInstance()->GetSubMenu()->mRedraw = true;
        MenuManager::GetInstance()->mUnk_ECE              = 16;
        MenuManager::GetInstance()->mUnk_EB9              = false;
        G2S_SetBG2Offset(0, 0);

        u16 slot = 0;
        switch (data_020ddb30->mUnk_14) {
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
                characters->func_02055cc8(slot);
                characters->func_02055148(slot);
            }
        }
        if (data_020ddb30->func_02074c38()) {
            data_020ddb30->func_02074c2c(0);
        }
    }

    void cMultiError::InitGraphics() {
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
        G2_SetBG2Priority(2);
        G2_BG2Mosaic(FALSE);
        G2_SetBG2ControlText(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0x0800, GX_BG_CHARBASE_0x10000);
        G2_SetBG3Priority(3);
        G2_BG3Mosaic(FALSE);
        G2_SetBG3ControlText(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0x1000, GX_BG_CHARBASE_0x18000);
        G2_BlendNone();
    }

    void cMultiError::vfunc_0C() {
        MenuManager::GetInstance()->GetMainBg()->AllocateScreen(&mBg1, 1, 0, 24, 0, 0, 0, 0);
        MenuManager::GetInstance()->GetMainBg()->AllocateScreen(&mBg2, 2, 0, 24, 0, 0, 4, 1);
        MenuManager::GetInstance()->GetMainBg()->AllocateScreen(&mBg3, 3, 0, 24, 0, 0, 6, 2);
        MI_CpuClearFast(mText, sizeof(mText));
    }

    void cMultiError::vfunc_10() {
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
            s32 size = file.GetSize();
            MenuManager::GetInstance()->GetMainBgPalette()->Allocate(&mBgPalette, size);
            MI_CpuCopyFast(file.GetColors(), mBgPalette.GetAddress(), size);
        }
        {
            buffer.Load(data_020ddb30->Get2DPath("/down_menu/bg/sis1506_menu_bg_ncg.bin"));
            cNcg file(buffer.mData);
            s32 size = file.GetSize();
            MenuManager::GetInstance()->GetMainBg()->AllocateChars(&mBg2Chars, 4, size);
            MI_CpuCopyFast(file.GetTiles(), mBg2Chars.GetAddress(), size);
        }
        {
            buffer.Load(data_020ddb30->Get2DPath("/down_menu/bg/sis1506_menu_bg2_ncg.bin"));
            cNcg file(buffer.mData);
            s32 size = file.GetSize();
            MenuManager::GetInstance()->GetMainBg()->AllocateChars(&mBg3Chars, 8, size);
            MI_CpuCopyFast(file.GetTiles(), mBg3Chars.GetAddress(), size);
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
            mMessageBuffer.func_02040528(data_020ddb30->GetLocalizedPath("msg_multiPlay.msg", 0));
            mMessage.SetData(mMessageBuffer.mData);
            mMessage.SetMessage(0);
            mMessage.mLineSpacing = 4;
        }
    }

    s32 cMultiError::vfunc_2C(fx32 step) {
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
                NNS_G2dTickCellAnimation(&mIcon.mAnimation, FX32_ONE);
                break;
        }
        return 48;
    }

    s32 cMultiError::vfunc_5C(MenuTouch *touch, s32 result) {
        s32 i;
        GameData *game = data_020ddb30;
        Multiplayer *multi;
        cCharacterManager *characters = data_020ddb08;
        multi                         = Multiplayer::GetInstance();
        if (FadeManager::GetInstance()->mFading) {
            return 0;
        }
        if (game->mUnk_14 == 2 && WifiConnection::GetInstance()->HasFatalError()) {
            data_020ddbd8->StopBgm(0);
            data_020ddbd8->StopSound(0, -1);
            for (i = 0; i < 20; ++i) {
                data_020ddbd8->Update();
                OS_Sleep(16);
            }
            OS_Terminate();
        }

        if (touch->flags & 4) {
            if (game->mUnk_14 == 1) {
                MenuManager::GetInstance()->mUnk_E9C                   = 8;
                MenuManager::GetInstance()->GetMainMenu()->mNextMenuId = 45;
                MenuManager::GetInstance()->GetMainMenu()->mState      = 7;
            } else if (game->mUnk_14 == 2) {
                if (WifiConnection::GetInstance()->func_020a6400()) {
                    WifiConnection::GetInstance()->func_020a63a4(0, false);
                    MenuManager::GetInstance()->mUnk_E9C                   = 8;
                    MenuManager::GetInstance()->GetMainMenu()->mNextMenuId = 56;
                    MenuManager::GetInstance()->GetMainMenu()->mState      = 7;
                } else {
                    if (WifiConnection::GetInstance()->HasFatalError()) {
                        return result;
                    }
                    MenuManager::GetInstance()->mUnk_E9C                   = 8;
                    MenuManager::GetInstance()->GetMainMenu()->mNextMenuId = 54;
                    MenuManager::GetInstance()->GetMainMenu()->mState      = 7;
                    WifiConnection::GetInstance()->mUnk_ECA                = true;
                }
                multi->func_02080d78();
                WifiConnection::GetInstance()->ClearError();
            }
            for (u32 i = 0; i < 3; ++i) {
                cCharacter *character = characters->GetCharacter(i);
                if (character != NULL) {
                    character->mStats.Refresh(0xFFFF, 0xFFFF);
                }
            }
            characters->func_020558bc(0);
            MenuManager::GetInstance()->func_02061738();
            game->mUnk_1A04 = false;
            multi->mUnk_04  = false;
        }
        return result;
    }

    s32 cMultiError::vfunc_30() {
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
        if (data_020ddb30->mUnk_14 == 1) {
            mMessage.SetMessage(183);
            this->DrawMessage(mText, 32, 1, &mMessage, false, 10, 2, 0, 0);
            if (Multiplayer::GetInstance()->func_02080cf4() == 1) {
                mMessage.SetMessage(57);
                this->DrawMessage(mText, 32, 1, &mMessage, false, 29, 43, 0, 0);
            } else if (Multiplayer::GetInstance()->func_02080cf4() == 2) {
                mMessage.SetMessage(56);
                this->DrawMessage(mText, 32, 1, &mMessage, false, 29, 43, 0, 0);
            }
        } else if (data_020ddb30->mUnk_14 == 2) {
            mMessage.SetMessage(184);
            this->DrawMessage(mText, 32, 1, &mMessage, false, 10, 2, 0, 0);
            if (Multiplayer::GetInstance()->GetWifi()->func_020a6400()) {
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
        if (data_020ddb30->mUnk_14 == 2 && Multiplayer::GetInstance()->GetWifi()->HasFatalError()) {
            visible = false;
        }
        if (visible) {
            DrawMainAnimation(mIcon, 228, 160, mObjChars, mObjPalette, 2);
        }
    }

    void cMultiError::vfunc_20(s32 arg) {
        if (mState == 5 || mState == 6 || mState == 10) {
            MI_CpuCopyFast(MenuManager::GetInstance()->GetMainOam()->mObjects, (void *) HW_OAM, HW_OAM_SIZE);
            MenuManager::GetInstance()->GetMainOam()->Clear();
            MI_CpuCopyFast(mText, mTextChars.GetAddress(), sizeof(mText));
        }
    }

    void cMultiError::vfunc_1C() {
        this->vfunc_18();
        for (s32 i = 0; i < 3; ++i) {
            if (data_020ddb08->GetCharacter(i + 29)) {
                data_020ddb08->DeleteCharacter(i + 29);
            }
        }
    }

    void cMultiError::vfunc_18() {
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
        MenuManager::GetInstance()->GetMainBg()->FreeChars(&mBg2Chars);
        MenuManager::GetInstance()->GetMainBg()->FreeChars(&mBg3Chars);
        MenuManager::GetInstance()->GetMainBgPalette()->FreePalette(&mTextPalette);
        MenuManager::GetInstance()->GetMainBgPalette()->FreePalette(&mBgPalette);
        MenuManager::GetInstance()->GetMainBg()->FreeScreen(&mBg1);
        MenuManager::GetInstance()->GetMainBg()->FreeScreen(&mBg2);
        MenuManager::GetInstance()->GetMainBg()->FreeScreen(&mBg3);
        GX_SetVisiblePlane(GX_PLANEMASK_NONE);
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
