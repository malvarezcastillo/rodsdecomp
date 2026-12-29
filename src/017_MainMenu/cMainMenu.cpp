#include "053_FieldMenu/cFieldMenu.hpp"
#include "Character/cAction.hpp"
#include "Effect/EffectManager.hpp"
#include "Graphics/cG2DCellAnim.hpp"
#include "Item/Inventory.hpp"
#include "Menu/MenuGraphics.hpp"
#include "Menu/MenuInput.hpp"
#include "Menu/MenuMotion.hpp"
#include "Network/Network.hpp"
#include "Script/CFlag.hpp"
#include "Sound/SoundManager.hpp"
#include "System/cFile.hpp"

#include <stdio.h>

static const MenuRect sButtons[] = {
    {160, 64, 255, 87},   {160, 96, 255, 119},  {160, 128, 255, 151}, {160, 64, 255, 87},   {160, 96, 255, 119},
    {160, 128, 255, 151}, {160, 64, 255, 87},   {160, 96, 255, 119},  {160, 128, 255, 151}, {160, 64, 255, 87},
    {160, 96, 255, 119},  {224, 176, 255, 192}, {8, 88, 48, 168},     {56, 88, 96, 168},    {104, 88, 144, 168},
    {152, 24, 175, 47},   {176, 24, 199, 47},   {200, 24, 223, 47},   {224, 24, 247, 47},
};

struct JobOffsets {
    /* 00 */ s8 offsets[34][2];
    /* 44 */
};

static const JobOffsets sJobOffsets = {{
    {3, -1}, {3, -2}, {4, -1}, {4, -1}, {3, -1}, {3, -1}, {4, -1}, {2, -2}, {4, -1}, {2, -2}, {3, -1}, {1, -2},
    {1, -2}, {3, -2}, {2, -2}, {3, -2}, {1, -1}, {2, -1}, {3, -1}, {3, -1}, {3, -1}, {2, -1}, {3, -1}, {3, -1},
    {3, -1}, {3, -1}, {3, -1}, {3, -1}, {3, -1}, {3, -2}, {3, -1}, {3, -1}, {1, -1}, {3, -1},
}};

static const PaletteTiming sPaletteTiming = {{11, 9, 9, 9, 35, 9, 9, 9}};

class cMainMenu : public cFieldMenuMode {
public:
    /* 0020 */ cMainMenu *mSelf;
    /* 0024 */ bool mMultiplayer;
    /* 0025 */ bool mShowNotices;
    /* 0028 */ s32 mBlinkTimer;
    /* 002C */ u8 mPaletteFrame;
    /* 002E */ u16 mFrameTimer;
    /* 0030 */ cMessage mMessage;
    /* 0058 */ cBuffer mBuffer;
    /* 0064 */ u8 mUnk_64;
    /* 0068 */ cNtrPltRamBlk mTextPalette;
    /* 0088 */ cNtrBgChrVrmBlk mTextChars;
    /* 00AC */ u8 mText[32 * 24 * 32];
    /* 60AC */ cNtrObjChrVrmBlk mUnk_60AC;
    /* 60D0 */ cNtrPltRamBlk mUnk_60D0;
    /* 60F0 */ cNtrObjChrVrmBlk mObjChars;
    /* 6114 */ cNtrPltRamBlk mObjPalette;
    /* 6134 */ MenuCells mCells;
    /* 614C */ MenuAnimations mAnimations;
    /* 6164 */ cG2DCellAnim mIcon;
    /* 61D0 */ cNtrBgScrVrmBlk mBg1;
    /* 61FC */ cNtrBgScrVrmBlk mBg2;
    /* 6228 */ cNtrBgScrVrmBlk mBg3;
    /* 6254 */ cNtrBgChrVrmBlk mBgChars;
    /* 6278 */ cNtrBgChrVrmBlk mBg2Chars;
    /* 629C */ cNtrPltRamBlk mBgPalette;
    /* 62BC */ MenuPalette mPalette;
    /* 62D4 */ u16 *mPaletteAddress;
    /* 62D8 */ u8 mCurrentPalette;
    /* 62D9 */ u8 mPanelSequence;
    /* 62DA */ u8 mMotionSlot;
    /* 62DC */ MenuMotion mMotion;
    /* 655C */ bool mSlidingIn;
    /* 655E */ MenuFade mFade;
    /* 65A8 */

    cMainMenu();
    virtual ~cMainMenu();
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
    void DrawNotices(u8 page);
    void UpdateLevelEffect(u8 slot);
    void ClearText();
    u8 HandleCharacter(MenuTouch *touch, u8 result);
    u8 HandleItems(MenuTouch *touch, u8 result);
    u8 HandleQuest(MenuTouch *touch, u8 result);
    u8 HandleSettings(MenuTouch *touch, u8 result);
    void SelectCharacter(u8 slot);
    void SetPaletteFrame(u8 frame);
    void SlidePanel(bool out);
    void UpdatePanel();

    bool IsRemote() {
        bool remote = false;
        if (mMultiplayer) {
            if (MenuManager::GetInstance()->GetCharacterSlot() != this->GetLocalId()) {
                remote = true;
            }
        }
        return remote;
    }

    bool IsMultiplayer() {
        bool multi = false;
        if (Multiplayer::GetInstance()) {
            multi = true;
            if (Multiplayer::GetInstance()->mMode != 1 && Multiplayer::GetInstance()->mMode != 2) {
                multi = false;
            }
        }
        return multi;
    }

    s32 GetLocalId() {
        s32 local = 0;
        if (Multiplayer::GetInstance()) {
            local = Multiplayer::GetInstance()->GetLocalId();
        }
        return local;
    }

    s16 GetPanelOffset() {
        s16 offset = 0;
        if (mMotion.mSlots[mMotionSlot].type == 4) {
            offset = mMotion.mSlots[mMotionSlot].x;
        }
        return offset;
    }

    BOOL IsDead(cCharacter *character) {
        return character->mStats.mSettings.mBits.mUnk_02 ? TRUE : FALSE;
    }
};

cMainMenu::cMainMenu() :
    mMessage(40 * data_020ddb30->GetTextCapacityMultiplier()),
    mBuffer(0),
    mFade(0, 1) {
    mSelf                                       = this;
    mMenuId                                     = 11;
    mNextMenuId                                 = 11;
    mState                                      = 0;
    mFrameTimer                                 = 0;
    mPaletteFrame                               = 0;
    mMultiplayer                                = false;
    mShowNotices                                = false;
    mBlinkTimer                                 = 0;
    mPanelSequence                              = 0;
    mMotionSlot                                 = 0;
    mSlidingIn                                  = false;
    MenuManager::GetInstance()->mShowCharacters = true;
    MenuManager::GetInstance()->func_02061f24(1);
    MenuManager::GetInstance()->mUnk_EBB = false;
    MenuManager *menu                    = MenuManager::GetInstance();
    menu->mPartyEnabled[0]               = 1;
    menu->mPartyEnabled[1]               = 1;
    menu->mPartyEnabled[2]               = 1;
    MenuManager::GetInstance()->func_0206170c(0);
    MenuManager::GetInstance()->mCharacterSource = 0;
}

