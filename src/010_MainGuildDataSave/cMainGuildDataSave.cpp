#include "010_MainGuildDataSave/cMainGuildDataSave.hpp"
#include "Menu/GuildMenu.hpp"

#include <stdio.h>

#include "053_FieldMenu/cFieldMenu.hpp"
#include "Graphics/FadeManager.hpp"
#include "Graphics/cG2DCellAnim.hpp"
#include "Item/Inventory.hpp"
#include "Menu/MenuFace.hpp"
#include "Menu/MenuSave.hpp"
#include "Network/Network.hpp"
#include "Script/CFlag.hpp"
#include "System/Memory.hpp"
#include <string.h>

extern "C" void HaltSystem();

// Fake match: no code uses the word in front of the timing. As a constant of its own, the linker drops it.
static const struct SaveTiming {
    /* 00 */ u32 unk_00;
    /* 04 */ PaletteTiming timing;
    /* 0C */
} sTiming = {1, {{11, 9, 9, 9, 35, 9, 9, 9}}};

static char sBoth[]               = "sis1809_save_bg1_nsc.bin";
static char sEmpty[]              = "sis1809_sav3_bg1_nsc.bin";
static char sFirst[]              = "sis1809_sav1_bg1_nsc.bin";
static char sSecond[]             = "sis1809_sav2_bg1_nsc.bin";
static const char *sBackgrounds[] = {sEmpty, sFirst, sSecond, sBoth};
static u16 sX[]                   = {24, 144, 144, 32, 147, 28, 32, 14, 32, 24, 32};
static u16 sY[]                   = {37, 44, 59, 79, 79, 44, 72, 30, 130, 101, 58};
static GuildButton sButtons[]     = {{16, 32, 224, 64}, {16, 96, 224, 64}, {224, 176, 32, 16}};
static GuildCell sCells[]         = {{6, 224, 176}, {0, 224, 176}};

inline void cMainGuildDataSave::SelectSlot(u32 slot) {
    if (mSelection == slot) {
        if (mResults[slot] == SaveManager::SUCCESS || mResults[slot] == SaveManager::INVALID) {
            MenuManager::GetInstance()->SetMode(28);
        } else if (mResults[slot] == SaveManager::EMPTY) {
            MenuManager::GetInstance()->SetMode(29);
        } else {
            return;
        }
        ChangeMainMenu(25);
        MenuManager::GetInstance()->mItemId               = slot;
        MenuManager::GetInstance()->GetSubMenu()->mRedraw = true;
        cFieldMenu *field = dynamic_cast<cFieldMenu *>(MenuManager::GetInstance()->GetSubMenu());
        if (mResults[slot] == SaveManager::SUCCESS) {
            if (field) {
                field->mShowParty = true;
            }
        } else {
            if (field) {
                field->mShowParty = false;
            }
        }
        gSoundManager->PlaySound(0);
    } else {
        mSelection                                        = slot;
        MenuManager::GetInstance()->mItemId               = slot;
        MenuManager::GetInstance()->GetSubMenu()->mRedraw = true;
        cFieldMenu *field = dynamic_cast<cFieldMenu *>(MenuManager::GetInstance()->GetSubMenu());
        if (mResults[slot] == SaveManager::SUCCESS) {
            if (field) {
                field->mShowParty = true;
            }
            // Original bug: an empty entry has the ID -1, so this copies the memory in front of the units.
            for (s32 i = 0; i < 3; ++i) {
                memcpy(&mUnits[i], mSaves[slot]->GetUnit(mSaves[slot]->mPartyIds[i]), sizeof(cUnit));
            }
            UnitStats stats;
            StatModifiers bonuses;
            MenuManager::GetInstance()->CalculateSavedStats(mSaves[slot], &stats, &bonuses);
            mUnits[0].mStats   = stats;
            mUnits[0].mBonuses = bonuses;
        } else {
            if (field) {
                field->mShowParty = false;
            }
        }
        gSoundManager->PlaySound(3);
    }
}

inline void cMainGuildDataSave::ReadSlot(u32 slot, s32 request) {
    gGameData->mSaveData = mSaves[slot];
    SaveManager::GetInstance()->Start(request);
    while (SaveManager::GetInstance()->mOperation != SaveManager::IDLE) {
        SaveManager::GetInstance()->Update();
    }
    mResults[slot] = SaveManager::GetInstance()->mResult;
}

