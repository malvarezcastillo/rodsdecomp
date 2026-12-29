#include "053_FieldMenu/cFieldMenu.hpp"
#include "Graphics/cG2DCellAnim.hpp"
#include "Item/Inventory.hpp"
#include "Menu/MenuFace.hpp"
#include "Menu/MenuGraphics.hpp"
#include "Menu/MenuInput.hpp"
#include "Script/CFlag.hpp"
#include "Sound/SoundManager.hpp"
#include "System/Memory.hpp"
#include "System/SaveData.hpp"
#include "System/SaveManager.hpp"
#include "System/cFile.hpp"
#include "System/cTaskID.hpp"
#include "System/cTaskManager.hpp"
#include <string.h>

#include <stdio.h>

extern "C" void func_0207b974();

extern "C" void func_0207be48();

static const MenuRect sButtons[] = {{64, 148, 112, 172}, {144, 148, 192, 172}};

class cMainRestart : public cFieldMenuMode {
    // Each overlay supplies its own constructors and destructors for these portraits.
    struct Face : MenuFace {};

public:
    /* 0020 */ u8 mUnk_20;
    /* 0024 */ cMessage mMessage;
    /* 004C */ cBuffer mMessageBuffer;
    /* 0058 */ cNtrPltRamBlk mTextPalette;
    /* 0078 */ cNtrBgChrVrmBlk mTextChars;
    /* 009C */ u8 mText[32 * 24 * 32];
    /* 609C */ cNtrObjChrVrmBlk mObjChars;
    /* 60C0 */ cNtrPltRamBlk mObjPalette;
    /* 60E0 */ MenuCells mCells;
    /* 60F8 */ MenuAnimations mAnimations;
    /* 6110 */ cG2DCellAnim mIcon;
    /* 617C */ cNtrBgScrVrmBlk mBg1;
    /* 61A8 */ cNtrBgScrVrmBlk mBg2;
    /* 61D4 */ cNtrBgScrVrmBlk mBg3;
    /* 6200 */ cNtrBgChrVrmBlk mBgChars;
    /* 6224 */ cNtrBgChrVrmBlk mBg2Chars;
    /* 6248 */ cNtrPltRamBlk mBgPalette;
    /* 6268 */ cG2DCellAnim mUnk_6268[3];
    /* 63AC */ cG2DCellAnim mUnk_63AC[3];
    /* 64F0 */ Face mFaces[3];
    /* 661C */ cNtrObjChrVrmBlk mFaceChars[3];
    /* 6688 */ cNtrPltRamBlk mFacePalettes[3];
    /* 66E8 */ s32 mStep;
    /* 66EC */ s32 mMessageId;
    /* 66F0 */ SaveData *mSaveData;
    /* 66F4 */ SaveManager::Result mSaveResult;
    /* 66F8 */ u32 mFrameCount;
    /* 66FC */ MenuPalette mPalette;
    /* 6714 */ u16 *mPaletteAddress;
    /* 6718 */ u8 mCurrentPalette;
    /* 671C */

    cMainRestart();
    virtual ~cMainRestart();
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
    void LoadPalette(cNtrPltRamBlk *block, const char *path);
    void DrawText();
    void DrawButtons();
    void ClearText();
    void LoadFaces();
    void FreeFaces();
    void CancelRestart() {
        data_020ddb30->mFlags->Set(4000);
        MenuManager::GetInstance()->mUnk_E9C                   = 8;
        MenuManager::GetInstance()->GetSubMenu()->mNextMenuId  = 6;
        MenuManager::GetInstance()->GetSubMenu()->mState       = 7;
        MenuManager::GetInstance()->GetMainMenu()->mNextMenuId = 12;
        MenuManager::GetInstance()->GetMainMenu()->mState      = 7;
        data_020ddbbc->SetMode(0);
        data_020ddb30->mMode = 0;
    }
};

cMainRestart::cMainRestart() :
    mMessage(128),
    mMessageBuffer(0) {
    mMenuId                                     = 33;
    mNextMenuId                                 = 33;
    mState                                      = 0;
    mUnk_20                                     = 0xFF;
    MenuManager::GetInstance()->mShowCharacters = false;
    mFrameCount                                 = 0;
}

