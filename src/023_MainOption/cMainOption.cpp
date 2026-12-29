#include "Graphics/cG2DCellAnim.hpp"
#include "Menu/MenuGraphics.hpp"
#include "Menu/MenuInput.hpp"
#include "Sound/SoundManager.hpp"
#include "System/cFile.hpp"

static const MenuRect sButtons[] = {
    {224, 176, 255, 192}, {136, 35, 152, 51}, {136, 67, 152, 83},  {136, 99, 152, 115},
    {216, 35, 232, 51},   {216, 67, 232, 83}, {216, 99, 232, 115},
};

class cMainOption : public cFieldMenuMode {
public:
    /* 0020 */ u8 mUnk_20;
    /* 0024 */ cMessage mMessage;
    /* 004C */ cBuffer mMessageBuffer;
    /* 0058 */ u8 mUnk_58;
    /* 005C */ cNtrPltRamBlk mTextPalette;
    /* 007C */ cNtrBgChrVrmBlk mTextChars;
    /* 00A0 */ u8 mText[32 * 24 * 32];
    /* 60A0 */ cNtrObjChrVrmBlk mObjChars;
    /* 60C4 */ cNtrPltRamBlk mObjPalette;
    /* 60E4 */ MenuCells mCells;
    /* 60FC */ MenuAnimations mAnimations;
    /* 6114 */ cNtrBgScrVrmBlk mBg0;
    /* 6140 */ cNtrBgScrVrmBlk mBg1;
    /* 616C */ cNtrBgScrVrmBlk mBg2;
    /* 6198 */ cNtrBgScrVrmBlk mBg3;
    /* 61C4 */ cNtrBgChrVrmBlk mBgChars;
    /* 61E8 */ cNtrBgChrVrmBlk mBg2Chars;
    /* 620C */ cNtrPltRamBlk mBgPalette;
    /* 622C */ cG2DCellAnim mLeft[3];
    /* 6370 */ cG2DCellAnim mRight[3];
    /* 64B4 */ MenuPalette mPalette;
    /* 64CC */ u16 *mPaletteAddress;
    /* 64D0 */ u8 mUnk_64D0;
    /* 64D4 */

    cMainOption();
    virtual ~cMainOption();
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
    void ClearText();
};

cMainOption::cMainOption() :
    mMessage(24 * data_020ddb30->GetTextCapacityMultiplier()),
    mMessageBuffer(0) {
    mMenuId                                     = 31;
    mNextMenuId                                 = 31;
    mState                                      = 0;
    mUnk_20                                     = 0xFF;
    MenuManager::GetInstance()->mShowCharacters = false;
}

cMainOption::~cMainOption() {
    this->Release();
}

void cMainOption::InitGraphics() {
    GX_SetGraphicsMode(GX_DISPMODE_GRAPHICS, GX_BGMODE_0, GX_BG0_AS_2D);
    MenuManager::GetInstance()->GetMainBg()->Init(GX_VRAM_BG_128_D, GX_BGMODE_0, false);
    GX_SetVisibleWnd(GX_WNDMASK_NONE);
    GX_SetVisiblePlane(GX_PLANEMASK_BG0 | GX_PLANEMASK_BG1 | GX_PLANEMASK_BG2 | GX_PLANEMASK_BG3 | GX_PLANEMASK_OBJ);
    GX_SetOBJVRamModeChar(GX_OBJVRAMMODE_CHAR_1D_32K);
    G2_SetBG0Priority(1);
    G2_BG0Mosaic(FALSE);
    G2_SetBG0Control(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0x0000, GX_BG_CHARBASE_0x10000,
                     GX_BG_EXTPLTT_01);
    G2_SetBG0Offset(0, 0);
    G2_SetBG1Priority(0);
    G2_BG1Mosaic(FALSE);
    G2_SetBG1Control(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0x0800, GX_BG_CHARBASE_0x00000,
                     GX_BG_EXTPLTT_23);
    G2_SetBG1Offset(0, 0);
    G2_SetBG2Priority(3);
    G2_BG2Mosaic(FALSE);
    G2_SetBG2ControlText(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0x1000, GX_BG_CHARBASE_0x14000);
    G2_SetBG3Priority(2);
    G2_BG3Mosaic(FALSE);
    G2_SetBG3ControlText(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0x1800, GX_BG_CHARBASE_0x10000);
    G2_BlendNone();
}

