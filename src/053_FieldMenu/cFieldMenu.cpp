#include "053_FieldMenu/cFieldMenu.hpp"
#include "010_MainGuildDataSave/cMainGuildDataSave.hpp"
#include "012_MainGuildDone/cMainGuildDone.hpp"
#include "013_MainGuildConfirm/cMainGuildConfirm.hpp"
#include "Character/cCharacter.hpp"
#include "Character/cChrParam.hpp"
#include "Guild/cGuildManager.hpp"
#include "Item/Inventory.hpp"
#include "Menu/MenuGraphics.hpp"
#include "Network/Network.hpp"
#include "System/SaveData.hpp"
#include "System/cFile.hpp"

#include <stdio.h>
#include <string.h>

#pragma thumb on

static const s32 sChangeIcons[] = {0, 1, 0xFFFF};

#define LABEL(x, tile)                                     \
    {                                                      \
        {GX_OAM_SHAPE_32x16 | ((x) << 16) | 9}, {{tile,0}} \
    }
static const GXOamAttr sLabels[] = {LABEL(48, 0), LABEL(72, 8), LABEL(96, 16), LABEL(120, 24)};
#undef LABEL

#define BAR(x, y, tile)                                                                                \
    {{GX_OAM_SHAPE_32x8 | GX_OAM_ATTR01_CM_MASK | ((x) << 16) | (y)}, {{tile, 0}}},                    \
        {{GX_OAM_SHAPE_32x8 | GX_OAM_ATTR01_CM_MASK | (((x) + 32) << 16) | (y)}, {{(tile) + 8, 0}}}, { \
        {GX_OAM_SHAPE_16x8 | GX_OAM_ATTR01_CM_MASK | (((x) + 64) << 16) | (y)}, {{(tile)+16,0}}        \
    }
static const GXOamAttr sBars[] = {BAR(36, 57, 0), BAR(156, 57, 40), BAR(36, 73, 80), BAR(156, 73, 120)};
#undef BAR

cFieldMenu::cFieldMenu() :
    mMessage(24 * gGameData->GetTextCapacityMultiplier()),
    mBuffer(0),
    mFade(1, 0) {
    mSelf       = this;
    mMenuId     = 1;
    mNextMenuId = 1;
    mState      = 0;
    for (s32 i = 0; i < 10; i++) {
        mPalettes[i].mFrame     = 0;
        mPalettes[i].mLastFrame = 0;
        mPalettes[i].mTimer     = 0;
        mPalettes[i].mColors    = NULL;
        mPalettes[i].mPalette.Free();
    }
}

cFieldMenu::~cFieldMenu() {
    this->Release();
}

void cFieldMenu::InitGraphics() {
    GXS_SetGraphicsMode(GX_BGMODE_0);
    GXS_SetVisibleWnd(GX_WNDMASK_NONE);
    GXS_SetVisiblePlane(GX_PLANEMASK_BG0 | GX_PLANEMASK_BG1 | GX_PLANEMASK_BG2 | GX_PLANEMASK_BG3 | GX_PLANEMASK_OBJ);
    GXS_SetOBJVRamModeChar(GX_OBJVRAMMODE_CHAR_1D_32K);
    G2S_SetBG0Priority(0);
    G2S_BG0Mosaic(FALSE);
    G2S_SetBG0Control(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0x0000, GX_BG_CHARBASE_0x10000,
                      GX_BG_EXTPLTT_01);
    G2S_SetBG1Priority(3);
    G2S_BG1Mosaic(FALSE);
    G2S_SetBG1Control(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0x0800, GX_BG_CHARBASE_0x00000,
                      GX_BG_EXTPLTT_23);
    G2S_SetBG2Priority(2);
    G2S_BG2Mosaic(FALSE);
    G2S_SetBG2ControlText(GX_BG_SCRSIZE_TEXT_256x512, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0x1000, GX_BG_CHARBASE_0x00000);
    G2S_SetBG3Priority(1);
    G2S_BG3Mosaic(FALSE);
    G2S_SetBG3ControlText(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0x2000, GX_BG_CHARBASE_0x00000);
    G2S_BlendNone();
    G2S_SetBlendAlpha(GX_PLANEMASK_NONE, GX_PLANEMASK_BG1, 8, 8);
}

void cFieldMenu::AllocateScreens() {
    MenuManager::GetInstance()->GetSubBg()->AllocateScreen(&mBg0, 0, 0, 24, 0, 0, 4, 0);
    MenuManager::GetInstance()->GetSubBg()->AllocateScreen(&mBg1, 1, 0, 24, 0, 0, 0, 1);
    MenuManager::GetInstance()->GetSubBg()->AllocateScreen(&mBg2, 2, 0, 24, 2, 0, 0, 2);
    MenuManager::GetInstance()->GetSubBg()->AllocateScreen(&mBg3, 3, 0, 24, 0, 0, 0, 4);
    MI_CpuClearFast(mText, sizeof(mText));
    mRedraw = true;
}

