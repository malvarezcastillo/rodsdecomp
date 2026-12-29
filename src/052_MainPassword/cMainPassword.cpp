#include "058_FieldDetails/cFieldDetails.hpp"
#include "Graphics/FadeManager.hpp"
#include "Graphics/cG2DCellAnim.hpp"
#include "Item/Inventory.hpp"
#include "Item/cItemDatabase.hpp"
#include "Menu/MenuGraphics.hpp"
#include "Script/LuaScript.hpp"
#include "Sound/SoundManager.hpp"

#include <string.h>

static const MenuRect sButtons[] = {
    {224, 176, 255, 192}, {24, 48, 232, 64}, {24, 64, 232, 80}, {24, 80, 232, 96}, {96, 148, 160, 164},
};

static s32 sEventItems[] = {36, 38, 37};

class cMainPassword : public cFieldMenuMode {
public:
    /* 0020 */ cMessage mMessage;
    /* 0048 */ cBuffer mMessageBuffer;
    /* 0054 */ s32 mUnk_54;
    /* 0058 */ cNtrPltRamBlk mTextPalette;
    /* 0078 */ cNtrBgChrVrmBlk mTextChars;
    /* 009C */ u8 mText[32 * 24 * 32];
    /* 609C */ cNtrObjChrVrmBlk mObjChars;
    /* 60C0 */ cNtrPltRamBlk mObjPalette;
    /* 60E0 */ MenuCells mCells;
    /* 60F8 */ MenuAnimations mAnimations;
    /* 6110 */ cNtrBgScrVrmBlk mBg0;
    /* 613C */ cNtrBgScrVrmBlk mBg1;
    /* 6168 */ cNtrBgScrVrmBlk mBg2;
    /* 6194 */ cNtrBgScrVrmBlk mBg3;
    /* 61C0 */ cNtrBgChrVrmBlk mBgChars[2];
    /* 6208 */ cNtrPltRamBlk mBgPalette;
    /* 6228 */ cG2DCellAnim mIcon;
    /* 6294 */ MenuPalette mPalette;
    /* 62AC */ u8 mUnk_62AC[8];
    /* 62B4 */ s32 mStep;
    /* 62B8 */ s32 mPressed;
    /* 62BC */ s32 mSelection;
    /* 62C0 */ s32 mItemId;
    /* 62C4 */ char mPassword[3][8][8];
    /* 6384 */

    cMainPassword();
    virtual ~cMainPassword();
    virtual void vfunc_08();
    virtual void vfunc_0C();
    virtual void vfunc_10();
    virtual void vfunc_18();
    virtual void vfunc_1C();
    virtual void vfunc_20(s32 arg);
    virtual s32 vfunc_2C(fx32 step);
    virtual s32 vfunc_30();

    virtual u8 vfunc_5C(MenuTouch *touch, u8 result);
    virtual bool vfunc_60(MenuTouch *touch, u8 index);

    void InitGraphics();
    void LoadPalette(cNtrPltRamBlk *block, const char *path);
    void DrawText();
    void DrawButtons();
    void ClearText();
};

static inline s32 PasswordMessageCapacity(GameData *game) {
    // All three calls are present in the original constructor.
    return 64 * game->GetTextCapacityMultiplier() * game->GetTextCapacityMultiplier() * game->GetTextCapacityMultiplier();
}

cMainPassword::cMainPassword() :
    mMessage(PasswordMessageCapacity(data_020ddb30)),
    mMessageBuffer(0) {
    mMenuId                                     = 38;
    mNextMenuId                                 = mMenuId;
    mState                                      = 0;
    MenuManager::GetInstance()->mShowCharacters = false;
    mPressed                                    = -1;
    mItemId                                     = 0;
    memset(mPassword, 0, sizeof(mPassword));
}

cMainPassword::~cMainPassword() {
    this->vfunc_1C();
}

void cMainPassword::InitGraphics() {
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
    G2_SetBG1Control(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0x0800, GX_BG_CHARBASE_0x08000,
                     GX_BG_EXTPLTT_23);
    G2_SetBG1Offset(0, 0);
    G2_SetBG2Priority(2);
    G2_BG2Mosaic(FALSE);
    G2_SetBG2ControlText(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0x1000, GX_BG_CHARBASE_0x10000);
    G2_SetBG3Priority(3);
    G2_BG3Mosaic(FALSE);
    G2_SetBG3ControlText(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0x1800, GX_BG_CHARBASE_0x18000);
    G2_BlendNone();
}

