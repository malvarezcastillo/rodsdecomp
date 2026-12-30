#include "Character/cCharacter.hpp"
#include "Graphics/FadeManager.hpp"
#include "Graphics/cG2DCellAnim.hpp"
#include "Menu/MenuGraphics.hpp"
#include "Menu/MenuInput.hpp"
#include "Menu/MenuSizes.hpp"
#include "Network/Network.hpp"
#include "Sound/SoundManager.hpp"
#include "System/cFile.hpp"

#include <stdio.h>

#include <nitro/fs.h>

static const MenuRect sButtons[] = {
    {224, 176, 255, 192}, {56, 154, 119, 173}, {136, 154, 199, 173}, {224, 0, 255, 15},    {103, 48, 118, 63},
    {143, 48, 158, 63},   {103, 64, 118, 79},  {143, 64, 158, 79},   {103, 80, 118, 95},   {143, 80, 158, 95},
    {103, 96, 118, 111},  {143, 96, 158, 111}, {103, 112, 118, 127}, {143, 112, 158, 127}, {103, 128, 118, 143},
    {143, 128, 158, 143}, {64, 144, 111, 167}, {144, 144, 191, 167},
};

static const u8 sStatCost[]               = {2, 3, 4, 5, 6, 7, 8, 9, 10, 11};
static const PaletteTiming sPaletteTiming = {{11, 9, 9, 9, 35, 9, 9, 9}};

class cMainStatus : public cFieldMenuMode {
public:
    /* 0020 */ cMainStatus *mSelf;
    /* 0024 */ bool mNewCharacter;
    /* 0025 */ bool mBackgroundLoaded;
    /* 0026 */ bool mConfirm;
    /* 0027 */ bool mApply;
    /* 0028 */ bool mConfirmExit;
    /* 0029 */ bool mCanRaise;
    /* 002A */ u8 mUnk_2A;
    /* 002B */ u8 mUnk_2B;
    /* 002C */ u8 mPaletteFrame;
    /* 002E */ u16 mFrameTimer;
    /* 0030 */ u8 mAdded[6];
    /* 0036 */ u16 mPoints;
    /* 0038 */ cMessage mMessage;
    /* 0060 */ cBuffer mBuffer;
    /* 006C */ u8 mUnk_6C;
    /* 0070 */ cNtrPltRamBlk mTextPalette;
    /* 0090 */ cNtrBgChrVrmBlk mTextChars;
    /* 00B4 */ u8 mText[32 * 24 * 32];
    /* 60B4 */ cNtrObjChrVrmBlk mObjChars;
    /* 60D8 */ cNtrPltRamBlk mObjPalette;
    /* 60F8 */ MenuCells mCells;
    /* 6110 */ MenuAnimations mAnimations;
    /* 6128 */ cG2DCellAnim mPlus;
    /* 6194 */ cG2DCellAnim mMinus;
    /* 6200 */ cG2DCellAnim mIcon;
    /* 626C */ cNtrBgScrVrmBlk mBg1;
    /* 6298 */ cNtrBgScrVrmBlk mBg2;
    /* 62C4 */ cNtrBgScrVrmBlk mBg3;
    /* 62F0 */ cNtrBgChrVrmBlk mBgChars;
    /* 6314 */ cNtrBgChrVrmBlk mBg2Chars;
    /* 6338 */ cNtrPltRamBlk mBgPalette;
    /* 6358 */ MenuPalette mPalette;
    /* 6370 */ u16 *mPaletteAddress;
    /* 6374 */ u8 mCurrentPalette;
    /* 6376 */ u16 mTransition;
    /* 6378 */

    cMainStatus();
    virtual ~cMainStatus();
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
    void LoadPalette(cNtrPltRamBlk *block, const char *path);
    void DrawText();
    void DrawButtons();
    void DrawDialogText();
    void DrawDialogButtons();
    void ClearText();
    void SetPaletteFrame(u8 frame);
    void ReadStats();
    void ApplyStats();
    void PreviewStats();
    void CheckPoints();
    void LoadBackground();

    static u16 GetStat(const UnitStats *stats, s32 index) {
        u16 value = 0;
        switch (index) {
            case 0:
                value = stats->mStr;
                break;
            case 1:
                value = stats->mAgi;
                break;
            case 2:
                value = stats->mVit;
                break;
            case 3:
                value = stats->mInt;
                break;
            case 4:
                value = stats->mDex;
                break;
            case 5:
                value = stats->mLuk;
                break;
        }
        return value;
    }

    void DrawCell(MenuManager *menu, s16 x, s16 y, u8 sequence) {
        menu->GetMainOam()->DrawCell(&mCells, &mAnimations, x, y, mObjChars.mTileOffset, mObjPalette.mFirstPalette, 2,
                                     sequence, 0);
    }
    void DrawArrow(MenuManager *menu, cG2DCellAnim *arrow, s16 x, s16 y) {
        menu->GetMainOam()->DrawAnimation(arrow, x, y, mObjChars.mTileOffset, mObjPalette.mFirstPalette, 2);
    }
    static s16 StatChange(u16 value, u16 base) {
        return value - base;
    }
    void DrawStatButtons(MenuManager *menu, const u16 &value, s32 index, s16 y) {
        if (!mAdded[index]) {
            this->DrawCell(menu, 103, y, 58);
        } else if (menu->GetButtonState(4 + index * 2)) {
            this->DrawCell(menu, 103, y, 56);
        } else {
            this->DrawArrow(menu, &mMinus, 103, y);
        }
        if (value >= 99 || mPoints < sStatCost[(value - 1) / 10]) {
            this->DrawCell(menu, 143, y, 57);
        } else if (menu->GetButtonState(5 + index * 2)) {
            this->DrawCell(menu, 143, y, 54);
        } else {
            this->DrawArrow(menu, &mPlus, 143, y);
        }
    }
};
CHECK_MENU_SIZE(cMainStatus);