cMainMenu::~cMainMenu() {
    this->vfunc_1C();
}

void cMainMenu::InitGraphics() {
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
    G2_SetBG2Priority(3);
    G2_BG2Mosaic(FALSE);
    G2_SetBG2ControlText(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0x0800, GX_BG_CHARBASE_0x10000);
    G2_SetBG3Priority(2);
    G2_BG3Mosaic(FALSE);
    G2_SetBG3ControlText(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0x1000, GX_BG_CHARBASE_0x14000);
    G2_BlendNone();
    G2_SetBlendAlpha(GX_BLEND_PLANEMASK_BG0,
                     GX_BLEND_PLANEMASK_BG1 | GX_BLEND_PLANEMASK_BG2 | GX_BLEND_PLANEMASK_BG3 | GX_BLEND_PLANEMASK_OBJ |
                         GX_BLEND_PLANEMASK_BD,
                     0, 0);
}

void cMainMenu::vfunc_0C() {
    MenuManager::GetInstance()->GetMainBg()->AllocateScreen(&mBg1, 1, 0, 24, 0, 0, 0, 0);
    MenuManager::GetInstance()->GetMainBg()->AllocateScreen(&mBg2, 2, 0, 24, 0, 0, 4, 1);
    MenuManager::GetInstance()->GetMainBg()->AllocateScreen(&mBg3, 3, 0, 24, 0, 0, 5, 2);
    MI_CpuClearFast(mText, sizeof(mText));
    mRedraw = true;
}

void cMainMenu::vfunc_10() {
    MI_CpuClear8((void *) HW_BG_PLTT, HW_BG_PLTT_SIZE);
    MenuManager::GetInstance()->GetMainBg()->AllocateTiles(&mTextChars, 2, 32 * 24);
    cFile::ChangeDir(data_020ddb30->Get2DPath("/down_menu/cell"));
    {
        MenuCharacters file;
        file.Load("sis1506_menu_ic.NCGR");
        LoadObjChars(MenuManager::GetInstance()->GetMainObj(), &mObjChars, &file);
    }
    {
        MenuPalette file;
        file.Load("sis1506_menu_ic.NCLR");
        LoadObjPalette(MenuManager::GetInstance()->GetMainObjPalette(), &mObjPalette, &file);
        mPalette.Load("sis1505_anim.NCLR");
        mPaletteAddress = (u16 *) HW_OBJ_PLTT;
        mPaletteAddress += (mObjPalette.mFirstPalette + 1) * 16;
        mCurrentPalette = 8;
    }
    mCells.Load("sis1506_menu_ic.NCER");
    mAnimations.Load("sis1506_menu_ic.NANR");
    mIcon.Init(mCells.mData, mAnimations.mData, NULL);
    mIcon.SetSequence(8, true);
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
        buffer.Load("sis1506_menu_bg1_nsc.bin");
        cNsc file(buffer.mData);
        CopyBgScreen(file, mBg3, mBgChars, mBgPalette, 3, false);
    }
    this->LoadPalette(&mTextPalette, data_020ddb30->GetLocalizedPath("font.NCLR", 0));
    if (!mBuffer.mData) {
        mBuffer.func_02040528(data_020ddb30->GetLocalizedPath("msg_multiPlay.msg", 0));
        mMessage.SetData(mBuffer.mData);
        mMessage.SetMessage(0);
        mUnk_64 = 0;
        this->ResetText();
        mMessage.mLineSpacing = 4;
    }
    InitTextMap(mBg1, mTextChars, mTextPalette, 1);
}

void cMainMenu::vfunc_08() {
    JobOffsets offsets = sJobOffsets;
    if (mState != 0) {
        return;
    }
    this->InitGraphics();
    this->vfunc_0C();
    this->vfunc_10();
    if (MenuManager::GetInstance()->mUnk_EB9) {
        mMultiplayer = true;
        MenuManager::GetInstance()->func_02062994();
    }
    if (MenuManager::GetInstance()->mCharacterSource != 0) {
        MenuManager::GetInstance()->SetCharacterSlot(0);
    }
    if (this->IsMultiplayer()) {
        s32 id = this->GetLocalId();
        MenuManager::GetInstance()->SetCharacterSlot(id);
    }
    for (s32 i = 0; i < 3; ++i) {
        cCharacter *character = data_020ddb08->GetCharacter(i);
        if (!character) {
            continue;
        }
        CharacterAppearance appearance = character->GetAppearance();
        cCharacter *preview            = data_020ddb08->CreateCharacter(i + 29, appearance, 0, true);
        if (preview) {
            cVecFx32 position;
            cVecFx32 offset;
            data_020ddbbc->ScreenToWorld((u16) (36 + i * 46), 156, &position, 136);
            preview->SetPosition(position);
            preview->SetAlpha(0);
            s32 job = appearance.mJob;
            data_020ddbbc->ScreenToWorld((u16) (i * 44 + offsets.offsets[job][0] + 36),
                                         (u16) (i + 156 + offsets.offsets[job][1]), &offset, 136);
            offset.Subtract(position);
            if (i == 1) {
                offset.x += 16;
                offset.z -= 33;
            } else if (i == 2) {
                offset.x += 53;
                offset.z -= 49;
            }
            preview->mUnk_1D4.x = offset.x;
            preview->mUnk_1D4.y = offset.y;
            preview->mUnk_1D4.z = offset.z;
            if (i == MenuManager::GetInstance()->GetCharacterSlot() && !this->IsDead(character)) {
                preview->func_0204be30(0, FX32_ONE);
            }
            data_020ddb08->CopyConditions(i, i + 29);
        }
        this->UpdateLevelEffect(i);
        if (this->IsDead(character) == true) {
            if (EffectManager::GetInstance()->GetEffect(i + 61)) {
                EffectManager::GetInstance()->RemoveEffect(i + 61);
            }
            EffectParams params;
            cVecFx32 pos(0, 0x30B, 0);
            params.Init();
            params.mId     = 256;
            params.mUnk_10 = 0x800;
            params.mFlags  = 0x1000;
            params.mUnk_0C = 0x731;
            EffectManager::GetInstance()->AttachEffect(i + 61, &params, i + 29, pos, 0, 0, 0, 0);
            cEffect *effect = EffectManager::GetInstance()->GetEffect(i + 61);
            if (effect) {
                effect->mAlpha = 0;
            }
        }
    }
    mState  = 6;
    u8 slot = MenuManager::GetInstance()->GetCharacterSlot();
    data_020ddb08->GetCharacter(slot)->mStats.mConditions.RefreshStats();
    MenuManager::GetInstance()->func_02061f24(1);
    MenuManager::GetInstance()->GetSubMenu()->mRedraw = true;
    mFade.Start(8, 16, 15, 10);
    mFade.Start(2, 16, 5, 25);
    mMotionSlot = mMotion.MoveXFor(4, 120, -8, 15, 0, true);
    this->UpdatePanel();
}

