#include "053_FieldMenu/cFieldMenu.hpp"
#include "Graphics/FadeManager.hpp"
#include "Graphics/cG2DCellAnim.hpp"
#include "Item/Inventory.hpp"
#include "Menu/MenuFace.hpp"
#include "Menu/MenuGraphics.hpp"
#include "Menu/MenuInput.hpp"
#include "Menu/MenuSave.hpp"
#include "Menu/MenuSizes.hpp"
#include "Script/CFlag.hpp"
#include "Sound/SoundManager.hpp"
#include "System/Memory.hpp"
#include "System/cFile.hpp"
#include "System/cTaskID.hpp"
#include <string.h>

#include <stdio.h>

extern "C" void HaltSystem();

static const PaletteTiming sPaletteTiming = {{11, 9, 9, 9, 35, 9, 9, 9}};

class cMainDataLoad : public cFieldMenuMode {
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
    /* 6268 */ cBuffer mScreenBuffer;
    /* 6274 */ cNsc mScreen;
    /* 6280 */ bool mCopyScreen;
    /* 6284 */ cG2DCellAnim mUnk_6284[3];
    /* 63C8 */ cG2DCellAnim mUnk_63C8[3];
    /* 650C */ cG2DCellAnim mCursor;
    /* 6578 */ Face mFaces[2][3];
    /* 67D0 */ cNtrObjChrVrmBlk mFaceChars[2][3];
    /* 68A8 */ cNtrPltRamBlk mFacePalettes[2][3];
    /* 6968 */ s32 mScreenId;
    /* 696C */ s32 mStep;
    /* 6970 */ s32 mMessageId;
    /* 6974 */ s32 mSelection;
    /* 6978 */ SaveData *mSaveData;
    /* 697C */ SaveManager::Result mSaveResult[2];
    /* 6984 */ u32 mFrameCount[2];
    /* 698C */ u8 mPaletteFrame;
    /* 698E */ u16 mFrameTimer;
    /* 6990 */ MenuPalette mPalette;
    /* 69A8 */ u16 *mPaletteAddress;
    /* 69AC */ u8 mCurrentPalette;
    /* 69B0 */

    cMainDataLoad();
    virtual ~cMainDataLoad();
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
    void DrawSlot(s32 slot, s32 x, s32 y);
    void ClearText();
    void LoadFaces();
    void FreeFaces();
    void LoadBackground(s32 screen, bool copy);
    void CopyBackground();
    void PreviewParty(s32 slot);
    void SetPaletteFrame(u8 frame);

    void UpdatePartyPreview(bool reload) {
        cFieldMenu *menu = dynamic_cast<cFieldMenu *>(MenuManager::GetInstance()->GetSubMenu());
        if (mSaveResult[mSelection] == SaveManager::SUCCESS) {
            if (reload) {
                gCharacterManager->RemovePartyMember(0);
                this->PreviewParty(mSelection);
            }
            MenuManager::GetInstance()->GetSubMenu()->mRedraw = true;
            if (menu) {
                menu->mShowParty = true;
                menu->mZeny      = Inventory::GetInstance()->mZeny;
            }
        } else {
            if (reload) {
                gCharacterManager->RemovePartyMember(0);
            }
            MenuManager::GetInstance()->GetSubMenu()->mRedraw = true;
            if (menu) {
                menu->mShowParty = false;
                menu->mZeny      = 0;
            }
        }
    }
};
CHECK_MENU_SIZE(cMainDataLoad);

static const MenuRect sButtons[] = {
    {224, 176, 255, 192}, {16, 32, 240, 96}, {16, 96, 240, 160}, {64, 148, 112, 172}, {144, 148, 192, 172},
};

