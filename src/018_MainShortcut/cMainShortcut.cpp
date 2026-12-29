#include "Graphics/FadeManager.hpp"
#include "Graphics/cG2DCellAnim.hpp"
#include "Graphics/cNtrPack.hpp"
#include "Item/cItemDatabase.hpp"
#include "Menu/MenuGraphics.hpp"
#include "Menu/MenuInput.hpp"
#include "Menu/ShortcutManager.hpp"
#include "Network/Network.hpp"
#include "Skill/cSkillDatabase.hpp"
#include "Sound/SoundManager.hpp"
#include "System/cFile.hpp"

#include <stdio.h>

extern u16 data_020c515c[];
extern u16 data_020c4ce8[];

static const PaletteTiming sPaletteTiming = {{11, 9, 9, 9, 35, 9, 9, 9}};

static char sBackground2[] = "sis1519_sck2_bg1";
static char sBackground1[] = "sis1518_sck1_bg1";
static char sBackground3[] = "sis151a_sck3_bg1";

static const MenuRect sButtons[] = {
    {224, 176, 255, 192}, {6, 100, 53, 123},    {202, 100, 249, 123}, {88, 96, 111, 119},   {112, 96, 135, 119},
    {136, 96, 159, 119},  {160, 96, 183, 119},  {28, 140, 51, 163},   {52, 140, 75, 163},   {76, 140, 99, 163},
    {100, 140, 123, 163}, {148, 140, 171, 163}, {172, 140, 195, 163}, {196, 140, 219, 163}, {220, 140, 243, 163},
};

static const char *sBackgrounds[] = {
    sBackground1,
    sBackground2,
    sBackground3,
};

class cMainShortcut : public cFieldMenuMode {
public:
    struct Icon {
        /* 00 */ cNtrObjChrVrmBlk mChars;
        /* 24 */ cNtrPltRamBlk mPalette;
        /* 44 */ MenuCells mCells;
        /* 5C */ MenuAnimations mAnimations;
        /* 74 */ bool mLoaded;
        /* 78 */
    };

    /* 0020 */ cMainShortcut *mSelf;
    /* 0024 */ cNtrPack mPacks[3][4];
    /* 0294 */ u8 mUnk_294;
    /* 0295 */ u8 mUnk_295;
    /* 0296 */ bool mNotice;
    /* 0297 */ u8 mSelection;
    /* 0298 */ u8 mPaletteFrame;
    /* 029A */ u16 mFrameTimer;
    /* 029C */ cMessage mSkillMessage;
    /* 02C4 */ cBuffer mSkillBuffer;
    /* 02D0 */ cMessage mItemMessage;
    /* 02F8 */ cBuffer mItemBuffer;
    /* 0304 */ u8 mUnk_304;
    /* 0308 */ cNtrPltRamBlk mTextPalette;
    /* 0328 */ cNtrBgChrVrmBlk mTextChars;
    /* 034C */ u8 mText[32 * 24 * 32];
    /* 634C */ cNtrObjChrVrmBlk mObjChars;
    /* 6370 */ cNtrPltRamBlk mObjPalette;
    /* 6390 */ MenuCells mCells;
    /* 63A8 */ MenuAnimations mAnimations;
    /* 63C0 */ cG2DCellAnim mCursor;
    /* 642C */ Icon mIcons[3][4];
    /* 69CC */ cNtrObjChrVrmBlk mDigitChars;
    /* 69F0 */ cNtrPltRamBlk mDigitPalette;
    /* 6A10 */ MenuCells mDigitCells;
    /* 6A28 */ MenuAnimations mDigitAnimations;
    /* 6A40 */ cNtrBgScrVrmBlk mBg0;
    /* 6A6C */ cNtrBgScrVrmBlk mBg1;
    /* 6A98 */ cNtrBgScrVrmBlk mBg2;
    /* 6AC4 */ cNtrBgScrVrmBlk mBg3;
    /* 6AF0 */ cNtrBgChrVrmBlk mBgChars;
    /* 6B14 */ cNtrBgChrVrmBlk mBg2Chars;
    /* 6B38 */ cNtrPltRamBlk mBgPalette;
    /* 6B58 */ MenuPalette mPalette;
    /* 6B70 */ u16 *mPaletteAddress;
    /* 6B74 */ u8 mCurrentPalette;
    /* 6B78 */