s32 cMainMenu::vfunc_2C(fx32 step) {
    switch (mState) {
        case 0:
            this->vfunc_08();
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
            MenuManager *menu = MenuManager::GetInstance();
            mIcon.Tick(FX32_ONE);
            menu->func_020629ec();
            if (++mBlinkTimer == 40) {
                mShowNotices ^= 1;
                mBlinkTimer = 0;
            }
            mFade.Update();
            s16 alpha = 16;
            if (mFade.mLayers[1].mFrames) {
                alpha = mFade.mLayers[1].mAlpha;
                for (s32 i = 0; i < 3; ++i) {
                    cEffect *effect = EffectManager::GetInstance()->GetEffect(i + 61);
                    if (effect) {
                        effect->mAlpha = 0;
                    }
                }
            }
            if (alpha != 0 && alpha > 6) {
                alpha *= 2;
                for (s32 i = 0; i < 3; ++i) {
                    cCharacter *character = data_020ddb08->GetCharacter(i + 29);
                    if (character) {
                        character->SetAlpha(alpha >= 31 ? 31 : alpha);
                        u8 effectId = character->mEffectId;
                        if (effectId != 0xFF) {
                            cEffect *attached = EffectManager::GetInstance()->GetEffect(effectId);
                            attached->mAlpha  = alpha >= 31 ? 31 : alpha;
                        }
                        cEffect *effect = EffectManager::GetInstance()->GetEffect(i + 61);
                        if (effect) {
                            effect->mAlpha = alpha >= 31 ? 31 : alpha;
                        }
                    }
                }
            }
            mMotion.Update(FX32_ONE);
            if (!mSlidingIn && mMotion.mSlots[1].type == 1) {
                if (menu->GetMainPage() == 0) {
                    if (menu->GetCharacterSlot() != this->GetLocalId()) {
                        menu->SetMainPage(1);
                    }
                }
                this->UpdatePanel();
                this->SlidePanel(false);
            }
            break;
    }
    return 11;
}

