#include "051_MainButterfly/cMainButterfly.hpp"
#include "061_FieldButterfly/cFieldButterfly.hpp"
#include "Character/cCharacterManager.hpp"
#include "Effect/EffectManager.hpp"
#include "Graphics/FadeManager.hpp"
#include "Graphics/Renderer.hpp"
#include "Graphics/cTexVrm.hpp"
#include "Item/Inventory.hpp"
#include "Map/CMapScript.hpp"
#include "Map/FieldCursor.hpp"
#include "Map/cMap.hpp"
#include "Menu/MenuInput.hpp"
#include "Menu/ShortcutManager.hpp"
#include "Script/CFlag.hpp"
#include "Skill/AttackManager.hpp"
#include "Skill/SkillManager.hpp"
#include "Sound/SoundManager.hpp"

static const MenuRect sButtons[] = {
    {224, 176, 255, 192}, {80, 56, 176, 80},   {80, 88, 176, 112}, {80, 120, 176, 144},
    {80, 64, 176, 88},    {80, 112, 176, 136}, {64, 88, 112, 112}, {144, 88, 192, 112},
};

static u8 sDestinations[] = {GameData::MAP_PRONTERA_MENU, GameData::MAP_GEFFEN_MENU, GameData::MAP_MOROCC_MENU,
                             GameData::MAP_JUNO_MENU, GameData::MAP_LIGHTHALZEN_MENU};
static u8 sMapGroups[]    = {
    0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 1, 1, 1, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 0, 0, 1, 0,
};

cMainButterfly::cMainButterfly() :
    mMessage(64 * data_020ddb30->GetTextCapacityMultiplier()),
    mMessageBuffer(0) {
    mMenuId                                     = 37;
    mNextMenuId                                 = 37;
    mState                                      = 0;
    MenuManager::GetInstance()->mShowCharacters = false;
    mMap                                        = sMapGroups[data_020ddb30->mMapType];
    mPressed                                    = -1;
}

cMainButterfly::~cMainButterfly() {
    this->Release();
}

void cMainButterfly::InitGraphics() {
    GX_SetGraphicsMode(GX_DISPMODE_GRAPHICS, GX_BGMODE_0, GX_BG0_AS_2D);
    MenuManager::GetInstance()->GetMainBg()->Init(GX_VRAM_BG_128_D, GX_BGMODE_0, false);
    GX_SetVisibleWnd(GX_WNDMASK_NONE);
    GX_SetVisiblePlane(GX_PLANEMASK_BG1 | GX_PLANEMASK_BG2 | GX_PLANEMASK_BG3 | GX_PLANEMASK_OBJ);
    GX_SetOBJVRamModeChar(GX_OBJVRAMMODE_CHAR_1D_32K);
    G2_SetBG0Priority(0);
    G2_BG0Mosaic(FALSE);
    // The game writes BG1 control here, between BG0 operations.
    G2_SetBG1Control(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0x0000, GX_BG_CHARBASE_0x00000,
                     GX_BG_EXTPLTT_01);
    G2_SetBG0Offset(0, 0);
    G2_SetBG1Priority(0);
    G2_BG1Mosaic(FALSE);
    G2_SetBG1Control(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0x0800, GX_BG_CHARBASE_0x00000,
                     GX_BG_EXTPLTT_23);
    G2_SetBG1Offset(0, 0);
    G2_SetBG2Priority(2);
    G2_BG2Mosaic(FALSE);
    G2_SetBG2ControlText(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0x1000, GX_BG_CHARBASE_0x08000);
    G2_SetBG3Priority(3);
    G2_BG3Mosaic(FALSE);
    G2_SetBG3ControlText(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0x1800, GX_BG_CHARBASE_0x08000);
    G2_BlendNone();
}

void cMainButterfly::AllocateScreens() {
    MenuManager::GetInstance()->GetMainBg()->AllocateScreen(&mBg0, 0, 0, 24, 0, 0, 0, 0);
    MenuManager::GetInstance()->GetMainBg()->AllocateScreen(&mBg1, 1, 0, 24, 0, 0, 0, 1);
    MenuManager::GetInstance()->GetMainBg()->AllocateScreen(&mBg2, 2, 0, 24, 0, 0, 2, 2);
    MenuManager::GetInstance()->GetMainBg()->AllocateScreen(&mBg3, 3, 0, 24, 0, 0, 2, 3);
    MI_CpuClearFast(mText, sizeof(mText));
    mRedraw = true;
}