void cFieldMenu::LoadGraphics() {
    MenuManager *menu = MenuManager::GetInstance();
    MI_CpuClear8((void *) HW_DB_BG_PLTT, HW_DB_BG_PLTT_SIZE);
    MI_CpuClear8(G2S_GetBG0CharPtr(), 0x6000);
    MI_CpuClear8(G2S_GetBG1CharPtr(), 0x6000);
    MI_CpuClear8(G2S_GetBG2CharPtr(), 0x6000);
    MI_CpuClear8(G2S_GetBG3CharPtr(), 0x6000);
    MI_CpuClear8(G2S_GetBG0ScrPtr(), 0x2800);
    menu->GetSubBg()->AllocateTiles(&mTextChars, 1, 32 * 24);
    cFile::ChangeDir(gGameData->Get2DPath("/up_menu/cell"));
    {
        MenuCharacters file;
        file.Load("sis1501_gauge.NCGR");
        LoadObjChars(menu->GetSubObj(), &mGaugeChars, &file);
        file.Load("sis1860_statusic.NCGR");
        LoadObjChars(menu->GetSubObj(), &mStatusChars, &file);
    }
    {
        MenuPalette file;
        file.Load("sis1501_gauge.NCLR");
        LoadObjPalette(menu->GetSubObjPalette(), &mGaugePalette, &file);
        file.Load("sis1860_statusic.NCLR");
        LoadObjPalette(menu->GetSubObjPalette(), &mStatusPalette, &file);
        s8 offsets[10] = {1, 1, 2, 2, 3, 3, 1, 2, 3, 0};
        for (s32 i = 0; i < 10; i++) {
            mPalettes[i].mFrame     = 0;
            mPalettes[i].mLastFrame = 0;
            mPalettes[i].mTimer     = 0;
            mPalettes[i].mColors    = (u16 *) HW_DB_OBJ_PLTT + mGaugePalette.mPaletteCount * 16;
            mPalettes[i].mColors += offsets[i] * 16;
        }
        mPalettes[0].mPalette.Load("sis1860_poi.NCLR");
        mPalettes[1].mPalette.Load("sis1860_sil.NCLR");
        mPalettes[2].mPalette.Load("sis1860_dar.NCLR");
        mPalettes[3].mPalette.Load("sis1860_cur.NCLR");
        mPalettes[4].mPalette.Load("sis1860_con.NCLR");
        mPalettes[5].mPalette.Load("sis1860_imm.NCLR");
        mPalettes[6].mPalette.Load("sis1860_sto.NCLR");
        mPalettes[7].mPalette.Load("sis1860_fre.NCLR");
        mPalettes[8].mPalette.Load("sis1860_stu.NCLR");
        mPalettes[9].mPalette.Load("sis1860_sle.NCLR");
    }
    mGaugeCells.Load("sis1501_gauge.NCER");
    mGaugeAnimations.Load("sis1501_gauge.NANR");
    mStatusCells.Load("sis1860_statusic.NCER");
    mStatusAnimations.Load("sis1860_statusic.NANR");
    menu->GetSubObj()->AllocateCharBytes(&mLabelChars, sizeof(mLabels), 0);
    {
        MenuPalette file;
        file.Load(gGameData->GetLocalizedPath("font.NCLR", 0));
        LoadObjPalette(menu->GetSubObjPalette(), &mLabelPalette, &file);
    }
    menu->GetSubObj()->AllocateTiles(&mFaceChars, 16, 0);
    menu->GetSubObjPalette()->AllocatePalettes(&mFacePalette, 1);
    this->LoadFaces();
    cFile::ChangeDir(gGameData->Get2DPath("/up_menu/bg"));
    cBuffer buffer(0);
    u16 palette;
    {
        buffer.Load("sis1500_menu_bg_ncl.bin");
        cNcl file(buffer.mData);
        CopySubBgPalette(menu, mBgPalette, file);
    }
    {
        buffer.Load("sis1500_menu_bg_ncg.bin");
        cNcg file(buffer.mData);
        CopySubBgChars(menu, mBgChars, file, 14);
    }
    {
        buffer.Load("sis1500_menu_bg2_nsc.bin");
        cNsc file(buffer.mData);
        u8 height = file.GetHeight();
        u8 width  = file.GetWidth();
        file.CopyRect(mBg1.GetAddress(), 0, 0, mBg1.GetWidth(), 0, 0, width, height, mBgChars.GetTileOffset(1),
                      mBgPalette.mFirstPalette);
    }
    {
        buffer.Load("sis1500_menu_bg1_nsc.bin");
        u16 *map = (u16 *) mBg2.GetAddress();
        u16 tile = mBgChars.GetTileOffset(2);
        palette  = mBgPalette.mFirstPalette;
        for (s32 i = 0; i < 32 * 64; i++) {
            *map++ = (palette << 12) | tile;
        }
        cNsc file(buffer.mData);
        file.CopyRect(mBg2.GetAddress(), 0, 0, mBg2.GetWidth(), 0, 0, file.GetWidth(), file.GetHeight(), tile, palette);
    }
    {
        buffer.Load("sis1500_menu_bg0_nsc.bin");
        cNsc file(buffer.mData);
        CopyBgScreen(file, mBg3, mBgChars, mBgPalette, 3, false);
    }
    MenuManager::GetInstance()->GetSubObj()->AllocateCharBytes(&mBarChars, sizeof(mBars), 0);
    MI_CpuClearFast(mBars, sizeof(mBars));
    if (!mBuffer.mData) {
        mBuffer.LoadFile(gGameData->GetLocalizedPath("sample_test.msg", 0));
        mMessage.SetData(mBuffer.mData);
        mMessage.SetMessage(0);
        this->ResetText();
        mMessage.mLineSpacing = 4;
    }
    this->LoadPalette(&mTextPalette, gGameData->GetLocalizedPath("font.NCLR", 0));
    if (!mBlankTile.IsAllocated()) {
        menu->GetSubBg()->AllocateTiles(&mBlankTile, 1, 1);
    }
    MI_CpuClearFast(mBlankTile.GetAddress(), mBlankTile.GetSize());
    MI_CpuFill16(mBg0.GetAddress(), mBlankTile.GetTileOffset(0), mBg0.GetSize());
    u16 *map = (u16 *) mBg0.GetAddress();
    palette  = mTextPalette.mFirstPalette;
    u32 tile = (u16) (mTextChars.GetTileOffset(0) | (palette << 12));
    for (s32 i = 0; i < 32 * 24; i++) {
        *map++ = tile++;
    }
}

void cFieldMenu::Init() {
    if (mState == 0) {
        this->InitGraphics();
        this->AllocateScreens();
        this->LoadGraphics();
        mItemId = MenuManager::GetInstance()->mItemId;
        mZeny   = Inventory::GetInstance()->mZeny;
        switch (MenuManager::GetInstance()->GetMode()) {
            case 20:
            case 21:
                mShowStatus = false;
                mUnk_81B5   = false;
                mShowParty  = true;
                break;
            case 27:
            case 28:
            case 29:
            case 30:
            case 31:
            case 32:
                mShowStatus = true;
                mUnk_81B5   = true;
                mShowParty  = true;
                break;
            default:
                mShowStatus = false;
                mUnk_81B5   = false;
                mShowParty  = true;
                if (MenuManager::GetInstance()->mCharacterSource == 0) {
                    mShowStatus = true;
                } else {
                    for (u32 i = 0; i < 3; i++) {
                        MenuManager *menu = MenuManager::GetInstance();
                        s8 party          = gGameData->mPartyIds[(u8) i];
                        if (party == menu->GetCharacterSlot()) {
                            mShowStatus = true;
                            break;
                        }
                    }
                }
                break;
        }
        mState = 6;
        mFade.Start(8, 16, 15, 10);
        mFade.Start(1, 16, 5, 25);
        mFade.MoveY(2, -90, 6, 15, 0);
    }
}

s32 cFieldMenu::Update(fx32 step) {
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
            mFade.Update();
            break;
    }
    return 1;
}

s32 cFieldMenu::Draw() {
    switch (mState) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 7:
            break;
        case 8:
            return 1;
        case 4:
        case 5:
        case 6:
            if (mRedraw) {
                this->ClearText();
                MenuManager::GetInstance()->GetSubOam()->Clear();
                this->DrawStats();
                this->DrawText();
                this->DrawIcons();
                if (!mFade.IsActive()) {
                    mRedraw = false;
                    G2S_SetBG0Priority(0);
                    G2S_SetBG1Priority(3);
                    G2S_SetBG2Priority(2);
                    G2S_SetBG3Priority(1);
                }
            }
            for (s32 i = 0; i < 10; i++) {
                if (++mPalettes[i].mTimer >= 10) {
                    mPalettes[i].mTimer = 0;
                    if (++mPalettes[i].mFrame >= 6) {
                        mPalettes[i].mFrame = 0;
                    }
                }
                this->UpdatePalette(i, mPalettes[i].mFrame);
            }
            break;
    }
    return 0;
}