s32 cMainMenu::vfunc_30() {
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

void cMainMenu::LoadPalette(cNtrPltRamBlk *block, const char *path) {
    LoadMainPalette(block, path);
}

void cMainMenu::DrawText() {
    char text[128];
    MenuManager::GetInstance()->SetMenuMessage(65);
    this->DrawMessage(mText, 32, 1, &MenuManager::GetInstance()->mMenuMessage, false, 10, 2, 0, 0);
    {
        MenuManager *source = MenuManager::GetInstance();
        MenuManager *menu   = MenuManager::GetInstance();
        menu->SetMenuMessage(source->GetMainPage());
        this->DrawMessage(mText, 32, 1, &MenuManager::GetInstance()->mMenuMessage, false, 10, 38, 0, 0);
    }
    {
        MenuManager *source = MenuManager::GetInstance();
        MenuManager *menu   = MenuManager::GetInstance();
        menu->SetMenuMessage(source->GetMainPage() + 223);
        this->DrawMessage(mText, 32, 0, &MenuManager::GetInstance()->mMenuMessage, false, 10, 178, 0, 0);
    }
    if (this->IsMultiplayer()) {
        MenuManager::GetInstance()->DrawTime(&mMessage, mText, 32);
        DrawMainCell(&mCells, &mAnimations, 190, 0, mObjChars, mObjPalette, 2, 19, 0);
    } else {
        sprintf(text, "%9d Z", Inventory::GetInstance()->mZeny);
        this->DrawString(mText, 32, 0, text, 188, 6, 1, 0);
    }
    if (mMotion.mSlots[mMotionSlot].type == 4) {
        return;
    }
    switch (MenuManager::GetInstance()->GetMainPage()) {
        case 0: {
            MenuManager *menu;

            {
                menu = MenuManager::GetInstance();
                menu->SetMenuMessage(113);
                s32 y = MenuManager::GetInstance()->GetButtonState(0);
                menu  = MenuManager::GetInstance();
                this->DrawMessage(mText, 32, 0, &menu->mMenuMessage, false, 170, 70 + (s16) y, 256, 192, 0, 0);
            }
            {
                menu = MenuManager::GetInstance();
                menu->SetMenuMessage(118);
                s32 y = MenuManager::GetInstance()->GetButtonState(1);
                menu  = MenuManager::GetInstance();
                this->DrawMessage(mText, 32, 0, &menu->mMenuMessage, false, 170, 102 + (s16) y, 256, 192, 0, 0);
            }
            {
                menu = MenuManager::GetInstance();
                menu->SetMenuMessage(117);
                s32 y = MenuManager::GetInstance()->GetButtonState(2);
                menu  = MenuManager::GetInstance();
                this->DrawMessage(mText, 32, 0, &menu->mMenuMessage, false, 170, 134 + (s16) y, 256, 192, 0, 0);
            }
            break;
        }
        case 1: {
            bool remote = this->IsRemote();
            {
                MenuManager::GetInstance()->SetMenuMessage(116);
                s16 y;
                if (remote) {
                    y = 0;
                } else {
                    y = MenuManager::GetInstance()->GetButtonState(3);
                }
                this->DrawMessage(mText, 32, 0, &MenuManager::GetInstance()->mMenuMessage, false, 170, 70 + (s16) y, 256, 192,
                                  0, 0);
            }
            {
                MenuManager::GetInstance()->SetMenuMessage(119);
                s16 y;
                if (remote) {
                    y = 0;
                } else {
                    y = MenuManager::GetInstance()->GetButtonState(4);
                }
                this->DrawMessage(mText, 32, 0, &MenuManager::GetInstance()->mMenuMessage, false, 170, 102 + (s16) y, 256, 192,
                                  0, 0);
            }
            {
                MenuManager::GetInstance()->SetMenuMessage(121);
                s16 y;
                if (remote) {
                    y = 0;
                } else {
                    y = MenuManager::GetInstance()->GetButtonState(5);
                }
                this->DrawMessage(mText, 32, 0, &MenuManager::GetInstance()->mMenuMessage, false, 170, 134 + (s16) y, 256, 192,
                                  0, 0);
            }
            break;
        }
        case 2: {
            {
                MenuManager::GetInstance()->SetMenuMessage(123);
                s32 y = MenuManager::GetInstance()->GetButtonState(6);
                this->DrawMessage(mText, 32, 0, &MenuManager::GetInstance()->mMenuMessage, false, 170, 70 + (s16) y, 256, 192,
                                  0, 0);
            }
            {
                s16 y;
                if (data_020ddb30->mProgress < 500) {
                    y = 0;
                } else {
                    y = MenuManager::GetInstance()->GetButtonState(7);
                }
                MenuManager::GetInstance()->SetMenuMessage(122);
                this->DrawMessage(mText, 32, 0, &MenuManager::GetInstance()->mMenuMessage, false, 170, 102 + (s16) y, 256, 192,
                                  0, 0);
            }
            {
                MenuManager::GetInstance()->SetMenuMessage(124);
                s32 y = MenuManager::GetInstance()->GetButtonState(8);
                this->DrawMessage(mText, 32, 0, &MenuManager::GetInstance()->mMenuMessage, false, 170, 134 + (s16) y, 256, 192,
                                  0, 0);
            }
            break;
        }
        case 3: {
            {
                MenuManager::GetInstance()->SetMenuMessage(125);
                s32 y = MenuManager::GetInstance()->GetButtonState(9);
                this->DrawMessage(mText, 32, 0, &MenuManager::GetInstance()->mMenuMessage, false, 170, 70 + (s16) y, 256, 192,
                                  0, 0);
            }
            {
                s16 y;
                if (data_020ddb30->mFlags->Test(4007)) {
                    y = 0;
                } else {
                    y = MenuManager::GetInstance()->GetButtonState(10);
                }
                MenuManager::GetInstance()->SetMenuMessage(126);
                this->DrawMessage(mText, 32, 0, &MenuManager::GetInstance()->mMenuMessage, false, 170, 102 + (s16) y, 256, 192,
                                  0, 0);
            }
            break;
        }
    }
}

void cMainMenu::DrawButtons() {
    s16 offset   = this->GetPanelOffset();
    s32 priority = 3;
    switch (MenuManager::GetInstance()->GetMainPage()) {
        case 0: {
            {
                u8 palette        = mObjPalette.mFirstPalette;
                u16 tile          = mObjChars.mTileOffset;
                MenuManager *menu = MenuManager::GetInstance();
                menu->GetMainOam()->DrawCell(&mCells, &mAnimations, 152 + offset, 40, tile, palette, 3, mPanelSequence, 0);
            }
            priority = 2;
            {
                MenuButtonSequence sequence = GetButtonSequence(0, MAIN_MENU_BUTTON, MAIN_MENU_BUTTON_DOWN);
                s32 y                       = MenuManager::GetInstance()->GetButtonState(0);
                u8 palette                  = mObjPalette.mFirstPalette;
                u16 tile                    = mObjChars.mTileOffset;
                MenuManager::GetInstance()->GetMainOam()->DrawCell(&mCells, &mAnimations, 160 + offset, 60 + (s16) y, tile,
                                                                   palette, 2, sequence, 0);
            }
            {
                MenuButtonSequence sequence = GetButtonSequence(1, MAIN_MENU_BUTTON, MAIN_MENU_BUTTON_DOWN);
                s32 y                       = MenuManager::GetInstance()->GetButtonState(1);
                u8 palette                  = mObjPalette.mFirstPalette;
                u16 tile                    = mObjChars.mTileOffset;
                MenuManager::GetInstance()->GetMainOam()->DrawCell(&mCells, &mAnimations, 160 + offset, 92 + (s16) y, tile,
                                                                   palette, 2, sequence, 0);
            }
            {
                MenuButtonSequence sequence = GetButtonSequence(2, MAIN_MENU_BUTTON, MAIN_MENU_BUTTON_DOWN);
                s32 y                       = MenuManager::GetInstance()->GetButtonState(2);
                u8 palette                  = mObjPalette.mFirstPalette;
                u16 tile                    = mObjChars.mTileOffset;
                MenuManager::GetInstance()->GetMainOam()->DrawCell(&mCells, &mAnimations, 160 + offset, 124 + (s16) y, tile,
                                                                   palette, 2, sequence, 0);
            }
            break;
        }
        case 1: {
            {
                u8 palette        = mObjPalette.mFirstPalette;
                u16 tile          = mObjChars.mTileOffset;
                MenuManager *menu = MenuManager::GetInstance();
                menu->GetMainOam()->DrawCell(&mCells, &mAnimations, 152 + offset, 40, tile, palette, 3, mPanelSequence, 0);
            }
            priority    = 2;
            bool remote = this->IsRemote();
            {
                u8 sequence;
                s16 y;
                if (remote) {
                    sequence = MAIN_MENU_BUTTON_DISABLED;
                    y        = 0;
                } else {
                    sequence = GetButtonSequence(3, MAIN_MENU_BUTTON, MAIN_MENU_BUTTON_DOWN);
                    y        = MenuManager::GetInstance()->GetButtonState(3);
                }
                u8 palette = mObjPalette.mFirstPalette;
                u16 tile   = mObjChars.mTileOffset;
                MenuManager::GetInstance()->GetMainOam()->DrawCell(&mCells, &mAnimations, 160 + offset, 60 + (s16) y, tile,
                                                                   palette, 2, sequence, 0);
            }
            {
                u8 sequence;
                s16 y;
                if (remote) {
                    sequence = MAIN_MENU_BUTTON_DISABLED;
                    y        = 0;
                } else {
                    sequence = GetButtonSequence(4, MAIN_MENU_BUTTON, MAIN_MENU_BUTTON_DOWN);
                    y        = MenuManager::GetInstance()->GetButtonState(4);
                }
                u8 palette = mObjPalette.mFirstPalette;
                u16 tile   = mObjChars.mTileOffset;
                MenuManager::GetInstance()->GetMainOam()->DrawCell(&mCells, &mAnimations, 160 + offset, 92 + (s16) y, tile,
                                                                   palette, 2, sequence, 0);
            }
            {
                u8 sequence;
                s16 y;
                if (remote) {
                    sequence = MAIN_MENU_BUTTON_DISABLED;
                    y        = 0;
                } else {
                    sequence = GetButtonSequence(5, MAIN_MENU_BUTTON, MAIN_MENU_BUTTON_DOWN);
                    y        = MenuManager::GetInstance()->GetButtonState(5);
                }
                u8 palette = mObjPalette.mFirstPalette;
                u16 tile   = mObjChars.mTileOffset;
                MenuManager::GetInstance()->GetMainOam()->DrawCell(&mCells, &mAnimations, 160 + offset, 124 + (s16) y, tile,
                                                                   palette, 2, sequence, 0);
            }
            break;
        }
        case 2: {
            {
                u8 palette        = mObjPalette.mFirstPalette;
                u16 tile          = mObjChars.mTileOffset;
                MenuManager *menu = MenuManager::GetInstance();
                menu->GetMainOam()->DrawCell(&mCells, &mAnimations, 152 + offset, 40, tile, palette, 3, mPanelSequence, 0);
            }
            priority = 2;
            {
                MenuButtonSequence sequence = GetButtonSequence(6, MAIN_MENU_BUTTON, MAIN_MENU_BUTTON_DOWN);
                s32 y                       = MenuManager::GetInstance()->GetButtonState(6);
                u8 palette                  = mObjPalette.mFirstPalette;
                u16 tile                    = mObjChars.mTileOffset;
                MenuManager::GetInstance()->GetMainOam()->DrawCell(&mCells, &mAnimations, 160 + offset, 60 + (s16) y, tile,
                                                                   palette, 2, sequence, 0);
            }
            {
                u8 sequence;
                s16 y;
                if (data_020ddb30->mProgress >= 500) {
                    sequence = GetButtonSequence(7, MAIN_MENU_BUTTON, MAIN_MENU_BUTTON_DOWN);
                    y        = MenuManager::GetInstance()->GetButtonState(7);
                } else {
                    sequence = MAIN_MENU_BUTTON_DISABLED;
                    y        = 0;
                }
                u8 palette = mObjPalette.mFirstPalette;
                u16 tile   = mObjChars.mTileOffset;
                MenuManager::GetInstance()->GetMainOam()->DrawCell(&mCells, &mAnimations, 160 + offset, 92 + (s16) y, tile,
                                                                   palette, 2, sequence, 0);
            }
            {
                MenuButtonSequence sequence = GetButtonSequence(8, MAIN_MENU_BUTTON, MAIN_MENU_BUTTON_DOWN);
                s32 y                       = MenuManager::GetInstance()->GetButtonState(8);
                u8 palette                  = mObjPalette.mFirstPalette;
                u16 tile                    = mObjChars.mTileOffset;
                MenuManager::GetInstance()->GetMainOam()->DrawCell(&mCells, &mAnimations, 160 + offset, 124 + (s16) y, tile,
                                                                   palette, 2, sequence, 0);
            }
            break;
        }
        case 3: {
            {
                u8 palette        = mObjPalette.mFirstPalette;
                u16 tile          = mObjChars.mTileOffset;
                MenuManager *menu = MenuManager::GetInstance();
                menu->GetMainOam()->DrawCell(&mCells, &mAnimations, 152 + offset, 40, tile, palette, 3, mPanelSequence, 0);
            }
            priority = 2;
            {
                MenuButtonSequence sequence = GetButtonSequence(9, MAIN_MENU_BUTTON, MAIN_MENU_BUTTON_DOWN);
                s32 y                       = MenuManager::GetInstance()->GetButtonState(9);
                u8 palette                  = mObjPalette.mFirstPalette;
                u16 tile                    = mObjChars.mTileOffset;
                MenuManager::GetInstance()->GetMainOam()->DrawCell(&mCells, &mAnimations, 160 + offset, 60 + (s16) y, tile,
                                                                   palette, 2, sequence, 0);
            }
            {
                u8 sequence;
                s16 y;
                if (data_020ddb30->mFlags->Test(4007)) {
                    sequence = MAIN_MENU_BUTTON_DISABLED;
                    y        = 0;
                } else {
                    sequence = GetButtonSequence(10, MAIN_MENU_BUTTON, MAIN_MENU_BUTTON_DOWN);
                    y        = MenuManager::GetInstance()->GetButtonState(10);
                }
                u8 palette = mObjPalette.mFirstPalette;
                u16 tile   = mObjChars.mTileOffset;
                MenuManager::GetInstance()->GetMainOam()->DrawCell(&mCells, &mAnimations, 160 + offset, 92 + (s16) y, tile,
                                                                   palette, 2, sequence, 0);
            }
            break;
        }
    }
    s32 back = MenuManager::GetInstance()->GetButtonState(11) ? 7 : 6;
    DrawMainCell(&mCells, &mAnimations, 224, 176, mObjChars, mObjPalette, priority, (u8) back, 0);
    if (mShowNotices) {
        this->DrawNotices(MenuManager::GetInstance()->GetMainPage());
    }
    u8 x                 = MenuManager::GetInstance()->GetCharacterSlot() * 48 + 8;
    PaletteTiming timing = sPaletteTiming;
    if (++mFrameTimer >= timing.frames[mPaletteFrame]) {
        mFrameTimer = 0;
        if (++mPaletteFrame >= 8) {
            mPaletteFrame = 0;
        }
    }
    this->SetPaletteFrame(mPaletteFrame);
    if (!mFade.IsActive()) {
        DrawMainAnimation(mIcon, x, 88, mObjChars, mObjPalette, 1);
    }
}

void cMainMenu::DrawNotices(u8 page) {
    s16 offset = this->GetPanelOffset();
    switch (page) {
        case 0: {
            s32 local             = this->GetLocalId();
            cCharacter *character = data_020ddb08->GetCharacter(local);
            if (character->mStats.mBaseLevelsGained) {
                u8 palette = mObjPalette.mFirstPalette;
                u16 tile   = mObjChars.mTileOffset;
                s32 y      = MenuManager::GetInstance()->GetButtonState(0) ? 69 : 68;
                MenuManager::GetInstance()->GetMainOam()->DrawCell(&mCells, &mAnimations, 240 + offset, y, tile, palette, 1, 9,
                                                                   0);
            }
            if (character->mId == this->GetLocalId() && character->mStats.mJobLevelsGained) {
                u8 palette = mObjPalette.mFirstPalette;
                u16 tile   = mObjChars.mTileOffset;
                s32 y      = MenuManager::GetInstance()->GetButtonState(1) ? 101 : 100;
                MenuManager::GetInstance()->GetMainOam()->DrawCell(&mCells, &mAnimations, 240 + offset, y, tile, palette, 1, 9,
                                                                   0);
            }
            break;
        }
        case 1: {
            bool remote = this->IsRemote();
            if (MenuManager::GetInstance()->mUnk_EC9 || MenuManager::GetInstance()->mUnk_ECA) {
                s16 y;
                if (remote) {
                    y = 0;
                } else {
                    y = MenuManager::GetInstance()->GetButtonState(3);
                }
                DrawMainCell(&mCells, &mAnimations, 240 + offset, 68 + y, mObjChars, mObjPalette, 1, 9, 0);
            }
            if (MenuManager::GetInstance()->mUnk_ECA) {
                s16 y;
                if (remote) {
                    y = 0;
                } else {
                    y = MenuManager::GetInstance()->GetButtonState(4);
                }
                DrawMainCell(&mCells, &mAnimations, 240 + offset, 100 + y, mObjChars, mObjPalette, 1, 9, 0);
            }
            if (MenuManager::GetInstance()->mUnk_ECB) {
                s16 y;
                if (remote) {
                    y = 0;
                } else {
                    y = MenuManager::GetInstance()->GetButtonState(5);
                }
                DrawMainCell(&mCells, &mAnimations, 240 + offset, 132 + y, mObjChars, mObjPalette, 1, 9, 0);
            }
            break;
        }
        case 2:
        case 3:
            break;
    }
}

void cMainMenu::UpdateLevelEffect(u8 slot) {
    cCharacter *character = data_020ddb08->GetCharacter(slot);
    if (!character) {
        return;
    }
    if (slot != this->GetLocalId()) {
        static_cast<cCell3DCharacter *>(data_020ddb08->GetCharacter(slot + 29))->func_0204fab8();
        return;
    }
    if (character->mStats.mBaseLevelsGained || character->mStats.mJobLevelsGained) {
        cCell3DCharacter *preview = static_cast<cCell3DCharacter *>(data_020ddb08->GetCharacter(slot + 29));
        preview->ClearEffect();
        u8 id = preview->func_0204f8c0(0, 0, 0, 0, 0, 0);
        if (id != 0xFF) {
            EffectManager::GetInstance()->GetEffect(id)->mAlpha = 0;
        }
    } else {
        static_cast<cCell3DCharacter *>(data_020ddb08->GetCharacter(slot + 29))->func_0204fab8();
    }
}

void cMainMenu::ClearText() {
    MI_CpuClearFast(mText, sizeof(mText));
}

void cMainMenu::vfunc_20(s32 arg) {
    if (mState == 5 || mState == 6) {
        MI_CpuCopyFast(MenuManager::GetInstance()->GetMainOam()->mObjects, (void *) HW_OAM, HW_OAM_SIZE);
        MI_CpuCopyFast(mText, mTextChars.GetAddress(), sizeof(mText));
        MenuManager::GetInstance()->GetMainOam()->Clear();
    }
}

void cMainMenu::vfunc_18() {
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
    menu->GetMainObj()->FreeChars(&mUnk_60AC);
    menu->GetMainObj()->FreeChars(&mObjChars);
    menu->GetMainObjPalette()->FreePalette(&mUnk_60D0);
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
    data_020ddb08->func_02057260(1);
    GX_SetVisiblePlane(GX_PLANEMASK_NONE);
}

void cMainMenu::vfunc_1C() {
    if (mSelf) {
        this->vfunc_18();
        for (s32 i = 0; i < 3; ++i) {
            cCharacter *character = data_020ddb08->GetCharacter(i + 29);
            if (character) {
                u8 effect = character->mEffectId;
                if (effect != 0xFF) {
                    EffectManager::GetInstance()->RemoveEffect(effect);
                }
                data_020ddb08->DeleteCharacter(i + 29);
            }
            if (EffectManager::GetInstance()->GetEffect(i + 61)) {
                EffectManager::GetInstance()->RemoveEffect(i + 61);
            }
        }
        mSelf = NULL;
    }
}

void cMainMenu::vfunc_58() {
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
        MenuManager::GetInstance()->SetButtonState(8, 1, 0);
        MenuManager::GetInstance()->SetButtonState(9, 1, 0);
        MenuManager::GetInstance()->SetButtonState(10, 1, 0);
        MenuManager::GetInstance()->SetButtonState(11, 1, 0);
        MenuManager::GetInstance()->SetButtonState(19, 1, 0);
    }
}