void cMainPassword::vfunc_0C() {
    MenuManager::GetInstance()->GetMainBg()->AllocateScreen(&mBg0, 0, 0, 24, 0, 0, 0, 0);
    MenuManager::GetInstance()->GetMainBg()->AllocateScreen(&mBg1, 1, 0, 24, 0, 0, 2, 1);
    MenuManager::GetInstance()->GetMainBg()->AllocateScreen(&mBg2, 2, 0, 24, 0, 0, 4, 2);
    MenuManager::GetInstance()->GetMainBg()->AllocateScreen(&mBg3, 3, 0, 24, 0, 0, 6, 3);
    MI_CpuClearFast(mText, sizeof(mText));
    mRedraw = true;

    LuaScript script;
    script.Open();
    lua_settop(script.mState, 0);
    script.RunFile("/script/dat/password.lbn");
    for (s32 i = 0; i < 3; ++i) {
        for (s32 j = 0; j < 8; ++j) {
            strcpy(mPassword[i][j], script.GetStringField("%s%d%d", "PASSWORD", i + 1, j + 1));
        }
    }
    script.Close();
}

void cMainPassword::vfunc_10() {
    MI_CpuClear8((void *) HW_BG_PLTT, HW_BG_PLTT_SIZE);
    MI_CpuClear8(G2_GetBG0CharPtr(), 0x6000);
    MI_CpuClear8(G2_GetBG1CharPtr(), 0x6000);
    MI_CpuClear8(G2_GetBG2CharPtr(), 0x6000);
    MI_CpuClear8(G2_GetBG3CharPtr(), 0x6000);
    MI_CpuClear8(G2_GetBG0ScrPtr(), 0x2000);
    MenuManager::GetInstance()->GetMainBg()->AllocateTiles(&mTextChars, 2, 32 * 24);
    {
        MenuCharacters chars;
        chars.Load(data_020ddb30->Get2DPath("/down_menu/cell/sis1505_icon.NCGR"));
        LoadObjChars(MenuManager::GetInstance()->GetMainObj(), &mObjChars, &chars);
        MenuPalette palette;
        palette.Load(data_020ddb30->Get2DPath("/down_menu/cell/sis1505_icon.NCLR"));
        LoadObjPalette(MenuManager::GetInstance()->GetMainObjPalette(), &mObjPalette, &palette);
        mCells.Load(data_020ddb30->Get2DPath("/down_menu/cell/sis1505_icon.NCER"));
        mAnimations.Load(data_020ddb30->Get2DPath("/down_menu/cell/sis1505_icon.NANR"));
        mIcon.Init(mCells.mData, mAnimations.mData, NULL);
        mIcon.SetSequence(52, true);
    }
    cBuffer buffer(0);
    {
        buffer.Load(data_020ddb30->Get2DPath("/down_menu/bg/sis1506_menu_bg_ncl.bin"));
        cNcl palette(buffer.mData);
        s32 size = palette.GetSize();
        MenuManager::GetInstance()->GetMainBgPalette()->Allocate(&mBgPalette, size);
        MI_CpuCopyFast(palette.GetColors(), mBgPalette.GetAddress(), size);
        {
            buffer.Load(data_020ddb30->Get2DPath("/down_menu/bg/sis1506_menu_bg2_ncg.bin"));
            cNcg chars(buffer.mData);
            size = chars.GetSize();
            MenuManager::GetInstance()->GetMainBg()->AllocateChars(&mBgChars[0], 8, size);
            MI_CpuCopyFast(chars.GetTiles(), mBgChars[0].GetAddress(), size);
            buffer.Load(data_020ddb30->Get2DPath("/down_menu/bg/sis1506_menu_bg2_nsc.bin"));
            cNsc file(buffer.mData);
            CopyBgScreen(file, mBg3, mBgChars[0], mBgPalette, 3, false);
        }
        buffer.Load(data_020ddb30->Get2DPath("/down_menu/bg/sis1508_stat_bg_ncg.bin"));
        cNcg chars(buffer.mData);
        size = chars.GetSize();
        MenuManager::GetInstance()->GetMainBg()->AllocateChars(&mBgChars[1], 4, size);
        MI_CpuCopyFast(chars.GetTiles(), mBgChars[1].GetAddress(), size);
    }
    if (data_020ddb30->mProgress < 1400) {
        {
            buffer.Load(data_020ddb30->Get2DPath("/down_menu/bg/sis151e_stka_bg1_nsc.bin"));
            cNsc file(buffer.mData);
            CopyBgScreen(file, mBg2, mBgChars[1], mBgPalette, 2, false);
        }
        MenuManager::GetInstance()->mFieldTextId = 39;
        mStep                                    = 0;
    } else {
        buffer.Load(data_020ddb30->Get2DPath("/down_menu/bg/sis1535_pas1_bg1_nsc.bin"));
        cNsc file(buffer.mData);
        CopyBgScreen(file, mBg2, mBgChars[1], mBgPalette, 2, false);
        MenuManager::GetInstance()->mFieldTextId = 40;
        mStep                                    = 16;
    }
    this->LoadPalette(&mTextPalette, data_020ddb30->GetLocalizedPath("font.NCLR", 0));
    mMessageBuffer.func_02040528(data_020ddb30->GetLocalizedPath("msg_password.msg", 0));
    mMessage.SetData(mMessageBuffer.mData);
    mMessage.SetMessage(0, 0);
    mMessage.mLineSpacing = 4;
    u16 *map              = (u16 *) mBg1.GetAddress();
    u16 tile              = mTextChars.GetTileOffset(1) | (mTextPalette.mFirstPalette << 12);
    for (u16 i = 0; i < 32 * 24; ++i) {
        map[i] = i + tile;
    }
}