void cMainButterfly::LoadGraphics() {
    MI_CpuClear8((void *) HW_BG_PLTT, HW_BG_PLTT_SIZE);
    MI_CpuClear8(G2_GetBG0CharPtr(), 0x6000);
    MI_CpuClear8(G2_GetBG1CharPtr(), 0x6000);
    MI_CpuClear8(G2_GetBG2CharPtr(), 0x6000);
    MI_CpuClear8(G2_GetBG3CharPtr(), 0x6000);
    MI_CpuClear8(G2_GetBG0ScrPtr(), 0x2000);
    MenuManager::GetInstance()->GetMainBg()->AllocateTiles(&mTextChars, 2, 32 * 24);
    {
        MenuCharacters chars;
        chars.Load(data_020ddb30->Get2DPath("/butterfly/obj/sis1941.NCGR"));
        LoadObjChars(MenuManager::GetInstance()->GetMainObj(), &mObjChars, &chars);
        MenuPalette palette;
        palette.Load(data_020ddb30->Get2DPath("/butterfly/obj/sis1941.NCLR"));
        LoadObjPalette(MenuManager::GetInstance()->GetMainObjPalette(), &mObjPalette, &palette);
        mCells.Load(data_020ddb30->Get2DPath("/butterfly/obj/sis1941.NCER"));
        mAnimations.Load(data_020ddb30->Get2DPath("/butterfly/obj/sis1941.NANR"));
        mIcon.Init(mCells.mData, mAnimations.mData, NULL);
        mIcon.SetSequence(6, true);
    }
    cBuffer buffer(0);
    {
        buffer.Load(data_020ddb30->Get2DPath("/butterfly/bg/sis193a_mes_ncl.bin"));
        cNcl palette(buffer.mData);
        s32 size = palette.GetSize();
        MenuManager::GetInstance()->GetMainBgPalette()->Allocate(&mBgPalette, size);
        MI_CpuCopyFast(palette.GetColors(), mBgPalette.GetAddress(), size);

        buffer.Load(data_020ddb30->Get2DPath("/butterfly/bg/sis193a_mes_ncg.bin"));
        cNcg chars(buffer.mData);
        size = chars.GetSize();
        MenuManager::GetInstance()->GetMainBg()->AllocateChars(&mBgChars, 12, size);
        MI_CpuCopyFast(chars.GetTiles(), mBgChars.GetAddress(), size);
        {
            buffer.Load(data_020ddb30->Get2DPath("/butterfly/bg/sis193a_mes_bg2_nsc.bin"));
            cNsc file(buffer.mData);
            CopyBgScreen(file, mBg3, mBgChars, mBgPalette, 3, false);
        }
        {
            buffer.Load(data_020ddb30->Get2DPath("/butterfly/bg/sis193a_mes_bg1_nsc.bin"));
            cNsc file(buffer.mData);
            CopyBgScreen(file, mBg2, mBgChars, mBgPalette, 2, false);
        }
    }
    this->LoadPalette(&mTextPalette, data_020ddb30->GetLocalizedPath("font.NCLR", 0));
    mMessageBuffer.LoadFile(data_020ddb30->GetLocalizedPath("msg_butterfly_0.msg", 0));
    mMessage.SetData(mMessageBuffer.mData);
    mMessage.SetMessage(0, 0);
    mMessage.mLineSpacing = 4;
    u16 *map              = (u16 *) mBg1.GetAddress();
    u16 tile              = mTextChars.GetTileOffset(1) | (mTextPalette.mFirstPalette << 12);
    for (u16 i = 0; i < 32 * 24; ++i) {
        map[i] = i + tile;
    }
}

void cMainButterfly::Init() {
    if (mState != 0) {
        return;
    }
    this->InitGraphics();
    this->AllocateScreens();
    this->LoadGraphics();
    mStep        = 0;
    mPressed     = -1;
    mDestination = -1;
    mState       = 6;
}