cMainGuildDataSave::cMainGuildDataSave() :
    mMessage(24 * gGameData->GetTextCapacityMultiplier()),
    mMessageBuffer(0),
    mPressed(0) {
    mPaletteFrame                               = 0;
    mFrameTimer                                 = 0;
    mMenuId                                     = 28;
    mNextMenuId                                 = 28;
    mState                                      = 0;
    MenuManager::GetInstance()->mShowCharacters = false;
    MenuManager::GetInstance()->SetCharacterSlot(0);
}

cMainGuildDataSave::~cMainGuildDataSave() {
    this->Release();
}

void cMainGuildDataSave::Init() {
    if (mState != 0) {
        return;
    }
    gCharacterManager->SaveUnit(0);
    gCharacterManager->SaveUnit(1);
    gCharacterManager->SaveUnit(2);
    s32 previous = MenuManager::GetInstance()->mPreviousMainMenuId;
    if (previous != 25 && previous != 26) {
        MenuManager::GetInstance()->mItemId = 0;
        mSelection                          = 0;
    } else {
        mSelection = MenuManager::GetInstance()->mItemId;
    }
    this->InitGraphics();
    this->AllocateScreens();
    this->LoadGraphics();
    mPressed             = 3;
    gGameData->mSaveData = NULL;
    mState               = 6;
}

void cMainGuildDataSave::InitGraphics() {
    GX_SetGraphicsMode(GX_DISPMODE_GRAPHICS, GX_BGMODE_0, GX_BG0_AS_2D);
    MenuManager::GetInstance()->GetMainBg()->Init(GX_VRAM_BG_128_D, GX_BGMODE_0, false);
    GX_SetVisibleWnd(GX_WNDMASK_NONE);
    GX_SetVisiblePlane(GX_PLANEMASK_BG0 | GX_PLANEMASK_BG2 | GX_PLANEMASK_BG3 | GX_PLANEMASK_OBJ);
    GX_SetOBJVRamModeChar(GX_OBJVRAMMODE_CHAR_1D_32K);
    G2_SetBG0Priority(3);
    G2_BG0Mosaic(FALSE);
    G2_SetBG0Control(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0x0000, GX_BG_CHARBASE_0x14000,
                     GX_BG_EXTPLTT_23);
    G2_SetBG0Offset(0, 0);
    G2_SetBG2Priority(1);
    G2_BG2Mosaic(FALSE);
    G2_SetBG2ControlText(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0x0800, GX_BG_CHARBASE_0x10000);
    G2_SetBG3Priority(0);
    G2_BG3Mosaic(FALSE);
    G2_SetBG3ControlText(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0x1000, GX_BG_CHARBASE_0x00000);
    G2_BlendNone();
}

void cMainGuildDataSave::AllocateScreens() {
    mSaves[0] = new(0, NULL, 0) SaveData;
    mSaves[1] = new(0, NULL, 0) SaveData;
    memset(mSaves[0], 0, sizeof(SaveData));
    memset(mSaves[1], 0, sizeof(SaveData));
    this->ReadSlot(0, 3);
    this->ReadSlot(1, 5);
    u32 slot = MenuManager::GetInstance()->mItemId;
    if (mResults[slot] == SaveManager::SUCCESS) {
        UnitStats stats;
        StatModifiers bonuses;
        MenuManager::GetInstance()->CalculateSavedStats(mSaves[slot], &stats, &bonuses);
        for (s32 i = 0; i < 3; ++i) {
            s32 id = mSaves[slot]->mPartyIds[i];
            if (id != -1) {
                memcpy(&mUnits[i], mSaves[slot]->GetUnit(id), sizeof(cUnit));
            }
        }
        mUnits[0].mStats   = stats;
        mUnits[0].mBonuses = bonuses;
    }
    MenuManager::GetInstance()->GetMainBg()->AllocateScreen(&mBg0, 0, 0, 24, 0, 0, 5, 0);
    MenuManager::GetInstance()->GetMainBg()->AllocateScreen(&mBg2, 2, 0, 24, 0, 0, 4, 1);
    MenuManager::GetInstance()->GetMainBg()->AllocateScreen(&mBg3, 3, 0, 24, 0, 0, 0, 2);
    MI_CpuClearFast(mText, sizeof(mText));
}