u8 cMainMenu::vfunc_5C(MenuTouch *touch, u8 result) {
    if (this->IsMultiplayer() && MenuManager::GetInstance()->mUnk_EF8 == 0) {
        MenuManager::GetInstance()->func_02062be8();
        return result;
    }
    if (mFade.IsActive()) {
        return result;
    }
    if (mMotion.mSlots[mMotionSlot].type == 4) {
        return result;
    }
    if (this->vfunc_60(touch, 11)) {
        if ((touch->flags & 1) && !(touch->flags & 2)) {
            MenuManager::GetInstance()->SetButtonState(11, 1, 1);
            MenuManager::GetInstance()->mPressedButton = 11;
            result                                     = 1;
        }
        if ((touch->flags & 4) && MenuManager::GetInstance()->mPressedButton == 11) {
            MenuManager::GetInstance()->SetButtonState(11, 1, 0);
            if (MenuManager::GetInstance()->mUnk_EB9) {
                MenuManager::GetInstance()->func_02062be8();
                data_020ddbd8->PlaySound(1);
                return result;
            }
            ReturnToFieldMenu();
            data_020ddbd8->PlaySound(1);
        }
    }
    for (s32 i = 0; i < 4; ++i) {
        if (i == 0) {
            if (MenuManager::GetInstance()->GetCharacterSlot() != this->GetLocalId()) {
                continue;
            }
        }
        if (this->vfunc_60(touch, i + 15)) {
            if ((touch->flags & 1) && !(touch->flags & 2)) {
                MenuManager::GetInstance()->SetButtonState(i + 15, 1, 1);
                MenuManager::GetInstance()->mPressedButton = i + 15;
                result                                     = 1;
            }
            if ((touch->flags & 4) && MenuManager::GetInstance()->mPressedButton == i + 15) {
                MenuManager::GetInstance()->ClearButtons();
                MenuManager::GetInstance()->SetButtonState(i + 15, 1, 0);
                if (mMultiplayer && i > 1) {
                    data_020ddbd8->PlaySound(2);
                    break;
                }
                if (i == MenuManager::GetInstance()->GetMainPage()) {
                    data_020ddbd8->PlaySound(2);
                    break;
                }
                MenuManager::GetInstance()->SetMainPage(i);
                this->UpdatePanel();
                data_020ddbd8->PlaySound(0);
            }
        }
    }
    switch (MenuManager::GetInstance()->GetMainPage()) {
        case 0:
            result = this->HandleCharacter(touch, result);
            break;
        case 1:
            result = this->HandleItems(touch, result);
            break;
        case 2:
            result = this->HandleQuest(touch, result);
            break;
        case 3:
            result = this->HandleSettings(touch, result);
            break;
    }
    for (s32 i = 0; i < 3; ++i) {
        if (this->vfunc_60(touch, i + 12)) {
            if ((touch->flags & 1) && !(touch->flags & 2)) {
                MenuManager::GetInstance()->mPressedButton = i + 12;
                result                                     = 1;
            }
            if ((touch->flags & 4) && MenuManager::GetInstance()->mPressedButton == i + 12) {
                if (data_020ddb08->GetCharacter(i)) {
                    if (this->IsMultiplayer() && i != this->GetLocalId()) {
                        data_020ddbd8->PlaySound(2);
                    } else {
                        this->SelectCharacter(i);
                    }
                }
            }
        }
    }
    return result;
}