cMainStatus::cMainStatus() :
    mMessage(24 * gGameData->GetTextCapacityMultiplier()),
    mBuffer(0) {
    mSelf             = this;
    mMenuId           = 12;
    mNextMenuId       = 12;
    mState            = 0;
    mFrameTimer       = 0;
    mPaletteFrame     = 0;
    mUnk_2B           = 0;
    mUnk_2A           = 0xFF;
    mBackgroundLoaded = false;
    mConfirm          = false;
    mConfirmExit      = false;
    mApply            = false;
    mNewCharacter     = false;
    mCanRaise         = false;
    mPoints           = 0;
    for (s32 i = 0; i < 6; ++i) {
        mAdded[i] = 0;
    }
    MenuManager::GetInstance()->mShowCharacters = false;
    MenuManager::GetInstance()->mStatsChanged   = false;
    MenuManager::GetInstance()->mDetailCategory = 8;
    mTransition                                 = 0;
}

cMainStatus::~cMainStatus() {
    this->Release();
}

void cMainStatus::InitGraphics() {
    GX_SetGraphicsMode(GX_DISPMODE_GRAPHICS, GX_BGMODE_0, GX_BG0_AS_3D);
    GX_SetVisibleWnd(GX_WNDMASK_NONE);
    GX_SetVisiblePlane(GX_PLANEMASK_BG1 | GX_PLANEMASK_BG2 | GX_PLANEMASK_BG3 | GX_PLANEMASK_OBJ);
    GX_SetOBJVRamModeChar(GX_OBJVRAMMODE_CHAR_1D_32K);
    G2_SetBG1Priority(1);
    G2_BG1Mosaic(FALSE);
    G2_SetBG1Control(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0x0000, GX_BG_CHARBASE_0x00000,
                     GX_BG_EXTPLTT_23);
    G2_SetBG1Offset(0, 0);
    G2_SetBG2Priority(3);
    G2_BG2Mosaic(FALSE);
    G2_SetBG2ControlText(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0x0800, GX_BG_CHARBASE_0x14000);
    G2_SetBG3Priority(2);
    G2_BG3Mosaic(FALSE);
    G2_SetBG3ControlText(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0x1000, GX_BG_CHARBASE_0x10000);
    G2_BlendNone();
}

void cMainStatus::AllocateScreens() {
    MenuManager::GetInstance()->GetMainBg()->AllocateScreen(&mBg1, 1, 0, 24, 0, 0, 0, 0);
    MenuManager::GetInstance()->GetMainBg()->AllocateScreen(&mBg2, 2, 0, 24, 0, 0, 5, 1);
    MenuManager::GetInstance()->GetMainBg()->AllocateScreen(&mBg3, 3, 0, 24, 0, 0, 4, 2);
    MI_CpuClearFast(mText, sizeof(mText));
    mRedraw = true;
}

void cMainStatus::LoadGraphics() {
    MenuManager *menu = MenuManager::GetInstance();
    MI_CpuClear8((void *) HW_BG_PLTT, HW_BG_PLTT_SIZE);
    menu->GetMainBg()->AllocateTiles(&mTextChars, 2, 32 * 24);
    cFile::ChangeDir(gGameData->Get2DPath("/down_menu/cell"));
    {
        MenuCharacters file;
        file.Load("sis1505_icon.NCGR");
        LoadObjChars(menu->GetMainObj(), &mObjChars, &file);
    }
    {
        MenuPalette file;
        file.Load("sis1505_icon.NCLR");
        LoadObjPalette(menu->GetMainObjPalette(), &mObjPalette, &file);
        mPalette.Load("sis1505_anim.NCLR");
        mPaletteAddress = (u16 *) HW_OBJ_PLTT;
        mPaletteAddress += (mObjPalette.mFirstPalette + 1) * 16;
        mCurrentPalette = 8;
    }
    mCells.Load("sis1505_icon.NCER");
    mAnimations.Load("sis1505_icon.NANR");
    mPlus.Init(mCells.mData, mAnimations.mData, NULL);
    mPlus.SetSequence(53, true);
    mMinus.Init(mCells.mData, mAnimations.mData, NULL);
    mMinus.SetSequence(55, true);
    mIcon.Init(mCells.mData, mAnimations.mData, NULL);
    mIcon.SetSequence(52, true);
    cFile::ChangeDir(gGameData->Get2DPath("/down_menu/bg"));
    cBuffer buffer(0);
    {
        buffer.Load("sis1506_menu_bg_ncl.bin");
        cNcl file(buffer.mData);
        CopyMainBgPalette(menu, mBgPalette, file);
    }
    {
        buffer.Load("sis1506_menu_bg_ncg.bin");
        cNcg file(buffer.mData);
        CopyMainBgChars(menu, mBgChars, file, 8);
    }
    {
        buffer.Load("sis1506_menu_bg2_ncg.bin");
        cNcg file(buffer.mData);
        CopyMainBgChars(menu, mBg2Chars, file, 4);
    }
    {
        buffer.Load("sis1506_menu_bg2_nsc.bin");
        cNsc file(buffer.mData);
        CopyBgScreen(file, mBg2, mBg2Chars, mBgPalette, 2, false);
    }
    {
        buffer.Load("sis1508_stat_bg1_nsc.bin");
        cNsc file(buffer.mData);
        CopyBgScreen(file, mBg3, mBgChars, mBgPalette, 3, false);
    }
    mBackgroundLoaded = true;
    this->LoadPalette(&mTextPalette, gGameData->GetLocalizedPath("font.NCLR", 0));
    if (!mBuffer.mData) {
        mBuffer.LoadFile(gGameData->GetLocalizedPath("sample_test.msg", 0));
        mMessage.SetData(mBuffer.mData);
        mMessage.SetMessage(0);
        mUnk_6C = 0;
        this->ResetText();
        mMessage.mLineSpacing = 4;
    }
    InitTextMap(mBg1, mTextChars, mTextPalette, 1);
}