s32 cMainButterfly::Update(fx32 step) {
    switch (mState) {
        case 0:
            this->Init();
            break;
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
            break;
        case 7:
            mState = 8;
            break;
        case 8:
            return 60;
    }
    mIcon.Tick(FX32_ONE);
    return 35;
}

s32 cMainButterfly::Draw() {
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

void cMainButterfly::LoadPalette(cNtrPltRamBlk *block, const char *path) {
    LoadMainPalette(block, path);
}

void cMainButterfly::DrawText() {
    if (mStep >= 0 && mStep <= 31) {
        mMessage.SetMessage(0);
        this->DrawMessage(mText, 32, 1, &mMessage, false, 24, 18, 0, 0);
    }
    if (mStep >= 0 && mStep <= 15) {
        mMessage.SetMessage(1);
        this->DrawMessage(mText, 32, 1, &mMessage, false, 40, 72, 0, 0);
    }
    if (mStep >= 16 && mStep <= 31) {
        for (s32 i = 1; i <= 5; ++i) {
            if (mMap == 0) {
                if (i >= 4 && i <= 5) {
                    continue;
                }
            } else {
                if (i >= 1 && i <= 3) {
                    continue;
                }
            }
            if (data_020ddb30->mFlags->Test(i + 91)) {
                mMessage.SetMessage(i + 2);
            } else {
                mMessage.SetMessage(8);
            }
            this->DrawMessage(mText, 32, 0, &mMessage, false, sButtons[i].left + 12, sButtons[i].top + 6, 0, 0);
        }
        mMessage.SetMessage(2);
        this->DrawMessage(mText, 32, 0, &mMessage, false, 6, 178, 0, 0);
    }
    if (mStep >= 32 && mStep <= 47) {
        mMessage.SetMessage(mDestination + 8);
        this->DrawMessage(mText, 32, 1, &mMessage, false, 56, 48, 0, 0);
        s32 offset = 0;
        if (data_020ddb30->mLanguage == 1) {
            offset = 2;
        }
        mMessage.SetMessage(14);
        this->DrawMessage(mText, 32, 0, &mMessage, false, 76 + offset, 94, 0, 0);
        offset = 0;
        if (data_020ddb30->mLanguage == 1) {
            offset = 12;
        }
        mMessage.SetMessage(15);
        this->DrawMessage(mText, 32, 0, &mMessage, false, 150 + offset, 94, 0, 0);
    }
}

void cMainButterfly::DrawButtons() {
    if (mStep >= 0 && mStep <= 15) {
        DrawMainAnimation(mIcon, 204, 88, mObjChars, mObjPalette, 1);
    }
    if (mStep >= 16 && mStep <= 31) {
        u8 sequence = mPressed == 0 ? 1 : 0;
        DrawMainCell(&mCells, &mAnimations, 224, 176, mObjChars, mObjPalette, 1, sequence, 0);
        for (s32 i = 1; i <= 5; ++i) {
            if (mMap == 0) {
                if (i >= 4 && i <= 5) {
                    continue;
                }
            } else {
                if (i >= 1 && i <= 3) {
                    continue;
                }
            }
            sequence   = mDestination == i ? 5 : 4;
            u8 palette = mObjPalette.mFirstPalette;
            u16 tile   = mObjChars.mTileOffset;
            MenuManager::GetInstance()->GetMainOam()->DrawCell(&mCells, &mAnimations, sButtons[i].left, sButtons[i].top, tile,
                                                               palette, 1, sequence, 0);
        }
    }
    if (mStep >= 32 && mStep <= 47) {
        u8 sequence = mPressed == 6 ? 3 : 2;
        DrawMainCell(&mCells, &mAnimations, 64, 88, mObjChars, mObjPalette, 1, sequence, 0);
        sequence = mPressed == 7 ? 3 : 2;
        DrawMainCell(&mCells, &mAnimations, 144, 88, mObjChars, mObjPalette, 1, sequence, 0);
    }
}

void cMainButterfly::ClearText() {
    MI_CpuClearFast(mText, sizeof(mText));
}

void cMainButterfly::VBlank(s32 arg) {
    if (mState == 5 || mState == 6) {
        MI_CpuCopyFast(MenuManager::GetInstance()->GetMainOam()->mObjects, (void *) HW_OAM, HW_OAM_SIZE);
        MI_CpuCopyFast(mText, mTextChars.GetAddress(), sizeof(mText));
        MenuManager::GetInstance()->GetMainOam()->Clear();
    }
}

void cMainButterfly::FreeGraphics() {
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
    MenuManager::GetInstance()->GetMainBgPalette()->FreePalette(&mTextPalette);
    MenuManager::GetInstance()->GetMainBgPalette()->FreePalette(&mBgPalette);
    MenuManager::GetInstance()->GetMainBg()->FreeScreen(&mBg0);
    MenuManager::GetInstance()->GetMainBg()->FreeScreen(&mBg1);
    MenuManager::GetInstance()->GetMainBg()->FreeScreen(&mBg2);
    MenuManager::GetInstance()->GetMainBg()->FreeScreen(&mBg3);
    mPalette.Free();
    GX_SetVisiblePlane(GX_PLANEMASK_NONE);
}

void cMainButterfly::Release() {
    if (this != NULL) {
        this->FreeGraphics();
    }
}

u8 cMainButterfly::HandleTouch(MenuTouch *touch, u8 result) {
    switch (mStep) {
        case 0: {
            s32 map                = mMap;
            cFieldButterfly *field = static_cast<cFieldButterfly *>(MenuManager::GetInstance()->GetSubMenu());
            field->mMap            = map;
            s32 selection          = mDestination - 1;
            field                  = static_cast<cFieldButterfly *>(MenuManager::GetInstance()->GetSubMenu());
            field->mSelection      = selection;
            ++mStep;
            break;
        }
        case 1:
            if (touch->flags & 1) {
                FadeManager::GetInstance()->FadeOut(true, false, false, 15);
                ++mStep;
                data_020ddbd8->PlaySound(0);
            }
            break;
        case 2:
            if (!FadeManager::GetInstance()->mFading) {
                mStep = 16;
            }
            break;
        case 16: {
            cBuffer buffer(0);
            buffer.Load(data_020ddb30->Get2DPath("/butterfly/bg/sis193b_mes_bg1_nsc.bin"));
            cNsc file(buffer.mData);
            CopyBgScreen(file, mBg2, mBgChars, mBgPalette, 2, false);
            FadeManager::GetInstance()->FadeIn(true, false, 15);
            ++mStep;
            break;
        }
        case 17:
            if (!FadeManager::GetInstance()->mFading) {
                ++mStep;
            }
            break;
        case 18: {
            s32 button = -1;
            if (touch->flags) {
                for (u32 i = 0; i <= 5; ++i) {
                    if (mMap == 0) {
                        if (i >= 4 && i <= 5) {
                            continue;
                        }
                    } else {
                        if (i >= 1 && i <= 3) {
                            continue;
                        }
                    }
                    if (this->HitButton(touch, i)) {
                        button = i;
                        break;
                    }
                }
            }
            if (button == -1) {
                mPressed = -1;
            } else {
                switch (button) {
                    case 0:
                        if (touch->flags == 1) {
                            mPressed = button;
                        } else if (touch->flags == 4 && mPressed == button) {
                            data_020ddb30->mFlags->Clear(GameData::FLAG_WARP_BY_SKILL);
                            if (MenuManager::GetInstance()->mPreviousMainMenuId == 10) {
                                ReturnToFieldMenu();
                            } else {
                                MenuManager::GetInstance()->mTransition               = 8;
                                MenuManager::GetInstance()->GetSubMenu()->mNextMenuId = 6;
                                MenuManager::GetInstance()->GetSubMenu()->Close();
                                MenuManager::GetInstance()->GetMainMenu()->mNextMenuId = 13;
                                MenuManager::GetInstance()->GetMainMenu()->Close();
                            }
                            data_020ddbd8->PlaySound(1);
                        }
                        break;
                    case 1:
                    case 2:
                    case 3:
                    case 4:
                    case 5:
                        if (touch->flags == 1) {
                            mPressed = button;
                            if (mDestination != button) {
                                mDestination  = button;
                                s32 selection = mDestination - 1;
                                cFieldButterfly *field =
                                    static_cast<cFieldButterfly *>(MenuManager::GetInstance()->GetSubMenu());
                                field->mSelection = selection;
                                data_020ddbd8->PlaySound(0);
                            } else if (data_020ddb30->mFlags->Test(mDestination + 91)) {
                                FadeManager::GetInstance()->FadeOut(true, false, false, 15);
                                ++mStep;
                                data_020ddbd8->PlaySound(0);
                            } else {
                                data_020ddbd8->PlaySound(2);
                            }
                        }
                        break;
                }
            }
            break;
        }
        case 19:
            if (!FadeManager::GetInstance()->mFading) {
                mStep = 32;
            }
            break;
        case 32: {
            cBuffer buffer(0);
            buffer.Load(data_020ddb30->Get2DPath("/butterfly/bg/sis193c_mes_bg1_nsc.bin"));
            cNsc file(buffer.mData);
            CopyBgScreen(file, mBg2, mBgChars, mBgPalette, 2, false);
            FadeManager::GetInstance()->FadeIn(true, false, 15);
            ++mStep;
            break;
        }
        case 33:
            if (!FadeManager::GetInstance()->mFading) {
                ++mStep;
            }
            break;
        case 34:
            if (this->HitButton(touch, 6)) {
                if (touch->flags == 1) {
                    mPressed = 6;
                } else if (touch->flags == 4 && mPressed == 6) {
                    if (!data_020ddb30->mFlags->Test(GameData::FLAG_WARP_BY_SKILL)) {
                        s32 count = Inventory::GetInstance()->GetQuantity(ITEM_CONSUMPTION, 16, 1);
                        Inventory::GetInstance()->RemoveItem(ITEM_CONSUMPTION, 16, 1, 1);
                        if (count <= 1) {
                            u8 page, slot;
                            if (ShortcutManager::GetInstance()->Find(&page, &slot, 1, 16)) {
                                ShortcutManager::GetInstance()->Clear(page, slot);
                            }
                        }
                    }
                    data_020ddb30->mFlags->Clear(GameData::FLAG_WARP_BY_SKILL);
                    cMap::GetInstance()->Unload(true);
                    if (MenuManager::GetInstance()->mActiveSkill != -1) {
                        MenuManager::GetInstance()->CancelShortcutSkill(1);
                    }
                    SkillManager::GetInstance()->StopAll();
                    EffectManager::GetInstance()->RemoveAllEffects();
                    data_020ddb08->StorePartyMember(0);
                    data_020ddb08->StorePartyMember(1);
                    data_020ddb08->StorePartyMember(2);
                    data_020ddb08->DeleteAllCharacters();
                    AttackManager::GetInstance()->Clear();
                    FieldCursor::GetInstance()->Reset();
                    CMapScript::GetInstance()->DestroyInstance();
                    Renderer::GetInstance()->DestroyInstance();
                    cTexPixVrmMngr::GetInstance()->DestroyInstance();
                    cTexPltVrmMngr::GetInstance()->DestroyInstance();
                    data_020ddb30->mFieldLoaded = 0;
                    // Destination buttons are numbered from one. The linker folds the -1 into the table address.
                    data_020ddb30->mMapType = *(sDestinations + mDestination - 1);
                    data_020ddb30->mMapNo   = 0;
                    ReturnToFieldMenu();
                    data_020ddbd8->PlaySound(98);
                }
            } else if (this->HitButton(touch, 7)) {
                if (touch->flags == 1) {
                    mPressed = 7;
                } else if (touch->flags == 4 && mPressed == 7) {
                    FadeManager::GetInstance()->FadeOut(true, false, false, 15);
                    ++mStep;
                    data_020ddbd8->PlaySound(1);
                }
            } else {
                mPressed = -1;
            }
            break;
        case 35:
            if (!FadeManager::GetInstance()->mFading) {
                mStep = 16;
            }
            break;
    }
    return result;
}

bool cMainButterfly::HitButton(MenuTouch *touch, u8 index) {
    return sButtons[index].Contains(touch);
}
