#include "Graphics/FadeManager.hpp"
#include "Graphics/cG2DCellAnim.hpp"
#include "Menu/MenuInput.hpp"
#include "Menu/MultiMenu.hpp"
#include "Sound/SoundManager.hpp"
#include "System/Pad.hpp"

namespace MultiMenu {
    static const MenuRect sButtons[] = {
        {224, 176, 255, 192}, {104, 152, 151, 167}, {228, 24, 255, 43}, {0, 24, 27, 43},
        {48, 48, 207, 64},    {48, 72, 207, 88},    {48, 96, 207, 112}, {48, 120, 207, 136},
    };

    class cMultiMsgEdit : public cFieldMenuMode {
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
        /* 6178 */ cG2DCellAnim mPrevious;
        /* 61E4 */ cG2DCellAnim mCursor;
        /* 6250 */ cNtrPltRamBlk mBgPalette;
        /* 6270 */ cNtrBgScrVrmBlk mBg1;
        /* 629C */ cNtrBgChrVrmBlk mBg2Chars;
        /* 62C0 */ cNtrBgScrVrmBlk mBg2;
        /* 62EC */ cNtrBgChrVrmBlk mBg3Chars;
        /* 6310 */ cNtrBgScrVrmBlk mBg3;
        /* 633C */ u8 mView;
        /* 633D */ u8 mUnk_633D;
        /* 633E */ u8 mUnk_633E;
        /* 633F */ u8 mCurrentPage;
        /* 6340 */ u8 mNumPages;
        /* 6341 */ u8 mSelection;
        /* 6342 */ u8 mUnk_6342[6];
        /* 6348 */ MenuPalette mPalette;
        /* 6360 */ u16 *mPaletteAddress;
        /* 6364 */ u8 mUnk_6364;
        /* 6368 */

        cMultiMsgEdit();
        virtual ~cMultiMsgEdit();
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
        void DrawMessages();
        void ClearText();
        void LoadPalette(cNtrPltRamBlk *block, const char *path);
        bool CheckButton(MenuTouch *touch, u8 index, u8 *result);
        bool CheckRow(MenuTouch *touch, u8 *result, u8 *row);
        void SetView(u8 view);
        void AssignMessage(u8 button);
    };

    cMultiMsgEdit::cMultiMsgEdit() :
        mMessage(40 * data_020ddb30->GetTextCapacityMultiplier()),
        mMessageBuffer(0) {
        mMenuId     = 50;
        mNextMenuId = 50;
        mState      = 0;
    }

    cMultiMsgEdit::~cMultiMsgEdit() {
        this->Release();
    }

    void cMultiMsgEdit::Init() {
        if (mState != 0) {
            return;
        }
        this->InitGraphics();
        this->AllocateScreens();
        this->LoadGraphics();
        if (MenuManager::GetInstance()->mPreviousMainMenuId == 36) {
            mSelection   = MenuManager::GetInstance()->mEditMessage - 1;
            mCurrentPage = mSelection / 4;
        } else {
            mSelection   = 0;
            mCurrentPage = 0;
        }
        mNumPages = 3;
        mUnk_633E = 0;
        mState    = 6;
        this->SetView(0);
    }

    void cMultiMsgEdit::InitGraphics() {
        InitMainGraphics();
    }

    void cMultiMsgEdit::AllocateScreens() {
        AllocateMainScreens(*this);
    }

    void cMultiMsgEdit::LoadGraphics() {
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
            mPalette.Load(data_020ddb30->Get2DPath("/down_menu/cell/sis1505_anim.NCLR"));
            mPaletteAddress = (u16 *) HW_OBJ_PLTT;
            mPaletteAddress += (mObjPalette.mFirstPalette + 1) * 16;
            mUnk_6364 = 8;
        }
        mCells.Load(data_020ddb30->Get2DPath("/down_menu/cell/sis1505_icon.NCER"));
        mAnimations.Load(data_020ddb30->Get2DPath("/down_menu/cell/sis1505_icon.NANR"));

        mNext.Init(mCells.mData, mAnimations.mData, NULL);
        mNext.SetSequence(19, true);
        mPrevious.Init(mCells.mData, mAnimations.mData, NULL);
        mPrevious.SetSequence(20, true);
        mCursor.Init(mCells.mData, mAnimations.mData, NULL);
        mCursor.SetSequence(123, true);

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
            buffer.Load(data_020ddb30->Get2DPath("/down_menu/bg/sis1988_mesh_bg1_nsc.bin"));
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

