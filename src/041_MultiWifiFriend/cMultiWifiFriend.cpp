#include "Graphics/FadeManager.hpp"
#include "Graphics/cG2DCellAnim.hpp"
#include "Menu/MenuInput.hpp"
#include "Menu/MenuMotion.hpp"
#include "Menu/MultiMenu.hpp"
#include "Network/Network.hpp"
#include "Sound/SoundManager.hpp"
#include "System/SaveManager.hpp"

extern "C" void func_0207b974();

namespace MultiMenu {
    static const MenuRect sButtons[] = {
        {224, 176, 255, 192}, {104, 158, 152, 174}, {64, 144, 112, 168}, {144, 144, 192, 168}, {104, 104, 152, 136},
        {236, 70, 251, 127},  {4, 70, 19, 127},     {60, 48, 195, 72},   {60, 80, 195, 104},   {60, 112, 195, 136},
        {48, 48, 207, 64},    {48, 72, 207, 88},    {48, 96, 207, 112},  {48, 120, 207, 136},
    };

    class Keypad {
    public:
        /* 00 */ MenuTouch mTouch;
        /* 0C */ MenuTouch mPrevious;
        /* 18 */ u16 mX;
        /* 1A */ u16 mY;
        /* 1C */ u16 mWidth;
        /* 1E */ u16 mHeight;
        /* 20 */ u16 mKey;
        /* 24 */

        Keypad() {
            Update();
            Select(0, 0, 0, 0, 0xFFFF);
        }

        void Update() {
            mPrevious.flags     = mTouch.flags;
            mPrevious.x         = mTouch.x;
            mPrevious.y         = mTouch.y;
            mPrevious.previousX = mTouch.previousX;
            mPrevious.previousY = mTouch.previousY;
            GetTouch(&mTouch);
        }
        void Select(u16 x, u16 y, u16 width, u16 height, u16 key) {
            mX      = x;
            mY      = y;
            mWidth  = width;
            mHeight = height;
            mKey    = key;
        }
        bool IsDown(const MenuTouch &touch) const {
            if (touch.flags & MenuTouch::Down) {
                return true;
            }
            return false;
        }
        bool Pressed() const {
            return IsDown(mTouch) && !IsDown(mPrevious);
        }
        bool Hit(u16 x, u16 y, u16 width, u16 height, bool active) const {
            if (active && mTouch.x >= x && mTouch.x <= x + width && mTouch.y >= y && mTouch.y <= y + height) {
                return true;
            }
            return false;
        }
        bool IsReleased() const {
            if (mTouch.flags & MenuTouch::Released) {
                return true;
            }
            return false;
        }
        bool Released() const {
            return Hit(mX, mY, mWidth, mHeight, IsReleased());
        }
        bool CheckKey(u16 x, u16 width, u16 key) {
            if (Hit(x, 56, width, 15, Pressed())) {
                Select(x, 56, width, 15, key);
            }
            return Released() && mKey == key;
        }
    };

    class cMultiWifiFriend : public cFieldMenuMode {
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
        /* 610C */ cG2DCellAnim mNextPage;
        /* 6178 */ cG2DCellAnim mPreviousPage;
        /* 61E4 */ cG2DCellAnim mNext;
        /* 6250 */ cG2DCellAnim mHighlight;
        /* 62BC */ cNtrPltRamBlk mBgPalette;
        /* 62DC */ cNtrBgScrVrmBlk mBg1;
        /* 6308 */ cNtrBgChrVrmBlk mBg2Chars;
        /* 632C */ cNtrBgScrVrmBlk mBg2;
        /* 6358 */ cNtrBgChrVrmBlk mBg3Chars;
        /* 637C */ cNtrBgScrVrmBlk mBg3;
        /* 63A8 */ u8 mPage;
        /* 63A9 */ u8 mBackground;
        /* 63AA */ u8 mLoadedBackground;
        /* 63AC */ Keypad mKeypad;
        /* 63D0 */ cNtrObjChrVrmBlk mUnk_63D0;
        /* 63F4 */ cNtrPltRamBlk mUnk_63F4;
        /* 6414 */ MenuCells mUnk_6414;
        /* 642C */ MenuAnimations mUnk_642C;
        /* 6444 */ u8 mLength;
        /* 6445 */ u8 mCursor;
        /* 6446 */ u16 mBlink;
        /* 6448 */ u16 mCursorX;
        /* 644A */ u8 mDigits[12];
        /* 6456 */ u8 mListPage;
        /* 6457 */ u8 mPageCount;
        /* 6458 */ u8 mSelection;
        /* 645C */ MenuPalette mPaletteAnim;
        /* 6474 */ u16 *mPaletteAddress;
        /* 6478 */ u8 mUnk_6478;
        /* 647C */ u64 mFriendKey;
        /* 6484 */ MenuMotion mMotion;
        /* 6704 */ u8 mSaveError;
        /* 6708 */

        cMultiWifiFriend();
        virtual ~cMultiWifiFriend();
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
        void DrawMenu();
        void DrawList();
        void DrawDeletePrompt();
        void DrawDeleted();
        void DrawFriendKey();
        void DrawKeypad();
        void DrawNotice();
        void ClearText();
        void LoadPalette(cNtrPltRamBlk *block, const char *path);
        bool CheckButton(MenuTouch *touch, u8 index, u8 *result);
        void SetPage(u8 page);
        void UpdateKeypad();
        void MoveLeft();
        void MoveRight();
        void Backspace();
        void DeleteDigit();
        void ClearCode();
        void RegisterFriend();
        bool CheckFriend(MenuTouch *touch, u8 *result, u8 *row);
        void InitList();
        void WaitForSave();
        void ShowSaveError();
        void Halt();
    };