void cFieldMenu::DrawBar(u8 *tiles, u32 value, u32 max, u8 color, cNtrPltRamBlk *palette) {
    s32 i;
    s32 index = color * 2;
    index     = (u8) (index + (palette->mFirstColor - 1));
    union {
        u8 bytes[3][80];
        u64 words[3][10];
    } rows;
    u64 scale  = FX_DivFx64c(80, max);
    s32 length = (FX_Mul32x64cInline(FX32_CONST(value), scale) + FX32_ONE - 1) >> FX32_SHIFT;
    if (length > 80) {
        length = 80;
    }
    // Original bug: both ends of the changed part come from the same value, so it is always empty.
    s32 other = (FX_Mul32x64cInline(FX32_CONST(value), scale) + FX32_ONE - 1) >> FX32_SHIFT;
    if (other > 80) {
        other = 80;
    }
    s32 first, last;
    if (length < other) {
        first = length;
        last  = other;
    } else {
        first = other;
        last  = length;
    }
    for (i = 0; i < first; ++i) {
        rows.bytes[0][i] = index;
        rows.bytes[1][i] = index + 1u;
        rows.bytes[2][i] = index + 1u;
    }
    for (i = first; i < last; ++i) {
        rows.bytes[0][i] = index;
        rows.bytes[1][i] = index + 1u;
        rows.bytes[2][i] = index + 1u;
    }
    for (i = last; i < 80; i++) {
        rows.bytes[0][i] = 0;
        rows.bytes[1][i] = 0;
        rows.bytes[2][i] = 0;
    }
    // Each tile takes eight pixels from each row, starting three rows into the tile.
    u64 *dst          = (u64 *) (tiles + 24);
    i                 = 0;
    const u64 *middle = rows.words[1], *bottom = rows.words[2], *top = rows.words[0];
    for (; i < 10; i++) {
        u64 middleRow = middle[0];
        u64 bottomRow = bottom[0];
        u64 topRow    = top[0];
        dst[0]        = topRow;
        dst[1]        = middleRow;
        dst[2]        = bottomRow;
        middle++;
        bottom++;
        top++;
        dst += 8;
    }
}

void cFieldMenu::DrawNumber(s32 value, s16 x, s16 y, s32 color) {
    s8 leading = 4;
    s32 n      = value;
    s32 left   = x;
    while (n > 0) {
        n /= 10;
        leading--;
    }
    s32 i, divisor;
    u8 palette;
    u16 tile;
    s32 digit;
    s32 start;
    i       = 0;
    divisor = 1000;
    while (i < 4) {
        digit = value / divisor;
        if (digit || i >= leading || i == 3) {
            s8 style = color == 3 ? 1 : color == 12 ? 2 : 0;
            start    = 32 + style * 10;
            palette  = mGaugePalette.mFirstPalette;
            tile     = mGaugeChars.mTileOffset;
            MenuManager::GetInstance()->GetSubOam()->DrawCell(&mGaugeCells, &mGaugeAnimations, left, y, tile, palette, 0,
                                                              start + digit, 0);
        }
        left += 8;
        i++;
        value %= divisor;
        divisor /= 10;
    }
}

void cFieldMenu::LoadPalette(cNtrPltRamBlk *block, const char *path) {
    LoadSubPalette(block, path);
}

void cFieldMenu::DrawAttribute(void *tiles, u16 stride, u16 value, s16 bonus, s32 color, s32 bonusColor, u16 x, u16 y,
                               s32 font, bool zero) {
    char text[8];
    if (bonus > 99 || bonus < -99) {
        x -= 3;
    }
    if (zero && value + bonus == 0) {
        sprintf(text, "%2d", 0);
        this->DrawString(tiles, stride, 12, text, x, y, font, 0);
        return;
    }
    sprintf(text, "%2d", value);
    u16 next = this->DrawString(tiles, stride, color, text, x, y, font, 0);
    if (bonus) {
        sprintf(text, "%-+2d", bonus);
        this->DrawString(tiles, stride, bonusColor, text, next, y, font, 0);
    }
}

void cFieldMenu::DrawStat(void *tiles, u16 stride, s32 value, s16 bonus, s32 color, u16 x, u16 y, s32 font) {
    char text[8];
    sprintf(text, "%3d", value);
    u16 next = this->DrawString(tiles, stride, color, text, x, y, font, 0);
    if (bonus) {
        sprintf(text, "%-+3d", bonus);
        this->DrawString(tiles, stride, 0, text, next, y, font, 0);
    }
}

void cFieldMenu::DrawIcons() {
    u32 slot;
    bool show;
    MenuManager *menu = MenuManager::GetInstance();
    u8 index          = menu->GetCharacterSlot() % 3;
    if (menu->mShowLinkLevel) {
        u8 sequence = 17;
        if (gGameData->mMultiplayerMode == Multiplayer::MODE_WIFI) {
            sequence = 21;
        }
        int level = 0;
        if (Multiplayer::GetInstance()) {
            level = Multiplayer::GetInstance()->GetLinkLevel();
        }
        sequence += level;
        menu->GetSubOam()->DrawCell(&mGaugeCells, &mGaugeAnimations, 240, 0, mGaugeChars.mTileOffset,
                                    mGaugePalette.mFirstPalette, 0, sequence, 0);
    }
    menu->GetSubOam()->DrawCell(&mGaugeCells, &mGaugeAnimations, 8, 50 + mFade.mLayers[2].mY, mGaugeChars.mTileOffset,
                                mGaugePalette.mFirstPalette, 0, 25, 0);
    menu->GetSubOam()->DrawCell(&mGaugeCells, &mGaugeAnimations, 128, 50 + mFade.mLayers[2].mY, mGaugeChars.mTileOffset,
                                mGaugePalette.mFirstPalette, 0, 26, 0);
    menu->GetSubOam()->DrawCell(&mGaugeCells, &mGaugeAnimations, 8, 66 + mFade.mLayers[2].mY, mGaugeChars.mTileOffset,
                                mGaugePalette.mFirstPalette, 0, 27, 0);
    menu->GetSubOam()->DrawCell(&mGaugeCells, &mGaugeAnimations, 124, 66 + mFade.mLayers[2].mY, mGaugeChars.mTileOffset,
                                mGaugePalette.mFirstPalette, 0, 28, 0);
    if (mShowParty) {
        if (mFaces[index].mLoaded) {
            menu->GetSubOam()->DrawCell(&mFaces[index].mCells, &mFaces[index].mAnimations, 4, 8 + mFade.mLayers[2].mY,
                                        mFaceChars.mTileOffset, mFacePalette.mFirstPalette, 0, 0, 0);
        }
        if (mShowStatus) {
            slot       = 3;
            u8 count   = 0;
            show       = true;
            s32 source = MenuManager::GetInstance()->mCharacterSource;
            if (source == 0) {
                slot = menu->GetCharacterSlot();
            } else {
                show = false;
                if (source == 1) {
                    for (u32 i = 0; i < 3; i++) {
                        s8 party = gGameData->mPartyIds[(u8) i];
                        if (party == menu->GetCharacterSlot()) {
                            slot = i;
                            show = true;
                            break;
                        }
                    }
                }
            }
            if (show) {
                cCondition *conditions = &gCharacterManager->GetCharacter(slot)->mStats.mConditions;
                for (s32 i = 0; i < 10; i++) {
                    if (conditions->mActive[i + 1]) {
                        s32 y = 8 + 16 * (count / 2);
                        s32 x = 200 + 24 * (count % 2);
                        menu->GetSubOam()->DrawCell(&mStatusCells, &mStatusAnimations, x, y + mFade.mLayers[2].mY,
                                                    mStatusChars.mTileOffset, mStatusPalette.mFirstPalette, 0, i, 0);
                        count++;
                    }
                }
            }
        }
    }
}