void cMainGuildDataSave::LoadGraphics() {
    MI_CpuClear8((void *) HW_BG_PLTT, HW_BG_PLTT_SIZE);
    MenuManager::GetInstance()->GetMainBg()->AllocateTiles(&mTextChars, 8, 32 * 24);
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
    mCursor.Init(mCells.mData, mAnimations.mData, NULL);
    mCursor.SetSequence(6, true);
    for (u32 i = 0; i < 6; ++i) {
        MenuManager::GetInstance()->GetMainObj()->AllocateTiles(&mFaceChars[i], 16, 0);
        MenuManager::GetInstance()->GetMainObjPalette()->AllocatePalettes(&mFacePalettes[i], 1);
    }
    this->LoadFaces();
    cFile::ChangeDir(gGameData->Get2DPath("/down_menu/bg"));
    cBuffer buffer(0);
    {
        buffer.Load("sis1801_gime_bg_ncl.bin");
        cNcl file(buffer.mData);
        CopyMainBgPalette(mBgPalette, file);
    }
    {
        buffer.Load("sis1506_menu_bg_ncg.bin");
        cNcg file(buffer.mData);
        CopyMainBgChars(mBgChars, file, 4);
    }
    {
        buffer.Load("sis1506_menu_bg2_ncg.bin");
        cNcg file(buffer.mData);
        CopyMainBgChars(mBg2Chars, file, 1);
    }
    {
        buffer.Load("sis1506_menu_bg2_nsc.bin");
        cNsc file(buffer.mData);
        CopyBgScreen(file, mBg0, mBg2Chars, mBgPalette, 0, false);
    }
    {
        u32 index = 0;
        if (mResults[0] == SaveManager::SUCCESS) {
            index |= 1;
        }
        if (mResults[1] == SaveManager::SUCCESS) {
            index |= 2;
        }
        buffer.Load(sBackgrounds[index]);
        cNsc file(buffer.mData);
        CopyBgScreen(file, mBg2, mBgChars, mBgPalette, 2, false);
    }
    buffer.Free();
    this->LoadPalette(&mTextPalette, gGameData->GetLocalizedPath("font.NCLR", 0));
    if (!mMessageBuffer.mData) {
        mMessageBuffer.LoadFile(gGameData->GetLocalizedPath("sample_test.msg", 0));
        mMessage.SetData(mMessageBuffer.mData);
        mMessage.SetMessage(0);
        mUnk_270 = 0;
        this->ResetText();
        mMessage.mLineSpacing = 4;
    }
    InitTextMap(mBg3, mTextChars, mTextPalette, 3);
}

void cMainGuildDataSave::FreeGraphics() {
    if (!mObjChars.IsAllocated()) {
        return;
    }
    this->ClearText();
    MI_CpuCopyFast(mText, mTextChars.GetAddress(), sizeof(mText));
    MenuManager::GetInstance()->GetMainOam()->Clear();
    MI_CpuCopyFast(MenuManager::GetInstance()->GetMainOam()->mObjects, (void *) HW_OAM, HW_OAM_SIZE);
    mMessageBuffer.Free();
    mCells.Free();
    mAnimations.Free();
    this->FreeFaces();
    MenuManager::GetInstance()->GetMainObj()->FreeChars(&mObjChars);
    MenuManager::GetInstance()->GetMainObjPalette()->FreePalette(&mObjPalette);
    MenuManager::GetInstance()->GetMainBg()->FreeChars(&mBgChars);
    MenuManager::GetInstance()->GetMainBg()->FreeChars(&mBg2Chars);
    MenuManager::GetInstance()->GetMainBgPalette()->FreePalette(&mBgPalette);
    MenuManager::GetInstance()->GetMainBg()->FreeScreen(&mBg0);
    MenuManager::GetInstance()->GetMainBg()->FreeScreen(&mBg2);
    MenuManager::GetInstance()->GetMainBg()->FreeScreen(&mBg3);
}

void cMainGuildDataSave::Release() {
    this->FreeGraphics();
    // Original bug: this uses the array deallocator for save images that are not arrays.
    if (mSaves[0]) {
        delete[] mSaves[0];
        mSaves[0] = NULL;
    }
    if (mSaves[1]) {
        delete[] mSaves[1];
        mSaves[1] = NULL;
    }
}

void cMainGuildDataSave::VBlank(s32 arg) {
    if (mState == 5 || mState == 6) {
        MI_CpuCopyFast(MenuManager::GetInstance()->GetMainOam()->mObjects, (void *) HW_OAM, HW_OAM_SIZE);
        MI_CpuCopyFast(mText, mTextChars.GetAddress(), sizeof(mText));
        MenuManager::GetInstance()->GetMainOam()->Clear();
    }
}

