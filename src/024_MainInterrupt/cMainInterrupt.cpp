#include "Character/cCharacter.hpp"
#include "Graphics/cG2DCellAnim.hpp"
#include "Menu/MenuFace.hpp"
#include "Menu/MenuGraphics.hpp"
#include "Menu/MenuInput.hpp"
#include "Menu/MenuSizes.hpp"
#include "Sound/SoundManager.hpp"
#include "System/SaveManager.hpp"
#include "System/cFile.hpp"
#include "System/cTaskManager.hpp"

#include <stdio.h>

extern "C" void HaltSystem();

static const PaletteTiming sPaletteTiming = {{11, 9, 9, 9, 35, 9, 9, 9}};

static const MenuRect sButtons[] = {{64, 148, 112, 172}, {144, 148, 192, 172}};

class cMainInterrupt : public cFieldMenuMode {
public:
    /* 0020 */ u8 mUnk_20;
    /* 0022 */ u16 mPreviousCharacter;
    /* 0024 */ u8 mPaletteFrame;
    /* 0026 */ u16 mFrameTimer;
    /* 0028 */ cMessage mMessage;
    /* 0050 */ cBuffer mMessageBuffer;
    /* 005C */ cNtrPltRamBlk mTextPalette;
    /* 007C */ cNtrBgChrVrmBlk mTextChars;
    /* 00A0 */ u8 mText[32 * 24 * 32];
    /* 60A0 */ cNtrObjChrVrmBlk mObjChars;
    /* 60C4 */ cNtrPltRamBlk mObjPalette;
    /* 60E4 */ MenuCells mCells;
    /* 60FC */ MenuAnimations mAnimations;
    /* 6114 */ cG2DCellAnim mIcon;
    /* 6180 */ cNtrBgScrVrmBlk mBg1;
    /* 61AC */ cNtrBgScrVrmBlk mBg2;
    /* 61D8 */ cNtrBgScrVrmBlk mBg3;
    /* 6204 */ cNtrBgChrVrmBlk mBgChars;
    /* 6228 */ cNtrBgChrVrmBlk mBg2Chars;
    /* 624C */ cNtrPltRamBlk mBgPalette;
    /* 626C */ cG2DCellAnim mUnk_626C[3];
    /* 63B0 */ cG2DCellAnim mUnk_63B0[3];
    /* 64F4 */ MenuFace mFaces[3];
    /* 6620 */ cNtrObjChrVrmBlk mFaceChars[3];
    /* 668C */ cNtrPltRamBlk mFacePalettes[3];
    /* 66EC */ s32 mStep;
    /* 66F0 */ s32 mMessageId;
    /* 66F4 */ MenuPalette mPalette;
    /* 670C */ u16 *mPaletteAddress;
    /* 6710 */ u8 mCurrentPalette;
    /* 6714 */

    cMainInterrupt();
    virtual ~cMainInterrupt();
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
    void LoadFaces();
    void FreeFaces();
    void SetPaletteFrame(u8 frame);
};
CHECK_MENU_SIZE(cMainInterrupt);

cMainInterrupt::cMainInterrupt() :
    mMessage(64 * gGameData->GetTextCapacityMultiplier()),
    mMessageBuffer(0) {
    mMenuId                                     = 32;
    mNextMenuId                                 = 32;
    mState                                      = 0;
    mUnk_20                                     = 0xFF;
    MenuManager::GetInstance()->mShowCharacters = false;
    mPreviousCharacter                          = MenuManager::GetInstance()->GetCharacterSlot();
    MenuManager::GetInstance()->SetCharacterSlot(0);
}

cMainInterrupt::~cMainInterrupt() {
    MenuManager::GetInstance()->SetCharacterSlot(mPreviousCharacter);
    this->Release();
}