static inline u16 ClampStat(s32 value, s32 minimum, s32 maximum) {
    if (value < minimum) {
        value = minimum;
    } else if (value > maximum) {
        value = maximum;
    }
    return value;
}

void cFieldMenu::DrawStats() {
    s32 rank;
    Inventory *inventory;
    cMainGuildDataSave *save;
    cMainGuildDone *done;
    cMainGuildConfirm *confirm;
    bool live;
    u32 slot;
    s32 menuId;
    s32 attrIndex, statIndex;
    cChrParam *params;
    StatModifiers *bonuses;
    s8 party;
    s32 hpChange, spChange;
    s16 strChange, agiChange, vitChange, intChange, dexChange, lukChange;
    s32 hp, sp;
    s32 job;
    MenuManager *menu = MenuManager::GetInstance();
    params            = cChrParam::GetInstance();
    rank              = 0;
    if (!mShowParty) {
        return;
    }

    UnitStats *stats = menu->GetStats();
    bonuses          = &menu->mBonuses;
    UnitStats base;

    s16 changes[14];
    CharacterAppearance appearance;
    StatModifiers oldBonuses, rates, oldExtra, extra;

    memset(&extra, 0, sizeof(extra));
    memset(&oldExtra, 0, sizeof(oldExtra));
    switch (MenuManager::GetInstance()->GetMode()) {
        case 21:
        case 22: {
            memcpy(&base, stats, sizeof(base));
            memcpy(&oldBonuses, bonuses, sizeof(oldBonuses));
            u8 slot              = menu->GetCharacterSlot();
            cGuildManager *guild = cGuildManager::GetInstance();
            appearance           = guild->mRecruits[guild->mOrder[slot]].mAppearance;
            job                  = appearance.mJob % 17;
            MI_CpuFill16(&rates, 100, sizeof(rates));
            hp = (s16) stats->mHp;
            sp = (s16) stats->mSp;
            break;
        }
        case 27:
        case 28:
        case 29:
        case 30:
        case 31:
        case 32: {
            s32 id = MenuManager::GetInstance()->GetMainMenu()->mMenuId;
            cUnit unit;
            if (id == 28) {
                save = static_cast<cMainGuildDataSave *>(MenuManager::GetInstance()->GetMainMenu());
                if (save->mResults[menu->mItemId] != SaveManager::SUCCESS) {
                    return;
                }
                const cUnit *preview = &save->mUnits[0];
                unit                 = *preview;
                inventory            = (Inventory *) save->mSaves[menu->mItemId]->mInventory;
            } else if (id == 26) {
                done = static_cast<cMainGuildDone *>(MenuManager::GetInstance()->GetMainMenu());
                if (done->mResult != SaveManager::SUCCESS) {
                    return;
                }
                const cUnit *preview = &done->mUnit;
                unit                 = *preview;
                inventory            = (Inventory *) done->mSave->mInventory;
            } else if (id == 25) {
                confirm = static_cast<cMainGuildConfirm *>(MenuManager::GetInstance()->GetMainMenu());
                if (confirm->mResults[menu->mItemId] != SaveManager::SUCCESS) {
                    return;
                }
                const cUnit *preview = &confirm->mUnit;
                unit                 = *preview;
                inventory            = (Inventory *) confirm->mSaves[menu->mItemId]->mInventory;
            }
            mZeny      = inventory->mZeny;
            base       = unit.mStats;
            oldBonuses = unit.mBonuses;
            job        = unit.mAppearance.mJob % 17;
            memcpy(stats, &base, sizeof(base));
            memcpy(bonuses, &oldBonuses, sizeof(oldBonuses));
            rank = (s16) unit.mSettings.mRebirthCount;
            hp   = (s16) stats->mHp;
            sp   = (s16) stats->mSp;
            break;
        }
        default: {
            live = false;
            slot = 3;
            switch (MenuManager::GetInstance()->mCharacterSource) {
                case 0:
                default:
                    live = true;
                    slot = menu->GetCharacterSlot();
                    break;
                case 1:
                    for (u32 i = 0; i < 3; i++) {
                        party = gGameData->mPartyIds[(u8) i];
                        if (party == menu->GetCharacterSlot()) {
                            live = true;
                            slot = i;
                            break;
                        }
                    }
                    break;
                case 2:
                    break;
            }
            if (live) {
                cCharacter *character = gCharacterManager->GetCharacter(slot);
                if (!character) {
                    return;
                }
                menuId = MenuManager::GetInstance()->GetMainMenu()->mMenuId;
                if (menuId == 33 || menuId == 34) {
                    memcpy(&base, stats, sizeof(base));
                    memcpy(&oldBonuses, bonuses, sizeof(oldBonuses));
                    job = character->mJob;
                    hp  = (s16) base.mHp;
                    sp  = (s16) base.mSp;
                    break;
                }
                job = character->mJob;
                UnitSettings settings;
                character->mStats.GetBase(&base);
                character->mStats.GetBonuses(&oldBonuses);
                character->mStats.GetRates(&rates);
                character->mStats.GetSettings(&settings);
                params->CalcBonuses(&oldBonuses, character->GetId(), NULL, false, true, true);
                if (menuId == 18 || menuId == 12 || (menuId >= 40 && menuId <= 43) ||
                    (menuId == 13 && menu->mDetailCategory == 1)) {
                    params->CalcRates(&extra, character->GetId(), NULL, false);
                    params->CalcRateBonuses(&base, &oldBonuses, &extra, &oldExtra);
                    if (menuId == 12) {
                        memcpy(&extra, &oldExtra, sizeof(extra));
                    } else {
                        StatModifiers preview = menu->mRates;
                        params->CalcRateBonuses(stats, bonuses, &preview, &extra);
                    }
                    params->CalcCharacterStats(&base, &oldBonuses, &rates, character->GetId(), character->UsesBow(), false);
                    hp = (s16) base.mHp;
                    sp = (s16) base.mSp;
                } else {
                    params->CalcRates(&extra, character->GetId(), NULL, false);
                    params->CalcRateBonuses(&base, &oldBonuses, &extra, &oldExtra);
                    params->CalcRates(&rates, character->GetId(), NULL, true);
                    params->CalcRateBonuses(&base, &oldBonuses, &rates, &extra);
                    params->CalcCharacterStats(&base, &oldBonuses, &rates, character->GetId(), character->UsesBow(), false);
                    hp = (s16) character->mStats.GetHp();
                    sp = (s16) character->mStats.mBase.mSp;
                }
                rank = (s16) settings.mRebirthCount;
            } else {
                base       = gGameData->GetUnit(menu->GetCharacterSlot())->mStats;
                appearance = gGameData->GetUnit(menu->GetCharacterSlot())->mAppearance;
                job        = appearance.mJob % 17;
                memset(&oldBonuses, 0, sizeof(oldBonuses));
                MI_CpuFill16(&rates, 100, sizeof(rates));
                Inventory::GetInstance()->UpdateBonuses(menu->GetCharacterSlot(), NULL);
                params->SetJobBonuses(&oldBonuses, job, base.mJobLevel);
                params->AddEquipmentBonuses(&oldBonuses, menu->GetCharacterSlot(), NULL);
                params->AddEquipmentRates(&rates, menu->GetCharacterSlot(), NULL);
                params->CalcRateBonuses(&base, &oldBonuses, &rates, &oldExtra);
                ItemType left, right;
                Inventory::GetInstance()->GetEquippedItem(menu->GetCharacterSlot(), SLOT_LEFT_HAND, &left, NULL);
                Inventory::GetInstance()->GetEquippedItem(menu->GetCharacterSlot(), SLOT_RIGHT_HAND, &right, NULL);
                // Original bug: no unit is of kind 4. The game means mWeaponType, and calculates the attack of archers as
                // melee here.
                params->CalcStats(&base, &oldBonuses, &rates, job, left, right, appearance.mKind == 4, false);
                rank = (s16) gGameData->GetUnit(menu->GetCharacterSlot())->mSettings.mRebirthCount;
                memcpy(stats, &base, sizeof(base));
                memcpy(bonuses, &oldBonuses, sizeof(oldBonuses));
                memcpy(&extra, &oldExtra, sizeof(extra));
                hp = (s16) base.mHp;
                sp = (s16) base.mSp;
            }
            break;
        }
    }
    hpChange   = stats->mMaxHp + extra.mMaxHp - (base.mMaxHp + oldExtra.mMaxHp);
    spChange   = stats->mMaxSp + extra.mMaxSp - (base.mMaxSp + oldExtra.mMaxSp);
    changes[0] = stats->mStr - base.mStr;
    changes[1] = stats->mAgi - base.mAgi;
    changes[2] = stats->mVit - base.mVit;
    changes[3] = stats->mInt - base.mInt;
    changes[4] = stats->mDex - base.mDex;
    changes[5] = stats->mLuk - base.mLuk;
    changes[6] =
        stats->mMinAttack + bonuses->mAttack + extra.mAttack - (base.mMinAttack + oldBonuses.mAttack + oldExtra.mAttack);
    changes[7] = stats->mDefense + bonuses->mDefense + extra.mDefense + stats->mVit + bonuses->mVit -
                 (base.mDefense + oldBonuses.mDefense + oldExtra.mDefense + base.mVit + oldBonuses.mVit);
    changes[8] = stats->mMinMagicAttack + bonuses->mMagicAttack + extra.mMagicAttack -
                 (base.mMinMagicAttack + oldBonuses.mMagicAttack + oldExtra.mMagicAttack);
    changes[9] = stats->mMagicDefense + bonuses->mMagicDefense + extra.mMagicDefense + stats->mInt + bonuses->mInt -
                 (base.mMagicDefense + oldBonuses.mMagicDefense + oldExtra.mMagicDefense + base.mInt + oldBonuses.mInt);
    changes[10] = stats->mHit + bonuses->mHit + extra.mHit - (base.mHit + oldBonuses.mHit + oldExtra.mHit);
    changes[11] = stats->mFlee + bonuses->mFlee + extra.mFlee - (base.mFlee + oldBonuses.mFlee + oldExtra.mFlee);
    changes[12] =
        stats->mCritical + bonuses->mCritical + extra.mCritical - (base.mCritical + oldBonuses.mCritical + oldExtra.mCritical);
    changes[13] = stats->mAttackSpeed + bonuses->mAttackSpeed + extra.mAttackSpeed -
                  (base.mAttackSpeed + oldBonuses.mAttackSpeed + oldExtra.mAttackSpeed);
    strChange = bonuses->mStr + extra.mStr - (oldBonuses.mStr + oldExtra.mStr);
    agiChange = bonuses->mAgi + extra.mAgi - (oldBonuses.mAgi + oldExtra.mAgi);
    vitChange = bonuses->mVit + extra.mVit - (oldBonuses.mVit + oldExtra.mVit);
    intChange = bonuses->mInt + extra.mInt - (oldBonuses.mInt + oldExtra.mInt);
    dexChange = bonuses->mDex + extra.mDex - (oldBonuses.mDex + oldExtra.mDex);
    lukChange = bonuses->mLuk + extra.mLuk - (oldBonuses.mLuk + oldExtra.mLuk);
    menu->GetSubOam()->DrawCell(&mGaugeCells, &mGaugeAnimations, 84, 68 + mFade.mLayers[2].mY, mGaugeChars.mTileOffset,
                                mGaugePalette.mFirstPalette, 0, 30, 0);
    menu->GetSubOam()->DrawCell(&mGaugeCells, &mGaugeAnimations, 204, 68 + mFade.mLayers[2].mY, mGaugeChars.mTileOffset,
                                mGaugePalette.mFirstPalette, 0, 30, 0);
    if (base.mBaseLevel / 10 > 0) {
        menu->GetSubOam()->DrawCell(&mGaugeCells, &mGaugeAnimations, 100, 68 + mFade.mLayers[2].mY, mGaugeChars.mTileOffset,
                                    mGaugePalette.mFirstPalette, 0, 32 + base.mBaseLevel / 10, 0);
    }
    menu->GetSubOam()->DrawCell(&mGaugeCells, &mGaugeAnimations, 108, 68 + mFade.mLayers[2].mY, mGaugeChars.mTileOffset,
                                mGaugePalette.mFirstPalette, 0, 32 + base.mBaseLevel % 10, 0);
    if (base.mJobLevel / 10 > 0) {
        menu->GetSubOam()->DrawCell(&mGaugeCells, &mGaugeAnimations, 220, 68 + mFade.mLayers[2].mY, mGaugeChars.mTileOffset,
                                    mGaugePalette.mFirstPalette, 0, 32 + base.mJobLevel / 10, 0);
    }
    menu->GetSubOam()->DrawCell(&mGaugeCells, &mGaugeAnimations, 228, 68 + mFade.mLayers[2].mY, mGaugeChars.mTileOffset,
                                mGaugePalette.mFirstPalette, 0, 32 + base.mJobLevel % 10, 0);
    this->DrawAttribute(mText, 32, stats->mStr, (s16) (bonuses->mStr + extra.mStr), menu->GetStatColor(changes[0]),
                        menu->GetStatColor(strChange), 54, 118, 1, false);
    this->DrawAttribute(mText, 32, stats->mAgi, (s16) (bonuses->mAgi + extra.mAgi), menu->GetStatColor(changes[1]),
                        menu->GetStatColor(agiChange), 54, 130, 1, false);
    this->DrawAttribute(mText, 32, stats->mVit, (s16) (bonuses->mVit + extra.mVit), menu->GetStatColor(changes[2]),
                        menu->GetStatColor(vitChange), 54, 142, 1, false);
    this->DrawAttribute(mText, 32, stats->mInt, (s16) (bonuses->mInt + extra.mInt), menu->GetStatColor(changes[3]),
                        menu->GetStatColor(intChange), 54, 154, 1, false);
    this->DrawAttribute(mText, 32, stats->mDex, (s16) (bonuses->mDex + extra.mDex), menu->GetStatColor(changes[4]),
                        menu->GetStatColor(dexChange), 54, 166, 1, false);
    this->DrawAttribute(mText, 32, stats->mLuk, (s16) (bonuses->mLuk + extra.mLuk), menu->GetStatColor(changes[5]),
                        menu->GetStatColor(lukChange), 54, 178, 1, true);
    this->DrawNumber(stats->mMaxHp < hp ? stats->mMaxHp : hp, 44, 52 + mFade.mLayers[2].mY, 0);
    menu->GetSubOam()->DrawCell(&mGaugeCells, &mGaugeAnimations, 75, 52 + mFade.mLayers[2].mY, mGaugeChars.mTileOffset,
                                mGaugePalette.mFirstPalette, 0, 31, 0);
    this->DrawNumber(stats->mMaxHp, 84, 52 + mFade.mLayers[2].mY, menu->GetStatColor(hpChange));
    this->DrawNumber(stats->mMaxSp < sp ? stats->mMaxSp : sp, 164, 52 + mFade.mLayers[2].mY, 0);
    menu->GetSubOam()->DrawCell(&mGaugeCells, &mGaugeAnimations, 196, 52 + mFade.mLayers[2].mY, mGaugeChars.mTileOffset,
                                mGaugePalette.mFirstPalette, 0, 31, 0);
    this->DrawNumber(stats->mMaxSp, 204, 52 + mFade.mLayers[2].mY, menu->GetStatColor(spChange));
    {
        s32 color = menu->GetStatColor(changes[6]);
        this->DrawStat(mText, 32, ClampStat(stats->mMinAttack + bonuses->mAttack + extra.mAttack, 0, 999), 0, color, 203, 94,
                       1);
    }
    {
        s32 color = menu->GetStatColor(changes[7]);
        this->DrawStat(mText, 32, ClampStat(stats->mVit + bonuses->mVit + (bonuses->mDefense + extra.mDefense), 0, 999), 0,
                       color, 203, 106, 1);
    }
    {
        s32 color = menu->GetStatColor(changes[8]);
        this->DrawStat(mText, 32,
                       ClampStat(((u32) ((stats->mMaxMagicAttack + extra.mMaxMagicAttack) +
                                         (stats->mMinMagicAttack + extra.mMagicAttack)) /
                                  2) +
                                     bonuses->mMagicAttack,
                                 0, 999),
                       0, color, 203, 118, 1);
    }
    {
        s32 color = menu->GetStatColor(changes[9]);
        this->DrawStat(mText, 32,
                       ClampStat(stats->mInt + bonuses->mInt + (bonuses->mMagicDefense + extra.mMagicDefense), 0, 999), 0,
                       color, 203, 130, 1);
    }
    {
        s32 color = menu->GetStatColor(changes[10]);
        this->DrawStat(mText, 32, ClampStat(stats->mHit + bonuses->mHit + extra.mHit, 1, 999), 0, color, 203, 142, 1);
    }
    {
        s32 color = menu->GetStatColor(changes[11]);
        this->DrawStat(mText, 32, ClampStat(stats->mFlee + bonuses->mFlee + extra.mFlee, 1, 999), 0, color, 203, 154, 1);
    }
    {
        s32 color = menu->GetStatColor(changes[12]);
        this->DrawStat(mText, 32, ClampStat(stats->mCritical + bonuses->mCritical + extra.mCritical, 1, 100), 0, color, 203,
                       166, 1);
    }
    {
        s32 color = menu->GetStatColor(changes[13]);
        this->DrawStat(mText, 32, ClampStat(stats->mAttackSpeed + bonuses->mAttackSpeed + extra.mAttackSpeed, 1, 200), 0,
                       color, 203, 178, 1);
    }
    MenuOam::Params oam;
    oam.x           = 0;
    oam.y           = mFade.mLayers[2].mY;
    oam.affineIndex = 0;
    oam.palette     = mGaugePalette.mFirstPalette;
    oam.tile        = mBarChars.mTileOffset;
    oam.flags       = 1;
    menu->GetSubOam()->AddOam(&oam, sBars, 12);
    menu->GetSubOam()->DrawCell(&mGaugeCells, &mGaugeAnimations, 36, 56 + mFade.mLayers[2].mY, mGaugeChars.mTileOffset,
                                mGaugePalette.mFirstPalette, 1, 29, 0);
    menu->GetSubOam()->DrawCell(&mGaugeCells, &mGaugeAnimations, 156, 56 + mFade.mLayers[2].mY, mGaugeChars.mTileOffset,
                                mGaugePalette.mFirstPalette, 1, 29, 0);
    menu->GetSubOam()->DrawCell(&mGaugeCells, &mGaugeAnimations, 36, 72 + mFade.mLayers[2].mY, mGaugeChars.mTileOffset,
                                mGaugePalette.mFirstPalette, 1, 29, 0);
    menu->GetSubOam()->DrawCell(&mGaugeCells, &mGaugeAnimations, 156, 72 + mFade.mLayers[2].mY, mGaugeChars.mTileOffset,
                                mGaugePalette.mFirstPalette, 1, 29, 0);
    s16 current = stats->mMaxHp < hp ? stats->mMaxHp : hp;
    u32 percent = 100 * current / (s16) stats->mMaxHp;
    this->DrawBar(mBars[0], percent, 100, percent <= 30 ? 3 : 0, &mGaugePalette);
    // Original bug: this limits the SP by comparing the HP.
    if (stats->mMaxHp < hp) {
        sp = stats->mMaxSp;
    }
    percent = 100 * (s16) sp / (s16) stats->mMaxSp;
    this->DrawBar(mBars[1], percent, 100, percent <= 30 ? 3 : 1, &mGaugePalette);
    if (base.mBaseLevel >= 99) {
        percent = 0;
    } else {
        percent = 100 * base.mBaseExp / params->GetBaseExp(base.mBaseLevel);
    }
    this->DrawBar(mBars[2], percent, 100, 2, &mGaugePalette);
    percent     = 0;
    u8 maxLevel = params->GetMaxJobLevel(job, rank);
    if (base.mJobLevel < maxLevel) {
        percent = 100 * base.mJobExp / params->GetJobExp(job, (u8) base.mJobLevel);
    }
    this->DrawBar(mBars[3], percent, 100, 2, &mGaugePalette);

    if (!mFade.mLayers[3].mFrames) {
        for (attrIndex = 0; attrIndex < 6; attrIndex++) {
            if (changes[attrIndex] != 0) {
                s32 sign;
                if (changes[attrIndex] == 0) {
                    sign = 2;
                } else if (changes[attrIndex] <= 0) {
                    sign = 1;
                } else {
                    sign = 0;
                }
                menu->GetSubOam()->DrawCell(&mGaugeCells, &mGaugeAnimations, 92, 114 + attrIndex * 12, mGaugeChars.mTileOffset,
                                            mGaugePalette.mFirstPalette, 0, sChangeIcons[sign], 0);
            }
        }
        for (statIndex = 0; statIndex < 8; statIndex++) {
            if (changes[statIndex + 6] != 0) {
                s32 sign;
                if (changes[statIndex + 6] == 0) {
                    sign = 2;
                } else if (changes[statIndex + 6] <= 0) {
                    sign = 1;
                } else {
                    sign = 0;
                }
                menu->GetSubOam()->DrawCell(&mGaugeCells, &mGaugeAnimations, 232, 90 + statIndex * 12, mGaugeChars.mTileOffset,
                                            mGaugePalette.mFirstPalette, 0, sChangeIcons[sign], 0);
            }
        }
    }

    oam.x           = 0;
    oam.y           = mFade.mLayers[2].mY;
    oam.affineIndex = 0;
    oam.palette     = mLabelPalette.mFirstPalette;
    oam.tile        = mLabelChars.mTileOffset;
    oam.flags       = 0;
    menu->GetSubOam()->AddOam(&oam, sLabels, 4);
    oam.x    = 6;
    oam.y    = mFade.mLayers[2].mY + 22;
    oam.tile = mLabelChars.mTileOffset + 32;
    menu->GetSubOam()->AddOam(&oam, sLabels, 4);
}