void cMainOption::AllocateScreens() {
    MenuManager::GetInstance()->GetMainBg()->AllocateScreen(&mBg0, 0, 0, 24, 0, 0, 4, 0);
    MenuManager::GetInstance()->GetMainBg()->AllocateScreen(&mBg1, 1, 0, 24, 0, 0, 0, 1);
    MenuManager::GetInstance()->GetMainBg()->AllocateScreen(&mBg2, 2, 0, 24, 0, 0, 5, 2);
    MenuManager::GetInstance()->GetMainBg()->AllocateScreen(&mBg3, 3, 0, 24, 0, 0, 4, 3);
    MI_CpuClearFast(mText, sizeof(mText));
    mRedraw = true;
}

void cMainOption::LoadGraphics() {
    MI_CpuClear8((void *) HW_BG_PLTT, HW_BG_PLTT_SIZE);
    MenuManager::GetInstance()->GetMainBg()->AllocateTiles(&mTextChars, 2, 32 * 24);
    cFile::ChangeDir(data_020ddb30->Get2DPath("/down_menu/cell"));
    {
        MenuCharacters file;
        file.Load("sis1505_icon.NCGR");
        LoadObjChars(MenuManager::GetInstance()->GetMainObj(), &mObjChars, &file);
    }
    {
        MenuPalette file;
        file.Load("sis1505_icon.NCLR");
        LoadObjPalette(MenuManager::GetInstance()->GetMainObjPalette(), &mObjPalette, &file);
        mPalette.Load("sis1505_anim.NCLR");
        mPaletteAddress = (u16 *) HW_OBJ_PLTT;
        mPaletteAddress += (mObjPalette.mFirstPalette + 1) * 16;
        mUnk_64D0 = 8;
    }
    mCells.Load("sis1505_icon.NCER");
    mAnimations.Load("sis1505_icon.NANR");
    for (s32 i = 0; i < 3; ++i) {
        mLeft[i].Init(mCells.mData, mAnimations.mData, NULL);
        mLeft[i].SetSequence(25, true);
        mRight[i].Init(mCells.mData, mAnimations.mData, NULL);
        mRight[i].SetSequence(23, true);
    }
    cFile::ChangeDir(data_020ddb30->Get2DPath("/down_menu/bg"));
    cBuffer buffer(0);
    {
        buffer.Load("sis1506_menu_bg_ncl.bin");
        cNcl file(buffer.mData);
        CopyMainBgPalette(mBgPalette, file);
    }
    {
        buffer.Load("sis1506_menu_bg_ncg.bin");
        cNcg file(buffer.mData);
        CopyMainBgChars(mBgChars, file, 9);
    }
    {
        buffer.Load("sis1506_menu_bg2_ncg.bin");
        cNcg file(buffer.mData);
        CopyMainBgChars(mBg2Chars, file, 4);
    }
    {
        buffer.Load("sis1529_opse_bg0_nsc.bin");
        cNsc file(buffer.mData);
        CopyBgScreen(file, mBg0, mBgChars, mBgPalette, 0, false);
    }
    {
        buffer.Load("sis1506_menu_bg2_nsc.bin");
        cNsc file(buffer.mData);
        CopyBgScreen(file, mBg2, mBg2Chars, mBgPalette, 2, false);
    }
    {
        buffer.Load("sis1529_opse_bg1_nsc.bin");
        cNsc file(buffer.mData);
        CopyBgScreen(file, mBg3, mBgChars, mBgPalette, 3, false);
    }
    this->LoadPalette(&mTextPalette, data_020ddb30->GetLocalizedPath("font.NCLR", 0));
    if (!mMessageBuffer.mData) {
        mMessageBuffer.LoadFile(data_020ddb30->GetLocalizedPath("msg_option.msg", 0));
        mMessage.SetData(mMessageBuffer.mData);
        mMessage.SetMessage(0);
        mUnk_58 = 0;
        this->ResetText();
        mMessage.mLineSpacing = 4;
    }
    InitTextMap(mBg1, mTextChars, mTextPalette, 1);
}