cMainDataLoad::cMainDataLoad() :
    mMessage(128),
    mMessageBuffer(0),
    mScreenBuffer(0),
    mScreen(NULL) {
    mMenuId                                     = 34;
    mNextMenuId                                 = 34;
    mState                                      = 0;
    mUnk_20                                     = 0xFF;
    MenuManager::GetInstance()->mShowCharacters = false;
    mFrameCount[0]                              = 0;
    mFrameCount[1]                              = 0;
    mScreenId                                   = 0;
    mSelection                                  = 0;
    mCopyScreen                                 = false;
    mPaletteFrame                               = 0;
    mFrameTimer                                 = 0;
}

cMainDataLoad::~cMainDataLoad() {
    this->Release();
}

static const char *sBackgrounds[] = {
    "sis1809_sav3_bg1_nsc.bin",
    "sis1809_sav1_bg1_nsc.bin",
    "sis1809_sav2_bg1_nsc.bin",
    "sis1809_save_bg1_nsc.bin",
};

void cMainDataLoad::InitGraphics() {
    GX_SetVisibleWnd(GX_WNDMASK_NONE);
    GX_SetVisiblePlane(GX_PLANEMASK_BG1 | GX_PLANEMASK_BG2 | GX_PLANEMASK_BG3 | GX_PLANEMASK_OBJ);
    GX_SetOBJVRamModeChar(GX_OBJVRAMMODE_CHAR_1D_32K);
    G2_SetBG1Priority(0);
    G2_BG1Mosaic(FALSE);
    G2_SetBG1Control(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0x0000, GX_BG_CHARBASE_0x00000,
                     GX_BG_EXTPLTT_23);
    G2_SetBG1Offset(0, 0);
    G2_SetBG2Priority(3);
    G2_BG2Mosaic(FALSE);
    G2_SetBG2ControlText(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0x0800, GX_BG_CHARBASE_0x0c000);
    G2_SetBG3Priority(2);
    G2_BG3Mosaic(FALSE);
    G2_SetBG3ControlText(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0x1000, GX_BG_CHARBASE_0x08000);
    G2_BlendNone();
}

void cMainDataLoad::AllocateScreens() {
    MenuManager::GetInstance()->GetMainBg()->AllocateScreen(&mBg1, 1, 0, 24, 0, 0, 0, 0);
    MenuManager::GetInstance()->GetMainBg()->AllocateScreen(&mBg2, 2, 0, 24, 0, 0, 3, 1);
    MenuManager::GetInstance()->GetMainBg()->AllocateScreen(&mBg3, 3, 0, 24, 0, 0, 2, 2);
    MI_CpuClearFast(mText, sizeof(mText));
    mStep   = 0;
    mRedraw = true;
}