void cFieldMenu::DrawText() {
    MenuManager *menu    = MenuManager::GetInstance();
    MenuManager *manager = MenuManager::GetInstance();
    if (!mShowParty) {
        return;
    }
    s32 spacing = 12;
    if (gGameData->mLanguage == 1) {
        spacing = 6;
    }
    CharacterAppearance appearance;
    switch (manager->GetMode()) {
        case 21:
        case 22: {
            u8 slot              = menu->GetCharacterSlot();
            cGuildManager *guild = cGuildManager::GetInstance();
            appearance           = guild->mRecruits[guild->mOrder[slot]].mAppearance;
            menu->SetMenuMessage(104 + menu->GetCharacterSlot());
            this->DrawShortMessage(mLabels, 4, 0, &menu->mMenuMessage, 0, 0, 0, spacing);
            menu->SetJobMessage(appearance.mJob % 17);
            this->DrawShortMessage(mLabels + 0x400, 4, 0, &menu->mJobMessage, 0, 0, 0, spacing);
            break;
        }
        case 27:
        case 28:
        case 29:
        case 30:
        case 31:
        case 32: {
            s32 id = MenuManager::GetInstance()->GetMainMenu()->mMenuId;
            cUnit unit;
            if (id == 28) {
                cMainGuildDataSave *save = static_cast<cMainGuildDataSave *>(manager->GetMainMenu());
                if (save->mResults[menu->mItemId] != SaveManager::SUCCESS) {
                    return;
                }
                const cUnit *preview = &save->mUnits[0];
                unit                 = *preview;
            } else if (id == 26) {
                cMainGuildDone *done = static_cast<cMainGuildDone *>(manager->GetMainMenu());
                if (done->mResult != SaveManager::SUCCESS) {
                    return;
                }
                const cUnit *preview = &done->mUnit;
                unit                 = *preview;
            } else if (id == 25) {
                cMainGuildConfirm *confirm = static_cast<cMainGuildConfirm *>(manager->GetMainMenu());
                if (confirm->mResults[menu->mItemId] != SaveManager::SUCCESS) {
                    return;
                }
                const cUnit *preview = &confirm->mUnit;
                unit                 = *preview;
            }
            appearance = unit.mAppearance;
            mMessage.Format(unit.mName);
            this->DrawShortMessage(mLabels, 4, 0, &mMessage, 0, 0, 0, spacing);
            menu->SetJobMessage(appearance.mJob % 17);
            this->DrawShortMessage(mLabels + 0x400, 4, 0, &menu->mJobMessage, 0, 0, 0, spacing);
            break;
        }
        default:
            if (!MenuManager::GetInstance()->mCharacterSource) {
                cCharacter *character = gCharacterManager->GetCharacter(menu->GetCharacterSlot());
                if (!character) {
                    return;
                }
                appearance = character->GetAppearance();
                mMessage.Format(character->mName);
                this->DrawShortMessage(mLabels, 4, 0, &mMessage, 0, 0, 0, spacing);
                menu->SetJobMessage(appearance.mJob % 17);
                this->DrawShortMessage(mLabels + 0x400, 4, 0, &menu->mJobMessage, 0, 0, 0, spacing);
            } else {
                appearance = gGameData->GetUnit(menu->GetCharacterSlot())->mAppearance;
                mMessage.Format(gGameData->GetUnit(menu->GetCharacterSlot())->mName);
                this->DrawShortMessage(mLabels, 4, 0, &mMessage, 0, 0, 0, spacing);
                menu->SetJobMessage(appearance.mJob % 17);
                this->DrawShortMessage(mLabels + 0x400, 4, 0, &menu->mJobMessage, 0, 0, 0, spacing);
            }
            break;
    }
}