void cMainStatus::Init() {
    if (mState != 0) {
        return;
    }
    this->InitGraphics();
    this->AllocateScreens();
    this->LoadGraphics();
    MenuManager::GetInstance()->ResetTime();
    this->ReadStats();
    mNewCharacter         = gGameData->mMode == 2;
    u8 slot               = MenuManager::GetInstance()->GetCharacterSlot();
    cCharacter *character = gCharacterManager->GetCharacter(slot);
    if (character) {
        s32 local = 0;
        if (Multiplayer::GetInstance()) {
            local = Multiplayer::GetInstance()->GetLocalId();
        }
        if (character->mId == local) {
            character->mStats.mBaseLevelsGained = 0;
        }
        gCharacterManager->CreateCharacter(29, character->GetAppearance(), 0, false);
    }
    if (mNewCharacter) {
        MenuManager::GetInstance()->mNotice     = 23;
        MenuManager::GetInstance()->mNoticeTime = 300;
        mTransition                             = 0x2000;
    } else {
        MenuManager::GetInstance()->ClearNotice();
    }
    this->CheckPoints();
    mState                                            = 6;
    MenuManager::GetInstance()->GetSubMenu()->mRedraw = true;
}

s32 cMainStatus::Update(fx32 step) {
    MenuManager *menu = MenuManager::GetInstance();
    switch (mState) {
        case 0:
            this->Init();
            break;
        case 1:
        case 2:
        case 3:
        case 4:
        case 9:
            break;
        case 6:
            this->PreviewStats();
            MenuManager::GetInstance()->GetSubMenu()->mRedraw = true;
            break;
        case 7:
            mState = 8;
            break;
        case 8:
            return 60;
        case 5: {
            menu->UpdateTime();
            if (mTransition < 0x2000) {
                mPlus.Tick(FX32_ONE);
                mMinus.Tick(FX32_ONE);
            }
            mIcon.Tick(FX32_ONE);
            if (menu->HasMessage()) {
                if (menu->TickMessage()) {
                    menu->mNotice = 0;
                    if (gGameData->mMode != 2) {
                        mBackgroundLoaded                                 = false;
                        mConfirm                                          = false;
                        mApply                                            = false;
                        MenuManager::GetInstance()->GetMainMenu()->mState = 10;
                        menu->mTransition                                 = 10;
                        FadeManager::GetInstance()->FadeOut(true, false, false, 2);
                        mTransition = 0;
                    } else if (mTransition == 0x2000) {
                        mConfirm                                              = true;
                        MenuManager::GetInstance()->GetMainMenu()->mState     = 10;
                        MenuManager::GetInstance()->GetSubMenu()->mNextMenuId = 1;
                        MenuManager::GetInstance()->GetSubMenu()->mState      = 7;
                        menu->mTransition                                     = 10;
                        FadeManager::GetInstance()->FadeOut(false, true, false, 2);
                    } else {
                        mConfirm    = true;
                        mTransition = 0x3000;
                    }
                    MenuManager::GetInstance()->GetSubMenu()->mRedraw = true;
                }
            }
            break;
        }
        case 10:
            if ((mTransition >= 1 && mTransition < 0x100) || mTransition >= 0x1000) {
                mBackgroundLoaded = false;
                mConfirm ^= 1;
            }
            if ((mTransition >= 0x100 && mTransition < 0x1000) || mTransition == 0x11 || mTransition == 0x2000) {
                s32 next             = MenuManager::GetInstance()->GetSubMenu()->mNextMenuId;
                MenuManager *manager = MenuManager::GetInstance();
                manager->LoadMenu(true, next);
                MenuManager::GetInstance()->GetSubMenu()->mState = 0;
                MenuManager::GetInstance()->GetSubMenu()->Init();
                MenuManager::GetInstance()->GetSubMenu()->mState = 5;
                MenuManager::GetInstance()->mTransition          = 5;
                if (mTransition >= 0x100) {
                    FadeManager::GetInstance()->FadeIn(false, true, 2);
                    if (mTransition == 0x2000) {
                        mTransition = 0;
                    }
                } else {
                    mConfirm = true;
                    FadeManager::GetInstance()->FadeIn(true, true, 2);
                    MenuManager::GetInstance()->GetMainMenu()->mState = 5;
                    this->LoadBackground();
                }
            } else {
                MenuManager::GetInstance()->GetMainMenu()->mState = 5;
                MenuManager::GetInstance()->mTransition           = 5;
                FadeManager::GetInstance()->FadeIn(true, false, 2);
            }
            if (mApply) {
                this->ApplyStats();
                this->CheckPoints();
                MenuManager::GetInstance()->mNotice     = 22;
                MenuManager::GetInstance()->mNoticeTime = 300;
                MenuManager *manager                    = MenuManager::GetInstance();
                cCharacterManager *chars                = gCharacterManager;
                u8 slot                                 = manager->GetCharacterSlot();
                chars->SaveUnit(slot);
                mTransition = 0x1000;
            }
            break;
    }
    return 12;
}

s32 cMainStatus::Draw() {
    switch (mState) {
        case 8:
            return 1;
        case 4:
        case 5:
        case 6:
            this->ClearText();
            if (mConfirm || mConfirmExit) {
                this->DrawDialogText();
                this->DrawDialogButtons();
            } else {
                this->DrawText();
                this->DrawButtons();
            }
            break;
    }
    return 0;
}

void cMainStatus::LoadPalette(cNtrPltRamBlk *block, const char *path) {
    LoadMainPalette(block, path);
}