u8 cMainGuildDataSave::HandleTouch(MenuTouch *touch, u8 result) {
    if (mResults[0] == SaveManager::NO_RESPONSE || mResults[1] == SaveManager::NO_RESPONSE) {
        if (FadeManager::GetInstance()->mFading) {
            return 0;
        }
        HaltSystem();
    }
    u32 button = 3;
    for (u32 i = 0; i < 3; ++i) {
        if (this->Hit(*touch, sButtons[i])) {
            button = i;
            break;
        }
    }
    if (button == 3) {
        if (mPressed != 3) {
            mPressed = 3;
        }
    } else {
        switch (button) {
            case 0:
                if (touch->flags == MenuTouch::Down) {
                    mPressed = 0;
                } else if (touch->flags == MenuTouch::Released && mPressed == 0) {
                    this->SelectSlot(0);
                }
                break;
            case 1:
                if (touch->flags == MenuTouch::Down) {
                    mPressed = 1;
                } else if (touch->flags == MenuTouch::Released && mPressed == 1) {
                    this->SelectSlot(1);
                }
                break;
            case 2:
                if (touch->flags == MenuTouch::Down) {
                    mPressed = 2;
                } else if (touch->flags == MenuTouch::Released) {
                    if (mPressed == 2) {
                        if (gGameData->mMode == 9) {
                            MenuManager::GetInstance()->mTransition = 8;

                            MenuManager::GetInstance()->GetSubMenu()->mNextMenuId  = 5;
                            MenuManager::GetInstance()->GetSubMenu()->mState       = 7;
                            MenuManager::GetInstance()->GetMainMenu()->mNextMenuId = 24;
                            MenuManager::GetInstance()->GetMainMenu()->mState      = 7;
                            MenuManager::GetInstance()->SetMode(1);
                            gSoundManager->PlaySound(1);
                        } else if (gGameData->mMode == 10) {
                            ReturnToFieldMenu();
                            MenuManager::GetInstance()->SetMode(0);
                            gSoundManager->PlaySound(1);
                        } else if (gGameData->mMode == 2) {
                            MenuManager::GetInstance()->mTransition                = 8;
                            MenuManager::GetInstance()->mFieldTextId               = 37;
                            MenuManager::GetInstance()->GetSubMenu()->mNextMenuId  = 7;
                            MenuManager::GetInstance()->GetSubMenu()->mState       = 7;
                            MenuManager::GetInstance()->GetMainMenu()->mNextMenuId = 12;
                            MenuManager::GetInstance()->GetMainMenu()->mState      = 7;
                            MenuManager::GetInstance()->SetMode(0);
                            MenuManager::GetInstance()->SetCharacterSlot(0);
                            gSoundManager->PlaySound(1);
                        } else if (MenuManager::GetInstance()->mReturnMenuId == 39) {
                            MenuManager::GetInstance()->mTransition = 8;

                            MenuManager::GetInstance()->GetSubMenu()->mNextMenuId  = 0;
                            MenuManager::GetInstance()->GetSubMenu()->mState       = 7;
                            MenuManager::GetInstance()->GetMainMenu()->mNextMenuId = 39;
                            MenuManager::GetInstance()->GetMainMenu()->mState      = 7;
                            MenuManager::GetInstance()->SetMode(0);
                            MenuManager::GetInstance()->mReturnMenuId = 255;
                            gSoundManager->PlaySound(1);
                        } else if (MenuManager::GetInstance()->mReturnMenuId == 51) {
                            MenuManager::GetInstance()->mTransition                = 8;
                            MenuManager::GetInstance()->GetSubMenu()->mNextMenuId  = 0;
                            MenuManager::GetInstance()->GetSubMenu()->mState       = 7;
                            MenuManager::GetInstance()->GetMainMenu()->mNextMenuId = 10;
                            MenuManager::GetInstance()->GetMainMenu()->mState      = 7;
                            gFieldController->SetMode(FieldController::MODE_FIELD);
                            gGameData->mMode = 7;
                            MenuManager::GetInstance()->SetMode(0);
                            MenuManager::GetInstance()->mReturnMenuId = 255;
                            gGameData->mMultiplayerMode               = Multiplayer::MODE_NONE;
                            gGameData->mFlags->Set(GameData::FLAG_RETURN_TO_TOWER_LOBBY);
                            gSoundManager->PlaySound(1);
                        } else if (MenuManager::GetInstance()->mReturnMenuId != 255) {
                            MenuManager::GetInstance()->mTransition = 8;

                            MenuManager::GetInstance()->GetSubMenu()->mNextMenuId  = 7;
                            MenuManager::GetInstance()->GetSubMenu()->mState       = 7;
                            s32 next                                               = MenuManager::GetInstance()->mReturnMenuId;
                            MenuManager::GetInstance()->GetMainMenu()->mNextMenuId = next;
                            MenuManager::GetInstance()->GetMainMenu()->mState      = 7;
                            MenuManager::GetInstance()->SetMode(0);
                            MenuManager::GetInstance()->mReturnMenuId = 255;
                            gSoundManager->PlaySound(1);
                        }
                    }
                    Inventory::GetInstance()->UpdateBonuses(0, NULL);
                }
                break;
        }
    }
    return result;
}