void cMainInterrupt::InitGraphics() {
    GX_SetGraphicsMode(GX_DISPMODE_GRAPHICS, GX_BGMODE_0, GX_BG0_AS_2D);
    MenuManager::GetInstance()->GetMainBg()->Init(GX_VRAM_BG_128_D, GX_BGMODE_0, false);
    GX_SetVisibleWnd(GX_WNDMASK_NONE);
    GX_SetVisiblePlane(GX_PLANEMASK_BG1 | GX_PLANEMASK_BG2 | GX_PLANEMASK_BG3 | GX_PLANEMASK_OBJ);
    GX_SetOBJVRamModeChar(GX_OBJVRAMMODE_CHAR_1D_32K);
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

void cMainInterrupt::AllocateScreens() {
    MenuManager::GetInstance()->GetMainBg()->AllocateScreen(&mBg1, 1, 0, 24, 0, 0, 0, 1);
    MenuManager::GetInstance()->GetMainBg()->AllocateScreen(&mBg2, 2, 0, 24, 0, 0, 5, 2);
    MenuManager::GetInstance()->GetMainBg()->AllocateScreen(&mBg3, 3, 0, 24, 0, 0, 4, 3);
    MI_CpuClearFast(mText, sizeof(mText));
    mStep   = 0;
    mRedraw = true;
}

void cMainInterrupt::LoadGraphics() {
    MI_CpuClear8((void *) HW_BG_PLTT, HW_BG_PLTT_SIZE);
    MenuManager::GetInstance()->GetMainBg()->AllocateTiles(&mTextChars, 2, 32 * 24);
    cFile::ChangeDir(gGameData->Get2DPath("/down_menu/cell"));
    {
        MenuCharacters file;
        file.Load("sis151d_short_ic.NCGR");
        LoadObjChars(MenuManager::GetInstance()->GetMainObj(), &mObjChars, &file);
    }
    {
        MenuPalette file;
        file.Load("sis151d_short_ic.NCLR");
        LoadObjPalette(MenuManager::GetInstance()->GetMainObjPalette(), &mObjPalette, &file);
        mPalette.Load("sis1505_anim.NCLR");
        mPaletteAddress = (u16 *) HW_OBJ_PLTT;
        mPaletteAddress += (mObjPalette.mFirstPalette + 1) * 16;
        mCurrentPalette = 8;
    }
    mCells.Load("sis151d_short_ic.NCER");
    mAnimations.Load("sis151d_short_ic.NANR");
    mIcon.Init(mCells.mData, mAnimations.mData, NULL);
    mIcon.SetSequence(9, true);
    for (s32 i = 0; i < 3; ++i) {
        MenuManager::GetInstance()->GetMainObj()->AllocateTiles(&mFaceChars[i], 16, 0);
        MenuManager::GetInstance()->GetMainObjPalette()->AllocatePalettes(&mFacePalettes[i], 1);
    }
    this->LoadFaces();
    cFile::ChangeDir(gGameData->Get2DPath("/down_menu/bg"));
    cBuffer buffer(0);
    {
        buffer.Load("sis1506_menu_bg_ncl.bin");
        cNcl file(buffer.mData);
        CopyMainBgPalette(mBgPalette, file);
    }
    {
        buffer.Load("sis1506_menu_bg_ncg.bin");
        cNcg file(buffer.mData);
        CopyMainBgChars(mBgChars, file, 8);
    }
    {
        buffer.Load("sis1506_menu_bg2_ncg.bin");
        cNcg file(buffer.mData);
        CopyMainBgChars(mBg2Chars, file, 4);
    }
    {
        buffer.Load("sis1506_menu_bg2_nsc.bin");
        cNsc file(buffer.mData);
        CopyBgScreen(file, mBg2, mBg2Chars, mBgPalette, 2, false);
    }
    {
        buffer.Load("sis152b_saka_bg1_nsc.bin");
        cNsc file(buffer.mData);
        CopyBgScreen(file, mBg3, mBgChars, mBgPalette, 3, false);
    }
    this->LoadPalette(&mTextPalette, gGameData->GetLocalizedPath("font.NCLR", 0));
    if (!mMessageBuffer.mData) {
        mMessageBuffer.LoadFile(gGameData->GetLocalizedPath("msg_interrupt.msg", 0));
        mMessage.SetData(mMessageBuffer.mData);
        mMessage.SetMessage(0);
        this->ResetText();
        mMessage.mLineSpacing = 4;
    }
    InitTextMap(mBg1, mTextChars, mTextPalette, 1);
    mMessageId = -1;
}

void cMainInterrupt::Init() {
    if (mState != 0) {
        return;
    }
    gCharacterManager->SaveUnit(0);
    gCharacterManager->SaveUnit(1);
    gCharacterManager->SaveUnit(2);
    this->InitGraphics();
    this->AllocateScreens();
    this->LoadGraphics();
    MenuManager::GetInstance()->CalculateStats(1);
    mState = 6;
}

s32 cMainInterrupt::Update(fx32 step) {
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
            mIcon.Tick(FX32_ONE);
            break;
    }
    return 32;
}