void cFieldMenu::ClearText() {
    MI_CpuClearFast(mText, sizeof(mText));
    MI_CpuClearFast(mLabels, sizeof(mLabels));
}

void cFieldMenu::VBlank(s32 arg) {
    if (mState == 5 || mState == 6) {
        MI_CpuCopyFast(MenuManager::GetInstance()->GetSubOam()->mObjects, (void *) HW_DB_OAM, HW_DB_OAM_SIZE);
        MI_CpuCopyFast(mBars, mBarChars.GetAddress(), sizeof(mBars));
        MI_CpuCopyFast(mText, mTextChars.GetAddress(), sizeof(mText));
        MI_CpuCopyFast(mLabels, mLabelChars.GetAddress(), sizeof(mLabels));
    }
}

void cFieldMenu::FreeGraphics() {
    s32 i;
    if (mGaugeChars.IsAllocated()) {
        MenuManager *menu = MenuManager::GetInstance();
        MI_CpuClearFast(mBarChars.GetAddress(), sizeof(mBars));
        MI_CpuClearFast(mTextChars.GetAddress(), sizeof(mText));
        mBuffer.Free();
        mGaugeCells.Free();
        mGaugeAnimations.Free();
        mStatusCells.Free();
        mStatusAnimations.Free();
        menu->GetSubOam()->Clear();
        MI_CpuCopyFast(menu->GetSubOam()->mObjects, (void *) HW_DB_OAM, HW_DB_OAM_SIZE);
        menu->GetSubObj()->FreeChars(&mBarChars);
        menu->GetSubObj()->FreeChars(&mGaugeChars);
        menu->GetSubObj()->FreeChars(&mStatusChars);
        menu->GetSubObj()->FreeChars(&mLabelChars);
        menu->GetSubObjPalette()->FreePalette(&mGaugePalette);
        menu->GetSubObjPalette()->FreePalette(&mStatusPalette);
        menu->GetSubObj()->FreeChars(&mFaceChars);
        menu->GetSubObjPalette()->FreePalette(&mFacePalette);
        for (i = 0; i < 3; i++) {
            if (mFaces[i].mLoaded) {
                mFaces[i].mChars.Free();
                mFaces[i].mPalette.Free();
                mFaces[i].mCells.Free();
                mFaces[i].mAnimations.Free();
                mFaces[i].mLoaded = false;
            }
        }
        menu->GetSubBg()->FreeChars(&mBgChars);
        menu->GetSubBg()->FreeChars(&mBlankTile);
        menu->GetSubBg()->FreeChars(&mTextChars);
        menu->GetSubBgPalette()->FreePalette(&mBgPalette);
        menu->GetSubBgPalette()->FreePalette(&mTextPalette);
        menu->GetSubBg()->FreeScreen(&mBg0);
        menu->GetSubBg()->FreeScreen(&mBg1);
        menu->GetSubBg()->FreeScreen(&mBg2);
        menu->GetSubBg()->FreeScreen(&mBg3);
        GXS_SetVisiblePlane(GX_PLANEMASK_NONE);
    }
}