void cMainStatus::DrawText() {
    char text[64];

    MenuManager::GetInstance()->SetMenuMessage(68);
    this->DrawMessage(mText, 32, 1, &MenuManager::GetInstance()->mMenuMessage, false, 10, 2, 0, 0);
    if (mTransition >= 0x1000 && mTransition < 0x2000) {
        MenuManager::GetInstance()->SetMenuMessage(17);
        this->DrawMessage(mText, 32, 1, &MenuManager::GetInstance()->mMenuMessage, false, 26, 86, 0, 0);
        return;
    }
    UnitStats *stats      = MenuManager::GetInstance()->GetStats();
    u8 slot               = MenuManager::GetInstance()->GetCharacterSlot();
    cCharacter *character = gCharacterManager->GetCharacter(slot);
    if (!character) {
        return;
    }
    character->mStats.GetHp();
    character->mStats.GetMaxHp();
    s16 strChange = StatChange(stats->mStr, character->mStats.mBase.mStr);
    s16 agiChange = StatChange(stats->mAgi, character->mStats.mBase.mAgi);
    s16 vitChange = StatChange(stats->mVit, character->mStats.mBase.mVit);
    s16 intChange = StatChange(stats->mInt, character->mStats.mBase.mInt);
    s16 dexChange = StatChange(stats->mDex, character->mStats.mBase.mDex);
    s16 lukChange = StatChange(stats->mLuk, character->mStats.mBase.mLuk);
    s32 id        = 227;
    if (gGameData->mMode >= 1 && gGameData->mMode <= 2) {
        id = 228;
    } else if (!mCanRaise) {
        id = 230;
    }
    MenuManager::GetInstance()->SetMenuMessage(id);
    this->DrawMessage(mText, 32, 0, &MenuManager::GetInstance()->mMenuMessage, false, 10, 178, 0, 0);
    MenuManager::GetInstance()->SetMenuMessage(221);
    this->DrawMessage(mText, 32, 1, &MenuManager::GetInstance()->mMenuMessage, false, 22, 30, 0, 0);
    sprintf(text, "%3d", mPoints);
    this->DrawString(mText, 32, 1, text, 138, 31, 0, 0);
    {
        s32 x = 0;
        if (gGameData->mLanguage == 1) {
            x -= 4;
        }
        MenuManager::GetInstance()->SetMenuMessage(159);
        this->DrawMessage(mText, 32, 0, &MenuManager::GetInstance()->mMenuMessage, false, 76 + x, 51, 0, 0);
        sprintf(text, "%2d", stats->mStr);
        s32 color = MenuManager::GetInstance()->GetStatColor(strChange);
        this->DrawString(mText, 32, color, text, 126, 51, 0, 0);
        if (stats->mStr == 99) {
            sprintf(text, "--");
        } else {
            sprintf(text, "%2d", sStatCost[(stats->mStr - 1) / 10]);
        }
        this->DrawString(mText, 32, 0, text, 174, 51, 0, 0);
    }
    {
        s32 x = 0;
        if (gGameData->mLanguage == 1) {
            x = 8;
        }
        MenuManager::GetInstance()->SetMenuMessage(160);
        this->DrawMessage(mText, 32, 0, &MenuManager::GetInstance()->mMenuMessage, false, 64 + x, 67, 0, 0);
        sprintf(text, "%2d", stats->mAgi);
        s32 color = MenuManager::GetInstance()->GetStatColor(agiChange);
        this->DrawString(mText, 32, color, text, 126, 67, 0, 0);
        if (stats->mAgi == 99) {
            sprintf(text, "--");
        } else {
            sprintf(text, "%2d", sStatCost[(stats->mAgi - 1) / 10]);
        }
        this->DrawString(mText, 32, 0, text, 174, 67, 0, 0);
    }
    {
        s32 spacing = 24;
        s32 x       = 0;
        if (gGameData->mLanguage == 1) {
            spacing = 0;
            x       = 8;
        }
        MenuManager::GetInstance()->SetMenuMessage(161);
        this->DrawMessage(mText, 32, 0, &MenuManager::GetInstance()->mMenuMessage, false, 64 + x, 83, 0, spacing);
        sprintf(text, "%2d", stats->mVit);
        s32 color = MenuManager::GetInstance()->GetStatColor(vitChange);
        this->DrawString(mText, 32, color, text, 126, 83, 0, 0);
        if (stats->mVit == 99) {
            sprintf(text, "--");
        } else {
            sprintf(text, "%2d", sStatCost[(stats->mVit - 1) / 10]);
        }
        this->DrawString(mText, 32, 0, text, 174, 83, 0, 0);
    }
    {
        s32 x;
        s32 spacing = 24;
        x           = 0;
        if (gGameData->mLanguage == 1) {
            spacing = 0;
            x       = 8;
        }
        MenuManager::GetInstance()->SetMenuMessage(162);
        this->DrawMessage(mText, 32, 0, &MenuManager::GetInstance()->mMenuMessage, false, 64 + x, 99, 0, spacing);
        sprintf(text, "%2d", stats->mInt);
        s32 color = MenuManager::GetInstance()->GetStatColor(intChange);
        this->DrawString(mText, 32, color, text, 126, 99, 0, 0);
        if (stats->mInt == 99) {
            sprintf(text, "--");
        } else {
            sprintf(text, "%2d", sStatCost[(stats->mInt - 1) / 10]);
        }
        this->DrawString(mText, 32, 0, text, 174, 99, 0, 0);
    }
    {
        s32 x = 0;
        if (gGameData->mLanguage == 1) {
            x = 8;
        }
        MenuManager::GetInstance()->SetMenuMessage(163);
        this->DrawMessage(mText, 32, 0, &MenuManager::GetInstance()->mMenuMessage, false, 64 + x, 115, 0, 0);
        sprintf(text, "%2d", stats->mDex);
        s32 color = MenuManager::GetInstance()->GetStatColor(dexChange);
        this->DrawString(mText, 32, color, text, 126, 115, 0, 0);
        if (stats->mDex == 99) {
            sprintf(text, "--");
        } else {
            sprintf(text, "%2d", sStatCost[(stats->mDex - 1) / 10]);
        }
        this->DrawString(mText, 32, 0, text, 174, 115, 0, 0);
    }
    {
        s32 x = 0;
        if (gGameData->mLanguage == 1) {
            x -= 4;
        }
        MenuManager::GetInstance()->SetMenuMessage(164);
        this->DrawMessage(mText, 32, 0, &MenuManager::GetInstance()->mMenuMessage, false, 76 + x, 131, 0, 0);
        sprintf(text, "%2d", stats->mLuk);
        s32 color = MenuManager::GetInstance()->GetStatColor(lukChange);
        this->DrawString(mText, 32, color, text, 126, 131, 0, 0);
        if (stats->mLuk == 99) {
            sprintf(text, "--");
        } else {
            sprintf(text, "%2d", sStatCost[(stats->mLuk - 1) / 10]);
        }
        this->DrawString(mText, 32, 0, text, 174, 131, 0, 0);
    }
    if (MenuManager::GetInstance()->mStatsChanged || mNewCharacter) {
        {
            s32 x = 0;
            if (gGameData->mLanguage == 1) {
                x = 8;
            }
            MenuManager::GetInstance()->SetMenuMessage(154);
            s32 y = MenuManager::GetInstance()->GetButtonState(1) ? 160 : 159;
            this->DrawMessage(mText, 32, 0, &MenuManager::GetInstance()->mMenuMessage, false, 73 + x, y, 0, 0);
        }
        {
            s32 x = 0;
            if (gGameData->mLanguage == 1) {
                x = 8;
            }
            MenuManager::GetInstance()->SetMenuMessage(155);
            s32 y = MenuManager::GetInstance()->GetButtonState(2) ? 159 : 158;
            this->DrawMessage(mText, 32, 0, &MenuManager::GetInstance()->mMenuMessage, false, 145 + x, y, 0, 0);
        }
    }
    // The sub-menu lookup is skipped when the details button is down.
    if (!MenuManager::GetInstance()->GetButtonState(3)) {
        MenuManager::GetInstance()->GetSubMenu();
    }
    MenuManager::GetInstance()->SetMenuMessage(156);
    this->DrawMessage(mText, 32, 0, &MenuManager::GetInstance()->mMenuMessage, false, 231, 2, 0, 0);
}