void cMainOption::Init() {
    if (mState != 0) {
        return;
    }
    this->InitGraphics();
    this->AllocateScreens();
    this->LoadGraphics();
    mState = 6;
}

s32 cMainOption::Update(fx32 step) {
    switch (mState) {
        case 0:
            this->Init();
            break;
        case 1:
        case 2:
        case 3:
        case 4:
        case 6:
            break;
        case 7:
            mState = 8;
            break;
        case 8:
            return 60;
        case 5:
            for (s32 i = 0; i < 3; ++i) {
                mLeft[i].Tick(FX32_ONE);
                mRight[i].Tick(FX32_ONE);
            }
            break;
    }
    return 31;
}

s32 cMainOption::Draw() {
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
    }
    return 0;
}

void cMainOption::LoadPalette(cNtrPltRamBlk *block, const char *path) {
    LoadMainPalette(block, path);
}

void cMainOption::DrawText() {
    MenuManager::GetInstance()->SetMenuMessage(92);
    this->DrawMessage(mText, 32, 1, &MenuManager::GetInstance()->mMenuMessage, false, 10, 2, 0, 0);
    MenuManager::GetInstance()->SetMenuMessage(279);
    this->DrawMessage(mText, 32, 0, &MenuManager::GetInstance()->mMenuMessage, false, 10, 178, 0, 0);
    for (s32 i = 0; i < 3; ++i) {
        mMessage.SetMessage(i);
        this->DrawMessage(mText, 32, 1, &mMessage, false, 24, 38 + i * 32, 0, 0);
    }
    s32 offset;
    s32 option;
    option = (data_020ddb30->mOptions & 8) ? 1 : 0;
    offset = 0;
    if (data_020ddb30->mLanguage == 1) {
        if (option == 1) {
            offset = 6;
        } else {
            offset = 16;
        }
    }
    mMessage.SetMessage(3 + option);
    this->DrawMessage(mText, 32, 0, &mMessage, false, option ? offset + 170 : offset + 154, 38, 0, 0);

    offset = 0;
    if (data_020ddb30->mLanguage == 1) {
        offset -= 2;
    }
    mMessage.SetMessage(5 + data_020ddb30->GetTextSpeed());
    this->DrawMessage(mText, 32, 0, &mMessage, false, offset + 172, 70, 0, 0);

    option = data_020ddb30->IsOptionEnabled(16);
    mMessage.SetMessage(8 + option);
    this->DrawMessage(mText, 32, 0, &mMessage, false, 176, 102, 0, 0);
}

void cMainOption::DrawButtons() {
    s32 sequence = MenuManager::GetInstance()->GetButtonState(0);
    DrawMainCell(&mCells, &mAnimations, 224, 176, mObjChars, mObjPalette, 0, (u8) sequence, 0);
    for (s32 i = 0; i < 3; ++i) {
        s32 left  = i + 1;
        s32 right = i + 4;
        if (MenuManager::GetInstance()->GetButtonState(left)) {
            DrawMainCell(&mCells, &mAnimations, 136, 35 + i * 32, mObjChars, mObjPalette, 0, 26, 0);
        } else {
            DrawMainAnimation(mLeft[i], 136, 35 + i * 32, mObjChars, mObjPalette, 0);
        }
        if (MenuManager::GetInstance()->GetButtonState(right)) {
            DrawMainCell(&mCells, &mAnimations, 216, 35 + i * 32, mObjChars, mObjPalette, 0, 24, 0);
        } else {
            DrawMainAnimation(mRight[i], 216, 35 + i * 32, mObjChars, mObjPalette, 0);
        }
    }
}

void cMainOption::ClearText() {
    MI_CpuClearFast(mText, sizeof(mText));
}

void cMainOption::VBlank(s32 arg) {
    if (mState == 5 || mState == 6) {
        MI_CpuCopyFast(MenuManager::GetInstance()->GetMainOam()->mObjects, (void *) HW_OAM, HW_OAM_SIZE);
        MI_CpuCopyFast(mText, mTextChars.GetAddress(), sizeof(mText));
        MenuManager::GetInstance()->GetMainOam()->Clear();
    }
}