void cFieldMenu::Release() {
    if (mSelf != NULL) {
        this->FreeGraphics();
        mSelf = NULL;
    }
}

bool cFieldMenu::HitButton(MenuTouch *touch, u8 index) {
    return false;
}

bool cFieldMenu::CancelButton(MenuTouch *touch, u8 index) {
    return false;
}

void cFieldMenu::LoadFaces() {
    cFile::ChangeDir(gGameData->Get2DPath("/up_menu/face"));
    this->FreeFaces();
    for (s32 i = 0; i < 3; i++) {
        CharacterAppearance appearance;
        switch (MenuManager::GetInstance()->GetMode()) {
            case 21:
            case 22: {
                if (MenuManager::GetInstance()->GetCharacterSlot() >= 9) {
                    mFaces[i].mLoaded = false;
                    continue;
                }
                u8 slot              = MenuManager::GetInstance()->GetCharacterSlot();
                cGuildManager *guild = cGuildManager::GetInstance();
                appearance           = guild->mRecruits[guild->mOrder[slot]].mAppearance;
                break;
            }
            case 27:
            case 28:
            case 29:
            case 30:
            case 31:
            case 32: {
                if (i > 0) {
                    continue;
                }
                s32 id = MenuManager::GetInstance()->GetMainMenu()->mMenuId;
                cUnit unit;
                if (id == 28) {
                    cMainGuildDataSave *save = static_cast<cMainGuildDataSave *>(MenuManager::GetInstance()->GetMainMenu());
                    if (save->mResults[MenuManager::GetInstance()->mItemId] != SaveManager::SUCCESS) {
                        mFaces[i].mLoaded = false;
                        return;
                    }
                    const cUnit *preview = &save->mUnits[0];
                    unit                 = *preview;
                } else if (id == 26) {
                    cMainGuildDone *done = static_cast<cMainGuildDone *>(MenuManager::GetInstance()->GetMainMenu());
                    if (done->mResult != SaveManager::SUCCESS) {
                        mFaces[i].mLoaded = false;
                        return;
                    }
                    const cUnit *preview = &done->mUnit;
                    unit                 = *preview;
                } else if (id == 25) {
                    cMainGuildConfirm *confirm = static_cast<cMainGuildConfirm *>(MenuManager::GetInstance()->GetMainMenu());
                    if (confirm->mResults[MenuManager::GetInstance()->mItemId] != SaveManager::SUCCESS) {
                        mFaces[i].mLoaded = false;
                        return;
                    }
                    const cUnit *preview = &confirm->mUnit;
                    unit                 = *preview;
                }
                appearance = unit.mAppearance;
                break;
            }
            default:
                if (!MenuManager::GetInstance()->mCharacterSource) {
                    if (!gCharacterManager->GetCharacter(i)) {
                        mFaces[i].mLoaded = false;
                        continue;
                    }
                    appearance = gCharacterManager->GetCharacter(i)->GetAppearance();
                } else {
                    u8 slot    = MenuManager::GetInstance()->GetCharacterSlot();
                    appearance = gGameData->GetUnit(slot)->mAppearance;
                }
                break;
        }
        char path[512] = {};
        u8 gender      = appearance.mHead / 23;
        u8 color       = appearance.mPalette % 8 + gender * 8;
        u8 face        = appearance.mHead % 23;
        u16 id         = 0x1600 + gender * 0x80 + face;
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
    this->UploadFace();
}

void cFieldMenu::UploadFace() {
    u8 index = MenuManager::GetInstance()->GetCharacterSlot() % 3;
    if (mFaces[index].mLoaded) {
        LoadObjChars(MenuManager::GetInstance()->GetSubObj(), &mFaceChars, &mFaces[index].mChars);
        LoadObjPalette(MenuManager::GetInstance()->GetSubObjPalette(), &mFacePalette, &mFaces[index].mPalette);
    }
}

void cFieldMenu::FreeFaces() {
    if (mFaceChars.IsAllocated()) {
        MenuManager::GetInstance()->GetSubObj()->FreeChars(&mFaceChars);
        MenuManager::GetInstance()->GetSubObjPalette()->FreePalette(&mFacePalette);
    }
    for (s32 i = 0; i < 3; i++) {
        if (mFaces[i].mLoaded) {
            mFaces[i].mChars.Free();
            mFaces[i].mPalette.Free();
            mFaces[i].mCells.Free();
            mFaces[i].mAnimations.Free();
            mFaces[i].mLoaded = false;
        }
    }
}

void cFieldMenu::UpdatePalette(u8 index, u8 frame) {

    if (frame != mPalettes[index].mLastFrame) {
        mPalettes[index].mLastFrame = frame;
        s8 offsets[10]              = {1, 6, 1, 6, 1, 6, 11, 11, 11, 11};
        MI_CpuCopy8((u16 *) mPalettes[index].mPalette.mData->pRawData + frame * 16 + 1,
                    mPalettes[index].mColors + offsets[index], 10);
    }
}

bool cFieldMenu::IsFading() {
    return mFade.IsActive();
}