    cMainShortcut();
    virtual ~cMainShortcut();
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
    void DrawNotice();
    void DrawCursor();
    void SetPaletteFrame(u8 frame);
    void DrawShortcutName(u8 page, u8 slot);
    void LoadIcons();
    void ReloadIcons();
    void FreeIcons();
    void ShowNotice();
    void HideNotice();
    void OpenSlot();
    void ClearSlot();
    void SelectSlot(s32 row, s32 slot);
};

cMainShortcut::cMainShortcut() :
    mSkillMessage(40 * data_020ddb30->GetTextCapacityMultiplier()),
    mSkillBuffer(0),
    mItemMessage(40 * data_020ddb30->GetTextCapacityMultiplier()),
    mItemBuffer(0) {
    mSelf                                       = this;
    mMenuId                                     = 14;
    mNextMenuId                                 = 14;
    mState                                      = 0;
    mFrameTimer                                 = 0;
    mPaletteFrame                               = 0;
    mUnk_294                                    = 0;
    mUnk_295                                    = 0;
    mNotice                                     = false;
    MenuManager::GetInstance()->mShowCharacters = false;
}

cMainShortcut::~cMainShortcut() {
    this->vfunc_1C();
}

void cMainShortcut::InitGraphics() {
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

void cMainShortcut::vfunc_0C() {
    MenuManager::GetInstance()->GetMainBg()->AllocateScreen(&mBg1, 1, 0, 24, 0, 0, 0, 1);
    MenuManager::GetInstance()->GetMainBg()->AllocateScreen(&mBg2, 2, 0, 24, 0, 0, 5, 2);
    MenuManager::GetInstance()->GetMainBg()->AllocateScreen(&mBg3, 3, 0, 24, 0, 0, 4, 3);
    MI_CpuClearFast(mText, sizeof(mText));
    mRedraw = true;
}

void cMainShortcut::vfunc_10() {
    MenuManager *menu = MenuManager::GetInstance();
    MI_CpuClear8((void *) HW_BG_PLTT, HW_BG_PLTT_SIZE);
    menu->GetMainBg()->AllocateTiles(&mTextChars, 2, 32 * 24);
    cFile::ChangeDir(data_020ddb30->Get2DPath("/down_menu/cell"));
    {
        MenuCharacters file;
        file.Load("sis151d_short_ic.NCGR");
        LoadObjChars(menu->GetMainObj(), &mObjChars, &file);
    }
    {
        MenuPalette file;
        file.Load("sis1505_icon.NCLR");
        menu->GetMainObjPalette()->AllocatePalettes(&mObjPalette, 3);
        MI_CpuCopyFast(file.mData->pRawData, mObjPalette.GetAddress(), 3 * 32);
        mPalette.Load("sis1505_anim.NCLR");
        mPaletteAddress = (u16 *) HW_OBJ_PLTT;
        mPaletteAddress += (mObjPalette.mFirstPalette + 1) * 16;
        mCurrentPalette = 8;
    }
    mCells.Load("sis151d_short_ic.NCER");
    mAnimations.Load("sis151d_short_ic.NANR");
    mCursor.Init(mCells.mData, mAnimations.mData, NULL);
    mCursor.SetSequence(2, true);
    cFile::ChangeDir(data_020ddb30->Get2DPath("/down_menu/effect"));
    {
        MenuCharacters file;
        file.Load("sis1503_count.NCGR");
        menu->GetMainObj()->AllocateTiles(&mDigitChars, 20, 0);
        MI_CpuCopyFast(file.mData->pRawData, mDigitChars.GetAddress(), 20 * 32);
    }
    {
        MenuPalette file;
        file.Load("sis1503_count.NCLR");
        LoadObjPalette(menu->GetMainObjPalette(), &mDigitPalette, &file);
    }
    mDigitCells.Load("sis1503_count.NCER");
    mDigitAnimations.Load("sis1503_count.NANR");
    this->LoadIcons();
    cFile::ChangeDir(data_020ddb30->Get2DPath("/down_menu/bg"));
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
        CopyMainBgChars(mBg2Chars, file, 4);
    }
    mUnk_295 = 1;
    {
        buffer.Load("sis1506_menu_bg2_nsc.bin");
        cNsc file(buffer.mData);
        CopyBgScreen(file, mBg2, mBg2Chars, mBgPalette, 2, false);
    }
    {
        char name[256];
        sprintf(name, "%s_nsc.bin", sBackgrounds[ShortcutManager::GetInstance()->GetCurrentPage()]);
        buffer.Load(name);
        cNsc file(buffer.mData);
        CopyBgScreen(file, mBg3, mBgChars, mBgPalette, 3, false);
    }
    this->LoadPalette(&mTextPalette, data_020ddb30->GetLocalizedPath("font.NCLR", 0));
    if (!mSkillBuffer.mData) {
        mSkillBuffer.func_02040528(data_020ddb30->GetLocalizedPath("msg_skill_sub.msg", 0));
        mSkillMessage.SetData(mSkillBuffer.mData);
        mSkillMessage.SetMessage(0);
        mUnk_304 = 0;
        this->ResetText();
        mSkillMessage.mLineSpacing = 4;
    }
    if (!mItemBuffer.mData) {
        mItemBuffer.func_02040528(data_020ddb30->GetLocalizedPath("msg_consumption.msg", 0));
        mItemMessage.SetData(mItemBuffer.mData);
        mItemMessage.SetMessage(0);
        mUnk_304 = 0;
        this->ResetText();
        mItemMessage.mLineSpacing = 4;
    }
    InitTextMap(mBg1, mTextChars, mTextPalette, 1);
}