    cMultiWifiFriend::cMultiWifiFriend() :
        mMessage(120),
        mMessageBuffer(0) {
        mSaveError  = 0;
        mMenuId     = 57;
        mNextMenuId = 57;
        mState      = 0;
    }

    cMultiWifiFriend::~cMultiWifiFriend() {
        this->vfunc_1C();
    }

    void cMultiWifiFriend::vfunc_08() {
        if (mState != 0) {
            return;
        }
        this->InitGraphics();
        this->vfunc_0C();
        this->vfunc_10();
        mState            = 6;
        mLoadedBackground = 3;
        mKeypad.Update();
        DWCUserData *user = data_020ddb30->GetWifiUser();
        mFriendKey        = Multiplayer::GetInstance()->GetWifi()->CreateFriendKey(user);
        this->ClearCode();
        this->SetPage(0);
        MenuManager::GetInstance()->mShowLinkLevel = true;
    }

    void cMultiWifiFriend::InitGraphics() {
        InitMainGraphics();
    }

    void cMultiWifiFriend::vfunc_0C() {
        AllocateMainScreens(*this);
    }

    void cMultiWifiFriend::vfunc_10() {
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
            mPaletteAnim.Load(data_020ddb30->Get2DPath("/down_menu/cell/sis1505_anim.NCLR"));
            mPaletteAddress = (u16 *) HW_OBJ_PLTT;
            mPaletteAddress += (mObjPalette.mFirstPalette + 1) * 16;
            mUnk_6478 = 8;
        }
        mCells.Load(data_020ddb30->Get2DPath("/down_menu/cell/sis1505_icon.NCER"));
        mAnimations.Load(data_020ddb30->Get2DPath("/down_menu/cell/sis1505_icon.NANR"));

        mNextPage.Init(mCells.mData, mAnimations.mData, NULL);
        mNextPage.SetSequence(19, true);
        mPreviousPage.Init(mCells.mData, mAnimations.mData, NULL);
        mPreviousPage.SetSequence(20, true);
        mNext.Init(mCells.mData, mAnimations.mData, NULL);
        mNext.SetSequence(52, true);
        mHighlight.Init(mCells.mData, mAnimations.mData, NULL);
        mHighlight.SetSequence(123, true);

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
            buffer.Load(data_020ddb30->Get2DPath("/down_menu/bg/sis1980_muts_bg1_nsc.bin"));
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