void cMainStatus::DrawButtons() {
    u8 sequence;
    bool active;
    MenuManager *menu = MenuManager::GetInstance();
    UnitStats *stats  = &menu->mStats;
    if (mTransition >= 0x1000 && mTransition < 0x2000) {
        DrawMainAnimation(mIcon, 228, 160, mObjChars, mObjPalette, 0);
        return;
    }
    if (menu->mStatsChanged || mNewCharacter) {
        {
            sequence   = menu->GetButtonState(1) ? 92 : 91;
            u8 palette = mObjPalette.mFirstPalette;
            u16 tile   = mObjChars.mTileOffset;
            s32 y      = menu->GetButtonState(1) ? 155 : 154;
            menu->GetMainOam()->DrawCell(&mCells, &mAnimations, 56, y, tile, palette, 2, sequence, 0);
        }
        {
            u8 palette;
            u16 tile;
            u8 sequence = menu->GetButtonState(2) ? 92 : 91;
            palette     = mObjPalette.mFirstPalette;
            tile        = mObjChars.mTileOffset;
            s32 y       = menu->GetButtonState(2) ? 155 : 154;
            menu->GetMainOam()->DrawCell(&mCells, &mAnimations, 136, y, tile, palette, 2, sequence, 0);
        }
    }
    PaletteTiming timing = sPaletteTiming;
    if (++mFrameTimer >= timing.frames[mPaletteFrame]) {
        mFrameTimer = 0;
        if (++mPaletteFrame >= 8) {
            mPaletteFrame = 0;
        }
    }
    this->SetPaletteFrame(mPaletteFrame);
    active = false;
    if (menu->GetButtonState(3) || MenuManager::GetInstance()->GetSubMenu()->mMenuId == 6) {
        active = true;
    }
    this->DrawCell(menu, 224, 0, active ? DETAILS_BUTTON_DOWN : DETAILS_BUTTON);
    s32 back = menu->GetButtonState(0);
    this->DrawCell(menu, 224, 176, back);
    this->DrawStatButtons(menu, stats->mStr, 0, 48);
    this->DrawStatButtons(menu, stats->mAgi, 1, 64);
    this->DrawStatButtons(menu, stats->mVit, 2, 80);
    this->DrawStatButtons(menu, stats->mInt, 3, 96);
    this->DrawStatButtons(menu, stats->mDex, 4, 112);
    this->DrawStatButtons(menu, stats->mLuk, 5, 128);
}

void cMainStatus::DrawDialogText() {
    // Both language paths use the same inset. Keeping the separate assignments retains the X calculation.
    s32 spacing = 24;
    s32 x       = 0;
    if (gGameData->mLanguage == 1) {
        spacing = 0;
        x       = 8;
    } else {
        x = 8;
    }
    MenuManager::GetInstance()->SetMenuMessage(134);
    s32 y = MenuManager::GetInstance()->GetButtonState(16) ? 151 : 150;
    this->DrawMessage(mText, 32, 0, &MenuManager::GetInstance()->mMenuMessage, false, 70 + x, y, 0, spacing);
    x = 0;
    if (gGameData->mLanguage == 1) {
        x = 12;
    }
    MenuManager::GetInstance()->SetMenuMessage(135);
    y = MenuManager::GetInstance()->GetButtonState(17) ? 151 : 150;
    this->DrawMessage(mText, 32, 0, &MenuManager::GetInstance()->mMenuMessage, false, 150 + x, y, 0, 0);
    if (mConfirm) {
        MenuManager::GetInstance()->SetMenuMessage(68);
        this->DrawMessage(mText, 32, 1, &MenuManager::GetInstance()->mMenuMessage, false, 10, 2, 0, 0);
        MenuManager::GetInstance()->SetMenuMessage(16);
        this->DrawMessage(mText, 32, 1, &MenuManager::GetInstance()->mMenuMessage, false, 26, 44, 0, 0);
    } else {
        MenuManager::GetInstance()->SetMenuMessage(68);
        this->DrawMessage(mText, 32, 1, &MenuManager::GetInstance()->mMenuMessage, false, 10, 2, 0, 0);
        MenuManager::GetInstance()->SetMenuMessage(18);
        this->DrawMessage(mText, 32, 1, &MenuManager::GetInstance()->mMenuMessage, false, 50, 58, 0, 0);
    }
}