    s32 cMultiMsgEdit::Update(fx32 step) {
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
                mPrevious.Tick(FX32_ONE);
                mCursor.Tick(FX32_ONE);
                break;
        }
        return 50;
    }

    u8 cMultiMsgEdit::HandleTouch(MenuTouch *touch, u8 result) {
        if (FadeManager::GetInstance()->mFading) {
            return 0;
        }
        if (mView == 0 && this->CheckButton(touch, 0, &result)) {
            ReturnToFieldMenu();
            data_020ddbd8->PlaySound(1);
            return result;
        }
        if (mView == 0 && this->CheckButton(touch, 1, &result)) {
            u8 message         = mSelection + 1;
            MenuManager *menu  = MenuManager::GetInstance();
            menu->mEditMessage = message;
            ChangeMainMenu(36);
            data_020ddbd8->PlaySound(0);
            return result;
        }
        if (mView == 0 && this->CheckButton(touch, 3, &result)) {
            mCurrentPage = (mCurrentPage + mNumPages - 1) % mNumPages;
            mSelection   = mCurrentPage * 4;
            data_020ddbd8->PlaySound(0);
            return result;
        }
        if (mView == 0 && this->CheckButton(touch, 2, &result)) {
            mCurrentPage = (mCurrentPage + 1) % mNumPages;
            mSelection   = mCurrentPage * 4;
            data_020ddbd8->PlaySound(0);
            return result;
        }
        u8 row;
        if (mView == 0 && this->CheckRow(touch, &result, &row)) {
            mSelection = mCurrentPage * 4 + row;
            data_020ddbd8->PlaySound(0);
        }
        if (gPadPressed & PAD_BUTTON_A) {
            this->AssignMessage(0);
            data_020ddbd8->PlaySound(0);
        } else if (gPadPressed & PAD_BUTTON_B) {
            this->AssignMessage(1);
            data_020ddbd8->PlaySound(0);
        } else if (gPadPressed & PAD_BUTTON_X) {
            this->AssignMessage(2);
            data_020ddbd8->PlaySound(0);
        } else if (gPadPressed & PAD_BUTTON_Y) {
            this->AssignMessage(3);
            data_020ddbd8->PlaySound(0);
        }
        return result;
    }

    s32 cMultiMsgEdit::Draw() {
        switch (mState) {
            case 8:
                return 1;
            case 4:
            case 5:
            case 6:
                this->ClearText();
                switch (mView) {
                    case 0:
                        this->DrawMessages();
                        break;
                    case 1:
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

    void cMultiMsgEdit::DrawMessages() {
        mMessage.SetMessage(115);
        this->DrawMessage(mText, 32, 1, &mMessage, false, 10, 2, 0, 0);
        mMessage.Format("%2d/%2d", mCurrentPage + 1, mNumPages);
        this->DrawMessage(mText, 32, 1, &mMessage, false, 197, 27, 0, 0);
        s32 spacing = 24;
        s32 offset  = 0;
        if (data_020ddb30->mLanguage == 1) {
            spacing = 0;
            offset  = 8;
        }
        s16 x = 110 + offset;
        mMessage.SetMessage(116);
        this->DrawMessage(mText, 32, 0, &mMessage, false, x, MenuManager::GetInstance()->GetButtonState(1) ? 157 : 156, 0,
                          spacing);

        spacing = 12;
        if (data_020ddb30->mLanguage == 1) {
            spacing = 0;
        }
        for (u8 i = mCurrentPage * 4; i < (mCurrentPage + 1) * 4; ++i) {
            if (i >= 12) {
                break;
            }
            mMessage.Format(data_020ddb30->mQuickMessages[i]);
            this->DrawMessage(mText, 32, 1, &mMessage, false, 62, 51 + (i % 4) * 24, 0, spacing);
        }

        s32 sequence = MenuManager::GetInstance()->GetButtonState(0);
        DrawMainCell(&mCells, &mAnimations, 224, 176, mObjChars, mObjPalette, 2, (u8) sequence, 0);
        u8 editSequence = MenuManager::GetInstance()->GetButtonState(1) ? 14 : 13;
        u8 palette      = mObjPalette.mFirstPalette;
        u16 tile        = mObjChars.mTileOffset;
        s16 y           = MenuManager::GetInstance()->GetButtonState(1) ? 153 : 152;
        MenuManager::GetInstance()->GetMainOam()->DrawCell(&mCells, &mAnimations, 104, y, tile, palette, 2, editSequence, 0);
        if (MenuManager::GetInstance()->GetButtonState(2)) {
            DrawMainCell(&mCells, &mAnimations, 228, 24, mObjChars, mObjPalette, 2, 22, 0);
        } else {
            DrawMainAnimation(mNext, 228, 24, mObjChars, mObjPalette, 2);
        }
        if (MenuManager::GetInstance()->GetButtonState(3)) {
            DrawMainCell(&mCells, &mAnimations, 4, 24, mObjChars, mObjPalette, 2, 21, 0);
        } else {
            DrawMainAnimation(mPrevious, 4, 24, mObjChars, mObjPalette, 2);
        }
        DrawMainCell(&mCells, &mAnimations, 196, 25, mObjChars, mObjPalette, 2, 136, 0);
        palette = mObjPalette.mFirstPalette;
        tile    = mObjChars.mTileOffset;
        MenuManager::GetInstance()->GetMainOam()->DrawAnimation(&mCursor, 56, 48 + (mSelection % 4) * 24, tile, palette, 2);
        for (u8 i = 0; i < 4; ++i) {
            u8 palette;
            u16 tile;
            u8 id = data_020ddb30->mMessageButtons[i];
            if (id >= 4 * mCurrentPage && id < 4 * (mCurrentPage + 1)) {
                palette = mObjPalette.mFirstPalette;
                tile    = mObjChars.mTileOffset;
                MenuManager::GetInstance()->GetMainOam()->DrawCell(
                    &mCells, &mAnimations, 34, 48 + (id - mCurrentPage * 4) * 24, tile, palette, 2, 131 + i, 0);
            }
        }
    }

    void cMultiMsgEdit::VBlank(s32 arg) {
        CopyMainGraphics(*this);
    }

    void cMultiMsgEdit::Release() {
        this->FreeGraphics();
        DeleteCharacters();
    }

    void cMultiMsgEdit::FreeGraphics() {
        if (mObjChars.IsAllocated()) {
            ReleaseMainResources(*this);
            mPalette.Free();
            GX_SetVisiblePlane(GX_PLANEMASK_NONE);
        }
    }

    void cMultiMsgEdit::ClearText() {
        MI_CpuClearFast(mText, sizeof(mText));
    }

    bool cMultiMsgEdit::HitButton(MenuTouch *touch, u8 index) {
        return HitMenuButton(sButtons, touch, index);
    }

    bool cMultiMsgEdit::CheckButton(MenuTouch *touch, u8 index, u8 *result) {
        return CheckMenuButton(*this, touch, index, result);
    }

    bool cMultiMsgEdit::CheckRow(MenuTouch *touch, u8 *result, u8 *row) {
        for (u8 i = 0; i < 4; ++i) {
            if (mCurrentPage * 4 + i >= 12) {
                break;
            }
            s32 index = i + 4;
            if (this->HitButton(touch, index)) {
                if ((touch->flags & 1) && !(touch->flags & 2)) {
                    MenuManager *menu = MenuManager::GetInstance();
                    menu->SetButtonState(i + 4, 1, 1);
                    menu                 = MenuManager::GetInstance();
                    menu->mPressedButton = i + 4;
                    *result              = 1;
                }
                if ((touch->flags & 4) && index == MenuManager::GetInstance()->mPressedButton) {
                    *row = i;
                    return true;
                }
            }
        }
        return false;
    }

    bool cMultiMsgEdit::CancelButton(MenuTouch *touch, u8 index) {
        return CancelMenuButton(*this, sButtons, touch, index);
    }

    void cMultiMsgEdit::LoadPalette(cNtrPltRamBlk *block, const char *path) {
        LoadMainPalette(block, path);
    }

    void cMultiMsgEdit::ResetButtons() {
        if (MenuManager::GetInstance()->mUnk_1013) {
            MenuManager::GetInstance()->mPressedButton = 0xFF;
            MenuManager::GetInstance()->SetButtonState(1, 1, 0);
            MenuManager::GetInstance()->SetButtonState(0, 1, 0);
            MenuManager::GetInstance()->SetButtonState(2, 1, 0);
            MenuManager::GetInstance()->SetButtonState(3, 1, 0);
        }
    }

    void cMultiMsgEdit::SetView(u8 view) {
        mView                                             = view;
        MenuManager::GetInstance()->GetSubMenu()->mRedraw = true;
        switch (mView) {
            case 0:
                MenuManager::GetInstance()->mFieldTextId = 29;
                break;
            case 1:
                break;
        }
    }

    void cMultiMsgEdit::AssignMessage(u8 button) {
        for (u8 i = 0; i < 4; ++i) {
            if (mSelection == data_020ddb30->mMessageButtons[i] && i != button) {
                data_020ddb30->mMessageButtons[i] = data_020ddb30->mMessageButtons[button];
            }
        }
        data_020ddb30->mMessageButtons[button] = mSelection;
    }
} // namespace MultiMenu