    s32 cMultiWifiFriend::vfunc_2C(fx32 step) {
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
                mNextPage.Tick(FX32_ONE);
                mPreviousPage.Tick(FX32_ONE);
                mNext.Tick(FX32_ONE);
                mHighlight.Tick(FX32_ONE);
                mBlink += step >> FX32_SHIFT;
                switch (mPage) {
                    case 0:
                        break;
                    case 12:
                        this->WaitForSave();
                        break;
                    case 13:
                        this->ShowSaveError();
                        break;
                    case 14:
                        this->Halt();
                        break;
                    case 15:
                        break;
                }
                break;
        }
        return 57;
    }

    u8 cMultiWifiFriend::vfunc_5C(MenuTouch *touch, u8 result) {
        if (FadeManager::GetInstance()->mFading) {
            return 0;
        }
        if (mMotion.mSlots[0].type == 4 || mMotion.mSlots[1].type == 4 || mMotion.mSlots[2].type == 4) {
            return 0;
        }
        if ((mPage == 0 || mPage == 1 || mPage == 5) && this->CheckButton(touch, 0, &result)) {
            if (mPage == 0) {
                ChangeMainMenu(51);
                data_020ddbd8->PlaySound(1);
                return result;
            }
            this->SetPage(0);
            data_020ddbd8->PlaySound(1);
            return result;
        }
        if (mPage == 0 && this->CheckButton(touch, 7, &result)) {
            this->InitList();
            this->SetPage(1);
            data_020ddbd8->PlaySound(0);
            return result;
        }
        if (mPage == 0 && this->CheckButton(touch, 8, &result)) {
            if (mFriendKey == 0) {
                this->SetPage(10);
            } else {
                this->SetPage(4);
            }
            data_020ddbd8->PlaySound(0);
            return result;
        }
        u8 row;
        if (mPage == 1 && this->CheckFriend(touch, &result, &row)) {
            mSelection = mListPage * 4 + row;
        }
        if (mPage == 1 && this->CheckButton(touch, 6, &result) && mPageCount > 1) {
            mListPage  = (mListPage + mPageCount - 1) % mPageCount;
            mSelection = mListPage * 4;
            data_020ddbd8->PlaySound(0);
            return result;
        }
        if (mPage == 1 && this->CheckButton(touch, 5, &result) && mPageCount > 1) {
            mListPage  = (mListPage + 1) % mPageCount;
            mSelection = mListPage * 4;
            data_020ddbd8->PlaySound(0);
            return result;
        }
        if (mPage == 1 && data_020ddb30->GetFriendCount() && this->CheckButton(touch, 1, &result)) {
            this->SetPage(2);
            data_020ddbd8->PlaySound(0);
            return result;
        }
        if (mPage == 2 && this->CheckButton(touch, 2, &result)) {
            DWCFriendData entry = data_020ddb30->GetFriend(mSelection);
            data_020ddb30->UpdateFriend(&entry, 0, NULL);
            this->SetPage(3);
            data_020ddbd8->PlaySound(0);
            return result;
        }
        if (mPage == 2 && this->CheckButton(touch, 3, &result)) {
            this->SetPage(1);
            data_020ddbd8->PlaySound(1);
            return result;
        }
        if (mPage == 3 && (touch->flags & MenuTouch::Released)) {
            this->InitList();
            this->SetPage(1);
            data_020ddbd8->PlaySound(0);
            return result;
        }
        if (mPage == 0 && this->CheckButton(touch, 9, &result)) {
            if (!mFriendKey) {
                this->SetPage(11);
            } else if (data_020ddb30->GetFriendCount() < 20) {
                this->ClearCode();
                this->SetPage(5);
            } else {
                this->SetPage(8);
            }
            data_020ddbd8->PlaySound(0);
            return result;
        }
        if (mPage == 4 && (touch->flags & MenuTouch::Released)) {
            this->SetPage(0);
            data_020ddbd8->PlaySound(0);
            return result;
        }
        if (mPage == 5) {
            this->UpdateKeypad();
        }
        if (mPage == 5 && mLength == 12 && this->CheckButton(touch, 4, &result)) {
            this->RegisterFriend();
            data_020ddbd8->PlaySound(0);
            return result;
        }
        if (mPage == 6 && (touch->flags & MenuTouch::Released)) {
            this->SetPage(12);
            data_020ddb30->SavePartyPositions();
            if (data_020ddb30->mSaveSlot == 0) {
                SaveManager::GetInstance()->Start(2);
            } else {
                SaveManager::GetInstance()->Start(4);
            }
            data_020ddbd8->PlaySound(0);
            return result;
        }
        if (mPage == 7 && (touch->flags & MenuTouch::Released)) {
            this->SetPage(5);
            data_020ddbd8->PlaySound(0);
            return result;
        }
        if (mPage == 8 && (touch->flags & MenuTouch::Released)) {
            this->SetPage(0);
            data_020ddbd8->PlaySound(0);
            return result;
        }
        if (mPage == 9 && (touch->flags & MenuTouch::Released)) {
            this->SetPage(0);
            data_020ddbd8->PlaySound(0);
            return result;
        }
        if (mPage == 10 && (touch->flags & MenuTouch::Released)) {
            this->SetPage(0);
            data_020ddbd8->PlaySound(0);
            return result;
        }
        if (mPage == 11 && (touch->flags & MenuTouch::Released)) {
            this->SetPage(0);
            data_020ddbd8->PlaySound(0);
            return result;
        }

        return result;
    }

    void cMultiWifiFriend::UpdateKeypad() {
        mKeypad.Update();
        if (mKeypad.CheckKey(47, 15, 20)) {
            this->MoveLeft();
            data_020ddbd8->PlaySound(0);
        }
        if (mKeypad.CheckKey(63, 15, 21)) {
            this->MoveRight();
            data_020ddbd8->PlaySound(0);
        }
        if (mKeypad.CheckKey(79, 32, 22)) {
            this->Backspace();
            data_020ddbd8->PlaySound(1);
        }
        if (mKeypad.CheckKey(111, 32, 23)) {
            this->DeleteDigit();
            data_020ddbd8->PlaySound(1);
        }
        if (mKeypad.Hit(48, 72, 159, 15, mKeypad.Pressed())) {
            u8 key = (mKeypad.mTouch.x - 48) / 16;
            mKeypad.Select(47 + 16 * key, 72, 16, 16, key);
        }
        if (mKeypad.Released() && mKeypad.mKey < 20) {
            u8 digit = ((u8) mKeypad.mKey + 1) % 10;
            if (mLength < 12 && mCursor != mLength + 1) {
                for (s16 i = mLength; i >= mCursor; --i) {
                    mDigits[i] = mDigits[i - 1];
                }
                ++mLength;
            }
            if (mCursor == mLength + 1) {
                mDigits[mLength] = digit;
                mLength += mLength < 12 ? 1 : 0;
            } else {
                mDigits[mCursor - 1] = digit;
            }
            this->MoveRight();
            data_020ddbd8->PlaySound(0);
        }
    }

    void cMultiWifiFriend::MoveLeft() {
        mCursor -= mCursor - 1 > 0 ? 1 : 0;
        mBlink = 0;
    }

    void cMultiWifiFriend::MoveRight() {
        mCursor += mCursor + 1 <= mLength + 1 ? 1 : 0;
        mCursor = mCursor > 12 ? 12 : mCursor;
        mBlink  = 0;
    }

    void cMultiWifiFriend::Backspace() {
        if (mLength == 0 || mCursor == 1) {
            return;
        }
        if (mCursor == mLength + 1) {
            this->MoveLeft();
        } else {
            for (u8 i = mCursor - 1; i < mLength; ++i) {
                mDigits[i - 1] = mDigits[i];
            }
            this->MoveLeft();
        }
        --mLength;
    }

    void cMultiWifiFriend::DeleteDigit() {
        if (mLength == 0 || mCursor == mLength + 1) {
            return;
        }
        for (u8 i = mCursor - 1; i < mLength - 1; ++i) {
            mDigits[i] = mDigits[i + 1];
        }
        --mLength;
    }

    void cMultiWifiFriend::ClearCode() {
        mLength  = 0;
        mCursor  = 1;
        mBlink   = 0;
        mCursorX = 43;
    }

    void cMultiWifiFriend::RegisterFriend() {
        u64 key = 0;
        u8 i;
        for (i = 0; i < 11; ++i) {
            key += (u64) mDigits[i];
            key *= 10;
        }
        key += mDigits[i];
        s32 page;
        DWCUserData *user = data_020ddb30->GetWifiUser();
        if (Multiplayer::GetInstance()->GetWifi()->CheckFriendKey(user, key) && mFriendKey != key) {
            DWCFriendData token;
            GameData *game     = data_020ddb30;
            Multiplayer *multi = Multiplayer::GetInstance();
            multi->CreateFriendToken(game->GetWifiUser(), &token, key);
            page = data_020ddb30->UpdateFriend(&token, 1, NULL) ? 6 : 9;
        } else {
            page = 7;
        }
        this->SetPage(page);
    }

    s32 cMultiWifiFriend::vfunc_30() {
        switch (mState) {
            case 8:
                return 1;
            case 4:
            case 5:
            case 6:
                this->ClearText();
                switch (mPage) {
                    case 0:
                        this->DrawMenu();
                        break;
                    case 1:
                        this->DrawList();
                        break;
                    case 2:
                        this->DrawDeletePrompt();
                        break;
                    case 3:
                        this->DrawDeleted();
                        break;
                    case 4:
                        this->DrawFriendKey();
                        break;
                    case 5:
                        this->DrawKeypad();
                        break;
                    case 6:
                    case 7:
                    case 8:
                    case 9:
                    case 10:
                    case 11:
                        this->DrawNotice();
                        break;
                    case 12:
                        mMessage.SetMessage(109);
                        this->DrawMessage(mText, 32, 1, &mMessage, false, 10, 2, 0, 0);
                        mMessage.SetMessage(79);
                        this->DrawMessage(mText, 32, 1, &mMessage, false, 27, 43, 0, 0);
                        DrawMainAnimation(mNext, 228, 160, mObjChars, mObjPalette, 2);
                        break;
                    case 13:
                    case 14:
                        mMessage.SetMessage(109);
                        this->DrawMessage(mText, 32, 1, &mMessage, false, 10, 2, 0, 0);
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
                        break;
                    case 15:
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

    void cMultiWifiFriend::DrawMenu() {
        mMessage.SetMessage(106);
        this->DrawMessage(mText, 32, 1, &mMessage, false, 10, 2, 0, 0);
        if (mMotion.mSlots[0].type != 4) {
            mMessage.SetMessage(110);
            this->DrawMessage(mText, 32, 0, &mMessage, false, 72, 54, 0, 0);
        }
        if (mMotion.mSlots[1].type != 4) {
            mMessage.SetMessage(111);
            this->DrawMessage(mText, 32, 0, &mMessage, false, 72, 86, 0, 0);
        }
        if (mMotion.mSlots[2].type != 4) {
            mMessage.SetMessage(112);
            this->DrawMessage(mText, 32, 0, &mMessage, false, 72, 118, 0, 0);
        }
        s32 sequence = MenuManager::GetInstance()->GetButtonState(0);
        DrawMainCell(&mCells, &mAnimations, 224, 176, mObjChars, mObjPalette, 2, (u8) sequence, 0);
        s16 y    = mMotion.mSlots[0].y + 48;
        sequence = MenuManager::GetInstance()->GetButtonState(7) ? 113 : 112;
        DrawMainCell(&mCells, &mAnimations, 60, y, mObjChars, mObjPalette, 2, (u8) sequence, 0);
        y        = mMotion.mSlots[1].y + 80;
        sequence = MenuManager::GetInstance()->GetButtonState(8) ? 113 : 112;
        DrawMainCell(&mCells, &mAnimations, 60, y, mObjChars, mObjPalette, 2, (u8) sequence, 0);
        y        = mMotion.mSlots[2].y + 112;
        sequence = MenuManager::GetInstance()->GetButtonState(9) ? 113 : 112;
        DrawMainCell(&mCells, &mAnimations, 60, y, mObjChars, mObjPalette, 2, (u8) sequence, 0);
    }

    void cMultiWifiFriend::DrawList() {
        mMessage.SetMessage(107);
        this->DrawMessage(mText, 32, 1, &mMessage, false, 10, 2, 0, 0);
        {
            s32 spacing = 24;
            if (data_020ddb30->mLanguage == 1) {
                spacing = 0;
            }
            mMessage.SetMessage(181);
            s32 y = MenuManager::GetInstance()->GetButtonState(1) ? 163 : 162;
            this->DrawMessage(mText, 32, 0, &mMessage, false, 110, y, 0, spacing);
        }
        mMessage.Format("%2d/%2d", mListPage + 1, mPageCount);
        this->DrawMessage(mText, 32, 1, &mMessage, false, 209, 27, 0, 0);

        DWCFriendData *friends;
        GameData *game     = data_020ddb30;
        Multiplayer *multi = Multiplayer::GetInstance();
        friends            = game->GetFriends();
        for (u8 i = mListPage * 4; i < (mListPage + 1) * 4; ++i) {
            switch (multi->GetWifi()->GetFriendDataType(&friends[i])) {
                case DWC_FRIENDDATA_NODATA:
                    break;
                case DWC_FRIENDDATA_LOGIN_ID:
                case DWC_FRIENDDATA_FRIEND_KEY:
                    if (game->GetFriendName(i)[0]) {
                        s32 spacing = 12;
                        if (data_020ddb30->mLanguage == 1) {
                            spacing = 0;
                        }
                        mMessage.Format(game->GetFriendName(i));
                        this->DrawMessage(mText, 32, 1, &mMessage, false, 54, 51 + (i % 4) * 24, 0, spacing);
                    } else {
                        u64 key = multi->GetWifi()->GetFriendKey(&friends[i]);
                        mMessage.Format("%06d%06d", (s32) (key / 1000000), (s32) (key % 1000000));
                        this->DrawMessage(mText, 32, 1, &mMessage, false, 54, 51 + (i % 4) * 24, 0, 12);
                    }
                    break;
                case DWC_FRIENDDATA_GS_PROFILE_ID: {
                    char *name = game->GetFriendName(i);
                    if (name[0]) {
                        s32 spacing = 12;
                        if (data_020ddb30->mLanguage == 1) {
                            spacing = 0;
                        }
                        mMessage.Format(game->GetFriendName(i));
                        this->DrawMessage(mText, 32, 1, &mMessage, false, 54, 51 + (i % 4) * 24, 0, spacing);
                    } else {
                        mMessage.Format("%d%d%d%d%d%d%d%d%d%d%d%d", name[1], name[2], name[3], name[4], name[5], name[6],
                                        name[7], name[8], name[9], name[10], name[11], name[12]);
                        this->DrawMessage(mText, 32, 1, &mMessage, false, 54, 51 + (i % 4) * 24, 0, 12);
                    }
                    break;
                }
            }
        }
        s32 sequence = MenuManager::GetInstance()->GetButtonState(0);
        DrawMainCell(&mCells, &mAnimations, 224, 176, mObjChars, mObjPalette, 2, (u8) sequence, 0);
        {
            u8 sequence = game->GetFriendCount() == 0 ? 108 : (MenuManager::GetInstance()->GetButtonState(1) ? 14 : 13);
            u8 palette  = mObjPalette.mFirstPalette;
            u16 tile    = mObjChars.mTileOffset;
            s32 y       = MenuManager::GetInstance()->GetButtonState(1) ? 159 : 158;
            MenuManager::GetInstance()->GetMainOam()->DrawCell(&mCells, &mAnimations, 104, y, tile, palette, 2, sequence, 0);
        }
        if (mPageCount > 1) {
            if (MenuManager::GetInstance()->GetButtonState(5)) {
                DrawMainCell(&mCells, &mAnimations, 236, 70, mObjChars, mObjPalette, 2, 22, 0);
            } else {
                DrawMainAnimation(mNextPage, 236, 70, mObjChars, mObjPalette, 2);
            }
            if (MenuManager::GetInstance()->GetButtonState(6)) {
                DrawMainCell(&mCells, &mAnimations, 4, 70, mObjChars, mObjPalette, 2, 21, 0);
            } else {
                DrawMainAnimation(mPreviousPage, 4, 70, mObjChars, mObjPalette, 2);
            }
        }
        if (game->GetFriendCount()) {
            u8 palette = mObjPalette.mFirstPalette;
            u16 tile   = mObjChars.mTileOffset;
            MenuManager::GetInstance()->GetMainOam()->DrawAnimation(&mHighlight, 48, 48 + (mSelection % 4) * 24, tile, palette,
                                                                    2);
        }
    }

    void cMultiWifiFriend::DrawDeletePrompt() {
        mMessage.SetMessage(107);
        this->DrawMessage(mText, 32, 1, &mMessage, false, 10, 2, 0, 0);
        {
            s32 spacing = 24;
            s32 x       = 8;
            if (data_020ddb30->mLanguage == 1) {
                spacing = 0;
                x       = 8;
            }
            mMessage.SetMessage(179);
            s32 y = MenuManager::GetInstance()->GetButtonState(2) ? 151 : 150;
            this->DrawMessage(mText, 32, 0, &mMessage, false, 70 + x, y, 0, spacing);
        }
        {
            s32 x = 0;
            if (data_020ddb30->mLanguage == 1) {
                x = 12;
            }
            mMessage.SetMessage(180);
            s32 y = MenuManager::GetInstance()->GetButtonState(3) ? 151 : 150;
            this->DrawMessage(mText, 32, 0, &mMessage, false, 150 + x, y, 0, 0);
        }
        mMessage.SetMessage(97);
        this->DrawMessage(mText, 32, 1, &mMessage, false, 29, 75, 0, 0);
        DWCFriendData entry = data_020ddb30->GetFriend(mSelection);
        switch (Multiplayer::GetInstance()->GetWifi()->GetFriendDataType(&entry)) {
            case DWC_FRIENDDATA_NODATA:
                break;
            case DWC_FRIENDDATA_LOGIN_ID:
            case DWC_FRIENDDATA_FRIEND_KEY:
                if (data_020ddb30->GetFriendName(mSelection)[0]) {
                    mMessage.Format(data_020ddb30->GetFriendName(mSelection));
                    this->DrawMessage(mText, 32, 1, &mMessage, false, 48, 40, 0, 12);
                } else {
                    u64 key = Multiplayer::GetInstance()->GetWifi()->GetFriendKey(&entry);
                    mMessage.Format("%06d%06d", (s32) (key / 1000000), (s32) (key % 1000000));
                    this->DrawMessage(mText, 32, 1, &mMessage, false, 48, 40, 0, 12);
                }
                break;
            case DWC_FRIENDDATA_GS_PROFILE_ID: {
                char *name = data_020ddb30->GetFriendName(mSelection);
                if (name[0]) {
                    mMessage.Format(data_020ddb30->GetFriendName(mSelection));
                    this->DrawMessage(mText, 32, 1, &mMessage, false, 48, 40, 0, 12);
                } else {
                    mMessage.Format("%d%d%d%d%d%d%d%d%d%d%d%d", name[1], name[2], name[3], name[4], name[5], name[6], name[7],
                                    name[8], name[9], name[10], name[11], name[12]);
                    this->DrawMessage(mText, 32, 1, &mMessage, false, 48, 40, 0, 12);
                }
                break;
            }
        }
        {
            u8 sequence = MenuManager::GetInstance()->GetButtonState(2) ? 18 : 17;
            u8 palette  = mObjPalette.mFirstPalette;
            u16 tile    = mObjChars.mTileOffset;
            s32 y       = MenuManager::GetInstance()->GetButtonState(2) ? 145 : 144;
            MenuManager::GetInstance()->GetMainOam()->DrawCell(&mCells, &mAnimations, 64, y, tile, palette, 2, sequence, 0);
        }
        {
            u8 palette;
            u8 sequence = MenuManager::GetInstance()->GetButtonState(3) ? 18 : 17;
            palette     = mObjPalette.mFirstPalette;
            u16 tile    = mObjChars.mTileOffset;
            s32 y       = MenuManager::GetInstance()->GetButtonState(3) ? 145 : 144;
            MenuManager::GetInstance()->GetMainOam()->DrawCell(&mCells, &mAnimations, 144, y, tile, palette, 2, sequence, 0);
        }
    }

    void cMultiWifiFriend::DrawDeleted() {
        mMessage.SetMessage(107);
        this->DrawMessage(mText, 32, 1, &mMessage, false, 10, 2, 0, 0);
        mMessage.SetMessage(98);
        this->DrawMessage(mText, 32, 1, &mMessage, false, 29, 75, 0, 0);
        DrawMainAnimation(mNext, 228, 160, mObjChars, mObjPalette, 2);
    }

    void cMultiWifiFriend::DrawFriendKey() {
        mMessage.SetMessage(108);
        this->DrawMessage(mText, 32, 1, &mMessage, false, 10, 2, 0, 0);
        mMessage.SetMessage(100);
        this->DrawMessage(mText, 32, 1, &mMessage, false, 55, 55, 0, 0);
        mMessage.Format("%06d%06d", (s32) (mFriendKey / 1000000), (s32) (mFriendKey % 1000000));
        this->DrawMessage(mText, 32, 1, &mMessage, false, 55, 87, 0, 12);
        DrawMainAnimation(mNext, 228, 160, mObjChars, mObjPalette, 2);
    }

    void cMultiWifiFriend::DrawKeypad() {
        mMessage.SetMessage(109);
        this->DrawMessage(mText, 32, 1, &mMessage, false, 10, 2, 0, 0);
        {
            s32 spacing = 24;
            if (data_020ddb30->mLanguage == 1) {
                spacing = 0;
            }
            mMessage.SetMessage(6);
            s32 y = MenuManager::GetInstance()->GetButtonState(4) ? 110 : 108;
            this->DrawMessage(mText, 32, 0, &mMessage, false, 110, y, 0, spacing);
        }
        mMessage.Format("1234567890");
        this->DrawMessage(mText, 32, 0, &mMessage, false, 53, 75, 0, 16);
        mMessage.Format("BS");
        this->DrawMessage(mText, 32, 0, &mMessage, false, 91, 59, 0, 0);
        mMessage.Format("DEL");
        this->DrawMessage(mText, 32, 0, &mMessage, false, 120, 59, 0, 0);
        for (u8 i = 0; i < mLength; ++i) {
            mMessage.Format("%d", mDigits[i]);
            this->DrawMessage(mText, 32, 1, &mMessage, false, 48 + 14 * i, 38, 0, 0);
        }
        s32 sequence = MenuManager::GetInstance()->GetButtonState(0);
        DrawMainCell(&mCells, &mAnimations, 224, 176, mObjChars, mObjPalette, 2, (u8) sequence, 0);
        {
            u8 sequence = MenuManager::GetInstance()->GetButtonState(4) ? 14 : (mLength != 12 ? 108 : 13);
            u8 palette  = mObjPalette.mFirstPalette;
            u16 tile    = mObjChars.mTileOffset;
            s32 y       = MenuManager::GetInstance()->GetButtonState(4) ? 105 : 104;
            MenuManager::GetInstance()->GetMainOam()->DrawCell(&mCells, &mAnimations, 104, y, tile, palette, 2, sequence, 0);
        }

        if (mKeypad.Hit(mKeypad.mX, mKeypad.mY, mKeypad.mWidth, mKeypad.mHeight, mKeypad.IsDown(mKeypad.mTouch))) {
            u16 keySequence;
            if (mKeypad.mKey == 22 || mKeypad.mKey == 23) {
                keySequence = 124;
            } else if (mKeypad.mKey == 20) {
                keySequence = 125;
            } else if (mKeypad.mKey == 21) {
                keySequence = 126;
            } else {
                keySequence = 7;
            }
            DrawMainCell(&mCells, &mAnimations, mKeypad.mX, mKeypad.mY, mObjChars, mObjPalette, 2, keySequence, 0);
        }
        u16 target = 43 + 14 * (mCursor - 1);
        s32 step   = (s16) ((target - mCursorX) / 6);
        if (mCursorX < target) {
            step++;
        } else if (mCursorX > target) {
            step--;
        } else {
            step = 0;
        }
        mCursorX += step;
        if (mBlink % 60 < 30) {
            u8 palette = mObjPalette.mFirstPalette;
            u16 tile   = mObjChars.mTileOffset;
            MenuManager::GetInstance()->GetMainOam()->DrawCell(&mCells, &mAnimations, mCursorX, 35, tile, palette, 2, 127, 0);
        }
    }

    void cMultiWifiFriend::DrawNotice() {
        switch (mPage) {
            case 0:
            case 1:
            case 2:
            case 3:
            case 4:
            case 5:
                break;
            case 6:
                mMessage.SetMessage(109);
                this->DrawMessage(mText, 32, 1, &mMessage, false, 10, 2, 0, 0);
                mMessage.SetMessage(103);
                this->DrawMessage(mText, 32, 1, &mMessage, false, 27, 43, 0, 0);
                break;
            case 7:
                mMessage.SetMessage(109);
                this->DrawMessage(mText, 32, 1, &mMessage, false, 10, 2, 0, 0);
                mMessage.SetMessage(102);
                this->DrawMessage(mText, 32, 1, &mMessage, false, 27, 43, 0, 0);
                break;
            case 8:
                mMessage.SetMessage(109);
                this->DrawMessage(mText, 32, 1, &mMessage, false, 10, 2, 0, 0);
                mMessage.SetMessage(104);
                this->DrawMessage(mText, 32, 1, &mMessage, false, 27, 43, 0, 0);
                break;
            case 9:
                mMessage.SetMessage(109);
                this->DrawMessage(mText, 32, 1, &mMessage, false, 10, 2, 0, 0);
                mMessage.SetMessage(105);
                this->DrawMessage(mText, 32, 1, &mMessage, false, 27, 43, 0, 0);
                break;
            case 10:
                mMessage.SetMessage(108);
                this->DrawMessage(mText, 32, 1, &mMessage, false, 10, 2, 0, 0);
                mMessage.SetMessage(99);
                this->DrawMessage(mText, 32, 1, &mMessage, false, 29, 43, 0, 0);
                break;
            case 11:
                mMessage.SetMessage(109);
                this->DrawMessage(mText, 32, 1, &mMessage, false, 10, 2, 0, 0);
                mMessage.SetMessage(101);
                this->DrawMessage(mText, 32, 1, &mMessage, false, 29, 43, 0, 0);
                break;
        }
        DrawMainAnimation(mNext, 228, 160, mObjChars, mObjPalette, 2);
    }

    void cMultiWifiFriend::vfunc_20(s32 arg) {
        CopyMainGraphics(*this);
        if (mLoadedBackground != mBackground) {
            cBuffer buffer(0);
            switch (mBackground) {
                case 0:
                    buffer.Load(data_020ddb30->Get2DPath("/down_menu/bg/sis151e_stka_bg1_nsc.bin"));
                    break;
                case 1:
                    buffer.Load(data_020ddb30->Get2DPath("/down_menu/bg/sis1982_wifr_bg1_nsc.bin"));
                    break;
                case 3:
                    buffer.Load(data_020ddb30->Get2DPath("/down_menu/bg/sis1980_muts_bg1_nsc.bin"));
                    break;
                case 2:
                    buffer.Load(data_020ddb30->Get2DPath("/down_menu/bg/sis1983_wico_bg1_nsc.bin"));
                    break;
                default:
                    return;
            }
            cNsc file(buffer.mData);
            CopyBgScreen(file, mBg2, mBg2Chars, mBgPalette, 2, false);
            mLoadedBackground = mBackground;
        }
    }

    void cMultiWifiFriend::vfunc_1C() {
        this->vfunc_18();
        DeleteCharacters();
    }

    void cMultiWifiFriend::vfunc_18() {
        if (mObjChars.IsAllocated()) {
            this->ClearText();
            MI_CpuCopyFast(mText, mTextChars.GetAddress(), sizeof(mText));
            mMessageBuffer.Free();
            MenuManager::GetInstance()->GetMainOam()->Clear();
            MI_CpuCopyFast(MenuManager::GetInstance()->GetMainOam()->mObjects, (void *) HW_OAM, HW_OAM_SIZE);
            mCells.Free();
            mAnimations.Free();
            mUnk_6414.Free();
            mUnk_642C.Free();
            MenuManager::GetInstance()->GetMainObj()->FreeChars(&mObjChars);
            MenuManager::GetInstance()->GetMainObj()->FreeChars(&mUnk_63D0);
            MenuManager::GetInstance()->GetMainObjPalette()->FreePalette(&mObjPalette);
            MenuManager::GetInstance()->GetMainObjPalette()->FreePalette(&mUnk_63F4);
            MenuManager::GetInstance()->GetMainBg()->FreeChars(&mTextChars);
            MenuManager::GetInstance()->GetMainBg()->FreeChars(&mBg2Chars);
            MenuManager::GetInstance()->GetMainBg()->FreeChars(&mBg3Chars);
            MenuManager::GetInstance()->GetMainBgPalette()->FreePalette(&mTextPalette);
            MenuManager::GetInstance()->GetMainBgPalette()->FreePalette(&mBgPalette);
            MenuManager::GetInstance()->GetMainBg()->FreeScreen(&mBg1);
            MenuManager::GetInstance()->GetMainBg()->FreeScreen(&mBg2);
            MenuManager::GetInstance()->GetMainBg()->FreeScreen(&mBg3);
            mPaletteAnim.Free();
            GX_SetVisiblePlane(GX_PLANEMASK_NONE);
        }
    }

    void cMultiWifiFriend::ClearText() {
        MI_CpuClearFast(mText, sizeof(mText));
    }

    bool cMultiWifiFriend::vfunc_60(MenuTouch *touch, u8 index) {
        return HitMenuButton(sButtons, touch, index);
    }

    bool cMultiWifiFriend::CheckButton(MenuTouch *touch, u8 index, u8 *result) {
        return CheckMenuButton(*this, touch, index, result);
    }

    bool cMultiWifiFriend::CheckFriend(MenuTouch *touch, u8 *result, u8 *row) {
        for (u8 i = 0; i < 4; ++i) {
            if (i + 4 * mListPage >= data_020ddb30->GetFriendCount()) {
                break;
            }
            if (this->vfunc_60(touch, i + 10)) {
                if ((touch->flags & MenuTouch::Down) && !(touch->flags & MenuTouch::Held)) {
                    MenuManager *menu = MenuManager::GetInstance();
                    menu->SetButtonState(i + 10, 1, 1);
                    MenuManager::GetInstance()->mPressedButton = i + 10;
                    *result                                    = 1;
                }
                if ((touch->flags & MenuTouch::Released) && i + 10 == MenuManager::GetInstance()->mPressedButton) {
                    *row = i;
                    return true;
                }
            }
        }
        return false;
    }

    bool cMultiWifiFriend::vfunc_64(MenuTouch *touch, u8 index) {
        return CancelMenuButton(*this, sButtons, touch, index);
    }

    void cMultiWifiFriend::LoadPalette(cNtrPltRamBlk *block, const char *path) {
        LoadMainPalette(block, path);
    }

    void cMultiWifiFriend::vfunc_58() {
        if (MenuManager::GetInstance()->mUnk_1013) {
            MenuManager::GetInstance()->mPressedButton = 0xFF;
            EnableMenuButton(2);
            EnableMenuButton(3);
            EnableMenuButton(0);
            EnableMenuButton(4);
            EnableMenuButton(7);
            EnableMenuButton(8);
            EnableMenuButton(9);
            EnableMenuButton(5);
            EnableMenuButton(6);
            EnableMenuButton(1);
        }
    }
    void cMultiWifiFriend::InitList() {
        mPageCount = (data_020ddb30->GetFriendCount() - 1) / 4 + 1;
        mPageCount = data_020ddb30->GetFriendCount() ? mPageCount : 1;
        mSelection = 0;
        mListPage  = 0;
    }

    void cMultiWifiFriend::SetPage(u8 page) {
        mPage                                             = page;
        MenuManager::GetInstance()->GetSubMenu()->mRedraw = true;
        switch (mPage) {
            case 0:
                mMotion.MoveY(4, 0, 6, 0, 0, true);
                mMotion.MoveY(4, -32, 6, 0, 1, true);
                mMotion.MoveY(4, -64, 6, 0, 2, true);
                MenuManager::GetInstance()->mFieldTextId = 19;
                mBackground                              = 3;
                break;
            case 1:
                if (data_020ddb30->GetFriendCount()) {
                    MenuManager::GetInstance()->mFieldTextId = 20;
                } else {
                    MenuManager::GetInstance()->mFieldTextId = 22;
                }
                mBackground = 1;
                break;
            case 4:
                MenuManager::GetInstance()->mFieldTextId = 23;
                mBackground                              = 0;
                break;
            case 2:
                MenuManager::GetInstance()->mFieldTextId = 20;
                mBackground                              = 0;
                break;
            case 3:
                MenuManager::GetInstance()->mFieldTextId = 21;
                mBackground                              = 0;
                break;
            case 5:
                MenuManager::GetInstance()->mFieldTextId = 24;
                mBackground                              = 2;
                break;
            case 6:
                MenuManager::GetInstance()->mFieldTextId = 24;
                mBackground                              = 0;
                break;
            case 7:
                MenuManager::GetInstance()->mFieldTextId = 24;
                mBackground                              = 0;
                break;
            case 8:
                MenuManager::GetInstance()->mFieldTextId = 24;
                mBackground                              = 0;
                break;
            case 9:
                MenuManager::GetInstance()->mFieldTextId = 24;
                mBackground                              = 0;
                break;
            case 10:
                MenuManager::GetInstance()->mFieldTextId = 23;
                mBackground                              = 0;
                break;
            case 11:
                MenuManager::GetInstance()->mFieldTextId = 24;
                mBackground                              = 0;
                break;
            case 12:
            case 13:
            case 14:
            case 15:
                break;
        }
    }
    void cMultiWifiFriend::WaitForSave() {
        SaveManager::GetInstance()->Update();
        if (SaveManager::GetInstance()->mOperation != SaveManager::IDLE) {
            return;
        }
        switch (SaveManager::GetInstance()->mResult) {
            case SaveManager::SUCCESS:
                this->SetPage(0);
                break;
            case SaveManager::FAILURE:
                mSaveError = 0;
                this->SetPage(13);
                break;
            case SaveManager::ERROR:
                mSaveError = 0;
                this->SetPage(13);
                break;
            case SaveManager::TIMEOUT:
                mSaveError = 1;
                this->SetPage(13);
                break;
            case SaveManager::NO_RESPONSE:
                mSaveError = 2;
                this->SetPage(13);
                break;
        }
    }

    void cMultiWifiFriend::ShowSaveError() {
        this->SetPage(14);
    }

    void cMultiWifiFriend::Halt() {
        func_0207b974();
    }

} // namespace MultiMenu