void cMainStatus::DrawDialogButtons() {
    if (!mConfirm && !mConfirmExit) {
        return;
    }
    {
        u8 sequence = MenuManager::GetInstance()->GetButtonState(16) ? 18 : 17;
        u8 palette  = mObjPalette.mFirstPalette;
        u16 tile    = mObjChars.mTileOffset;
        s32 y       = MenuManager::GetInstance()->GetButtonState(16) ? 145 : 144;
        MenuManager::GetInstance()->GetMainOam()->DrawCell(&mCells, &mAnimations, 64, y, tile, palette, 2, sequence, 0);
    }
    {
        u8 palette;
        u8 sequence = MenuManager::GetInstance()->GetButtonState(17) ? 18 : 17;
        palette     = mObjPalette.mFirstPalette;
        u16 tile    = mObjChars.mTileOffset;
        s32 y       = MenuManager::GetInstance()->GetButtonState(17) ? 145 : 144;
        MenuManager::GetInstance()->GetMainOam()->DrawCell(&mCells, &mAnimations, 144, y, tile, palette, 2, sequence, 0);
    }
}

void cMainStatus::ClearText() {
    MI_CpuClearFast(mText, sizeof(mText));
}

void cMainStatus::VBlank(s32 arg) {
    if (mState == 5 || mState == 6) {
        MI_CpuCopyFast(MenuManager::GetInstance()->GetMainOam()->mObjects, (void *) HW_OAM, HW_OAM_SIZE);
        MI_CpuCopyFast(mText, mTextChars.GetAddress(), sizeof(mText));
        MenuManager::GetInstance()->GetMainOam()->Clear();
        if (!mBackgroundLoaded) {
            this->LoadBackground();
        }
    }
}

void cMainStatus::FreeGraphics() {
    if (!mObjChars.IsAllocated()) {
        return;
    }
    MenuManager *menu = MenuManager::GetInstance();
    this->ClearText();
    MI_CpuCopyFast(mText, mTextChars.GetAddress(), sizeof(mText));
    menu->GetMainOam()->Clear();
    MI_CpuCopyFast(menu->GetMainOam()->mObjects, (void *) HW_OAM, HW_OAM_SIZE);
    mBuffer.Free();
    mCells.Free();
    mAnimations.Free();
    menu->GetMainObj()->FreeChars(&mObjChars);
    menu->GetMainObjPalette()->FreePalette(&mObjPalette);
    menu->GetMainBg()->FreeChars(&mTextChars);
    menu->GetMainBg()->FreeChars(&mBgChars);
    menu->GetMainBg()->FreeChars(&mBg2Chars);
    menu->GetMainBgPalette()->FreePalette(&mTextPalette);
    menu->GetMainBgPalette()->FreePalette(&mBgPalette);
    menu->GetMainBg()->FreeScreen(&mBg1);
    menu->GetMainBg()->FreeScreen(&mBg2);
    menu->GetMainBg()->FreeScreen(&mBg3);
    mPalette.Free();
    GX_SetVisiblePlane(GX_PLANEMASK_NONE);
}

void cMainStatus::Release() {
    if (mSelf != NULL) {
        this->FreeGraphics();
        if (gCharacterManager->GetCharacter(29)) {
            gCharacterManager->DeleteCharacter(29);
        }
        mSelf = NULL;
    }
}

void cMainStatus::ResetButtons() {
    if (MenuManager::GetInstance()->mButtonsEnabled) {
        MenuManager::GetInstance()->mPressedButton = 0xFF;
        MenuManager::GetInstance()->SetButtonState(0, 1, 0);
        MenuManager::GetInstance()->SetButtonState(1, 1, 0);
        MenuManager::GetInstance()->SetButtonState(2, 1, 0);
        MenuManager::GetInstance()->SetButtonState(3, 1, 0);
        for (s32 i = 0; i < 6; ++i) {
            MenuManager::GetInstance()->SetButtonState(4 + i * 2, 1, 0);
            MenuManager::GetInstance()->SetButtonState(5 + i * 2, 1, 0);
        }
        MenuManager::GetInstance()->SetButtonState(16, 1, 0);
        MenuManager::GetInstance()->SetButtonState(17, 1, 0);
        mUnk_2A = 0xFF;
    }
}