void cMainDataLoad::LoadGraphics() {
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
    mCursor.Init(mCells.mData, mAnimations.mData, NULL);
    mCursor.SetSequence(6, true);
    for (s32 slot = 0; slot < 2; ++slot) {
        for (s32 i = 0; i < 3; ++i) {
            MenuManager::GetInstance()->GetMainObj()->AllocateTiles(&mFaceChars[slot][i], 16, 0);
            MenuManager::GetInstance()->GetMainObjPalette()->AllocatePalettes(&mFacePalettes[slot][i], 1);
        }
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
    buffer.Free();
    this->LoadPalette(&mTextPalette, gGameData->GetLocalizedPath("font.NCLR", 0));
    if (!mMessageBuffer.mData) {
        mMessageBuffer.LoadFile(gGameData->GetLocalizedPath("msg_restart.msg", 0));
        mMessage.SetData(mMessageBuffer.mData);
        mMessage.SetMessage(0);
        this->ResetText();
        mMessage.mLineSpacing = 4;
    }
    InitTextMap(mBg1, mTextChars, mTextPalette, 1);
    mMessageId = -1;
}

void cMainDataLoad::Init() {
    if (mState != 0) {
        return;
    }
    mSaveData = new(0, NULL, 0) SaveData[2];
    memset(mSaveData, 0, 2 * sizeof(SaveData));
    mSaveResult[0] = ReadMenuSave(&mSaveData[0], 3);
    mSaveResult[1] = ReadMenuSave(&mSaveData[1], 5);
    mFrameCount[0] = mSaveData[0].mFrameCount;
    mFrameCount[1] = mSaveData[1].mFrameCount;
    mSelection     = 0;
    if (mSaveResult[1] == SaveManager::SUCCESS) {
        if (mSaveResult[0] == SaveManager::SUCCESS) {
            if (mFrameCount[1] > mFrameCount[0]) {
                mSelection = 1;
            }
        } else {
            mSelection = 1;
        }
    }
    if (mSaveResult[mSelection] == SaveManager::SUCCESS) {
        this->PreviewParty(mSelection);
    }
    gGameData->CopyPartyIds();
    this->InitGraphics();
    this->AllocateScreens();
    this->LoadGraphics();
    MenuManager::GetInstance()->mPressedButton = 0xFF;
    mMessageId                                 = -1;
    this->LoadBackground(0, false);
    this->CopyBackground();
    mStep  = 1;
    mState = 6;
}

s32 cMainDataLoad::Update(fx32 step) {
    switch (mState) {
        case 0:
            this->Init();
            break;
        case 1:
        case 2:
        case 3:
        case 4:
            break;
        case 6:
            if (MenuManager::GetInstance()->GetSubMenu()->mMenuId == 1) {
                this->UpdatePartyPreview(false);
            }
            break;
        case 7:
            mState = 8;
            break;
        case 8:
            return 60;
        case 5:
            mIcon.Tick(FX32_ONE);
            mCursor.Tick(FX32_ONE);
            break;
    }
    return 33;
}

s32 cMainDataLoad::Draw() {
    switch (mState) {
        case 8:
            return 1;
        case 0:
        case 7:
            return 0;
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
            break;
    }
    this->ClearText();
    MenuManager::GetInstance()->SetMenuMessage(97);
    this->DrawMessage(mText, 32, 1, &MenuManager::GetInstance()->mMenuMessage, false, 10, 2, 0, 0);
    if (mScreenId == 0) {
        MenuManager::GetInstance()->SetMenuMessage(278);
        this->DrawMessage(mText, 32, 0, &MenuManager::GetInstance()->mMenuMessage, false, 10, 178, 0, 0);
        PaletteTiming timing = sPaletteTiming;
        if (++mFrameTimer >= timing.frames[mPaletteFrame]) {
            mFrameTimer   = 0;
            mPaletteFrame = (mPaletteFrame + 1) % 8;
        }
        this->SetPaletteFrame(mPaletteFrame);
        u8 palette = mObjPalette.mFirstPalette;
        u16 tile   = mObjChars.mTileOffset;
        MenuManager::GetInstance()->GetMainOam()->DrawAnimation(&mCursor, 14, 30 + 72 * mSelection, tile, palette, 1);
        for (s32 slot = 0; slot < 2; ++slot) {
            this->DrawSlot(slot, 0, slot * 72);
        }
        s32 back = MenuManager::GetInstance()->mPressedButton == 0 ? 1 : 0;
        DrawMainCell(&mCells, &mAnimations, 224, 176 + back, mObjChars, mObjPalette, 1, back, 0);
    } else {
        this->DrawSlot(mSelection, 0, 0);
        if (mMessageId != -1) {
            MenuManager *menu = MenuManager::GetInstance();
            menu->SetMenuMessage(mMessageId);
            this->DrawMessage(mText, 32, 1, &MenuManager::GetInstance()->mMenuMessage, false, 32, 108, 0, 0);
        }
        if (mStep >= 16 && mStep < 32) {
            s32 offset = 0;
            if (gGameData->mLanguage == 1) {
                offset = 2;
            }
            s32 y = MenuManager::GetInstance()->GetButtonState(3) ? 155 : 154;
            MenuManager::GetInstance()->SetMenuMessage(134);
            this->DrawMessage(mText, 32, 0, &MenuManager::GetInstance()->mMenuMessage, false, 76 + offset, y, 0, 0);

            offset = 0;
            if (gGameData->mLanguage == 1) {
                offset = 12;
            }
            y = MenuManager::GetInstance()->GetButtonState(4) ? 155 : 154;
            MenuManager::GetInstance()->SetMenuMessage(135);
            this->DrawMessage(mText, 32, 0, &MenuManager::GetInstance()->mMenuMessage, false, 150 + offset, y, 0, 0);
            {
                s32 y       = MenuManager::GetInstance()->GetButtonState(3) ? 149 : 148;
                u8 sequence = MenuManager::GetInstance()->GetButtonState(3) ? 8 : 7;
                DrawMainCell(&mCells, &mAnimations, 64, y, mObjChars, mObjPalette, 1, sequence, 0);
                y        = MenuManager::GetInstance()->GetButtonState(4) ? 149 : 148;
                sequence = MenuManager::GetInstance()->GetButtonState(4) ? 8 : 7;
                DrawMainCell(&mCells, &mAnimations, 144, y, mObjChars, mObjPalette, 1, sequence, 0);
            }
        }
    }
    return 0;
}

void cMainDataLoad::LoadPalette(cNtrPltRamBlk *block, const char *path) {
    LoadMainPalette(block, path);
}

void cMainDataLoad::DrawSlot(s32 slot, s32 x, s32 y) {
    if (mSaveResult[slot] == SaveManager::SUCCESS) {
        const cUnit *leader = mSaveData[slot].GetUnit(mSaveData[slot].mPartyIds[0]);
        mMessage.Format(leader->mName);
        this->DrawMessage(mText, 32, 1, &mMessage, false, 144, y + 44, 0, 0);
        mMessage.SetMessage(leader->mAppearance.mJob + 7);
        this->DrawMessage(mText, 32, 1, &mMessage, false, 144, y + 59, 0, 0);
        s32 time    = mFrameCount[slot] / 3600;
        s32 hours   = time / 60;
        s32 minutes = time % 60;
        if (hours > 999) {
            hours   = 999;
            minutes = 59;
        }
        mMessage.Format("TIME %3d:%02d", hours, minutes);
        this->DrawMessage(mText, 32, 1, &mMessage, false, 32, y + 79, 1, 0);
        mMessage.Format("LV %2d/%2d", leader->mStats.mBaseLevel, leader->mStats.mJobLevel);
        this->DrawMessage(mText, 32, 1, &mMessage, false, 147, y + 79, 1, 0);
        for (s32 i = 0; i < 3; ++i) {
            if (mFaces[slot][i].mLoaded) {
                DrawMainCell(&mFaces[slot][i].mCells, &mFaces[slot][i].mAnimations, 28 + i * 32, y + 44, mFaceChars[slot][i],
                             mFacePalettes[slot][i], 1, 0, 0);
            }
        }
    } else {
        s32 message;
        s32 line = y + 58;
        switch (mSaveResult[slot]) {
            case SaveManager::EMPTY:
                message = 381;
                break;
            case SaveManager::NO_RESPONSE:
                line -= 16;
                message = 379;
                break;
            case SaveManager::INVALID:
                message = 382;
                break;
            default:
                message = 383;
                break;
        }
        MenuManager::GetInstance()->SetMenuMessage(message);
        this->DrawMessage(mText, 32, 1, &MenuManager::GetInstance()->mMenuMessage, false, 32, line, 0, 0);
    }
}

void cMainDataLoad::ClearText() {
    MI_CpuClearFast(mText, sizeof(mText));
}

void cMainDataLoad::VBlank(s32 arg) {
    if (mCopyScreen) {
        mCopyScreen = false;
        this->CopyBackground();
    }
    if (mState == 5 || mState == 6) {
        MI_CpuCopyFast(MenuManager::GetInstance()->GetMainOam()->mObjects, (void *) HW_OAM, HW_OAM_SIZE);
        MI_CpuCopyFast(mText, mTextChars.GetAddress(), sizeof(mText));
        MenuManager::GetInstance()->GetMainOam()->Clear();
    }
}

void cMainDataLoad::FreeGraphics() {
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

void cMainDataLoad::Release() {
    if (this != NULL) {
        this->FreeGraphics();
        if (mSaveData) {
            delete[] mSaveData;
            mSaveData = NULL;
        }
    }
}

void cMainDataLoad::ResetButtons() {
    if (MenuManager::GetInstance()->mButtonsEnabled) {
        MenuManager::GetInstance()->mPressedButton = 0xFF;
        MenuManager::GetInstance()->SetButtonState(0, 1, 0);
        MenuManager::GetInstance()->SetButtonState(1, 1, 0);
        MenuManager::GetInstance()->SetButtonState(2, 1, 0);
        MenuManager::GetInstance()->SetButtonState(3, 1, 0);
        MenuManager::GetInstance()->SetButtonState(4, 1, 0);
    }
}

u8 cMainDataLoad::HandleTouch(MenuTouch *touch, u8 result) {
    this->UpdatePartyPreview(false);
    switch (mStep) {
        case 0:
            MenuManager::GetInstance()->mPressedButton = 0xFF;
            mMessageId                                 = -1;
            this->LoadBackground(0, true);
            FadeManager::GetInstance()->FadeIn(true, true, 10);
            ++mStep;
            break;
        case 1:
            if (!FadeManager::GetInstance()->mFading) {
                if (mSaveResult[0] == SaveManager::NO_RESPONSE || mSaveResult[1] == SaveManager::NO_RESPONSE) {
                    mStep = 0xFFF;
                } else {
                    ++mStep;
                }
            }
            break;
        case 2:
            for (s32 slot = 0; slot < 2; ++slot) {
                s32 button = slot + 1;
                if (this->HitButton(touch, button)) {
                    if ((touch->flags & 1) && !(touch->flags & 2)) {
                        MenuManager::GetInstance()->SetButtonState(button, 1, 1);
                        MenuManager::GetInstance()->mPressedButton = button;
                        result                                     = 1;
                    }
                    if ((touch->flags & 4) && button == MenuManager::GetInstance()->mPressedButton) {
                        if (mSelection != slot) {
                            mSelection = slot;
                            this->UpdatePartyPreview(true);
                            gSoundManager->PlaySound(0);
                        } else if (mSaveResult[mSelection] == SaveManager::SUCCESS) {
                            ++mStep;
                            gSoundManager->PlaySound(0);
                        } else {
                            gSoundManager->PlaySound(2);
                        }
                    }
                }
            }
            if (this->HitButton(touch, 0)) {
                if ((touch->flags & 1) && !(touch->flags & 2)) {
                    MenuManager::GetInstance()->SetButtonState(0, 1, 1);
                    MenuManager::GetInstance()->mPressedButton = 0;
                    result                                     = 1;
                }
                if ((touch->flags & 4) && MenuManager::GetInstance()->mPressedButton == 0) {
                    gGameData->mFlags->Set(GameData::FLAG_SKIP_TITLE_INTRO);
                    gSoundManager->PlaySound(1);
                    MenuManager::GetInstance()->mTransition                = 8;
                    MenuManager::GetInstance()->GetSubMenu()->mNextMenuId  = 6;
                    MenuManager::GetInstance()->GetSubMenu()->mState       = 7;
                    MenuManager::GetInstance()->GetMainMenu()->mNextMenuId = 12;
                    MenuManager::GetInstance()->GetMainMenu()->mState      = 7;
                    gFieldController->SetMode(FieldController::MODE_FIELD);
                    gGameData->mMode = 0;
                    Inventory::GetInstance()->UpdateBonuses(0, NULL);
                }
            }
            break;
        case 3:
            mMessageId = -1;
            this->LoadBackground(0, true);
            FadeManager::GetInstance()->FadeOut(true, true, false, 10);
            ++mStep;
            break;
        case 4:
            if (!FadeManager::GetInstance()->mFading) {
                mStep = 16;
            }
            break;
        case 16:
            MenuManager::GetInstance()->mPressedButton = 0xFF;
            mMessageId                                 = 384;
            this->LoadBackground(1, true);
            FadeManager::GetInstance()->FadeIn(true, true, 10);
            ++mStep;
            break;
        case 17:
            if (!FadeManager::GetInstance()->mFading) {
                ++mStep;
            }
            break;
        case 18:
            if (this->HitButton(touch, 3)) {
                if ((touch->flags & 1) && !(touch->flags & 2)) {
                    MenuManager::GetInstance()->SetButtonState(3, 1, 1);
                    MenuManager::GetInstance()->mPressedButton = 3;
                    result                                     = 1;
                }
                if ((touch->flags & 4) && MenuManager::GetInstance()->mPressedButton == 3) {
                    cTaskID::GetInstance()->mNext = 2;
                    gSoundManager->PlaySound(33);
                    gSoundManager->StopBgm(20);
                    gCharacterManager->RemovePartyMember(0);
                    gGameData->LoadSaveData(&mSaveData[mSelection]);
                    gGameData->mPosNo = -1;
                    gGameData->CopyPartyIds();
                    MenuManager::GetInstance()->mTransition                = 7;
                    MenuManager::GetInstance()->GetSubMenu()->mNextMenuId  = 0;
                    MenuManager::GetInstance()->GetSubMenu()->mState       = 7;
                    MenuManager::GetInstance()->GetMainMenu()->mNextMenuId = 10;
                    MenuManager::GetInstance()->GetMainMenu()->mState      = 7;
                    gFieldController->SetMode(FieldController::MODE_FIELD);
                    if (mSaveData[mSelection].mProgress == 0) {
                        gGameData->mMode = 1;
                    } else {
                        gGameData->mMode = 7;
                    }
                    mStep = 0x100;
                }
            }
            if (this->HitButton(touch, 4)) {
                if ((touch->flags & 1) && !(touch->flags & 2)) {
                    MenuManager::GetInstance()->SetButtonState(4, 1, 1);
                    MenuManager::GetInstance()->mPressedButton = 4;
                    result                                     = 1;
                }
                if ((touch->flags & 4) && MenuManager::GetInstance()->mPressedButton == 4) {
                    gSoundManager->PlaySound(1);
                    ++mStep;
                }
            }
            break;
        case 19:
            FadeManager::GetInstance()->FadeOut(true, true, false, 10);
            this->ResetButtons();
            ++mStep;
            break;
        case 20:
            if (!FadeManager::GetInstance()->mFading) {
                mStep = 0;
            }
            break;
        case 0xFFF:
            HaltSystem();
            break;
    }
    return result;
}

bool cMainDataLoad::HitButton(MenuTouch *touch, u8 index) {
    return HitMenuButton(sButtons, touch, index);
}

bool cMainDataLoad::CancelButton(MenuTouch *touch, u8 index) {
    return CancelMenuButton(*this, sButtons, touch, index);
}

void cMainDataLoad::LoadFaces() {
    cFile::ChangeDir(gGameData->Get2DPath("/up_menu/face"));
    this->FreeFaces();
    for (s32 slot = 0; slot < 2; ++slot) {
        for (s32 i = 0; i < 3; ++i) {
            s32 unit = mSaveData[slot].mPartyIds[i];
            if (unit == -1 || mSaveResult[slot] != SaveManager::SUCCESS) {
                mFaces[slot][i].mLoaded = false;
                continue;
            }
            char path[512]                 = {};
            CharacterAppearance appearance = mSaveData[slot].GetUnit(unit)->mAppearance;
            u8 gender                      = appearance.mHead / 23;
            u8 face                        = appearance.mHead % 23;
            u8 color                       = appearance.mPalette % 8 + gender * 8;
            u16 id                         = 0x1600 + gender * 0x80 + face;
            sprintf(path, "sis%4x_%d_%c.NCGR", id, face + 1, gender == 0 ? 'm' : 'f');
            mFaces[slot][i].mChars.Load(path);
            sprintf(path, "%s", gFacePalettes[color]);
            mFaces[slot][i].mPalette.Load(path);
            sprintf(path, "sis%4x_%d_%c.NCER", id, face + 1, gender == 0 ? 'm' : 'f');
            mFaces[slot][i].mCells.Load(path);
            sprintf(path, "sis%4x_%d_%c.NANR", id, face + 1, gender == 0 ? 'm' : 'f');
            mFaces[slot][i].mAnimations.Load(path);
            mFaces[slot][i].mLoaded = true;
        }
    }
    for (s32 slot = 0; slot < 2; ++slot) {
        for (s32 i = 0; i < 3; ++i) {
            if (mFaces[slot][i].mLoaded) {
                LoadObjChars(MenuManager::GetInstance()->GetMainObj(), &mFaceChars[slot][i], &mFaces[slot][i].mChars);
                LoadObjPalette(MenuManager::GetInstance()->GetMainObjPalette(), &mFacePalettes[slot][i],
                               &mFaces[slot][i].mPalette);
            }
        }
    }
}

void cMainDataLoad::FreeFaces() {
    for (s32 slot = 0; slot < 2; ++slot) {
        for (s32 i = 0; i < 3; ++i) {
            if (mFaceChars[slot][i].IsAllocated()) {
                MenuManager::GetInstance()->GetMainObj()->FreeChars(&mFaceChars[slot][i]);
                MenuManager::GetInstance()->GetMainObjPalette()->FreePalette(&mFacePalettes[slot][i]);
            }
        }
    }
    for (s32 slot = 0; slot < 2; ++slot) {
        for (s32 i = 0; i < 3; ++i) {
            if (mFaces[slot][i].mLoaded) {
                mFaces[slot][i].mChars.Free();
                mFaces[slot][i].mPalette.Free();
                mFaces[slot][i].mCells.Free();
                mFaces[slot][i].mAnimations.Free();
                mFaces[slot][i].mLoaded = false;
            }
        }
    }
}

void cMainDataLoad::LoadBackground(s32 screen, bool copy) {
    char name[64];
    // The two screens are the slot list and the confirmation dialog.
    const char *path;
    cFile::ChangeDir(gGameData->Get2DPath("/down_menu/bg"));
    switch (screen) {
        case 0: {
            s32 index = 0;
            if (mSaveResult[0] == SaveManager::SUCCESS) {
                index |= 1;
            }
            if (mSaveResult[1] == SaveManager::SUCCESS) {
                index |= 2;
            }
            path = sBackgrounds[index];
            break;
        }
        case 1: {
            s32 index = mSelection;
            if (mSaveResult[mSelection] != SaveManager::SUCCESS) {
                index += 2;
            }
            sprintf(name, "sis152b_sak%d_bg1_nsc.bin", index + 1);
            path = name;
            break;
        }
    }
    mScreenBuffer.Free();
    mScreenBuffer.Load(path);
    mScreen.SetData(mScreenBuffer.mData);
    mCopyScreen = copy;
    mScreenId   = screen;
}

void cMainDataLoad::CopyBackground() {
    CopyBgScreen(mScreen, mBg3, mBgChars, mBgPalette, 3, false);
    mScreenBuffer.Free();
}

void cMainDataLoad::PreviewParty(s32 slot) {
    cUnit *unit = gGameData->GetUnit(0);
    UnitStats stats;
    MenuManager *menu = MenuManager::GetInstance();
    StatModifiers modifiers;
    menu->CalculateSavedStats(&mSaveData[slot], &stats, &modifiers);
    memcpy((void *) unit, mSaveData[slot].mUnits[0], sizeof(cUnit));
    unit->mStats   = stats;
    unit->mBonuses = modifiers;
    gCharacterManager->AddPartyMember(0, 0, false);
    MenuManager::GetInstance()->SetStats(&stats, &modifiers);
}

void cMainDataLoad::SetPaletteFrame(u8 frame) {
    if (mCurrentPalette != frame) {
        mCurrentPalette = frame;
        MI_CpuCopy8((u8 *) mPalette.mData->pRawData + mCurrentPalette * 32, mPaletteAddress, 18);
    }
}
