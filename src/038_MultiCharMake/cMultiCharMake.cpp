#include "Character/cCharacter.hpp"
#include "Graphics/FadeManager.hpp"
#include "Item/Inventory.hpp"
#include "Menu/MenuInput.hpp"
#include "Menu/MenuMotion.hpp"
#include "Menu/MenuSizes.hpp"
#include "Menu/MultiMenu.hpp"
#include "Sound/SoundManager.hpp"

namespace MultiMenu {
    static const u8 sColors[]        = {1, 0, 2, 3, 4, 5, 6, 7};
    static const u8 sFaces[]         = {1, 0, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22};
    static const u16 sMasks[]        = {1,     2,     4,     8,     0x10,   0x20,   0x40,   0x80,
                                        0x100, 0x200, 0x400, 0x800, 0x1000, 0x2000, 0x4000, 0x8000};
    static const s16 sJobOffsets[34] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,  0, 0, 0,
                                        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, -5, 0, 0, 0};
    static const MenuRect sButtons[] = {
        {224, 176, 255, 192}, {64, 144, 112, 168},  {144, 144, 192, 168}, {180, 148, 227, 171}, {120, 148, 167, 171},
        {104, 152, 151, 175}, {164, 43, 243, 58},   {164, 67, 243, 82},   {164, 91, 243, 106},  {164, 115, 243, 130},
        {176, 20, 234, 35},   {176, 140, 234, 155}, {164, 43, 243, 58},   {164, 67, 243, 82},   {164, 91, 243, 106},
        {164, 115, 243, 130}, {24, 36, 104, 146},   {152, 36, 232, 146},
    };

    class cMultiCharMake : public cFieldMenuMode {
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
        /* 610C */ cG2DCellAnim mUp;
        /* 6178 */ cG2DCellAnim mDown;
        /* 61E4 */ cG2DCellAnim mHighlight;
        /* 6250 */ cNtrPltRamBlk mBgPalette;
        /* 6270 */ cNtrBgScrVrmBlk mBg1;
        /* 629C */ cNtrBgChrVrmBlk mBg2Chars;
        /* 62C0 */ cNtrBgScrVrmBlk mBg2;
        /* 62EC */ cNtrBgChrVrmBlk mBg3Chars;
        /* 6310 */ cNtrBgScrVrmBlk mBg3;
        /* 633C */ u8 mPage;
        /* 633D */ u8 mBackground;
        /* 633E */ u8 mLoadedBackground;
        /* 633F */ char mName[27];
        /* 635A */ u8 mGender;
        /* 635B */ u8 mFace;
        /* 635C */ u8 mColor;
        /* 635D */ u8 mFirstFace;
        /* 635E */ u8 mFirstColor;
        /* 6360 */ u32 mLocked;
        /* 6364 */ MenuMotion mMotion;
        /* 65E4 */ s16 mRepeat;
        /* 65E6 */ u8 mAlpha;
        /* 65E8 */

        cMultiCharMake();
        virtual ~cMultiCharMake();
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
        void DrawMenu();
        template <bool face> void DrawChoices();
        MenuMotion::Slot &ChoiceMotion(s16 index) {
            return mMotion.mSlots[index];
        }
        enum PreviewMotion {
            SELECTED,
            UNSELECTED
        };
        void DrawGender();
        void DrawPrompt();
        void ClearText();
        void LoadPalette(cNtrPltRamBlk *block, const char *path);
        bool CheckButton(MenuTouch *touch, u8 index, u8 *result);
        void SetPage(u8 page);
        void UpdatePreview(bool face, bool job);
        void SlideChoices(u8 motion);
        bool IsSliding() const {
            return mMotion.mSlots[3].type == 4 || mMotion.mSlots[7].type == 4;
        }
        void ConfirmGender() {
            this->SetPage(mGender != MenuManager::GetInstance()->mCharacterGender ? 6 : 0);
            gSoundManager->PlaySound(0);
        }
    };
    CHECK_MENU_SIZE(cMultiCharMake);

    cMultiCharMake::cMultiCharMake() :
        mMessage(120 * gGameData->GetTextCapacityMultiplier()),
        mMessageBuffer(0) {
        MenuManager::GetInstance()->mShowCharacters = true;
        mMenuId                                     = 49;
        mNextMenuId                                 = 49;
        mState                                      = 0;
    }

    cMultiCharMake::~cMultiCharMake() {
        this->Release();
    }

    void cMultiCharMake::Init() {
        if (mState != 0) {
            return;
        }
        this->InitGraphics();
        this->AllocateScreens();
        this->LoadGraphics();
        if (MenuManager::GetInstance()->mPreviousMainMenuId != 36) {
            strcpy(mName, gGameData->mLoginName);
            mGender = gGameData->mGender;
            mFace   = sFaces[gGameData->mFace];
            mColor  = sColors[gGameData->mColor];
            strcpy(MenuManager::GetInstance()->mLoginName, mName);
            u8 gender                                    = mGender;
            MenuManager::GetInstance()->mCharacterGender = gender;
            u8 face                                      = sFaces[mFace];
            MenuManager::GetInstance()->mCharacterFace   = face;
            u8 color                                     = sColors[mColor];
            MenuManager::GetInstance()->mCharacterColor  = color;
            mAlpha                                       = 0;
        } else {
            strcpy(mName, MenuManager::GetInstance()->mLoginName);
            mGender = MenuManager::GetInstance()->mCharacterGender;
            mFace   = sFaces[MenuManager::GetInstance()->mCharacterFace];
            mColor  = sColors[MenuManager::GetInstance()->mCharacterColor];
            mAlpha  = 0;
        }
        cCharacter *leader             = gCharacterManager->GetCharacter(0);
        CharacterAppearance appearance = leader->GetAppearance();
        s32 job                        = appearance.mJob;
        if (job < 17) {
            job += 17;
        }
        cCharacterManager &manager = *gCharacterManager;
        cCharacter *preview        = manager.CreateCharacter(29, appearance, 0, true);
        if (preview) {
            cVecFx32 position;
            gFieldController->ScreenToWorld(70, (u16) (150 + sJobOffsets[job]), &position, 100);
            preview->SetPosition(position);
            preview->PlayMotion(cCharacter::MOTION_WALK, FX32_ONE);
            preview->mBits.mHidden = 0;
            preview->SetAlpha(mAlpha);
        }
        preview = gCharacterManager->CreateCharacter(30, appearance, 0, true);
        if (preview) {
            cVecFx32 position;
            gFieldController->ScreenToWorld(192, (u16) (136 + sJobOffsets[job]), &position, 100);
            preview->SetPosition(position);
            preview->mBits.mHidden = 1;
        }

        mLocked = 0;
        for (u8 i = 0; i <= 10; ++i) {
            if (!Inventory::GetInstance()->GetQuantity(ITEM_EVENT, 40 + i, 1)) {
                mLocked |= sMasks[i];
            }
        }
        for (u8 i = 0; i <= 3; ++i) {
            if (!Inventory::GetInstance()->GetQuantity(ITEM_EVENT, 51 + i, 1)) {
                mLocked |= sMasks[i + 11];
            }
        }
        if (!Inventory::GetInstance()->GetQuantity(ITEM_EVENT, 39, 1)) {
            mLocked |= 0x8000;
        }
        this->SlideChoices(0);
        mState            = 6;
        mLoadedBackground = 1;
        this->SetPage(0);
    }

    void cMultiCharMake::InitGraphics() {
        GX_SetGraphicsMode(GX_DISPMODE_GRAPHICS, GX_BGMODE_0, GX_BG0_AS_3D);
        GX_SetVisibleWnd(GX_WNDMASK_NONE);
        GX_SetVisiblePlane(GX_PLANEMASK_BG0 | GX_PLANEMASK_BG1 | GX_PLANEMASK_BG2 | GX_PLANEMASK_BG3 | GX_PLANEMASK_OBJ);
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
        G2_SetBlendAlpha(GX_BLEND_PLANEMASK_BG0,
                         GX_BLEND_PLANEMASK_BG1 | GX_BLEND_PLANEMASK_BG2 | GX_BLEND_PLANEMASK_BG3 | GX_BLEND_PLANEMASK_OBJ |
                             GX_BLEND_PLANEMASK_BD,
                         0, 0);
    }

    void cMultiCharMake::AllocateScreens() {
        AllocateMainScreens(*this);
    }

    void cMultiCharMake::LoadGraphics() {
        MI_CpuClear8((void *) HW_BG_PLTT, HW_BG_PLTT_SIZE);
        MenuManager::GetInstance()->GetMainBg()->AllocateTiles(&mTextChars, 2, 32 * 24);
        {
            MenuCharacters file;
            file.Load(gGameData->Get2DPath("/down_menu/cell/sis151d_short_ic.NCGR"));
            LoadObjChars(MenuManager::GetInstance()->GetMainObj(), &mObjChars, &file);
        }
        {
            MenuPalette file;
            file.Load(gGameData->Get2DPath("/down_menu/cell/sis151d_short_ic.NCLR"));
            LoadObjPalette(MenuManager::GetInstance()->GetMainObjPalette(), &mObjPalette, &file);
        }
        mCells.Load(gGameData->Get2DPath("/down_menu/cell/sis151d_short_ic.NCER"));
        mAnimations.Load(gGameData->Get2DPath("/down_menu/cell/sis151d_short_ic.NANR"));

        mUp.Init(mCells.mData, mAnimations.mData, NULL);
        mUp.SetSequence(36, true);
        mDown.Init(mCells.mData, mAnimations.mData, NULL);
        mDown.SetSequence(38, true);
        mHighlight.Init(mCells.mData, mAnimations.mData, NULL);
        mHighlight.SetSequence(43, true);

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
            buffer.Load(gGameData->Get2DPath("/down_menu/bg/sis1984_chma_bg1_nsc.bin"));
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

    s32 cMultiCharMake::Update(fx32 step) {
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
                mUp.Tick(FX32_ONE);
                mDown.Tick(FX32_ONE);
                mHighlight.Tick(FX32_ONE);
                switch (mPage) {
                    case 0:
                    case 1:
                    case 2:
                    case 3:
                        if (mAlpha < 31) {
                            ++mAlpha;
                            if (mAlpha == 1) {
                                gCharacterManager->GetCharacter(29)->mBits.mHidden = 0;
                            }
                            gCharacterManager->GetCharacter(29)->SetAlpha(mAlpha);
                        }
                        break;
                    case 4:
                    case 5:
                    case 6:
                        break;
                }
                break;
        }
        return 49;
    }

    u8 cMultiCharMake::HandleTouch(MenuTouch *touch, u8 result) {
        if (FadeManager::GetInstance()->mFading) {
            return 0;
        }
        if (mPage == 1 || mPage == 2) {
            u8 *first = mPage == 2 ? &mFirstColor : &mFirstFace;
            u8 count  = mPage == 2 ? 8 : 23;
            if (this->CheckButton(touch, 10, &result) && !this->IsSliding()) {
                *first = *first == 0 ? count - 1 : *first - 1;
                gSoundManager->PlaySound(3);
                this->SlideChoices(2);
                return result;
            }
            if (this->CheckButton(touch, 11, &result) && !this->IsSliding()) {
                *first = (*first + 1) % count;
                gSoundManager->PlaySound(3);
                this->SlideChoices(1);
                return result;
            }
            s32 up   = MenuManager::GetInstance()->GetButtonState(10);
            s32 down = MenuManager::GetInstance()->GetButtonState(11);
            if ((touch->flags & MenuTouch::Down) && !(touch->flags & MenuTouch::Held) && (up || down)) {
                mRepeat = 30;
            }
            if (up || down) {
                if (mRepeat) {
                    --mRepeat;
                } else {
                    if (up) {
                        *first = *first == 0 ? count - 1 : *first - 1;
                        this->SlideChoices(2);
                    } else {
                        *first = (*first + 1) % count;
                        this->SlideChoices(1);
                    }
                    mRepeat = 10;
                    gSoundManager->PlaySound(3);
                }
            } else {
                mRepeat = 0;
            }
        }
        if (this->IsSliding()) {
            return 0;
        }
        if (this->CheckButton(touch, 0, &result)) {
            switch (mPage) {
                case 0:

                    this->SetPage(5);
                    gSoundManager->PlaySound(1);
                    return result;
                case 1:
                    mFace = sFaces[MenuManager::GetInstance()->mCharacterFace];
                    this->SetPage(0);
                    gSoundManager->PlaySound(1);
                    return result;
                case 2:
                    mColor = sColors[MenuManager::GetInstance()->mCharacterColor];
                    this->SetPage(0);
                    gSoundManager->PlaySound(1);
                    return result;
                case 3:
                    mGender = MenuManager::GetInstance()->mCharacterGender;
                    this->SetPage(0);
                    gSoundManager->PlaySound(1);
                    return result;
            }
        }
        switch (mPage) {
            case 0:
                if (this->CheckButton(touch, 6, &result)) {
                    strcpy(MenuManager::GetInstance()->mLoginName, mName);
                    MenuManager::GetInstance()->mEditMessage = 0;
                    ChangeMainMenu(36);
                    gSoundManager->PlaySound(0);
                    return result;
                }
                if (!(mLocked & 0x8000) && this->CheckButton(touch, 7, &result)) {
                    this->SetPage(3);
                    gSoundManager->PlaySound(0);
                    return result;
                }
                if (this->CheckButton(touch, 8, &result)) {
                    mFirstFace = mFace;
                    this->SetPage(1);
                    gSoundManager->PlaySound(0);
                    return result;
                }
                if (this->CheckButton(touch, 9, &result)) {
                    mFirstColor = mColor;
                    this->SetPage(2);
                    gSoundManager->PlaySound(0);
                    return result;
                }
                if (this->CheckButton(touch, 3, &result)) {
                    this->SetPage(4);
                    gSoundManager->PlaySound(0);
                    return result;
                }
                break;
            case 1:
                if (this->CheckButton(touch, 4, &result)) {
                    u8 value                                   = sFaces[mFace];
                    MenuManager::GetInstance()->mCharacterFace = value;
                    this->SetPage(0);
                    gSoundManager->PlaySound(0);
                    return result;
                }
                for (u8 i = 0; i < 4; ++i) {
                    if (this->CheckButton(touch, i + 12, &result)) {
                        u16 choice = (mFirstFace + i) % 23;
                        if (choice >= 12 && (mLocked & sMasks[choice - 12])) {
                            break;
                        }
                        if (mFace == choice) {
                            MenuManager::GetInstance()->mCharacterFace = sFaces[mFace];
                            this->SetPage(0);
                            gSoundManager->PlaySound(0);
                            return result;
                        }
                        mFace = choice;
                        this->UpdatePreview(true, false);
                        gSoundManager->PlaySound(3);
                        return result;
                    }
                }
                break;
            case 2:
                if (this->CheckButton(touch, 4, &result)) {
                    u8 value                                    = sColors[mColor];
                    MenuManager::GetInstance()->mCharacterColor = value;
                    this->SetPage(0);
                    gSoundManager->PlaySound(0);
                    return result;
                }
                for (u8 i = 0; i < 4; ++i) {
                    if (this->CheckButton(touch, i + 12, &result)) {
                        u16 choice = (mFirstColor + i) % 8;
                        if (choice >= 4 && (mLocked & sMasks[choice + 7])) {
                            break;
                        }
                        if (mColor == choice) {
                            MenuManager::GetInstance()->mCharacterColor = sColors[mColor];
                            this->SetPage(0);
                            gSoundManager->PlaySound(0);
                            return result;
                        }
                        mColor = choice;
                        this->UpdatePreview(true, false);
                        gSoundManager->PlaySound(3);
                        return result;
                    }
                }
                break;
            case 3:
                if (this->CheckButton(touch, 5, &result)) {
                    this->ConfirmGender();
                    return result;
                }
                if (this->CheckButton(touch, 16, &result)) {
                    if (mGender == 0) {
                        this->ConfirmGender();
                        return result;
                    }
                    mGender = 0;
                    gCharacterManager->GetCharacter(29)->PlayMotion(cCharacter::MOTION_WALK, FX32_ONE);
                    gCharacterManager->GetCharacter(30)->PlayMotion(cCharacter::MOTION_STAND, FX32_ONE);
                    gSoundManager->PlaySound(3);
                    return result;
                }
                if (this->CheckButton(touch, 17, &result)) {
                    if (mGender == 1) {
                        this->ConfirmGender();
                        return result;
                    }
                    mGender = 1;
                    gCharacterManager->GetCharacter(29)->PlayMotion(cCharacter::MOTION_STAND, FX32_ONE);
                    gCharacterManager->GetCharacter(30)->PlayMotion(cCharacter::MOTION_WALK, FX32_ONE);
                    gSoundManager->PlaySound(3);
                    return result;
                }
                break;
            case 4:
            case 5:
            case 6:
                if (mPage == 4 && this->CheckButton(touch, 1, &result)) {
                    strcpy(gGameData->mLoginName, mName);
                    gGameData->mGender = mGender;
                    gGameData->mFace   = sFaces[mFace];
                    // The two tables have identical entries for all eight colors.
                    gGameData->mColor = sFaces[mColor];
                    ReturnToFieldMenu();
                    gSoundManager->PlaySound(0);
                    return result;
                }
                if (mPage == 4 && this->CheckButton(touch, 2, &result)) {
                    this->SetPage(0);
                    gSoundManager->PlaySound(1);
                    return result;
                }
                if (mPage == 5 && this->CheckButton(touch, 1, &result)) {
                    ReturnToFieldMenu();
                    gSoundManager->PlaySound(0);
                    return result;
                }
                if (mPage == 5 && this->CheckButton(touch, 2, &result)) {
                    this->SetPage(0);
                    gSoundManager->PlaySound(1);
                    return result;
                }
                if (mPage == 6 && this->CheckButton(touch, 1, &result)) {
                    u8 gender                                    = mGender;
                    MenuManager::GetInstance()->mCharacterGender = gender;
                    this->SetPage(0);
                    gSoundManager->PlaySound(0);
                    return result;
                }
                if (mPage == 6 && this->CheckButton(touch, 2, &result)) {
                    mAlpha = 31;
                    this->SetPage(3);
                    gSoundManager->PlaySound(1);
                    return result;
                }
                break;
        }
        return result;
    }
    s32 cMultiCharMake::Draw() {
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
                        this->DrawChoices<true>();
                        break;
                    case 2:
                        this->DrawChoices<false>();
                        break;
                    case 3:
                        this->DrawGender();
                        break;
                    case 4:
                    case 5:
                    case 6:
                        this->DrawPrompt();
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

    void cMultiCharMake::DrawMenu() {
        mMessage.SetMessage(127);
        this->DrawMessage(mText, 32, 1, &mMessage, false, 10, 2, 0, 0);
        mMessage.SetMessage(132);
        this->DrawMessage(mText, 32, 0, &mMessage, false, 10, 178, 0, 0);
        mMessage.Format(mName);
        this->DrawMessage(mText, 32, 1, &mMessage, false, 17, 24, 0, 0);
        s32 spacing = 12;
        if (gGameData->mLanguage == 1) {
            spacing = 0;
        }
        if (mMotion.mSlots[0].type != 4) {
            s32 offset = 0;
            if (gGameData->mLanguage == 1) {
                offset = 16;
            }
            u16 x = 176 + offset;
            mMessage.SetMessage(136);
            s32 y = MenuManager::GetInstance()->GetButtonState(6) ? 47 : 46;
            this->DrawMessage(mText, 32, 0, &mMessage, false, x, y, 0, spacing);
        }
        if (mMotion.mSlots[1].type != 4) {
            s32 offset = 0;
            if (gGameData->mLanguage == 1) {
                offset = 12;
            }
            u16 x = 176 + offset;
            mMessage.SetMessage(137);
            s32 y = MenuManager::GetInstance()->GetButtonState(7) ? 71 : 70;
            this->DrawMessage(mText, 32, 0, &mMessage, false, x, y, 0, spacing);
        }
        if (mMotion.mSlots[2].type != 4) {
            s32 offset = 0;
            if (gGameData->mLanguage == 1) {
                offset = 18;
            }
            u16 x = 176 + offset;
            mMessage.SetMessage(138);
            s32 y = MenuManager::GetInstance()->GetButtonState(8) ? 95 : 94;
            this->DrawMessage(mText, 32, 0, &mMessage, false, x, y, 0, spacing);
        }
        if (mMotion.mSlots[3].type != 4) {
            s32 offset = 0;
            if (gGameData->mLanguage == 1) {
                offset = 16;
            }
            u16 x = 176 + offset;
            mMessage.SetMessage(139);
            s32 y = MenuManager::GetInstance()->GetButtonState(9) ? 119 : 118;
            this->DrawMessage(mText, 32, 0, &mMessage, false, x, y, 0, spacing);
        }
        {
            s32 spacing = 24;
            s32 offset  = 0;
            if (gGameData->mLanguage == 1) {
                spacing = 0;
                offset  = 12;
            }
            u16 x = 186 + offset;
            mMessage.SetMessage(182);
            s32 y = MenuManager::GetInstance()->GetButtonState(3) ? 155 : 154;
            this->DrawMessage(mText, 32, 0, &mMessage, false, x, y, 0, spacing);
        }
        s32 sequence = MenuManager::GetInstance()->GetButtonState(0);
        DrawMainCell(&mCells, &mAnimations, 224, 176, mObjChars, mObjPalette, 2, (u8) sequence, 0);
        {
            u8 sequence;
            u8 palette;
            u16 x = 164 + mMotion.mSlots[0].x;

            sequence = MenuManager::GetInstance()->GetButtonState(6) ? 35 : 34;
            palette  = mObjPalette.mFirstPalette;
            u16 tile = mObjChars.mTileOffset;
            s32 y    = MenuManager::GetInstance()->GetButtonState(6) ? 44 : 43;
            MenuManager::GetInstance()->GetMainOam()->DrawCell(&mCells, &mAnimations, x, y, tile, palette, 2, sequence, 0);
        }
        {
            u8 palette;
            u16 x = 164 + mMotion.mSlots[1].x;

            u8 sequence = (mLocked & 0x8000) ? 41 : (MenuManager::GetInstance()->GetButtonState(7) ? 35 : 34);
            palette     = mObjPalette.mFirstPalette;
            u16 tile    = mObjChars.mTileOffset;
            s32 y       = MenuManager::GetInstance()->GetButtonState(7) ? 68 : 67;
            MenuManager::GetInstance()->GetMainOam()->DrawCell(&mCells, &mAnimations, x, y, tile, palette, 2, sequence, 0);
        }
        {
            u8 palette;
            u16 x = 164 + mMotion.mSlots[2].x;

            u8 sequence = MenuManager::GetInstance()->GetButtonState(8) ? 35 : 34;
            palette     = mObjPalette.mFirstPalette;
            u16 tile    = mObjChars.mTileOffset;
            s32 y       = MenuManager::GetInstance()->GetButtonState(8) ? 92 : 91;
            MenuManager::GetInstance()->GetMainOam()->DrawCell(&mCells, &mAnimations, x, y, tile, palette, 2, sequence, 0);
        }
        {
            u8 palette;
            u16 x = 164 + mMotion.mSlots[3].x;

            u8 sequence = MenuManager::GetInstance()->GetButtonState(9) ? 35 : 34;
            palette     = mObjPalette.mFirstPalette;
            u16 tile    = mObjChars.mTileOffset;
            s32 y       = MenuManager::GetInstance()->GetButtonState(9) ? 116 : 115;
            MenuManager::GetInstance()->GetMainOam()->DrawCell(&mCells, &mAnimations, x, y, tile, palette, 2, sequence, 0);
        }
        {
            u8 palette;
            u8 sequence = MenuManager::GetInstance()->GetButtonState(3) ? 8 : 7;
            palette     = mObjPalette.mFirstPalette;
            u16 tile    = mObjChars.mTileOffset;
            s32 y       = MenuManager::GetInstance()->GetButtonState(3) ? 149 : 148;
            MenuManager::GetInstance()->GetMainOam()->DrawCell(&mCells, &mAnimations, 180, y, tile, palette, 2, sequence, 0);
        }
    }

    template <bool face> void cMultiCharMake::DrawChoices() {
        s32 offset, spacing;
        u8 button;
        u16 x, y;

        mMessage.SetMessage(face ? 129 : 130);
        this->DrawMessage(mText, 32, 1, &mMessage, false, 10, 2, 0, 0);
        mMessage.SetMessage(face ? 133 : 134);
        this->DrawMessage(mText, 32, 0, &mMessage, false, 10, 178, 0, 0);
        mMessage.Format(mName);
        this->DrawMessage(mText, 32, 1, &mMessage, false, 17, 24, 0, 0);
        {
            spacing = 24;
            offset  = 0;
            if (gGameData->mLanguage == 1) {
                spacing = 0;
                offset  = 12;
            }
            x = 126 + offset;
            mMessage.SetMessage(182);
            s32 labelY = MenuManager::GetInstance()->GetButtonState(4) ? 155 : 154;
            this->DrawMessage(mText, 32, 0, &mMessage, false, x, labelY, 0, spacing);
        }

        enum {
            X_SLOT = 0,
            Y_SLOT = 4
        };
        for (u8 i = 0; i < 4; ++i) {
            if (this->ChoiceMotion(X_SLOT + i).type != 4) {
                s32 faceIndex = (mFirstFace + i) % 23;
                spacing       = !face || faceIndex < 9 ? 21 : 14;
                offset        = 0;
                if (gGameData->mLanguage == 1) {
                    spacing = 0;
                    offset  = face ? (faceIndex < 9 ? 12 : 9) : 8;
                }
                y = sButtons[i + 12].top + 3 + this->ChoiceMotion(Y_SLOT + i).y;
                mMessage.SetMessage(face ? 140 + faceIndex : 163 + (mFirstColor + i) % 8);
                this->DrawMessage(mText, 32, 0, &mMessage, false, offset + (sButtons[i + 12].left + 12), y, 0, spacing);
            }
        }
        s32 sequence = MenuManager::GetInstance()->GetButtonState(0);
        DrawMainCell(&mCells, &mAnimations, 224, 176, mObjChars, mObjPalette, 2, (u8) sequence, 0);
        {
            button      = MenuManager::GetInstance()->GetButtonState(4) ? 8 : 7;
            u8 palette  = mObjPalette.mFirstPalette;
            u16 tile    = mObjChars.mTileOffset;
            s32 buttonY = MenuManager::GetInstance()->GetButtonState(4) ? 149 : 148;
            MenuManager::GetInstance()->GetMainOam()->DrawCell(&mCells, &mAnimations, 120, buttonY, tile, palette, 2, button,
                                                               0);
        }

        for (u8 row = 0; row < 4; ++row) {
            u8 palette;
            u16 tile;
            u16 choice = face ? (mFirstFace + row) % 23 : (mFirstColor + row) % 8;
            if (face ? (choice >= 12 && (mLocked & sMasks[choice - 12])) : (choice >= 4 && (mLocked & sMasks[choice + 7]))) {
                button = 41;
            } else {
                button = (face ? mFace : mColor) == choice ? 35 : 34;
            }
            x       = sButtons[row + 12].left + this->ChoiceMotion(X_SLOT + row).x;
            y       = sButtons[row + 12].top + this->ChoiceMotion(Y_SLOT + row).y;
            palette = mObjPalette.mFirstPalette;
            tile    = mObjChars.mTileOffset;
            MenuManager::GetInstance()->GetMainOam()->DrawCell(&mCells, &mAnimations, x, y, tile, palette, 2, button, 0);
        }
        if (MenuManager::GetInstance()->GetButtonState(10)) {
            DrawMainCell(&mCells, &mAnimations, 176, 20, mObjChars, mObjPalette, 2, 37, 0);
        } else {
            DrawMainAnimation(mUp, 176, 20, mObjChars, mObjPalette, 2);
        }
        if (MenuManager::GetInstance()->GetButtonState(11)) {
            DrawMainCell(&mCells, &mAnimations, 176, 140, mObjChars, mObjPalette, 2, 39, 0);
        } else {
            DrawMainAnimation(mDown, 176, 140, mObjChars, mObjPalette, 2);
        }
    }

    template void cMultiCharMake::DrawChoices<true>();
    template void cMultiCharMake::DrawChoices<false>();

    void cMultiCharMake::DrawGender() {
        mMessage.SetMessage(131);
        this->DrawMessage(mText, 32, 1, &mMessage, false, 10, 2, 0, 0);
        mMessage.SetMessage(135);
        this->DrawMessage(mText, 32, 0, &mMessage, false, 10, 178, 0, 0);

        s32 spacing = 24;
        s32 offset  = 0;
        if (gGameData->mLanguage == 1) {
            spacing = 0;
            offset  = 8;
        }
        mMessage.SetMessage(171);
        this->DrawMessage(mText, 32, 1, &mMessage, false, 46 + offset, 155, 0, spacing);
        mMessage.SetMessage(172);
        this->DrawMessage(mText, 32, 1, &mMessage, false, 174 + offset, 155, 0, spacing);

        offset = 0;
        if (gGameData->mLanguage == 1) {
            offset = 12;
        }
        u16 x = 110 + offset;
        mMessage.SetMessage(182);
        s32 y = MenuManager::GetInstance()->GetButtonState(5) ? 159 : 158;
        this->DrawMessage(mText, 32, 0, &mMessage, false, x, y, 0, spacing);
        s32 sequence = MenuManager::GetInstance()->GetButtonState(0);
        DrawMainCell(&mCells, &mAnimations, 224, 176, mObjChars, mObjPalette, 2, (u8) sequence, 0);
        {
            u8 sequence = MenuManager::GetInstance()->GetButtonState(5) ? 8 : 7;
            u8 palette  = mObjPalette.mFirstPalette;
            u16 tile    = mObjChars.mTileOffset;
            s32 y       = MenuManager::GetInstance()->GetButtonState(5) ? 153 : 152;
            MenuManager::GetInstance()->GetMainOam()->DrawCell(&mCells, &mAnimations, 104, y, tile, palette, 2, sequence, 0);
        }

        u8 palette;
        u16 tile;
        u16 left = sButtons[mGender == 0 ? 16 : 17].left;
        u16 top  = sButtons[mGender == 0 ? 16 : 17].top;
        palette  = mObjPalette.mFirstPalette;
        tile     = mObjChars.mTileOffset;
        MenuManager::GetInstance()->GetMainOam()->DrawAnimation(&mHighlight, left, top, tile, palette, 2);
    }

    void cMultiCharMake::DrawPrompt() {
        {
            s32 spacing = 24;
            s32 x       = 0;
            if (gGameData->mLanguage == 1) {
                spacing = 0;
                x       = 8;
            }
            mMessage.SetMessage(179);
            s32 y = MenuManager::GetInstance()->GetButtonState(1) ? 151 : 150;
            this->DrawMessage(mText, 32, 0, &mMessage, false, 70 + x, y, 0, spacing);
        }
        {
            s32 x = 0;
            if (gGameData->mLanguage == 1) {
                x = 12;
            }
            mMessage.SetMessage(180);
            s32 y = MenuManager::GetInstance()->GetButtonState(2) ? 151 : 150;
            this->DrawMessage(mText, 32, 0, &mMessage, false, 150 + x, y, 0, 0);
        }
        if (mPage == 4) {
            mMessage.SetMessage(127);
            this->DrawMessage(mText, 32, 1, &mMessage, false, 10, 2, 0, 0);
            mMessage.SetMessage(124);
            this->DrawMessage(mText, 32, 1, &mMessage, false, 27, 43, 0, 0);
        } else if (mPage == 5) {
            mMessage.SetMessage(127);
            this->DrawMessage(mText, 32, 1, &mMessage, false, 10, 2, 0, 0);
            mMessage.SetMessage(125);
            this->DrawMessage(mText, 32, 1, &mMessage, false, 27, 43, 0, 0);
        } else if (mPage == 6) {
            mMessage.SetMessage(131);
            this->DrawMessage(mText, 32, 1, &mMessage, false, 10, 2, 0, 0);
            mMessage.SetMessage(126);
            this->DrawMessage(mText, 32, 1, &mMessage, false, 27, 43, 0, 0);
        }
        {
            u8 sequence = MenuManager::GetInstance()->GetButtonState(1) ? 8 : 7;
            u8 palette  = mObjPalette.mFirstPalette;
            u16 tile    = mObjChars.mTileOffset;
            s32 y       = MenuManager::GetInstance()->GetButtonState(1) ? 145 : 144;
            MenuManager::GetInstance()->GetMainOam()->DrawCell(&mCells, &mAnimations, 64, y, tile, palette, 2, sequence, 0);
        }
        {
            u8 palette;
            u8 sequence = MenuManager::GetInstance()->GetButtonState(2) ? 8 : 7;
            palette     = mObjPalette.mFirstPalette;
            u16 tile    = mObjChars.mTileOffset;
            s32 y       = MenuManager::GetInstance()->GetButtonState(2) ? 145 : 144;
            MenuManager::GetInstance()->GetMainOam()->DrawCell(&mCells, &mAnimations, 144, y, tile, palette, 2, sequence, 0);
        }
    }

    void cMultiCharMake::VBlank(s32 arg) {
        CopyMainGraphics(*this);
        if (mLoadedBackground != mBackground) {
            cBuffer buffer(0);
            switch (mBackground) {
                case 0:
                    buffer.Load(gGameData->Get2DPath("/down_menu/bg/sis151e_stka_bg1_nsc.bin"));
                    break;
                case 1:
                    buffer.Load(gGameData->Get2DPath("/down_menu/bg/sis1984_chma_bg1_nsc.bin"));
                    break;
                case 2:
                    buffer.Load(gGameData->Get2DPath("/down_menu/bg/sis1986_chmf_bg1_nsc.bin"));
                    break;
                case 3:
                    buffer.Load(gGameData->Get2DPath("/down_menu/bg/sis1985_chhe_bg1_nsc.bin"));
                    break;
                default:
                    return;
            }
            cNsc file(buffer.mData);
            CopyBgScreen(file, mBg2, mBg2Chars, mBgPalette, 2, false);
            mLoadedBackground = mBackground;
        }
    }

    void cMultiCharMake::Release() {
        this->FreeGraphics();
        if (gCharacterManager->GetCharacter(29)) {
            gCharacterManager->DeleteCharacter(29);
        }
        if (gCharacterManager->GetCharacter(30)) {
            gCharacterManager->DeleteCharacter(30);
        }
    }

    void cMultiCharMake::FreeGraphics() {
        if (mObjChars.IsAllocated()) {
            ReleaseMainResources(*this);
            gCharacterManager->UploadTextures(1);
            GX_SetVisiblePlane(GX_PLANEMASK_NONE);
        }
    }

    void cMultiCharMake::ClearText() {
        MI_CpuClearFast(mText, sizeof(mText));
    }

    bool cMultiCharMake::HitButton(MenuTouch *touch, u8 index) {
        return HitMenuButton(sButtons, touch, index);
    }

    bool cMultiCharMake::CheckButton(MenuTouch *touch, u8 index, u8 *result) {
        return CheckMenuButton(*this, touch, index, result);
    }

    bool cMultiCharMake::CancelButton(MenuTouch *touch, u8 index) {
        return CancelMenuButton(*this, sButtons, touch, index);
    }

    void cMultiCharMake::LoadPalette(cNtrPltRamBlk *block, const char *path) {
        LoadMainPalette(block, path);
    }

    void cMultiCharMake::ResetButtons() {
        if (MenuManager::GetInstance()->mButtonsEnabled) {
            MenuManager::GetInstance()->mPressedButton = 0xFF;
            EnableMenuButton(0);
            EnableMenuButton(12);
            EnableMenuButton(13);
            EnableMenuButton(14);
            EnableMenuButton(15);
            EnableMenuButton(6);
            EnableMenuButton(7);
            EnableMenuButton(8);
            EnableMenuButton(9);
            EnableMenuButton(3);
            EnableMenuButton(4);
            EnableMenuButton(5);
            EnableMenuButton(1);
            EnableMenuButton(2);
            EnableMenuButton(10);
            EnableMenuButton(11);
            EnableMenuButton(16);
            EnableMenuButton(17);
        }
    }

    void cMultiCharMake::SetPage(u8 page) {
        cCharacter *preview;
        mPage                                             = page;
        MenuManager::GetInstance()->GetSubMenu()->mRedraw = true;
        switch (mPage) {
            case 0:
                this->UpdatePreview(true, true);
                gCharacterManager->GetCharacter(30)->mBits.mHidden = 1;
                GX_SetVisiblePlane(GX_PLANEMASK_BG0 | GX_PLANEMASK_BG1 | GX_PLANEMASK_BG2 | GX_PLANEMASK_BG3 |
                                   GX_PLANEMASK_OBJ);
                MenuManager::GetInstance()->mFieldTextId = 31;
                mBackground                              = 1;
                this->SlideChoices(0);
                break;
            case 1:
                GX_SetVisiblePlane(GX_PLANEMASK_BG0 | GX_PLANEMASK_BG1 | GX_PLANEMASK_BG2 | GX_PLANEMASK_BG3 |
                                   GX_PLANEMASK_OBJ);
                MenuManager::GetInstance()->mFieldTextId = 33;
                mBackground                              = 3;
                this->SlideChoices(0);
                break;
            case 2:
                GX_SetVisiblePlane(GX_PLANEMASK_BG0 | GX_PLANEMASK_BG1 | GX_PLANEMASK_BG2 | GX_PLANEMASK_BG3 |
                                   GX_PLANEMASK_OBJ);
                MenuManager::GetInstance()->mFieldTextId = 34;
                mBackground                              = 3;
                this->SlideChoices(0);
                break;
            case 3: {
                preview                        = gCharacterManager->GetCharacter(29);
                CharacterAppearance appearance = preview->GetAppearance();
                cVecFx32 position;
                s32 job;
                if (appearance.mJob >= 17) {
                    job = appearance.mJob - 17;
                } else {
                    job = appearance.mJob;
                }
                gFieldController->ScreenToWorld(70, (u16) (136 + sJobOffsets[job]), &position, 100);
                appearance.mPalette = sColors[mColor];
                preview->SetPosition(position);
                preview->SetAppearance(appearance);
                preview->LoadParts(sFaces[mFace], 1);
                preview->LoadParts(job, 0);
                preview->LoadParts(appearance.mHeadgear, 2);
                preview->PlayMotion(mGender == 0 ? SELECTED : UNSELECTED, FX32_ONE);
                preview->Restart();
                preview->mBits.mHidden = 0;

                cCharacter *second = gCharacterManager->GetCharacter(30);
                appearance         = second->GetAppearance();
                job                = appearance.mJob;
                if (job < 17) {
                    job += 17;
                }
                appearance.mPalette = sColors[mColor] + 8;
                second->SetAppearance(appearance);
                second->LoadParts(sFaces[mFace] + 23, 1);
                second->LoadParts(job, 0);
                second->LoadParts(appearance.mHeadgear, 2);
                second->PlayMotion(mGender == 1 ? SELECTED : UNSELECTED, FX32_ONE);
                second->Restart();
                second->mBits.mHidden = 0;
            }
                GX_SetVisiblePlane(GX_PLANEMASK_BG0 | GX_PLANEMASK_BG1 | GX_PLANEMASK_BG2 | GX_PLANEMASK_BG3 |
                                   GX_PLANEMASK_OBJ);
                MenuManager::GetInstance()->mFieldTextId = 35;
                mBackground                              = 2;
                break;
            case 4:
            case 5:
                mAlpha                                             = 0;
                gCharacterManager->GetCharacter(29)->mBits.mHidden = 1;
                GX_SetVisiblePlane(GX_PLANEMASK_BG1 | GX_PLANEMASK_BG2 | GX_PLANEMASK_BG3 | GX_PLANEMASK_OBJ);
                MenuManager::GetInstance()->mFieldTextId = 31;
                mBackground                              = 0;
                break;
            case 6:
                mAlpha                                             = 0;
                gCharacterManager->GetCharacter(29)->mBits.mHidden = 1;
                gCharacterManager->GetCharacter(30)->mBits.mHidden = 1;
                GX_SetVisiblePlane(GX_PLANEMASK_BG1 | GX_PLANEMASK_BG2 | GX_PLANEMASK_BG3 | GX_PLANEMASK_OBJ);
                MenuManager::GetInstance()->mFieldTextId = 35;
                mBackground                              = 0;
                break;
        }
    }

    void cMultiCharMake::UpdatePreview(bool face, bool job) {
        cCharacter *preview            = gCharacterManager->GetCharacter(29);
        CharacterAppearance appearance = preview->GetAppearance();
        cVecFx32 position;
        s32 offset = appearance.mJob;
        if (offset < 17) {
            offset += 17;
        }
        gFieldController->ScreenToWorld(70, (u16) (150 + sJobOffsets[offset]), &position, 100);
        preview->SetPosition(position);
        if (face) {
            appearance.mPalette = mGender == 0 ? sColors[mColor] : sColors[mColor] + 8;
            preview->SetAppearance(appearance);
            preview->LoadParts(mGender == 0 ? sFaces[mFace] : sFaces[mFace] + 23, 1);
        }
        if (job) {
            if (mGender == 0) {
                s32 id = appearance.mJob;
                if (id >= 17) {
                    id -= 17;
                }
                preview->LoadParts(id, 0);
            } else {
                s32 id = appearance.mJob;
                if (id < 17) {
                    id += 17;
                }
                preview->LoadParts(id, 0);
            }
        }
        preview->LoadParts(appearance.mHeadgear, 2);
        preview->PlayMotion(cCharacter::MOTION_WALK, FX32_ONE);
        preview->Restart();
        preview->SetAlpha(mAlpha);
        if (mAlpha == 0) {
            preview->mBits.mHidden = 1;
        } else {
            preview->mBits.mHidden = 0;
        }
    }

    void cMultiCharMake::SlideChoices(u8 motion) {
        switch (motion) {
            case 0:
                mMotion.MoveX(4, 128, -12, 0, 0, true);
                mMotion.MoveX(4, 160, -12, 0, 1, true);
                mMotion.MoveX(4, 192, -12, 0, 2, true);
                mMotion.MoveX(4, 224, -12, 0, 3, true);
                break;
            case 1:
                mMotion.MoveY(4, 24, -2, 0, 4, true);
                mMotion.MoveY(4, 24, -2, 0, 5, true);
                mMotion.MoveY(4, 24, -2, 0, 6, true);
                mMotion.MoveX(4, 128, -12, 0, 3, true);
                break;
            case 2:
                mMotion.MoveX(4, 128, -12, 0, 0, true);
                mMotion.MoveY(4, -24, 2, 0, 5, true);
                mMotion.MoveY(4, -24, 2, 0, 6, true);
                mMotion.MoveY(4, -24, 2, 0, 7, true);
                break;
        }
    }
} // namespace MultiMenu