void cMainOption::FreeGraphics() {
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
    MenuManager::GetInstance()->GetMainBg()->FreeChars(&mBg2Chars);
    MenuManager::GetInstance()->GetMainBgPalette()->FreePalette(&mTextPalette);
    MenuManager::GetInstance()->GetMainBgPalette()->FreePalette(&mBgPalette);
    MenuManager::GetInstance()->GetMainBg()->FreeScreen(&mBg0);
    MenuManager::GetInstance()->GetMainBg()->FreeScreen(&mBg1);
    MenuManager::GetInstance()->GetMainBg()->FreeScreen(&mBg2);
    MenuManager::GetInstance()->GetMainBg()->FreeScreen(&mBg3);
    mPalette.Free();
    GX_SetVisiblePlane(GX_PLANEMASK_NONE);
}

void cMainOption::Release() {
    if (this != NULL) {
        this->FreeGraphics();
    }
}

void cMainOption::ResetButtons() {
    if (MenuManager::GetInstance()->mUnk_1013) {
        MenuManager::GetInstance()->mPressedButton = 0xFF;
        MenuManager::GetInstance()->SetButtonState(0, 1, 0);
        MenuManager::GetInstance()->SetButtonState(1, 1, 0);
        MenuManager::GetInstance()->SetButtonState(2, 1, 0);
        MenuManager::GetInstance()->SetButtonState(3, 1, 0);
        MenuManager::GetInstance()->SetButtonState(4, 1, 0);
        MenuManager::GetInstance()->SetButtonState(5, 1, 0);
        MenuManager::GetInstance()->SetButtonState(6, 1, 0);
        MenuManager::GetInstance()->SetButtonState(7, 1, 0);
    }
}

u8 cMainOption::HandleTouch(MenuTouch *touch, u8 result) {
    if (this->HitButton(touch, 0)) {
        if ((touch->flags & 1) && !(touch->flags & 2)) {
            MenuManager::GetInstance()->SetButtonState(0, 1, 1);
            MenuManager::GetInstance()->mPressedButton = 0;
            result                                     = 1;
        }
        if ((touch->flags & 4) && MenuManager::GetInstance()->mPressedButton == 0) {
            MenuManager::GetInstance()->SetButtonState(0, 1, 0);
            MenuManager::GetInstance()->mUnk_E9C                   = 8;
            MenuManager::GetInstance()->GetMainMenu()->mNextMenuId = 11;
            MenuManager::GetInstance()->GetMainMenu()->Close();
            MenuManager::GetInstance()->GetSubMenu()->mNextMenuId = 1;
            MenuManager::GetInstance()->GetSubMenu()->Close();
            data_020ddbd8->PlaySound(1);
        }
    }
    for (s32 i = 0; i < 6; ++i) {
        s32 index = i + 1;
        if (this->HitButton(touch, index)) {
            if ((touch->flags & 1) && !(touch->flags & 2)) {
                MenuManager::GetInstance()->SetButtonState(index, 1, 1);
                MenuManager::GetInstance()->mPressedButton = index;
                result                                     = 1;
            }
            if ((touch->flags & 4) && MenuManager::GetInstance()->mPressedButton == index) {
                MenuManager::GetInstance()->SetButtonState(index, 1, 0);
                switch (i % 3) {
                    case 0:
                        data_020ddb30->mOptions ^= 8;
                        data_020ddb30->SetOption(1, data_020ddb30->IsOptionEnabled(8));
                        break;
                    case 1:
                        if (i / 3 == 0) {
                            data_020ddb30->mTextSpeed = (data_020ddb30->mTextSpeed + 2) % 3;
                        } else {
                            data_020ddb30->mTextSpeed = (data_020ddb30->mTextSpeed + 4) % 3;
                        }
                        break;
                    case 2:
                        data_020ddb30->mOptions ^= 16;
                        break;
                }
                data_020ddbd8->PlaySound(0);
            }
        }
    }
    return result;
}

bool cMainOption::HitButton(MenuTouch *touch, u8 index) {
    return HitMenuButton(sButtons, touch, index);
}

bool cMainOption::CancelButton(MenuTouch *touch, u8 index) {
    return CancelMenuButton(*this, sButtons, touch, index);
}