u8 cMainMenu::HandleCharacter(MenuTouch *touch, u8 result) {
    if (this->vfunc_60(touch, 0)) {
        if ((touch->flags & 1) && !(touch->flags & 2)) {
            MenuManager::GetInstance()->SetButtonState(0, 1, 1);
            MenuManager::GetInstance()->mPressedButton = 0;
            result                                     = 1;
        }
        if ((touch->flags & 4) && MenuManager::GetInstance()->mPressedButton == 0) {
            MenuManager::GetInstance()->ClearButtons();
            MenuManager::GetInstance()->SetButtonState(0, 1, 0);
            MenuManager::GetInstance()->mUnk_E9C                   = 8;
            MenuManager::GetInstance()->GetMainMenu()->mNextMenuId = 12;
            MenuManager::GetInstance()->GetMainMenu()->vfunc_48();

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
            MenuManager::GetInstance()->ClearButtons();
            MenuManager::GetInstance()->SetButtonState(1, 1, 0);
            MenuManager::GetInstance()->mUnk_E9C                   = 8;
            MenuManager::GetInstance()->GetMainMenu()->mNextMenuId = 16;
            MenuManager::GetInstance()->GetMainMenu()->vfunc_48();
            MenuManager::GetInstance()->GetSubMenu()->mNextMenuId = 6;
            MenuManager::GetInstance()->GetSubMenu()->vfunc_48();

            data_020ddbd8->PlaySound(0);
        }
    }
    if (this->vfunc_60(touch, 2)) {
        if ((touch->flags & 1) && !(touch->flags & 2)) {
            MenuManager::GetInstance()->SetButtonState(2, 1, 1);
            MenuManager::GetInstance()->mPressedButton = 2;
            result                                     = 1;
        }
        if ((touch->flags & 4) && MenuManager::GetInstance()->mPressedButton == 2) {
            MenuManager::GetInstance()->ClearButtons();
            MenuManager::GetInstance()->SetButtonState(2, 1, 0);
            MenuManager::GetInstance()->mUnk_E9C                  = 8;
            MenuManager::GetInstance()->GetSubMenu()->mNextMenuId = 2;
            MenuManager::GetInstance()->GetSubMenu()->vfunc_48();
            MenuManager::GetInstance()->GetMainMenu()->mNextMenuId = 14;
            MenuManager::GetInstance()->GetMainMenu()->vfunc_48();

            data_020ddbd8->PlaySound(0);
        }
    }
    return result;
}