s32 cMainInterrupt::Draw() {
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

void cMainInterrupt::LoadPalette(cNtrPltRamBlk *block, const char *path) {
    LoadMainPalette(block, path);
}

void cMainInterrupt::DrawText() {
    MenuManager::GetInstance()->SetMenuMessage(93);
    this->DrawMessage(mText, 32, 1, &MenuManager::GetInstance()->mMenuMessage, false, 10, 2, 0, 0);
    cCharacter *leader = gCharacterManager->GetCharacter(0);
    mMessage.Format(leader->mName);
    this->DrawMessage(mText, 32, 1, &mMessage, false, 144, 44, 0, 0);
    mMessage.SetMessage(leader->mJob + 6);
    this->DrawMessage(mText, 32, 1, &mMessage, false, 144, 59, 0, 0);
    s32 base    = leader->mStats.GetBaseLevel();
    s32 job     = leader->mStats.GetJobLevel();
    s32 time    = cTaskManager::GetInstance()->mFrameCount / 3600;
    s32 hours   = time / 60;
    s32 minutes = time % 60;
    if (hours > 999) {
        hours   = 999;
        minutes = 59;
    }
    mMessage.Format("TIME %3d:%02d", hours, minutes);
    this->DrawMessage(mText, 32, 1, &mMessage, false, 32, 79, 1, 0);
    mMessage.Format("LV %2d/%2d", base, job);
    this->DrawMessage(mText, 32, 1, &mMessage, false, 147, 79, 1, 0);
    if (mMessageId != -1) {
        mMessage.SetMessage(mMessageId);
        this->DrawMessage(mText, 32, 1, &mMessage, false, 32, 108, 0, 0);
    }
    if (mStep >= 0 && mStep < 16) {
        s32 offset = 0;
        if (gGameData->mLanguage == 1) {
            offset = 2;
        }
        s32 y = MenuManager::GetInstance()->GetButtonState(0) ? 155 : 154;
        MenuManager::GetInstance()->SetMenuMessage(134);
        this->DrawMessage(mText, 32, 0, &MenuManager::GetInstance()->mMenuMessage, false, 76 + offset, y, 0, 0);

        offset = 0;
        if (gGameData->mLanguage == 1) {
            offset = 12;
        }
        y = MenuManager::GetInstance()->GetButtonState(1) ? 155 : 154;
        MenuManager::GetInstance()->SetMenuMessage(135);
        this->DrawMessage(mText, 32, 0, &MenuManager::GetInstance()->mMenuMessage, false, 150 + offset, y, 0, 0);
    }
}

void cMainInterrupt::DrawButtons() {
    if (mStep >= 0 && mStep < 16) {
        s32 y       = MenuManager::GetInstance()->GetButtonState(0) ? 149 : 148;
        u8 sequence = MenuManager::GetInstance()->GetButtonState(0) ? 8 : 7;
        DrawMainCell(&mCells, &mAnimations, 64, y, mObjChars, mObjPalette, 1, sequence, 0);
        y        = MenuManager::GetInstance()->GetButtonState(1) ? 149 : 148;
        sequence = MenuManager::GetInstance()->GetButtonState(1) ? 8 : 7;
        DrawMainCell(&mCells, &mAnimations, 144, y, mObjChars, mObjPalette, 1, sequence, 0);
    }
    for (s32 i = 0; i < 3; ++i) {
        if (mFaces[i].mLoaded) {
            DrawMainCell(&mFaces[i].mCells, &mFaces[i].mAnimations, 28 + i * 32, 44, mFaceChars[i], mFacePalettes[i], 1, 0, 0);
        }
    }
    if ((mStep >= 16 && mStep <= 32) || (mStep >= 32 && mStep <= 48)) {
        DrawMainAnimation(mIcon, 228, 160, mObjChars, mObjPalette, 1);
    }

    PaletteTiming timing = sPaletteTiming;
    if (++mFrameTimer >= timing.frames[mPaletteFrame]) {
        mFrameTimer = 0;
        if (++mPaletteFrame >= 8) {
            mPaletteFrame = 0;
        }
    }
    this->SetPaletteFrame(mPaletteFrame);
}

void cMainInterrupt::ClearText() {
    MI_CpuClearFast(mText, sizeof(mText));
}

void cMainInterrupt::VBlank(s32 arg) {
    if (mState == 5 || mState == 6) {
        MI_CpuCopyFast(MenuManager::GetInstance()->GetMainOam()->mObjects, (void *) HW_OAM, HW_OAM_SIZE);
        MI_CpuCopyFast(mText, mTextChars.GetAddress(), sizeof(mText));
        MenuManager::GetInstance()->GetMainOam()->Clear();
    }
}

void cMainInterrupt::FreeGraphics() {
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
    this->FreeFaces();
    MenuManager::GetInstance()->GetMainBg()->FreeChars(&mTextChars);
    MenuManager::GetInstance()->GetMainBg()->FreeChars(&mBgChars);
    MenuManager::GetInstance()->GetMainBg()->FreeChars(&mBg2Chars);
    MenuManager::GetInstance()->GetMainBgPalette()->FreePalette(&mTextPalette);
    MenuManager::GetInstance()->GetMainBgPalette()->FreePalette(&mBgPalette);
    MenuManager::GetInstance()->GetMainBg()->FreeScreen(&mBg1);
    MenuManager::GetInstance()->GetMainBg()->FreeScreen(&mBg2);
    MenuManager::GetInstance()->GetMainBg()->FreeScreen(&mBg3);
    mPalette.Free();
    GX_SetVisiblePlane(GX_PLANEMASK_NONE);
}

void cMainInterrupt::Release() {
    if (this != NULL) {
        this->FreeGraphics();
    }
}

void cMainInterrupt::ResetButtons() {
    if (MenuManager::GetInstance()->mButtonsEnabled) {
        MenuManager::GetInstance()->mPressedButton = 0xFF;
        MenuManager::GetInstance()->SetButtonState(0, 1, 0);
        MenuManager::GetInstance()->SetButtonState(1, 1, 0);
        MenuManager::GetInstance()->SetButtonState(2, 1, 0);
    }
}

u8 cMainInterrupt::HandleTouch(MenuTouch *touch, u8 result) {
    switch (mStep) {
        case 0:
            mMessageId = 0;
            ++mStep;
            break;
        case 1:
            if (this->HitButton(touch, 0)) {
                if ((touch->flags & 1) && !(touch->flags & 2)) {
                    MenuManager::GetInstance()->SetButtonState(0, 1, 1);
                    MenuManager::GetInstance()->mPressedButton = 0;
                    result                                     = 1;
                }
                if ((touch->flags & 4) && MenuManager::GetInstance()->mPressedButton == 0) {
                    mStep = 16;
                    gSoundManager->PlaySound(0);
                }
            }
            if (this->HitButton(touch, 1)) {
                if ((touch->flags & 1) && !(touch->flags & 2)) {
                    MenuManager::GetInstance()->SetButtonState(1, 1, 1);
                    MenuManager::GetInstance()->mPressedButton = 1;
                    result                                     = 1;
                }
                if ((touch->flags & 4) && MenuManager::GetInstance()->mPressedButton == 1) {
                    MenuManager::GetInstance()->SetButtonState(1, 1, 0);
                    MenuManager::GetInstance()->mTransition                = 8;
                    MenuManager::GetInstance()->GetMainMenu()->mNextMenuId = 11;
                    MenuManager::GetInstance()->GetMainMenu()->Close();
                    MenuManager::GetInstance()->GetSubMenu()->mNextMenuId = 1;
                    MenuManager::GetInstance()->GetSubMenu()->Close();
                    gSoundManager->PlaySound(1);
                }
            }
            break;
        case 16:
            gGameData->SavePartyPositions();
            SaveManager::GetInstance()->Start(6);
            mMessageId = 1;
            ++mStep;
            break;
        case 17:
            SaveManager::GetInstance()->Update();
            if (SaveManager::GetInstance()->mOperation == 0) {
                switch (SaveManager::GetInstance()->mResult) {
                    case 0:
                        mStep = 32;
                        break;
                    case 1:
                    case 7:
                        mMessageId = 5;
                        mStep      = 48;
                        break;
                    case 5:
                        mMessageId = 3;
                        mStep      = 48;
                        break;
                    case 6:
                        mMessageId = 4;
                        mStep      = 0xFFF;
                        break;
                }
            }
            break;
        case 32:
            gSoundManager->PlaySound(33);
            mMessageId = 2;
            ++mStep;
            break;
        case 33:
            if (touch->flags & 4) {
                gSoundManager->PlaySound(0);
                GX_DispOff();
                GXS_DispOff();
                OS_WaitVBlankIntr();
                OS_WaitVBlankIntr();
                OS_ResetSystem(OS_GetResetParameter() + 1);
            }
            break;
        case 48:
            if (touch->flags & 4) {
                mStep = 0;
            }
            break;
        case 0xFFF:
            HaltSystem();
            break;
    }
    return result;
}

bool cMainInterrupt::HitButton(MenuTouch *touch, u8 index) {
    return HitMenuButton(sButtons, touch, index);
}

bool cMainInterrupt::CancelButton(MenuTouch *touch, u8 index) {
    return CancelMenuButton(*this, sButtons, touch, index);
}

void cMainInterrupt::LoadFaces() {
    cFile::ChangeDir(gGameData->Get2DPath("/up_menu/face"));
    this->FreeFaces();
    for (s32 i = 0; i < 3; ++i) {
        cCharacter *character = gCharacterManager->GetCharacter(i);
        if (!character) {
            mFaces[i].mLoaded = false;
            continue;
        }
        char path[512]                 = {};
        CharacterAppearance appearance = character->mAppearance;
        u8 gender                      = appearance.mHead / 23;
        u8 face                        = appearance.mHead % 23;
        u8 color                       = appearance.mPalette % 8 + gender * 8;
        u16 id                         = 0x1600 + gender * 0x80 + face;
        sprintf(path, "sis%4x_%d_%c.NCGR", id, face + 1, gender == 0 ? 'm' : 'f');
        mFaces[i].mChars.Load(path);
        sprintf(path, "%s", gFacePalettes[color]);
        mFaces[i].mPalette.Load(path);
        sprintf(path, "sis%4x_%d_%c.NCER", id, face + 1, gender == 0 ? 'm' : 'f');
        mFaces[i].mCells.Load(path);
        sprintf(path, "sis%4x_%d_%c.NANR", id, face + 1, gender == 0 ? 'm' : 'f');
        mFaces[i].mAnimations.Load(path);
        mFaces[i].mLoaded = true;
    }
    for (s32 i = 0; i < 3; ++i) {
        if (mFaces[i].mLoaded) {
            LoadObjChars(MenuManager::GetInstance()->GetMainObj(), &mFaceChars[i], &mFaces[i].mChars);
            LoadObjPalette(MenuManager::GetInstance()->GetMainObjPalette(), &mFacePalettes[i], &mFaces[i].mPalette);
        }
    }
}

void cMainInterrupt::FreeFaces() {
    for (s32 i = 0; i < 3; ++i) {
        if (mFaceChars[i].IsAllocated()) {
            MenuManager::GetInstance()->GetMainObj()->FreeChars(&mFaceChars[i]);
            MenuManager::GetInstance()->GetMainObjPalette()->FreePalette(&mFacePalettes[i]);
        }
    }
    for (s32 i = 0; i < 3; ++i) {
        if (mFaces[i].mLoaded) {
            mFaces[i].mChars.Free();
            mFaces[i].mPalette.Free();
            mFaces[i].mCells.Free();
            mFaces[i].mAnimations.Free();
            mFaces[i].mLoaded = false;
        }
    }
}

void cMainInterrupt::SetPaletteFrame(u8 frame) {
    if (mCurrentPalette != frame) {
        mCurrentPalette = frame;
        MI_CpuCopy8((u8 *) mPalette.mData->pRawData + mCurrentPalette * 32, mPaletteAddress, 18);
    }
}