cMainRestart::~cMainRestart() {
    this->vfunc_1C();
}

void cMainRestart::InitGraphics() {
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

void cMainRestart::vfunc_0C() {
    MenuManager::GetInstance()->GetMainBg()->AllocateScreen(&mBg1, 1, 0, 24, 0, 0, 0, 1);
    MenuManager::GetInstance()->GetMainBg()->AllocateScreen(&mBg2, 2, 0, 24, 0, 0, 5, 2);
    MenuManager::GetInstance()->GetMainBg()->AllocateScreen(&mBg3, 3, 0, 24, 0, 0, 4, 3);
    MI_CpuClearFast(mText, sizeof(mText));
    mStep   = 0;
    mRedraw = true;
}

void cMainRestart::vfunc_10() {
    MI_CpuClear8((void *) HW_BG_PLTT, HW_BG_PLTT_SIZE);
    MenuManager::GetInstance()->GetMainBg()->AllocateTiles(&mTextChars, 2, 32 * 24);
    cFile::ChangeDir(data_020ddb30->Get2DPath("/down_menu/cell"));
    {
        MenuCharacters file;
        file.Load("sis151d_short_ic.NCGR");
        LoadObjChars(MenuManager::GetInstance()->GetMainObj(), &mObjChars, &file);
    }
    {
        MenuPalette file;
        file.Load("sis151d_short_ic.NCLR");
        LoadObjPalette(MenuManager::GetInstance()->GetMainObjPalette(), &mObjPalette, &file);
        mPalette.Load("sis151d_short_ic.NCLR");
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
    this->LoadPalette(&mTextPalette, data_020ddb30->GetLocalizedPath("font.NCLR", 0));
    if (!mMessageBuffer.mData) {
        mMessageBuffer.func_02040528(data_020ddb30->GetLocalizedPath("msg_restart.msg", 0));
        mMessage.SetData(mMessageBuffer.mData);
        mMessage.SetMessage(0);
        this->ResetText();
        mMessage.mLineSpacing = 4;
    }
    InitTextMap(mBg1, mTextChars, mTextPalette, 1);
    mMessageId = -1;
}

void cMainRestart::vfunc_08() {
    if (mState != 0) {
        return;
    }
    mSaveData = new(0, NULL, 0) SaveData;
    memset(mSaveData, 0, sizeof(SaveData));
    data_020ddb30->mSaveData = mSaveData;
    SaveManager::GetInstance()->Start(7);
    while (SaveManager::GetInstance()->mOperation != SaveManager::IDLE) {
        cTaskManager::GetInstance()->GetThread();
        func_0207be48();
        SaveManager::GetInstance()->Update();
    }
    mSaveResult = SaveManager::GetInstance()->mResult;
    if (mSaveResult == SaveManager::SUCCESS) {
        cUnit *unit = data_020ddb30->GetUnit(0);
        UnitStats stats;
        MenuManager *menu = MenuManager::GetInstance();
        StatModifiers modifiers;
        menu->func_02062c38(mSaveData, &stats, &modifiers);
        memcpy((void *) unit, mSaveData->mUnits[0], sizeof(cUnit));
        unit->mStats  = stats;
        unit->mUnk_84 = modifiers;
        data_020ddb08->func_02054b28(0, 0, false);
        MenuManager::GetInstance()->func_020626d0(&stats, &modifiers);
        mFrameCount = mSaveData->mFrameCount;
    }
    data_020ddb30->CopyPartyIds();
    this->InitGraphics();
    this->vfunc_0C();
    this->vfunc_10();
    mState = 6;
}

s32 cMainRestart::vfunc_2C(fx32 step) {
    switch (mState) {
        case 0:
            this->vfunc_08();
            break;
        case 1:
        case 2:
        case 3:
        case 4:
            break;
        case 6:
            if (MenuManager::GetInstance()->GetSubMenu()->mMenuId == 1 && mSaveResult != SaveManager::SUCCESS) {
                MenuManager::GetInstance()->GetSubMenu()->mRedraw = true;
                cFieldMenu *menu = dynamic_cast<cFieldMenu *>(MenuManager::GetInstance()->GetSubMenu());
                if (menu) {
                    menu->mUnk_81C8 = false;
                }
            }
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
    return 33;
}

s32 cMainRestart::vfunc_30() {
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

void cMainRestart::LoadPalette(cNtrPltRamBlk *block, const char *path) {
    LoadMainPalette(block, path);
}

void cMainRestart::DrawText() {
    MenuManager::GetInstance()->SetMenuMessage(94);
    this->DrawMessage(mText, 32, 1, &MenuManager::GetInstance()->mMenuMessage, false, 10, 2, 0, 0);
    if (mSaveResult == SaveManager::SUCCESS) {
        cUnit *leader = data_020ddb30->GetUnit(0);
        mMessage.Format(leader->mName);
        this->DrawMessage(mText, 32, 1, &mMessage, false, 144, 44, 0, 0);
        mMessage.SetMessage(leader->mAppearance.mJob + 7);
        this->DrawMessage(mText, 32, 1, &mMessage, false, 144, 59, 0, 0);
        s32 time    = mFrameCount / 3600;
        s32 hours   = time / 60;
        s32 minutes = time % 60;
        if (hours > 999) {
            hours   = 999;
            minutes = 59;
        }
        mMessage.Format("TIME %3d:%02d", hours, minutes);
        this->DrawMessage(mText, 32, 1, &mMessage, false, 32, 79, 1, 0);
        mMessage.Format("LV %2d/%2d", leader->mStats.mBaseLevel, leader->mStats.mJobLevel);
        this->DrawMessage(mText, 32, 1, &mMessage, false, 147, 79, 1, 0);
    }
    if (mMessageId != -1) {
        mMessage.SetMessage(mMessageId);
        this->DrawMessage(mText, 32, 1, &mMessage, false, 32, 108, 0, 0);
    }
    if (mStep >= 1 && mStep < 32) {
        s32 offset = 0;
        if (data_020ddb30->mLanguage == 1) {
            offset = 2;
        }
        s32 y = MenuManager::GetInstance()->GetButtonState(0) ? 155 : 154;
        MenuManager::GetInstance()->SetMenuMessage(134);
        this->DrawMessage(mText, 32, 0, &MenuManager::GetInstance()->mMenuMessage, false, 76 + offset, y, 0, 0);

        offset = 0;
        if (data_020ddb30->mLanguage == 1) {
            offset = 12;
        }
        y = MenuManager::GetInstance()->GetButtonState(1) ? 155 : 154;
        MenuManager::GetInstance()->SetMenuMessage(135);
        this->DrawMessage(mText, 32, 0, &MenuManager::GetInstance()->mMenuMessage, false, 150 + offset, y, 0, 0);
    }
}

void cMainRestart::DrawButtons() {
    if (mStep >= 1 && mStep < 32) {
        s32 y       = MenuManager::GetInstance()->GetButtonState(0) ? 149 : 148;
        u8 sequence = MenuManager::GetInstance()->GetButtonState(0) ? 8 : 7;
        DrawMainCell(&mCells, &mAnimations, 64, y, mObjChars, mObjPalette, 1, sequence, 0);
        y        = MenuManager::GetInstance()->GetButtonState(1) ? 149 : 148;
        sequence = MenuManager::GetInstance()->GetButtonState(1) ? 8 : 7;
        DrawMainCell(&mCells, &mAnimations, 144, y, mObjChars, mObjPalette, 1, sequence, 0);
    }
    if (mSaveResult == SaveManager::SUCCESS) {
        for (s32 i = 0; i < 3; ++i) {
            if (mFaces[i].mLoaded) {
                DrawMainCell(&mFaces[i].mCells, &mFaces[i].mAnimations, 28 + i * 32, 44, mFaceChars[i], mFacePalettes[i], 1, 0,
                             0);
            }
        }
    }
    if (mStep >= 0xF0 && mStep <= 0xFF) {
        DrawMainAnimation(mIcon, 228, 160, mObjChars, mObjPalette, 1);
    }
}

void cMainRestart::ClearText() {
    MI_CpuClearFast(mText, sizeof(mText));
}

void cMainRestart::vfunc_20(s32 arg) {
    if (mState == 5 || mState == 6) {
        MI_CpuCopyFast(MenuManager::GetInstance()->GetMainOam()->mObjects, (void *) HW_OAM, HW_OAM_SIZE);
        MI_CpuCopyFast(mText, mTextChars.GetAddress(), sizeof(mText));
        MenuManager::GetInstance()->GetMainOam()->Clear();
    }
}

void cMainRestart::vfunc_18() {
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

void cMainRestart::vfunc_1C() {
    if (this != NULL) {
        this->vfunc_18();
        if (mSaveData) {
            // The original uses the array deallocator for this fixed-size save image.
            operator delete[](mSaveData);
            mSaveData = NULL;
        }
    }
}

void cMainRestart::vfunc_58() {
    if (MenuManager::GetInstance()->mUnk_1013) {
        MenuManager::GetInstance()->mPressedButton = 0xFF;
        MenuManager::GetInstance()->SetButtonState(0, 1, 0);
        MenuManager::GetInstance()->SetButtonState(1, 1, 0);
        MenuManager::GetInstance()->SetButtonState(2, 1, 0);
    }
}

u8 cMainRestart::vfunc_5C(MenuTouch *touch, u8 result) {
    switch (mStep) {
        case 0:
            if (mSaveResult == SaveManager::SUCCESS) {
                mMessageId = 0;
                ++mStep;
            } else if (mSaveResult == SaveManager::EMPTY) {
                mMessageId = 2;
                mStep      = 0xFF;
            } else if (mSaveResult == SaveManager::INVALID) {
                mMessageId = 3;
                mStep      = 0xFF;
            } else if (mSaveResult == SaveManager::TIMEOUT) {
                mMessageId = 4;
                mStep      = 0xFF;
            } else if (mSaveResult == SaveManager::NO_RESPONSE) {
                mMessageId = 5;
                mStep      = 0xFFF;
            } else {
                mMessageId = 6;
                mStep      = 0xFF;
            }
            break;
        case 1:
            if (this->vfunc_60(touch, 0)) {
                if ((touch->flags & 1) && !(touch->flags & 2)) {
                    MenuManager::GetInstance()->SetButtonState(0, 1, 1);
                    MenuManager::GetInstance()->mPressedButton = 0;
                    result                                     = 1;
                }
                if ((touch->flags & 4) && MenuManager::GetInstance()->mPressedButton == 0) {
                    mStep = 32;
                    data_020ddbd8->PlaySound(0);
                }
            }
            if (this->vfunc_60(touch, 1)) {
                if ((touch->flags & 1) && !(touch->flags & 2)) {
                    MenuManager::GetInstance()->SetButtonState(1, 1, 1);
                    MenuManager::GetInstance()->mPressedButton = 1;
                    result                                     = 1;
                }
                if ((touch->flags & 4) && MenuManager::GetInstance()->mPressedButton == 1) {
                    data_020ddbd8->PlaySound(1);
                    this->CancelRestart();
                    Inventory::GetInstance()->func_02094860(0, 0);
                }
            }
            break;
        case 16:
            MenuManager::GetInstance()->mPressedButton = 0xFF;
            mMessageId                                 = 1;
            ++mStep;
            break;
        case 17:
            if (this->vfunc_60(touch, 0)) {
                if ((touch->flags & 1) && !(touch->flags & 2)) {
                    MenuManager::GetInstance()->SetButtonState(0, 1, 1);
                    MenuManager::GetInstance()->mPressedButton = 0;
                    result                                     = 1;
                }
                if ((touch->flags & 4) && MenuManager::GetInstance()->mPressedButton == 0) {
                    mStep = 48;
                    data_020ddbd8->PlaySound(0);
                }
            }
            if (this->vfunc_60(touch, 1)) {
                if ((touch->flags & 1) && !(touch->flags & 2)) {
                    MenuManager::GetInstance()->SetButtonState(1, 1, 1);
                    MenuManager::GetInstance()->mPressedButton = 1;
                    result                                     = 1;
                }
                if ((touch->flags & 4) && MenuManager::GetInstance()->mPressedButton == 1) {
                    data_020ddbd8->PlaySound(1);
                    this->CancelRestart();
                }
            }
            break;
        case 32:
        case 48:
            data_020ddb30->SavePartyPositions();
            mMessageId = -1;
            SaveManager::GetInstance()->Start(13);
            ++mStep;
            break;
        case 33:
            SaveManager::GetInstance()->Update();
            if (SaveManager::GetInstance()->mOperation == SaveManager::IDLE) {
                switch (SaveManager::GetInstance()->mResult) {
                    case SaveManager::SUCCESS:
                        cTaskID::GetInstance()->mNext = 2;
                        data_020ddbd8->PlaySound(33);
                        data_020ddbd8->StopBgm(20);
                        data_020ddb08->RemovePartyMember(0);
                        data_020ddb30->LoadSaveData(mSaveData);
                        data_020ddb30->mUnk_3A = -1;
                        data_020ddb30->CopyPartyIds();
                        ReturnToFieldMenu();
                        mStep = 0x100;
                        break;
                    case SaveManager::FAILURE:
                    case SaveManager::ERROR:
                        mMessageId = 6;
                        mStep      = 0xF0;
                        break;
                    case SaveManager::TIMEOUT:
                        mMessageId = 4;
                        mStep      = 0xF0;
                        break;
                    case SaveManager::NO_RESPONSE:
                        mMessageId = 5;
                        mStep      = 0xFFF;
                        break;
                }
            }
            break;
        case 49:
            SaveManager::GetInstance()->Update();
            if (SaveManager::GetInstance()->mOperation == SaveManager::IDLE) {
                switch (SaveManager::GetInstance()->mResult) {
                    case SaveManager::SUCCESS:
                        this->CancelRestart();
                        mStep = 0x100;
                        break;
                    case SaveManager::FAILURE:
                    case SaveManager::ERROR:
                        mMessageId = 6;
                        mStep      = 0xF1;
                        break;
                    case SaveManager::TIMEOUT:
                        mMessageId = 4;
                        mStep      = 0xF1;
                        break;
                    case SaveManager::NO_RESPONSE:
                        mMessageId = 5;
                        mStep      = 0xFFF;
                        break;
                }
            }
            break;
        case 0xF0:
            if (touch->flags & 4) {
                mStep = 0;
            }
            break;
        case 0xF1:
            if (touch->flags & 4) {
                this->CancelRestart();
            }
            break;
        case 0xFF:
            if (touch->flags & 4) {
                if (mSaveResult != SaveManager::INVALID) {
                    this->CancelRestart();
                } else {
                    mStep = 16;
                }
            }
            break;
        case 0xFFF:
            func_0207b974();
            break;
    }
    return result;
}

bool cMainRestart::vfunc_60(MenuTouch *touch, u8 index) {
    return HitMenuButton(sButtons, touch, index);
}

bool cMainRestart::vfunc_64(MenuTouch *touch, u8 index) {
    return CancelMenuButton(*this, sButtons, touch, index);
}

void cMainRestart::LoadFaces() {
    cFile::ChangeDir(data_020ddb30->Get2DPath("/up_menu/face"));
    this->FreeFaces();
    for (s32 i = 0; i < 3; ++i) {
        s32 unit = mSaveData->mPartyIds[i];
        if (unit == -1) {
            mFaces[i].mLoaded = false;
            continue;
        }
        char path[512]                 = {};
        CharacterAppearance appearance = mSaveData->GetUnit(unit)->mAppearance;
        u8 gender                      = appearance.mUnk_08 / 23;
        u8 face                        = appearance.mUnk_08 % 23;
        u8 color                       = appearance.mUnk_0C % 8 + gender * 8;
        u16 id                         = 0x1600 + gender * 0x80 + face;
        sprintf(path, "sis%4x_%d_%c.NCGR", id, face + 1, gender == 0 ? 'm' : 'f');
        mFaces[i].mChars.Load(path);
        sprintf(path, "%s", data_020c4d54[color]);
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

void cMainRestart::FreeFaces() {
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