u8 cMainMenu::HandleItems(MenuTouch *touch, u8 result) {
    bool remote = this->IsRemote();
    if (this->vfunc_60(touch, 3)) {
        if ((touch->flags & 1) && !(touch->flags & 2)) {
            MenuManager::GetInstance()->SetButtonState(3, 1, 1);
            MenuManager::GetInstance()->mPressedButton = 3;
            result                                     = 1;
        }
        if ((touch->flags & 4) && MenuManager::GetInstance()->mPressedButton == 3) {
            MenuManager::GetInstance()->ClearButtons();
            MenuManager::GetInstance()->SetButtonState(3, 1, 0);
            if (remote) {
                data_020ddbd8->PlaySound(2);
                return 1;
            }
            MenuManager::GetInstance()->mUnk_E9C                  = 8;
            MenuManager::GetInstance()->GetSubMenu()->mNextMenuId = 6;
            MenuManager::GetInstance()->GetSubMenu()->vfunc_48();
            MenuManager::GetInstance()->GetMainMenu()->mNextMenuId = 13;
            MenuManager::GetInstance()->GetMainMenu()->vfunc_48();

            data_020ddbd8->PlaySound(0);
        }
    }
    if (this->vfunc_60(touch, 4)) {
        if ((touch->flags & 1) && !(touch->flags & 2)) {
            MenuManager::GetInstance()->SetButtonState(4, 1, 1);
            MenuManager::GetInstance()->mPressedButton = 4;
            result                                     = 1;
        }
        if ((touch->flags & 4) && MenuManager::GetInstance()->mPressedButton == 4) {
            MenuManager::GetInstance()->ClearButtons();
            MenuManager::GetInstance()->SetButtonState(4, 1, 0);
            if (remote) {
                data_020ddbd8->PlaySound(2);
                return 1;
            }
            MenuManager::GetInstance()->mUnk_E9C                   = 8;
            MenuManager::GetInstance()->GetMainMenu()->mNextMenuId = 17;
            MenuManager::GetInstance()->GetMainMenu()->vfunc_48();

            data_020ddbd8->PlaySound(0);
        }
    }
    if (this->vfunc_60(touch, 5)) {
        if ((touch->flags & 1) && !(touch->flags & 2)) {
            MenuManager::GetInstance()->SetButtonState(5, 1, 1);
            MenuManager::GetInstance()->mPressedButton = 5;
            result                                     = 1;
        }
        if ((touch->flags & 4) && MenuManager::GetInstance()->mPressedButton == 5) {
            MenuManager::GetInstance()->ClearButtons();
            MenuManager::GetInstance()->SetButtonState(5, 1, 0);
            if (remote) {
                data_020ddbd8->PlaySound(2);
                return 1;
            }
            MenuManager::GetInstance()->mUnk_E9C                  = 8;
            MenuManager::GetInstance()->GetSubMenu()->mNextMenuId = 6;
            MenuManager::GetInstance()->GetSubMenu()->vfunc_48();
            MenuManager::GetInstance()->GetMainMenu()->mNextMenuId = 20;
            MenuManager::GetInstance()->GetMainMenu()->vfunc_48();

            data_020ddbd8->PlaySound(0);
        }
    }
    return result;
}

u8 cMainMenu::HandleQuest(MenuTouch *touch, u8 result) {
    if (this->vfunc_60(touch, 6)) {
        if ((touch->flags & 1) && !(touch->flags & 2)) {
            MenuManager::GetInstance()->SetButtonState(6, 1, 1);
            MenuManager::GetInstance()->mPressedButton = 6;
            result                                     = 1;
        }
        if ((touch->flags & 4) && MenuManager::GetInstance()->mPressedButton == 6) {
            MenuManager::GetInstance()->ClearButtons();
            MenuManager::GetInstance()->SetButtonState(6, 1, 0);
            MenuManager::GetInstance()->mUnk_E9C                  = 8;
            MenuManager::GetInstance()->GetSubMenu()->mNextMenuId = 4;
            MenuManager::GetInstance()->GetSubMenu()->vfunc_48();
            MenuManager::GetInstance()->GetMainMenu()->mNextMenuId = 22;
            MenuManager::GetInstance()->GetMainMenu()->vfunc_48();
            MenuManager::GetInstance()->mQuestView = 0;
            data_020ddbd8->PlaySound(0);
        }
    }
    if (this->vfunc_60(touch, 7)) {
        if ((touch->flags & 1) && !(touch->flags & 2)) {
            MenuManager::GetInstance()->SetButtonState(7, 1, 1);
            MenuManager::GetInstance()->mPressedButton = 7;
            result                                     = 1;
        }
        if ((touch->flags & 4) && MenuManager::GetInstance()->mPressedButton == 7) {
            if (data_020ddb30->mProgress >= 500) {
                MenuManager::GetInstance()->ClearButtons();
                MenuManager::GetInstance()->SetButtonState(7, 1, 0);
                MenuManager::GetInstance()->mUnk_E9C                  = 8;
                MenuManager::GetInstance()->GetSubMenu()->mNextMenuId = 5;
                MenuManager::GetInstance()->GetSubMenu()->vfunc_48();
                MenuManager::GetInstance()->GetMainMenu()->mNextMenuId = 23;
                MenuManager::GetInstance()->GetMainMenu()->vfunc_48();

                data_020ddbd8->PlaySound(0);
            } else {
                data_020ddbd8->PlaySound(2);
            }
        }
    }
    if (this->vfunc_60(touch, 8)) {
        if ((touch->flags & 1) && !(touch->flags & 2)) {
            MenuManager::GetInstance()->SetButtonState(8, 1, 1);
            MenuManager::GetInstance()->mPressedButton = 8;
            result                                     = 1;
        }
        if ((touch->flags & 4) && MenuManager::GetInstance()->mPressedButton == 8) {
            MenuManager::GetInstance()->ClearButtons();
            MenuManager::GetInstance()->SetButtonState(8, 1, 0);
            MenuManager::GetInstance()->mUnk_E9C                  = 8;
            MenuManager::GetInstance()->GetSubMenu()->mNextMenuId = 7;
            MenuManager::GetInstance()->GetSubMenu()->vfunc_48();
            MenuManager::GetInstance()->GetMainMenu()->mNextMenuId = 38;
            MenuManager::GetInstance()->GetMainMenu()->vfunc_48();

            data_020ddbd8->PlaySound(0);
        }
    }
    return result;
}