void cMainPassword::vfunc_08() {
    if (mState != 0) {
        return;
    }
    this->InitGraphics();
    this->vfunc_0C();
    this->vfunc_10();
    mPressed   = -1;
    mSelection = -1;
    mState     = 6;
}

s32 cMainPassword::vfunc_2C(fx32 step) {
    switch (mState) {
        case 0:
            this->vfunc_08();
            break;
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 9:
            break;
        case 7:
            mState = 8;
            break;
        case 8:
            return 60;
        case 10: {
            s32 id            = MenuManager::GetInstance()->GetSubMenu()->mNextMenuId;
            MenuManager *menu = MenuManager::GetInstance();
            menu->LoadMenu(true, id);
            MenuManager::GetInstance()->GetSubMenu()->mState = 0;
            MenuManager::GetInstance()->GetSubMenu()->vfunc_08();
            MenuManager::GetInstance()->GetSubMenu()->mState  = 5;
            MenuManager::GetInstance()->GetMainMenu()->mState = 5;
            MenuManager::GetInstance()->mUnk_E9C              = 5;
            FadeManager::GetInstance()->FadeIn(false, true, 2);
            static_cast<cFieldDetails *>(MenuManager::GetInstance()->GetSubMenu())->Refresh();
            break;
        }
    }
    mIcon.Tick(FX32_ONE);
    return 35;
}