void cMainShortcut::vfunc_08() {
    if (mState != 0) {
        return;
    }
    this->InitGraphics();
    this->vfunc_0C();
    this->vfunc_10();
    MenuManager::GetInstance()->func_02062994();
    MenuManager::GetInstance()->mButtons[1].mOffset = -64;
    MenuManager::GetInstance()->mButtons[2].mOffset = 64;
    MenuManager::GetInstance()->mButtons[1].mTarget = 0;
    MenuManager::GetInstance()->mButtons[2].mTarget = 0;
    if (MenuManager::GetInstance()->mPreviousMainMenuId != 15) {
        u8 page                                   = ShortcutManager::GetInstance()->GetCurrentPage();
        MenuManager::GetInstance()->mShortcutPage = page;
        MenuManager::GetInstance()->mShortcutSlot = 0;
        mSelection                                = 3;
        MenuManager::GetInstance()->mUnk_EB0      = 0;
    } else {
        ShortcutManager *shortcuts = ShortcutManager::GetInstance();
        s32 page                   = MenuManager::GetInstance()->mShortcutPage;
        s32 offset                 = ((page + 3 - shortcuts->GetCurrentPage()) % 3) * 4;
        mSelection                 = 3 + offset + MenuManager::GetInstance()->mShortcutSlot;
    }
    mState = 6;
}

s32 cMainShortcut::vfunc_2C(fx32 step) {
    switch (mState) {
        case 0:
            this->vfunc_08();
            break;
        case 1:
        case 2:
        case 3:
        case 4:
        case 9:
            break;
        case 6:
            MenuManager::GetInstance()->SlideButtons(8);
            break;
        case 7:
            mState = 8;
            break;
        case 8:
            return 60;
        case 5:
            mCursor.Tick(FX32_ONE);
            MenuManager::GetInstance()->func_020629ec();
            if (MenuManager::GetInstance()->mUnk_EAC > 0 && MenuManager::GetInstance()->TickMessage()) {
                MenuManager::GetInstance()->mUnk_EB0 = 0;
            }
            MenuManager::GetInstance()->SlideButtons(8);
            break;
        case 10: {
            this->ReloadIcons();
            mUnk_295          = 0;
            s32 next          = MenuManager::GetInstance()->GetSubMenu()->mNextMenuId;
            MenuManager *menu = MenuManager::GetInstance();
            menu->LoadMenu(true, next);
            MenuManager::GetInstance()->GetSubMenu()->mState = 0;
            MenuManager::GetInstance()->GetSubMenu()->vfunc_08();
            MenuManager::GetInstance()->GetSubMenu()->mState  = 5;
            MenuManager::GetInstance()->GetMainMenu()->mState = 5;
            MenuManager::GetInstance()->mUnk_E9C              = 5;
            FadeManager::GetInstance()->FadeIn(true, true, 2);
            break;
        }
    }
    return 12;
}