u8 cMainMenu::HandleSettings(MenuTouch *touch, u8 result) {
    if (this->vfunc_60(touch, 9)) {
        if ((touch->flags & 1) && !(touch->flags & 2)) {
            MenuManager::GetInstance()->SetButtonState(9, 1, 1);
            MenuManager::GetInstance()->mPressedButton = 9;
            result                                     = 1;
        }
        if ((touch->flags & 4) && MenuManager::GetInstance()->mPressedButton == 9) {
            MenuManager::GetInstance()->ClearButtons();
            MenuManager::GetInstance()->SetButtonState(9, 1, 0);
            MenuManager::GetInstance()->mUnk_E9C                  = 8;
            MenuManager::GetInstance()->GetSubMenu()->mNextMenuId = 1;
            MenuManager::GetInstance()->GetSubMenu()->vfunc_48();
            MenuManager::GetInstance()->GetMainMenu()->mNextMenuId = 31;
            MenuManager::GetInstance()->GetMainMenu()->vfunc_48();

            data_020ddbd8->PlaySound(0);
        }
    }
    if (this->vfunc_60(touch, 10)) {
        if ((touch->flags & 1) && !(touch->flags & 2)) {
            MenuManager::GetInstance()->SetButtonState(10, 1, 1);
            MenuManager::GetInstance()->mPressedButton = 10;
            result                                     = 1;
        }
        if ((touch->flags & 4) && MenuManager::GetInstance()->mPressedButton == 10) {
            if (data_020ddb30->mFlags->Test(4007)) {
                data_020ddbd8->PlaySound(2);
            } else {
                MenuManager::GetInstance()->ClearButtons();
                MenuManager::GetInstance()->SetButtonState(10, 1, 0);
                MenuManager::GetInstance()->mUnk_E9C                  = 8;
                MenuManager::GetInstance()->GetSubMenu()->mNextMenuId = 1;
                MenuManager::GetInstance()->GetSubMenu()->vfunc_48();
                MenuManager::GetInstance()->GetMainMenu()->mNextMenuId = 32;
                MenuManager::GetInstance()->GetMainMenu()->vfunc_48();

                data_020ddbd8->PlaySound(0);
            }
        }
    }
    return result;
}

bool cMainMenu::vfunc_60(MenuTouch *touch, u8 index) {
    return HitMenuButton(sButtons, touch, index);
}

bool cMainMenu::vfunc_64(MenuTouch *touch, u8 index) {
    return CancelMenuButton(*this, sButtons, touch, index);
}

void cMainMenu::SelectCharacter(u8 slot) {
    MenuManager *menu = MenuManager::GetInstance();
    if (slot == menu->GetCharacterSlot()) {
        return;
    }
    u8 old              = menu->GetCharacterSlot() + 29;
    cCharacter *preview = data_020ddb08->GetCharacter(old);
    if (preview) {
        preview->func_0204be30(1, FX32_ONE);
    }
    menu->SetCharacterSlot(slot);
    u8 current = menu->GetCharacterSlot() + 29;
    preview    = data_020ddb08->GetCharacter(current);
    if (preview) {
        u8 id = menu->GetCharacterSlot();
        if (!this->IsDead(data_020ddb08->GetCharacter(id))) {
            preview->func_0204be30(0, FX32_ONE);
        }
    }
    MenuManager::GetInstance()->GetSubMenu()->mRedraw = true;
    menu->func_02061f24(1);
    if (MenuManager::GetInstance()->GetSubMenu()->mMenuId == 1) {
        cFieldMenu *field = dynamic_cast<cFieldMenu *>(MenuManager::GetInstance()->GetSubMenu());
        if (field) {
            field->UploadFace();
        }
    }
    this->SlidePanel(true);
    data_020ddbd8->PlaySound(0);
}

void cMainMenu::SetPaletteFrame(u8 frame) {
    if (mCurrentPalette != frame) {
        mCurrentPalette = frame;
        MI_CpuCopy8((u8 *) mPalette.mData->pRawData + mCurrentPalette * 32, mPaletteAddress, 18);
    }
}

void cMainMenu::SlidePanel(bool out) {
    if (out) {
        mMotionSlot = mMotion.MoveX(4, 0, 16, 128, 1, false);
        mSlidingIn  = false;
    } else {
        mMotionSlot = mMotion.MoveX(4, 128, -16, 0, 1, true);
        mSlidingIn  = true;
    }
}

void cMainMenu::UpdatePanel() {
    bool self = true;
    if (MenuManager::GetInstance()->GetCharacterSlot() != this->GetLocalId()) {
        self = false;
    }
    switch (MenuManager::GetInstance()->GetMainPage()) {
        case 0:
            if (mMultiplayer) {
                mPanelSequence = 17;
            } else {
                mPanelSequence = 0;
            }
            break;
        case 1:
            if (mMultiplayer) {
                mPanelSequence = 18;
            } else if (!self) {
                mPanelSequence = 14;
            } else {
                mPanelSequence = 1;
            }
            break;
        case 2:
            if (!self) {
                mPanelSequence = 15;
            } else {
                mPanelSequence = 2;
            }
            break;
        case 3:
            if (!self) {
                mPanelSequence = 16;
            } else {
                mPanelSequence = 3;
            }
            break;
    }
}