s32 cMainPassword::vfunc_30() {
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

void cMainPassword::LoadPalette(cNtrPltRamBlk *block, const char *path) {
    LoadMainPalette(block, path);
}

void cMainPassword::DrawText() {
    mMessage.SetMessage(1);
    this->DrawMessage(mText, 32, 1, &mMessage, false, 10, 2, 0, 0);
    if (mStep >= 0 && mStep < 16) {
        mMessage.SetMessage(0);
        this->DrawMessage(mText, 32, 1, &mMessage, false, 32, 64, 0, 0);
    }
    if (mStep >= 16 && mStep < 32) {
        for (s32 i = 0; i < 3; ++i) {
            s32 id = sEventItems[i];
            if (Inventory::GetInstance()->GetQuantity(ITEM_EVENT, id, 1) > 0) {
                mMessage.Format(cItemDatabase::GetInstance()->GetItem(ITEM_EVENT, id)->GetName());
                this->DrawMessage(mText, 32, 0, &mMessage, false, 32, 51 + i * 16, 0, 0);
            } else {
                mMessage.SetMessage(3);
                this->DrawMessage(mText, 32, 0, &mMessage, false, 32, 51 + i * 16, 0, 0);
            }
        }
        mMessage.SetMessage(1);
        s32 offset = 0;
        // Both language paths use the same offset in the original.
        if (data_020ddb30->mLanguage == 1) {
            offset = 0;
        }
        this->DrawMessage(mText, 32, 0, &mMessage, false, offset + 98, 152, 0, 0);
    }
    if (mStep >= 32 && mStep < 48) {
        if (data_020ddb30->mLanguage != 1) {
            for (s32 i = 0; i < 8; ++i) {
                mMessage.Format(mPassword[mSelection][i]);
                this->DrawMessage(mText, 32, 1, &mMessage, false, 67 + i * 16, 43, 0, 0);
            }
        }
        s32 x       = 0;
        s32 y       = 0;
        s32 message = 5;
        if (data_020ddb30->mLanguage == 1) {
            x       = -18;
            y       = -36;
            message = 5 + mSelection;
        }
        mMessage.SetMessage(message);
        this->DrawMessage(mText, 32, 1, &mMessage, false, x + 48, y + 80, 0, 0);
    }
    if (mStep >= 16 && mStep < 48) {
        mMessage.SetMessage(2);
        this->DrawMessage(mText, 32, 0, &mMessage, false, 10, 178, 0, 0);
    }
}

void cMainPassword::DrawButtons() {
    if (mStep >= 0 && mStep < 16) {
        DrawMainAnimation(mIcon, 228, 160, mObjChars, mObjPalette, 1);
    }
    if (mStep >= 16 && mStep < 32) {
        u8 sequence = mPressed == 4 ? 92 : 91;
        DrawMainCell(&mCells, &mAnimations, 96, 148, mObjChars, mObjPalette, 1, sequence, 0);
        if (mSelection != -1) {
            u8 palette = mObjPalette.mFirstPalette;
            u16 tile   = mObjChars.mTileOffset;
            MenuManager::GetInstance()->GetMainOam()->DrawCell(&mCells, &mAnimations, 24, 48 + mSelection * 16, tile, palette,
                                                               1, 137, 0);
        }
    }
    if (mStep >= 16 && mStep < 48) {
        u8 sequence = mPressed == 0 ? 1 : 0;
        DrawMainCell(&mCells, &mAnimations, 224, 176, mObjChars, mObjPalette, 1, sequence, 0);
    }
}

void cMainPassword::ClearText() {
    MI_CpuClearFast(mText, sizeof(mText));
}

void cMainPassword::vfunc_20(s32 arg) {
    if (mState == 5 || mState == 6) {
        MI_CpuCopyFast(MenuManager::GetInstance()->GetMainOam()->mObjects, (void *) HW_OAM, HW_OAM_SIZE);
        MI_CpuCopyFast(mText, mTextChars.GetAddress(), sizeof(mText));
        MenuManager::GetInstance()->GetMainOam()->Clear();
    }
}

void cMainPassword::vfunc_18() {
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
    MenuManager::GetInstance()->GetMainBg()->FreeChars(&mBgChars[0]);
    MenuManager::GetInstance()->GetMainBg()->FreeChars(&mBgChars[1]);
    MenuManager::GetInstance()->GetMainBgPalette()->FreePalette(&mTextPalette);
    MenuManager::GetInstance()->GetMainBgPalette()->FreePalette(&mBgPalette);
    MenuManager::GetInstance()->GetMainBg()->FreeScreen(&mBg0);
    MenuManager::GetInstance()->GetMainBg()->FreeScreen(&mBg1);
    MenuManager::GetInstance()->GetMainBg()->FreeScreen(&mBg2);
    MenuManager::GetInstance()->GetMainBg()->FreeScreen(&mBg3);
    mPalette.Free();
    GX_SetVisiblePlane(GX_PLANEMASK_NONE);
}

void cMainPassword::vfunc_1C() {
    if (this != NULL) {
        this->vfunc_18();
    }
}

u8 cMainPassword::vfunc_5C(MenuTouch *touch, u8 result) {
    s32 button;
    u32 i;
    MenuManager *menu = MenuManager::GetInstance();
    switch (mStep) {
        case 0:
            ++mStep;
            break;
        case 1:
            if (touch->flags & 1) {
                menu->mUnk_EAC                                         = 1;
                menu->mUnk_E9C                                         = 8;
                MenuManager::GetInstance()->GetMainMenu()->mNextMenuId = 11;
                MenuManager::GetInstance()->GetMainMenu()->vfunc_48();
                MenuManager::GetInstance()->GetSubMenu()->mNextMenuId = 1;
                MenuManager::GetInstance()->GetSubMenu()->vfunc_48();
                data_020ddbd8->PlaySound(0);
            }
            break;
        case 16: {
            cBuffer buffer(0);
            buffer.Load(data_020ddb30->Get2DPath("/down_menu/bg/sis1535_pas1_bg1_nsc.bin"));
            cNsc file(buffer.mData);
            CopyBgScreen(file, mBg2, mBgChars[1], mBgPalette, 2, false);
            MenuManager::GetInstance()->mFieldTextId = 40;
            mPressed                                 = -1;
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
            button = -1;
            if (touch->flags) {
                for (i = 0; i <= 4; ++i) {
                    if (this->vfunc_60(touch, i)) {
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
                            menu->mUnk_EAC                                         = 1;
                            menu->mUnk_E9C                                         = 8;
                            MenuManager::GetInstance()->GetMainMenu()->mNextMenuId = 11;
                            MenuManager::GetInstance()->GetMainMenu()->vfunc_48();
                            MenuManager::GetInstance()->GetSubMenu()->mNextMenuId = 1;
                            MenuManager::GetInstance()->GetSubMenu()->vfunc_48();
                            data_020ddbd8->PlaySound(1);
                        }
                        break;
                    case 1:
                    case 2:
                    case 3:
                        if (touch->flags == 1) {
                            s32 selection = button - 1;
                            s32 id        = sEventItems[selection];
                            if (Inventory::GetInstance()->GetQuantity(ITEM_EVENT, id, 1) > 0) {
                                mPressed   = button;
                                mSelection = selection;
                                data_020ddbd8->PlaySound(0);
                                mItemId = id;
                                MenuManager::GetInstance()->SetDetailItem(ITEM_EVENT, id, 0);
                                MenuManager::GetInstance()->mUnk_EA0 = 3;
                                MenuManager::GetInstance()->mItemId  = id;
                                if (MenuManager::GetInstance()->GetSubMenu()->mMenuId != 6) {
                                    MenuManager::GetInstance()->GetMainMenu()->mState     = 10;
                                    MenuManager::GetInstance()->GetSubMenu()->mNextMenuId = 6;
                                    MenuManager::GetInstance()->GetSubMenu()->mState      = 8;
                                    MenuManager::GetInstance()->mUnk_E9C                  = 10;
                                    FadeManager::GetInstance()->FadeOut(false, true, false, 2);
                                } else {
                                    MenuManager::GetInstance()->GetSubMenu()->mRedraw = true;
                                    static_cast<cFieldDetails *>(MenuManager::GetInstance()->GetSubMenu())->Refresh();
                                }
                            } else {
                                data_020ddbd8->PlaySound(2);
                            }
                        }
                        break;
                    case 4:
                        if (touch->flags == 1) {
                            mPressed = button;
                        } else if (touch->flags == 4 && mPressed == button && mSelection != -1) {
                            s32 id               = sEventItems[mSelection];
                            Inventory *inventory = Inventory::GetInstance();
                            if (inventory->GetQuantity(ITEM_EVENT, id, 1) > 0) {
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
            buffer.Load(data_020ddb30->Get2DPath("/down_menu/bg/sis1536_pas2_bg1_nsc.bin"));
            cNsc file(buffer.mData);
            CopyBgScreen(file, mBg2, mBgChars[1], mBgPalette, 2, false);
            FadeManager::GetInstance()->FadeIn(true, false, 15);
            mPressed = -1;
            ++mStep;
            break;
        }
        case 33:
            if (!FadeManager::GetInstance()->mFading) {
                ++mStep;
            }
            break;
        case 34: {
            button = -1;
            if (touch->flags) {
                for (i = 0; i <= 4; ++i) {
                    if (this->vfunc_60(touch, i)) {
                        button = i;
                        break;
                    }
                }
            }
            if (button == -1) {
                mPressed = -1;
            } else if (button == 0) {
                if (touch->flags == 1) {
                    mPressed = button;
                } else if (touch->flags == 4 && mPressed == button) {
                    FadeManager::GetInstance()->FadeOut(true, false, false, 15);
                    ++mStep;
                    data_020ddbd8->PlaySound(1);
                }
            }
            break;
        }
        case 35:
            if (!FadeManager::GetInstance()->mFading) {
                mStep = 16;
            }
            break;
    }
    return result;
}

bool cMainPassword::vfunc_60(MenuTouch *touch, u8 index) {
    return sButtons[index].Contains(touch);
}