u8 cMainStatus::HandleTouch(MenuTouch *touch, u8 result) {
    UnitStats *stats;
    s32 i;
    MenuManager *menu = MenuManager::GetInstance();
    bool multi        = false;
    if (Multiplayer::GetInstance()) {
        multi = true;
        if (Multiplayer::GetInstance()->mMode != Multiplayer::MODE_LOCAL &&
            Multiplayer::GetInstance()->mMode != Multiplayer::MODE_WIFI) {
            multi = false;
        }
    }
    if (multi && menu->mTimeLeft == 0) {
        menu->ReturnToLobby();
        return result;
    }

    if (mTransition == 0x3000) {
        menu->mTransition                                      = 8;
        MenuManager::GetInstance()->GetSubMenu()->mNextMenuId  = 1;
        MenuManager::GetInstance()->GetSubMenu()->mState       = 7;
        MenuManager::GetInstance()->GetMainMenu()->mNextMenuId = 28;
        MenuManager::GetInstance()->GetMainMenu()->mState      = 7;
        MenuManager::GetInstance()->SetMode(27);
        this->ApplyStats();
        return result;
    }
    if (mTransition >= 0x1000) {
        if (touch->flags & 4) {
            menu->mNoticeTime = 1;
            gSoundManager->PlaySound(0);
        }
        return result;
    }
    stats = menu->GetStats();
    if (!mConfirm && !mConfirmExit && this->HitButton(touch, 0)) {
        if ((touch->flags & 1) && !(touch->flags & 2)) {
            menu->SetButtonState(0, 1, 1);
            menu->mPressedButton = 0;
            result               = 1;
        }
        if ((touch->flags & 4) && menu->mPressedButton == 0) {
            if (gGameData->mMode != 2) {
                menu->SetButtonState(0, 1, 0);
                menu->mTransition                                      = 8;
                MenuManager::GetInstance()->GetMainMenu()->mNextMenuId = 11;
                MenuManager::GetInstance()->GetMainMenu()->Close();
                MenuManager::GetInstance()->GetSubMenu()->mNextMenuId = 1;
                MenuManager::GetInstance()->GetSubMenu()->Close();
            } else {
                gFieldController->SetMode(FieldController::MODE_FIELD);
                gGameData->mMode = 1;
            }
            gSoundManager->PlaySound(1);
        }
    }
    if (!mConfirm && !mConfirmExit) {
        if ((menu->mStatsChanged || mNewCharacter) && this->HitButton(touch, 1)) {
            if ((touch->flags & 1) && !(touch->flags & 2)) {
                menu->SetButtonState(1, 1, 1);
                menu->mPressedButton = 1;
                result               = 1;
            }
            if ((touch->flags & 4) && menu->mPressedButton == 1) {
                menu->ClearButtons();
                menu->SetButtonState(1, 1, 0);
                mApply      = false;
                mTransition = 0x10;
                bool sub    = MenuManager::GetInstance()->GetSubMenu()->mMenuId != 1;
                if (sub) {
                    MenuManager::GetInstance()->GetSubMenu()->mState      = 8;
                    MenuManager::GetInstance()->GetSubMenu()->mNextMenuId = 1;
                    ++mTransition;
                }
                MenuManager::GetInstance()->GetMainMenu()->mState = 10;
                menu->mTransition                                 = 10;
                FadeManager::GetInstance()->FadeOut(true, sub, false, 2);
                gSoundManager->PlaySound(0);
            }
        }
        if ((menu->mStatsChanged || mNewCharacter) && this->HitButton(touch, 2)) {
            if ((touch->flags & 1) && !(touch->flags & 2)) {
                menu->SetButtonState(2, 1, 1);
                menu->mPressedButton = 2;
                result               = 1;
            }
            if ((touch->flags & 4) && menu->mPressedButton == 2) {
                menu->ClearButtons();
                menu->SetButtonState(2, 1, 0);
                this->ReadStats();
                this->ApplyStats();
                this->PreviewStats();
                MenuManager::GetInstance()->GetSubMenu()->mRedraw = true;
                gSoundManager->PlaySound(1);
            }
        }
        if (this->HitButton(touch, 3)) {
            if ((touch->flags & 1) && !(touch->flags & 2)) {
                menu->SetButtonState(3, 1, 1);
                menu->mPressedButton = 3;
                result               = 1;
            }
            if ((touch->flags & 4) && menu->mPressedButton == 3) {
                menu->ClearButtons();
                menu->SetButtonState(3, 1, 0);
                mApply                                            = false;
                MenuManager::GetInstance()->GetMainMenu()->mState = 10;
                if (MenuManager::GetInstance()->GetSubMenu()->mMenuId == 1) {
                    MenuManager::GetInstance()->GetSubMenu()->mNextMenuId = 6;
                } else {
                    MenuManager::GetInstance()->GetSubMenu()->mNextMenuId = 1;
                }
                MenuManager::GetInstance()->GetSubMenu()->mState = 8;
                menu->mTransition                                = 10;
                mTransition                                      = 0x100;
                FadeManager::GetInstance()->FadeOut(false, true, false, 2);
                gSoundManager->PlaySound(0);
            }
        }
        for (i = 0; i < 6; ++i) {
            s32 minus = 4 + i * 2;
            s32 plus  = 5 + i * 2;
            if (this->HitButton(touch, minus)) {
                if ((touch->flags & 1) && !(touch->flags & 2)) {
                    menu->SetButtonState(minus, 1, 1);
                    menu->mPressedButton = minus;
                    result               = 1;
                }
                if ((touch->flags & 4) && minus == menu->mPressedButton) {
                    menu->ClearButtons();
                    menu->SetButtonState(minus, 1, 0);
                    u16 value = GetStat(stats, i);
                    if (mAdded[i]) {
                        mPoints += sStatCost[(value - 2) / 10];
                        --mAdded[i];
                        this->PreviewStats();
                        menu->mStatsChanged = false;
                        for (s32 j = 0; j < 6; ++j) {
                            if (mAdded[j]) {
                                menu->mStatsChanged = true;
                                break;
                            }
                        }
                        MenuManager::GetInstance()->GetSubMenu()->mRedraw = true;
                        gSoundManager->PlaySound(0);
                    }
                }
            }
            if (this->HitButton(touch, plus)) {
                if ((touch->flags & 1) && !(touch->flags & 2)) {
                    menu->SetButtonState(plus, 1, 1);
                    menu->mPressedButton = plus;
                    result               = 1;
                }
                if ((touch->flags & 4) && plus == menu->mPressedButton) {
                    menu->ClearButtons();
                    menu->SetButtonState(plus, 1, 0);
                    u16 value = GetStat(stats, i);
                    if (value < 99 && mPoints != 0 && mPoints >= sStatCost[(value - 1) / 10]) {
                        mPoints -= sStatCost[(value - 1) / 10];
                        ++mAdded[i];
                        this->PreviewStats();
                        menu->mStatsChanged                               = true;
                        MenuManager::GetInstance()->GetSubMenu()->mRedraw = true;
                        gSoundManager->PlaySound(0);
                    }
                }
            }
        }
    } else if (mConfirm || mConfirmExit) {
        if (this->HitButton(touch, 16)) {
            if ((touch->flags & 1) && !(touch->flags & 2)) {
                menu->SetButtonState(16, 1, 1);
                menu->mPressedButton = 16;
                result               = 1;
            }
            if ((touch->flags & 4) && menu->mPressedButton == 16) {
                menu->ClearButtons();
                menu->SetButtonState(16, 1, 0);
                if (mConfirm) {
                    mApply                                            = true;
                    MenuManager::GetInstance()->GetMainMenu()->mState = 10;
                    menu->mTransition                                 = 10;
                    mTransition                                       = 0x1000;
                    FadeManager::GetInstance()->FadeOut(true, false, false, 2);
                } else {
                    this->ReadStats();
                    MenuManager::GetInstance()->GetSubMenu()->mRedraw = true;
                    menu->SetButtonState(0, 1, 0);
                    menu->mTransition                                      = 8;
                    MenuManager::GetInstance()->GetMainMenu()->mNextMenuId = 11;
                    MenuManager::GetInstance()->GetMainMenu()->Close();
                    if (MenuManager::GetInstance()->GetSubMenu()->mMenuId != 1) {
                        MenuManager::GetInstance()->GetSubMenu()->mNextMenuId = 1;
                        MenuManager::GetInstance()->GetSubMenu()->Close();
                    }
                }
                gSoundManager->PlaySound(0);
            }
        }
        if (this->HitButton(touch, 17)) {
            if ((touch->flags & 1) && !(touch->flags & 2)) {
                menu->SetButtonState(17, 1, 1);
                menu->mPressedButton = 17;
                result               = 1;
            }
            if ((touch->flags & 4) && menu->mPressedButton == 17) {
                menu->ClearButtons();
                menu->SetButtonState(17, 1, 0);
                if (!mConfirm) {
                    mBackgroundLoaded = false;
                    mConfirmExit      = false;
                } else {
                    mApply                                            = false;
                    MenuManager::GetInstance()->GetMainMenu()->mState = 10;
                    menu->mTransition                                 = 10;
                    mTransition                                       = 1;
                    FadeManager::GetInstance()->FadeOut(true, false, false, 2);
                }
                gSoundManager->PlaySound(1);
            }
        }
    }
    return result;
}