s32 cMainGuildDataSave::Update(fx32 step) {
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
            mCursor.Tick(FX32_ONE);
            break;
    }
    return 28;
}

s32 cMainGuildDataSave::Draw() {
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

void cMainGuildDataSave::DrawText() {
    char text[16] = {};
    MenuManager::GetInstance()->SetMenuMessage(96);
    this->DrawMessage(mText, 32, 1, &MenuManager::GetInstance()->mMenuMessage, false, 10, 2, 0, 0);
    MenuManager::GetInstance()->SetMenuMessage(278);
    this->DrawMessage(mText, 32, 0, &MenuManager::GetInstance()->mMenuMessage, false, 10, 178, 0, 0);
    for (u32 slot = 0; slot < 2; ++slot) {
        SaveData *save = mSaves[slot];
        s32 offset     = 0;
        if (mResults[slot] == SaveManager::SUCCESS) {
            cUnit units[3];
            for (s32 i = 0; i < 3; ++i) {
                s32 id = mSaves[slot]->mPartyIds[i];
                if (id != -1) {
                    memcpy(&units[i], mSaves[slot]->GetUnit(id), sizeof(cUnit));
                }
            }
            UnitStats stats = units[0].GetStats();
            mMessage.Format(units[0].mName);
            this->DrawMessage(mText, 32, 1, &mMessage, false, sX[1], sY[1] + slot * 72, 0, 0);
            MenuManager::GetInstance()->SetJobMessage(units[0].mAppearance.mJob % 17);
            this->DrawMessage(mText, 32, 1, &MenuManager::GetInstance()->mJobMessage, false, sX[2], sY[2] + slot * 72, 0, 0);
            s32 minutes = save->mFrameCount / 3600;
            s32 hours   = minutes / 60;
            minutes %= 60;
            if (hours > 999) {
                hours   = 999;
                minutes = 59;
            }
            sprintf(text, "TIME %3d:%02d", hours, minutes);
            this->DrawString(mText, 32, 1, text, sX[3], sY[3] + slot * 72, 1, 0);
            sprintf(text, "Lv %2d/%2d", stats.mBaseLevel, stats.mJobLevel);
            this->DrawString(mText, 32, 1, text, sX[4], sY[4] + slot * 72, 1, 8);
        } else {
            s32 message;
            switch (mResults[slot]) {
                case SaveManager::EMPTY:
                    message = 381;
                    break;
                case SaveManager::NO_RESPONSE:
                    offset -= 16;
                    message = 379;
                    break;
                case SaveManager::INVALID:
                    message = 382;
                    break;
                default:
                    message = 383;
                    break;
            }
            if (slot == 0) {
                MenuManager::GetInstance()->SetMenuMessage(message);
                this->DrawMessage(mText, 32, 1, &MenuManager::GetInstance()->mMenuMessage, false, sX[10], sY[10] + offset, 0,
                                  0);
            } else {
                MenuManager::GetInstance()->SetMenuMessage(message);
                this->DrawMessage(mText, 32, 1, &MenuManager::GetInstance()->mMenuMessage, false, sX[8], sY[8] + offset, 0, 0);
            }
        }
    }
}

void cMainGuildDataSave::DrawButtons() {
    PaletteTiming timing = sTiming.timing;
    if (++mFrameTimer >= timing.frames[mPaletteFrame]) {
        mFrameTimer   = 0;
        mPaletteFrame = (mPaletteFrame + 1) % 8;
    }
    this->SetPaletteFrame(mPaletteFrame);
    {
        s16 offset = 72 * (mSelection == 1);
        u8 palette = mObjPalette.mFirstPalette;
        u16 tile   = mObjChars.mTileOffset;
        MenuManager::GetInstance()->GetMainOam()->DrawAnimation(&mCursor, sX[7], sY[7] + offset, tile, palette, 1);
    }
    for (u32 i = 0; i < 6; ++i) {
        if (mFaces[i].mLoaded) {
            u8 palette = mFacePalettes[i].mFirstPalette;
            u16 tile   = mFaceChars[i].mTileOffset;
            MenuManager::GetInstance()->GetMainOam()->DrawCell(&mFaces[i].mCells, &mFaces[i].mAnimations,
                                                               sX[5] + sX[6] * (i % 3), sY[5] + sY[6] * (i / 3), tile, palette,
                                                               1, 0, 0);
        }
        if (mResults[i / 3] == SaveManager::SUCCESS) {
            u8 palette = mObjPalette.mFirstPalette;
            u16 tile   = mObjChars.mTileOffset;
            MenuManager::GetInstance()->GetMainOam()->DrawCell(&mCells, &mAnimations, sX[5] + 4 + sX[6] * (i % 3),
                                                               sY[5] + 4 + sY[6] * (i / 3), tile, palette, 1, 5, 0);
        }
    }
    {
        s32 offset = mPressed == 2 ? 1 : 0;
        u8 palette = mObjPalette.mFirstPalette;
        u16 tile   = mObjChars.mTileOffset;
        MenuManager::GetInstance()->GetMainOam()->DrawCell(&mCells, &mAnimations, sCells[1].x, sCells[1].y + offset, tile,
                                                           palette, 1, sCells[1].sequence + offset, 0);
    }
}

void cMainGuildDataSave::LoadPalette(cNtrPltRamBlk *block, const char *path) {
    LoadMainPalette(block, path);
}

void cMainGuildDataSave::ClearText() {
    MI_CpuClearFast(mText, sizeof(mText));
}

void cMainGuildDataSave::LoadFaces() {
    cFile::ChangeDir(gGameData->Get2DPath("/up_menu/face"));
    this->FreeFaces();
    for (u32 i = 0; i < 6; ++i) {
        cUnit unit;
        SaveData *save = mSaves[i / 3];
        s32 unitId;
        if (mResults[i / 3] == SaveManager::SUCCESS) {
            unitId = save->mPartyIds[i % 3];
            if (unitId == -1) {
                mFaces[i].mLoaded = false;
                continue;
            }
        } else {
            mFaces[i].mLoaded = false;
            continue;
        }
        memcpy(&unit, save->GetUnit(unitId), sizeof(cUnit));
        char path[512]                 = {};
        CharacterAppearance appearance = unit.GetAppearance();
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
    this->UploadFaces();
}

void cMainGuildDataSave::UploadFaces() {
    for (u32 i = 0; i < 6; ++i) {
        if (mFaces[i].mLoaded) {
            LoadObjChars(MenuManager::GetInstance()->GetMainObj(), &mFaceChars[i], &mFaces[i].mChars);
            LoadObjPalette(MenuManager::GetInstance()->GetMainObjPalette(), &mFacePalettes[i], &mFaces[i].mPalette);
        }
    }
}

void cMainGuildDataSave::FreeFaces() {
    for (u32 i = 0; i < 6; ++i) {
        if (mFaceChars[i].IsAllocated()) {
            MenuManager::GetInstance()->GetMainObj()->FreeChars(&mFaceChars[i]);
            MenuManager::GetInstance()->GetMainObjPalette()->FreePalette(&mFacePalettes[i]);
        }
    }
    for (u32 i = 0; i < 6; ++i) {
        if (mFaces[i].mLoaded) {
            mFaces[i].mChars.Free();
            mFaces[i].mPalette.Free();
            mFaces[i].mCells.Free();
            mFaces[i].mAnimations.Free();
            mFaces[i].mLoaded = false;
        }
    }
}

bool cMainGuildDataSave::Hit(MenuTouch touch, GuildButton button) {
    return HitGuildButton(touch, button);
}

void cMainGuildDataSave::SetPaletteFrame(u8 frame) {
    if (mCurrentPalette != frame) {
        mCurrentPalette = frame;
        MI_CpuCopy8((u8 *) mPalette.mData->pRawData + mCurrentPalette * 32, mPaletteAddress, 18);
    }
}