s32 cMainShortcut::vfunc_30() {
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

void cMainShortcut::LoadPalette(cNtrPltRamBlk *block, const char *path) {
    LoadMainPalette(block, path);
}

void cMainShortcut::DrawText() {
    MenuManager::GetInstance()->SetMenuMessage(83);
    this->DrawMessage(mText, 32, 1, &MenuManager::GetInstance()->mMenuMessage, false, 10, 2, 0, 0);
    MenuManager::GetInstance()->SetMenuMessage(33);
    this->DrawMessage(mText, 32, 1, &MenuManager::GetInstance()->mMenuMessage, false, 16, 30, 0, 0);
    this->DrawNotice();
    if (MenuManager::GetInstance()->mButtons[1].mOffset == 0) {
        MenuManager::GetInstance()->SetMenuMessage(152);
        s32 offset = 0;
        if (data_020ddb30->mLanguage == 1) {
            offset = 9;
        }
        s32 y = MenuManager::GetInstance()->GetButtonState(1) ? 107 : 106;
        this->DrawMessage(mText, 32, 0, &MenuManager::GetInstance()->mMenuMessage, false, 13 + offset, y, 0, 0);
    }
    if (MenuManager::GetInstance()->mButtons[2].mOffset == 0) {
        MenuManager::GetInstance()->SetMenuMessage(153);
        s32 spacing = 24;
        if (data_020ddb30->mLanguage == 1) {
            spacing = 0;
        }
        s32 y = MenuManager::GetInstance()->GetButtonState(2) ? 107 : 106;
        this->DrawMessage(mText, 32, 0, &MenuManager::GetInstance()->mMenuMessage, false, 208, y, 0, spacing);
    }
}

void cMainShortcut::DrawNotice() {
    switch (MenuManager::GetInstance()->mUnk_EB0) {
        case 0: {
            u8 slot = MenuManager::GetInstance()->mShortcutSlot;
            this->DrawShortcutName(MenuManager::GetInstance()->mShortcutPage, slot);
            break;
        }
        case 44:
            MenuManager::GetInstance()->SetMenuMessage(254);
            this->DrawMessage(mText, 32, 3, &MenuManager::GetInstance()->mMenuMessage, false, 10, 178, 0, 0);
            break;
        case 45:
            MenuManager::GetInstance()->SetMenuMessage(253);
            this->DrawMessage(mText, 32, 12, &MenuManager::GetInstance()->mMenuMessage, false, 10, 178, 0, 0);
            break;
    }
}

// Fake match: only level 3 keeps the byte conversion before the second button state lookup.
#pragma push
#pragma optimization_level 3
void cMainShortcut::DrawButtons() {
    s32 back = MenuManager::GetInstance()->GetButtonState(0);
    DrawMainCell(&mCells, &mAnimations, 224, 176, mObjChars, mObjPalette, 2, (u8) back, 0);
    u8 seq;
    {
        seq        = MenuManager::GetInstance()->GetButtonState(1) ? 8 : 7;
        s32 y      = MenuManager::GetInstance()->GetButtonState(1);
        u8 palette = mObjPalette.mFirstPalette;
        u16 tile   = mObjChars.mTileOffset;
        s16 offset = MenuManager::GetInstance()->mButtons[1].mOffset;
        MenuManager::GetInstance()->GetMainOam()->DrawCell(&mCells, &mAnimations, 6 + offset, 100 + y, tile, palette, 2, seq,
                                                           0);
    }
    {
        seq        = MenuManager::GetInstance()->GetButtonState(2) ? 8 : 7;
        s32 y      = MenuManager::GetInstance()->GetButtonState(2);
        u8 palette = mObjPalette.mFirstPalette;
        u16 tile   = mObjChars.mTileOffset;
        s16 offset = MenuManager::GetInstance()->mButtons[2].mOffset;
        MenuManager::GetInstance()->GetMainOam()->DrawCell(&mCells, &mAnimations, 202 + offset, 100 + y, tile, palette, 2, seq,
                                                           0);
    }
    this->DrawCursor();
    u32 x, y;
    for (s32 row = 0; row < 3; ++row) {
        if (row == 0) {
            x = 84;
            y = 92;
        } else if (row == 1) {
            x = 24;
            y = 136;
        } else {
            x = 144;
            y = 136;
        }
        ShortcutManager *shortcuts = ShortcutManager::GetInstance();
        u8 page                    = (row + shortcuts->GetCurrentPage()) % 3;
        for (s32 slot = 0; slot < 4; ++slot) {
            if (shortcuts->GetType(page, slot) == 3) {
                continue;
            }
            DrawMainCell(&mIcons[row][slot].mCells, &mIcons[row][slot].mAnimations, x + slot * 24, y, mIcons[row][slot].mChars,
                         mIcons[row][slot].mPalette, 1, 0, 0);
            if (shortcuts->GetType(page, slot) == 1) {
                u8 count = shortcuts->GetCount(page, slot);
                if (count / 10 > 0) {
                    DrawMainCell(&mDigitCells, &mDigitAnimations, x + 17 + slot * 24, y + 22, mDigitChars, mDigitPalette, 0,
                                 count / 10, 0);
                }
                DrawMainCell(&mDigitCells, &mDigitAnimations, x + 24 + slot * 24, y + 22, mDigitChars, mDigitPalette, 0,
                             count % 10, 0);
            }
        }
    }
}
#pragma pop

void cMainShortcut::DrawCursor() {
    u8 x = 0, y = 192;
    switch (mSelection) {
        case 3:
        case 4:
        case 5:
        case 6:
            x = 88 + MenuManager::GetInstance()->mShortcutSlot * 24;
            y = 96;
            break;
        case 7:
        case 8:
        case 9:
        case 10:
            x = 28 + MenuManager::GetInstance()->mShortcutSlot * 24;
            y = 140;
            break;
        case 11:
        case 12:
        case 13:
        case 14:
            x = 148 + MenuManager::GetInstance()->mShortcutSlot * 24;
            y = 140;
            break;
    }
    PaletteTiming timing = sPaletteTiming;
    if (++mFrameTimer >= timing.frames[mPaletteFrame]) {
        mFrameTimer = 0;
        if (++mPaletteFrame >= 8) {
            mPaletteFrame = 0;
        }
    }
    this->SetPaletteFrame(mPaletteFrame);
    DrawMainAnimation(mCursor, x, y, mObjChars, mObjPalette, 0);
}

void cMainShortcut::ClearText() {
    MI_CpuClearFast(mText, sizeof(mText));
}

void cMainShortcut::vfunc_20(s32 arg) {
    if (mState == 5 || mState == 6) {
        MI_CpuCopyFast(MenuManager::GetInstance()->GetMainOam()->mObjects, (void *) HW_OAM, HW_OAM_SIZE);
        MI_CpuCopyFast(mText, mTextChars.GetAddress(), sizeof(mText));
        MenuManager::GetInstance()->GetMainOam()->Clear();
    }
}

void cMainShortcut::vfunc_18() {
    if (!mObjChars.IsAllocated()) {
        return;
    }
    MenuManager *menu = MenuManager::GetInstance();
    this->ClearText();
    MI_CpuCopyFast(mText, mTextChars.GetAddress(), sizeof(mText));
    menu->GetMainOam()->Clear();
    MI_CpuCopyFast(menu->GetMainOam()->mObjects, (void *) HW_OAM, HW_OAM_SIZE);
    mSkillBuffer.Free();
    mItemBuffer.Free();
    mCells.Free();
    mAnimations.Free();
    mDigitCells.Free();
    mDigitAnimations.Free();
    menu->GetMainObj()->FreeChars(&mObjChars);
    menu->GetMainObj()->FreeChars(&mDigitChars);
    menu->GetMainObjPalette()->FreePalette(&mObjPalette);
    menu->GetMainObjPalette()->FreePalette(&mDigitPalette);
    this->FreeIcons();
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

void cMainShortcut::vfunc_1C() {
    if (mSelf != NULL) {
        this->vfunc_18();
        mSelf = NULL;
    }
}

void cMainShortcut::vfunc_58() {
    if (MenuManager::GetInstance()->mUnk_1013) {
        MenuManager::GetInstance()->mPressedButton = 0xFF;
        MenuManager::GetInstance()->SetButtonState(0, 1, 0);
        MenuManager::GetInstance()->SetButtonState(1, 1, 0);
        MenuManager::GetInstance()->SetButtonState(2, 1, 0);
        MenuManager::GetInstance()->SetButtonState(15, 1, 0);
    }
}

u8 cMainShortcut::vfunc_5C(MenuTouch *touch, u8 result) {
    bool multi = false;
    if (Multiplayer::GetInstance()) {
        multi = true;
        if (Multiplayer::GetInstance()->mMode != 1 && Multiplayer::GetInstance()->mMode != 2) {
            multi = false;
        }
    }
    if (multi && MenuManager::GetInstance()->mUnk_EF8 == 0) {
        MenuManager::GetInstance()->func_02062be8();
        return result;
    }

    if (MenuManager::GetInstance()->mButtons[1].mOffset || MenuManager::GetInstance()->mButtons[2].mOffset) {
        return result;
    }
    if (this->vfunc_60(touch, 0)) {
        if ((touch->flags & 1) && !(touch->flags & 2)) {
            MenuManager::GetInstance()->SetButtonState(0, 1, 1);
            MenuManager::GetInstance()->mPressedButton = 0;
            result                                     = 1;
        }
        if ((touch->flags & 4) && MenuManager::GetInstance()->mPressedButton == 0) {
            MenuManager::GetInstance()->SetButtonState(0, 1, 0);
            MenuManager::GetInstance()->mUnk_E9C                  = 8;
            MenuManager::GetInstance()->GetSubMenu()->mNextMenuId = 1;
            MenuManager::GetInstance()->GetSubMenu()->vfunc_48();
            MenuManager::GetInstance()->GetMainMenu()->mNextMenuId = 11;
            MenuManager::GetInstance()->GetMainMenu()->vfunc_48();
            MenuManager::GetInstance()->ClearNotice();
            data_020ddbd8->PlaySound(1);
        }
    }
    if (this->vfunc_60(touch, 1)) {
        if ((touch->flags & 1) && !(touch->flags & 2)) {
            MenuManager::GetInstance()->SetButtonState(1, 1, 1);
            MenuManager::GetInstance()->mPressedButton = 1;
            result                                     = 1;
        }
        if ((touch->flags & 4) && MenuManager::GetInstance()->mPressedButton == 1) {
            MenuManager::GetInstance()->SetButtonState(1, 1, 0);
            this->OpenSlot();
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
            MenuManager::GetInstance()->SetButtonState(2, 1, 0);
            this->ClearSlot();
            data_020ddbd8->PlaySound(0);
        }
    }
    for (s32 row = 0; row < 3; ++row) {
        for (s32 slot = 0; slot < 4; ++slot) {
            if (this->vfunc_60(touch, 3 + row * 4 + slot)) {
                if ((touch->flags & 1) && !(touch->flags & 2)) {
                    MenuManager::GetInstance()->mPressedButton = 3 + row * 4 + slot;
                    result                                     = 1;
                }
                if ((touch->flags & 4) && 3 + row * 4 + slot == MenuManager::GetInstance()->mPressedButton) {
                    if (mSelection == 3 + row * 4 + slot) {
                        this->OpenSlot();
                    } else {
                        this->SelectSlot(row, slot);
                    }
                    data_020ddbd8->PlaySound(0);
                }
            }
        }
    }
    return result;
}

bool cMainShortcut::vfunc_60(MenuTouch *touch, u8 index) {
    return HitMenuButton(sButtons, touch, index);
}

bool cMainShortcut::vfunc_64(MenuTouch *touch, u8 index) {
    return CancelMenuButton(*this, sButtons, touch, index);
}

void cMainShortcut::SetPaletteFrame(u8 frame) {
    if (mCurrentPalette != frame) {
        mCurrentPalette = frame;
        MI_CpuCopy8((u8 *) mPalette.mData->pRawData + mCurrentPalette * 32, mPaletteAddress, 18);
    }
}

void cMainShortcut::DrawShortcutName(u8 page, u8 slot) {
    ShortcutManager::Slot *shortcut = ShortcutManager::GetInstance()->GetSlot(page, slot);
    if (shortcut->mType == 0) {
        u8 id = shortcut->mId;
        mSkillMessage.Format(cSkillDatabase::GetInstance()->GetSkill(id)->GetName());
        this->DrawMessage(mText, 32, 0, &mSkillMessage, false, 10, 178, 0, 0);
    } else if (shortcut->mType == 1) {
        u8 id = shortcut->mId;
        mItemMessage.Format(cItemDatabase::GetInstance()->GetItem(ITEM_CONSUMPTION, id)->GetName());
        this->DrawMessage(mText, 32, 0, &mItemMessage, false, 10, 178, 0, 0);
    } else {
        MenuManager::GetInstance()->SetMenuMessage(222);
        this->DrawMessage(mText, 32, 0, &MenuManager::GetInstance()->mMenuMessage, false, 10, 178, 0, 0);
    }
}

void cMainShortcut::LoadIcons() {
    char path[512] = {};
    s32 page;
    for (s32 row = 0; row < 3; ++row) {
        u8 current = ShortcutManager::GetInstance()->GetCurrentPage();
        page       = (row + current) % 3;

        for (s32 slot = 0; slot < 4; ++slot) {
            ShortcutManager::Slot *shortcut = ShortcutManager::GetInstance()->GetSlot(page, slot);
            if (shortcut->mType == 3) {
                mIcons[row][slot].mLoaded = false;
                continue;
            }
            if (shortcut->mType == 0) {
                const char *format = data_020ddb30->Get2DPath("/skill_icon/sic%04x.ntrp");
                sprintf(path, format, data_020c515c[shortcut->mId]);
            } else {
                const char *format = data_020ddb30->Get2DPath("/item_icon/iic%04x.ntrp");
                sprintf(path, format, data_020c4ce8[shortcut->mId]);
            }
            mPacks[row][slot].Load(path);
            MenuCharacters chars;
            MenuPalette palette;
            chars.LoadData(mPacks[row][slot].GetCharacters(0));
            palette.LoadData(mPacks[row][slot].GetPalette(0));
            NNSG2dCharacterData *charData = chars.mData;
            LoadObjChars(MenuManager::GetInstance()->GetMainObj(), &mIcons[row][slot].mChars, charData);
            NNSG2dPaletteData *paletteData = palette.mData;
            void *file                     = palette.mBuffer.mData;
            LoadObjPalette(MenuManager::GetInstance()->GetMainObjPalette(), &mIcons[row][slot].mPalette, file, paletteData);
            mIcons[row][slot].mCells.LoadData(mPacks[row][slot].GetCells(0));
            mIcons[row][slot].mAnimations.LoadData(mPacks[row][slot].GetAnimations(0));
            mPacks[row][slot].Free();
            mIcons[row][slot].mLoaded = true;
        }
    }
}

void cMainShortcut::ReloadIcons() {
    this->FreeIcons();
    this->LoadIcons();
}

void cMainShortcut::FreeIcons() {
    for (s32 row = 0; row < 3; ++row) {
        for (s32 slot = 0; slot < 4; ++slot) {
            if (mIcons[row][slot].mLoaded) {
                MenuManager::GetInstance()->GetMainObj()->FreeChars(&mIcons[row][slot].mChars);
                MenuManager::GetInstance()->GetMainObjPalette()->FreePalette(&mIcons[row][slot].mPalette);
                mIcons[row][slot].mCells.Free();
                mIcons[row][slot].mAnimations.Free();
                mIcons[row][slot].mLoaded = false;
            }
        }
    }
}

void cMainShortcut::ShowNotice() {
    mNotice                              = true;
    MenuManager::GetInstance()->mUnk_EB0 = 44;
    MenuManager::GetInstance()->mUnk_EAC = 120;
}

void cMainShortcut::HideNotice() {
    mNotice                              = false;
    MenuManager::GetInstance()->mUnk_EB0 = 0;
    MenuManager::GetInstance()->mUnk_EAC = 0;
}

void cMainShortcut::OpenSlot() {
    MenuManager::GetInstance()->mUnk_E9C                   = 8;
    MenuManager::GetInstance()->GetSubMenu()->mState       = 8;
    MenuManager::GetInstance()->GetSubMenu()->mNextMenuId  = 6;
    MenuManager::GetInstance()->GetMainMenu()->mState      = 8;
    MenuManager::GetInstance()->GetMainMenu()->mNextMenuId = 15;
    FadeManager::GetInstance()->FadeOut(true, true, false, 2);
    this->HideNotice();
}

void cMainShortcut::ClearSlot() {
    u8 slot = MenuManager::GetInstance()->mShortcutSlot;
    u8 page = MenuManager::GetInstance()->mShortcutPage;
    if (ShortcutManager::GetInstance()->GetType(page, slot) == 3) {
        return;
    }
    slot = MenuManager::GetInstance()->mShortcutSlot;
    page = MenuManager::GetInstance()->mShortcutPage;
    ShortcutManager::GetInstance()->Clear(page, slot);
    this->ShowNotice();
    MenuManager::GetInstance()->mUnk_EB0 = 45;
}

void cMainShortcut::SelectSlot(s32 row, s32 slot) {
    s32 page                                  = (row + ShortcutManager::GetInstance()->GetCurrentPage()) % 3;
    MenuManager::GetInstance()->mShortcutPage = page;
    MenuManager::GetInstance()->mShortcutSlot = slot;
    mSelection                                = 3 + row * 4 + slot;
    this->HideNotice();
}