bool cMainStatus::HitButton(MenuTouch *touch, u8 index) {
    return HitMenuButton(sButtons, touch, index);
}

bool cMainStatus::CancelButton(MenuTouch *touch, u8 index) {
    return CancelMenuButton(*this, sButtons, touch, index);
}

void cMainStatus::SetPaletteFrame(u8 frame) {
    if (mCurrentPalette != frame) {
        mCurrentPalette = frame;
        MI_CpuCopy8((u8 *) mPalette.mData->pRawData + mCurrentPalette * 32, mPaletteAddress, 18);
    }
}

void cMainStatus::ReadStats() {
    u8 slot = MenuManager::GetInstance()->GetCharacterSlot();
    mPoints = gCharacterManager->GetCharacter(slot)->mStats.mBase.mStatusPoints;
    MenuManager::GetInstance()->CalculateStats(0);
}

void cMainStatus::ApplyStats() {
    for (s32 i = 0; i < 6; ++i) {
        mAdded[i] = 0;
    }
    MenuManager::GetInstance()->ApplyStats();
    u8 slot               = MenuManager::GetInstance()->GetCharacterSlot();
    cCharacter *character = gCharacterManager->GetCharacter(slot);
    character->mStats.SetStatusPoints((s16) mPoints);
    if (gGameData->mMode == 2) {
        character->mStats.Refresh(0xFFFF, 0xFFFF);
    }
    MenuManager::GetInstance()->mStatsChanged = false;
}

void cMainStatus::PreviewStats() {
    u8 slot           = MenuManager::GetInstance()->GetCharacterSlot();
    UnitStats *stats  = &gCharacterManager->GetCharacter(slot)->mStats.mBase;
    u16 lukValue      = stats->mLuk;
    u16 dexValue      = stats->mDex;
    u16 intValue      = stats->mInt;
    u16 vitValue      = stats->mVit;
    u16 agiValue      = stats->mAgi;
    u16 strValue      = stats->mStr;
    MenuManager *menu = MenuManager::GetInstance();
    menu->PreviewStats(mAdded[0] + strValue, mAdded[1] + agiValue, mAdded[2] + vitValue, mAdded[3] + intValue,
                       mAdded[4] + dexValue, mAdded[5] + lukValue);
}

void cMainStatus::CheckPoints() {
    mCanRaise        = false;
    UnitStats *stats = MenuManager::GetInstance()->GetStats();
    // Original bug: the check whether a point is affordable stops before Luck.
    for (s32 i = 0; i < 5; ++i) {
        u16 value = GetStat(stats, i);
        if (mPoints >= sStatCost[(value - 1) / 10]) {
            mCanRaise = true;
            return;
        }
    }
}

void cMainStatus::LoadBackground() {
    FS_ChangeDir(gGameData->Get2DPath("/down_menu/bg"));
    cBuffer buffer(0);
    if (mTransition == 0x1000) {
        buffer.Load("sis151e_stka_bg1_nsc.bin");
    } else if (mConfirmExit || mConfirm) {
        buffer.Load("sis151e_stka_bg1_nsc.bin");
    } else {
        buffer.Load("sis1508_stat_bg1_nsc.bin");
    }
    cNsc file(buffer.mData);
    CopyBgScreen(file, mBg3, mBgChars, mBgPalette, 3, false);
    mBackgroundLoaded = true;
}
