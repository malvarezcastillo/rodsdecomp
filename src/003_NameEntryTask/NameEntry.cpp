#include "003_NameEntryTask/NameEntry.hpp"
#include "Menu/MenuFace.hpp"
#include "Menu/MenuGraphics.hpp"
#include "Script/LuaScript.hpp"
#include "Sound/SoundManager.hpp"
#include "System/cFile.hpp"
#include "Text/CFontManager.hpp"
#include <stdio.h>
#include <string.h>

#pragma thumb on

static void LoadPalette(cNtrPltRamBlk *block, const char *path, bool main) {
    MenuPalette file;
    file.Load(path);
    NNSG2dPaletteData *data = file.mData;
    NNSG2dPaletteCompressInfo *info;
    u32 size;
    if (NNS_G2dGetUnpackedPaletteCompressInfo(file.mBuffer.mData, &info)) {
        size = info->numPalette * 32;
    } else {
        size = data->szByte;
    }
    if (!block->IsAllocated()) {
        if (main) {
            MenuManager::GetInstance()->GetMainBgPalette()->Allocate(block, size);
        } else {
            MenuManager::GetInstance()->GetSubBgPalette()->Allocate(block, size);
        }
    }
    MI_CpuCopyFast(data->pRawData, block->GetAddress(), size);
}

static void DrawMessage(s32 id, void *tiles, cMessage *message, u16 x, u16 y, s32 color, u8 spacing) {
    Font *font = &CFontManager::GetInstance()->mFonts[0];
    message->SetMessage(id);
    message->SetPosition(0);
    for (u8 i = 0; i < message->mLength; ++i) {
        u16 c = message->GetChar(true);
        if (!c || c == 0xFFFC) {
            break;
        }
        u8 width = font->DrawChar(tiles, 32, c, x, y, color);
        if (!spacing) {
            x += width;
        } else {
            x += spacing;
        }
    }
}

static void DrawName(const char *text, void *tiles, cMessage *message, u16 x, u16 y, bool fixed) {
    Font *font = &CFontManager::GetInstance()->mFonts[0];
    message->Format(text);
    message->SetPosition(0);
    for (u8 i = 0; i < message->mLength; ++i) {
        u16 c = message->GetChar(true);
        if (!c || c == 0xFFFC) {
            break;
        }
        u8 width = font->DrawChar(tiles, 32, c, x, y, 1);
        if (fixed) {
            x += 16;
        } else {
            x += width;
        }
    }
}

static void DrawString(const char *text, void *tiles, u16 x, u16 y, s32 font, s32 color, u8 spacing) {
    while (s8 c = *text++) {
        u8 width = CFontManager::GetInstance()->mFonts[font].DrawChar(tiles, 32, c, x, y, color);
        if (!spacing) {
            x += width;
        } else {
            x += spacing;
        }
    }
}

NameEntry::NameEntry(char *out, u8 capacity, const char *initial, s32 type) :
    mMessage(60),
    mBuffer(0),
    mKeyboard(mName, capacity, initial),
    mOutput(out),
    mCapacity(capacity),
    mType(type) {
    Init();
    if (mType != 4) {
        DrawSub();
    }
}

NameEntry::~NameEntry() {
    Unload();
}

void NameEntry::Init() {
    mTouch.Read();
    mState = 0;
    if (mType != 4) {
        DisableVramBanks();
        GX_SetBankForTex(GX_VRAM_TEX_01_AB);
        GX_SetBankForTexPltt(GX_VRAM_TEXPLTT_0_F);
        GX_SetBankForBG(GX_VRAM_BG_128_D);
        GX_SetBankForOBJ(GX_VRAM_OBJ_16_G);
        GX_SetBankForSubBG(GX_VRAM_SUB_BG_128_C);
        GX_SetBankForSubOBJ(GX_VRAM_SUB_OBJ_16_I);
        GX_SetBankForSubBGExtPltt(GX_VRAM_SUB_BGEXTPLTT_0123_H);
        MenuManager::GetInstance()->InitVram(GX_VRAM_BG_128_D, GX_VRAM_OBJ_16_G, GX_VRAM_SUB_BG_128_C, GX_VRAM_SUB_OBJ_16_I);
    }
    LoadMain();
    if (mType != 4) {
        LoadSub();
    }
    if (!mBuffer.mData) {
        mBuffer.func_02040528(data_020ddb30->GetLocalizedPath("msg_nameEntry.msg", 0));
        mMessage.SetData(mBuffer.mData);
        mMessage.SetMessage(0);
        mMessage.mLineSpacing = 4;
    }
}

void NameEntry::LoadMain() {
    GX_SetGraphicsMode(GX_DISPMODE_GRAPHICS, GX_BGMODE_0, GX_BG0_AS_3D);
    GX_SetVisibleWnd(GX_WNDMASK_NONE);
    GX_SetVisiblePlane(GX_PLANEMASK_BG1 | GX_PLANEMASK_BG2 | GX_PLANEMASK_BG3 | GX_PLANEMASK_OBJ);
    GX_SetOBJVRamModeChar(GX_OBJVRAMMODE_CHAR_1D_32K);
    G2_SetBG1Priority(1);
    G2_BG1Mosaic(FALSE);
    G2_SetBG1Control(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0x1000, GX_BG_CHARBASE_0x08000,
                     GX_BG_EXTPLTT_23);
    G2_SetBG1Offset(0, 0);
    G2_SetBG2Priority(2);
    G2_BG2Mosaic(FALSE);
    G2_SetBG2ControlText(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0x2000, GX_BG_CHARBASE_0x00000);
    G2_SetBG2Offset(0, 0);
    G2_SetBG3Priority(3);
    G2_BG3Mosaic(FALSE);
    G2_SetBG3ControlText(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0x3000, GX_BG_CHARBASE_0x00000);
    G2_SetBG3Offset(0, 0);
    G2_BlendNone();
    MenuManager::GetInstance()->GetMainBg()->AllocateScreen(&mMainBg1, 1, 0, 24, 0, 0, 2, 2);
    MenuManager::GetInstance()->GetMainBg()->AllocateScreen(&mMainBg2, 2, 0, 24, 0, 0, 0, 4);
    MenuManager::GetInstance()->GetMainBg()->AllocateScreen(&mMainBg3, 3, 0, 24, 0, 0, 0, 6);
    MI_CpuClear8((void *) HW_BG_PLTT, HW_BG_PLTT_SIZE);
    MenuManager::GetInstance()->GetMainBg()->AllocateTiles(&mMainTextChars, 2, 32 * 24);
    {
        MenuCharacters chars;
        chars.Load(data_020ddb30->Get2DPath("/nameEntry/obj/sis15b0_name_obj.NCGR"));
        LoadObjChars(MenuManager::GetInstance()->GetMainObj(), &mObjChars, &chars);
    }
    {
        MenuPalette palette;
        palette.Load(data_020ddb30->Get2DPath("/nameEntry/obj/sis15b0_name_obj.NCLR"));
        LoadObjPalette(MenuManager::GetInstance()->GetMainObjPalette(), &mObjPalette, &palette);
    }
    mCells.Load(data_020ddb30->Get2DPath("/nameEntry/obj/sis15b0_name_obj.NCER"));
    mAnimations.Load(data_020ddb30->Get2DPath("/nameEntry/obj/sis15b0_name_obj.NANR"));
    mAnimation.Init(mCells.mData, mAnimations.mData, NULL);
    mAnimation.SetSequence(17, true);
    cBuffer file(0);
    file.Load(data_020ddb30->Get2DPath("/nameEntry/bg/sis15a0_name_bg_ncl.bin"));
    {
        cNcl palette(file.mData);
        CopyMainBgPalette(mMainPalette, palette);
    }
    file.Load(data_020ddb30->Get2DPath("/nameEntry/bg/sis15a0_name_bg_ncg.bin"));
    {
        cNcg chars(file.mData);
        CopyMainBgChars(mMainChars, chars, 12);
    }
    LoadDialog(mState);
    file.Load(data_020ddb30->Get2DPath("/nameEntry/bg/sis15a0_name_bg2_nsc.bin"));
    {
        cNsc screen(file.mData);
        CopyBgScreen(screen, mMainBg3, mMainChars, mMainPalette, 3);
    }
    LoadPalette(&mMainTextPalette, data_020ddb30->GetLocalizedPath("font.NCLR", 0), true);
    InitTextMap(mMainBg1, mMainTextChars, mMainTextPalette, 1);
}

void NameEntry::LoadSub() {
    GXS_SetGraphicsMode(GX_BGMODE_0);
    GXS_SetVisibleWnd(GX_WNDMASK_NONE);
    GXS_SetVisiblePlane(GX_PLANEMASK_BG0 | GX_PLANEMASK_BG1 | GX_PLANEMASK_BG2 | GX_PLANEMASK_BG3 | GX_PLANEMASK_OBJ);
    GXS_SetOBJVRamModeChar(GX_OBJVRAMMODE_CHAR_1D_32K);
    if (mType == 0 || mType == 1 || mType == 3) {
        G2S_SetBG0Priority(1);
        G2S_BG1Mosaic(FALSE);
        G2S_SetBG0Control(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0x1000, GX_BG_CHARBASE_0x08000,
                          GX_BG_EXTPLTT_01);
        G2S_SetBG0Offset(0, 0);
        G2S_SetBG1Priority(0);
        G2S_BG1Mosaic(FALSE);
        G2S_SetBG1Control(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0x0000, GX_BG_CHARBASE_0x10000,
                          GX_BG_EXTPLTT_23);
        G2S_SetBG1Offset(0, 0);
        G2S_SetBG2Priority(2);
        G2S_BG2Mosaic(FALSE);
        G2S_SetBG2ControlText(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0x2000, GX_BG_CHARBASE_0x08000);
        G2S_SetBG2Offset(0, 0);
        G2S_SetBG3Priority(3);
        G2S_BG3Mosaic(FALSE);
        G2S_SetBG3ControlText(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0x3000, GX_BG_CHARBASE_0x08000);
        G2S_SetBG3Offset(0, 0);
    } else {
        G2S_SetBG1Priority(1);
        G2S_BG1Mosaic(FALSE);
        G2S_SetBG1Control(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0x0000, GX_BG_CHARBASE_0x10000,
                          GX_BG_EXTPLTT_23);
        G2S_SetBG1Offset(0, 0);
        G2S_SetBG1Priority(2);
        G2S_BG2Mosaic(FALSE);
        G2S_SetBG2ControlText(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0x2000, GX_BG_CHARBASE_0x08000);
        G2S_SetBG2Offset(0, 0);
        G2S_SetBG3Priority(3);
        G2S_BG3Mosaic(FALSE);
        G2S_SetBG3ControlText(GX_BG_SCRSIZE_TEXT_256x256, GX_BG_COLORMODE_16, GX_BG_SCRBASE_0x3000, GX_BG_CHARBASE_0x08000);
        G2S_SetBG3Offset(0, 0);
    }
    G2S_BlendNone();
    if (mType == 0 || mType == 1 || mType == 3) {
        MenuManager::GetInstance()->GetSubBg()->AllocateScreen(&mSubBg0, 0, 0, 24, 0, 0, 2, 2);
        MenuManager::GetInstance()->GetSubBg()->AllocateScreen(&mSubBg1, 1, 0, 24, 0, 0, 4, 0);
        MenuManager::GetInstance()->GetSubBg()->AllocateScreen(&mSubBg2, 2, 0, 24, 0, 0, 2, 4);
        MenuManager::GetInstance()->GetSubBg()->AllocateScreen(&mSubBg3, 3, 0, 24, 0, 0, 2, 6);
    } else {
        MenuManager::GetInstance()->GetSubBg()->AllocateScreen(&mSubBg1, 1, 0, 24, 0, 0, 4, 0);
        MenuManager::GetInstance()->GetSubBg()->AllocateScreen(&mSubBg2, 2, 0, 24, 0, 0, 2, 4);
        MenuManager::GetInstance()->GetSubBg()->AllocateScreen(&mSubBg3, 3, 0, 24, 0, 0, 2, 6);
    }
    MI_CpuClearFast(mText, sizeof(mText));
    MI_CpuClear8((void *) HW_DB_BG_PLTT, HW_DB_BG_PLTT_SIZE);
    MenuManager::GetInstance()->GetSubBg()->AllocateTiles(&mSubTextChars, 2, 32 * 24);
    if (mType == 0 || mType == 1 || mType == 3) {
        s32 style, hair;
        if (!mType) {
            style = 1;
            hair  = 1;
        } else if (mType == 1) {
            style = data_020ddb30->mUnits[1].mAppearance.mUnk_08;
            hair  = data_020ddb30->mUnits[1].mAppearance.mUnk_0C;
        } else {
            u8 id       = data_020ddb30->mNameEntryType + 1;
            cUnit *unit = data_020ddb30->GetUnit(id);
            style       = unit->mAppearance.mUnk_08;
            hair        = unit->mAppearance.mUnk_0C;
        }
        cFile::ChangeDir(data_020ddb30->Get2DPath("/up_menu/face"));
        char path[256] = {0};
        u8 gender      = style / 23;
        u8 color       = hair % 8 + gender * 8;
        u8 face        = style % 23;
        u16 id         = 0x1600 + gender * 0x80 + face;
        {
            MenuCharacters chars;
            sprintf(path, "sis%4x_%d_%c.NCGR", id, face + 1, gender == 0 ? 'm' : 'f');
            chars.Load(path);
            LoadObjChars(MenuManager::GetInstance()->GetSubObj(), &mFaceChars, &chars);
        }
        {
            MenuPalette palette;
            sprintf(path, "%s", data_020c4d54[color]);
            palette.Load(path);
            LoadObjPalette(MenuManager::GetInstance()->GetSubObjPalette(), &mFacePalette, &palette);
        }
        sprintf(path, "sis%4x_%d_%c.NCER", id, face + 1, gender == 0 ? 'm' : 'f');
        mFaceCells.Load(path);
        sprintf(path, "sis%4x_%d_%c.NANR", id, face + 1, gender == 0 ? 'm' : 'f');
        mFaceAnimations.Load(path);
    }

    cBuffer file(0);
    if (mType == 0 || mType == 1 || mType == 3) {
        file.Load(data_020ddb30->Get2DPath("/down_menu/bg/sis1506_menu_bg_ncl.bin"));
        {
            cNcl palette(file.mData);
            s32 size = palette.GetSize();
            MenuManager::GetInstance()->GetSubBgPalette()->Allocate(&mSubPalette, size);
            MI_CpuCopyFast(palette.GetColors(), mSubPalette.GetAddress(), size);
        }
        file.Load(data_020ddb30->Get2DPath("/down_menu/bg/sis1506_menu_bg_ncg.bin"));
        {
            cNcg chars(file.mData);
            s32 size = chars.GetSize();
            MenuManager::GetInstance()->GetSubBg()->AllocateChars(&mSubChars2, 5, size);
            MI_CpuCopyFast(chars.GetTiles(), mSubChars2.GetAddress(), size);
        }
        file.Load(data_020ddb30->Get2DPath("/down_menu/bg/sis1800_name_bg1_nsc.bin"));
        {
            cNsc map(file.mData);
            CopyBgScreen(map, mSubBg2, mSubChars2, mSubPalette, 2);
        }
        file.Load(data_020ddb30->Get2DPath("/down_menu/bg/sis1800_name_bg0_nsc.bin"));
        {
            cNsc map(file.mData);
            CopyBgScreen(map, mSubBg0, mSubChars2, mSubPalette, 0);
        }
    } else {
        file.Load(data_020ddb30->Get2DPath("/up_menu/bg/sis1500_menu_bg_ncl.bin"));
        {
            cNcl palette(file.mData);
            s32 size = palette.GetSize();
            MenuManager::GetInstance()->GetSubBgPalette()->Allocate(&mSubPalette, size);
            MI_CpuCopyFast(palette.GetColors(), mSubPalette.GetAddress(), size);
        }
        file.Load(data_020ddb30->Get2DPath("/up_menu/bg/sis1960_text_bg_ncg.bin"));
        {
            cNcg chars(file.mData);
            s32 size = chars.GetSize();
            MenuManager::GetInstance()->GetSubBg()->AllocateChars(&mSubChars2, 8, size);
            MI_CpuCopyFast(chars.GetTiles(), mSubChars2.GetAddress(), size);
        }
        file.Load(data_020ddb30->Get2DPath("/up_menu/bg/sis1960_text_bg1_nsc.bin"));
        {
            cNsc map(file.mData);
            CopyBgScreen(map, mSubBg3, mSubChars2, mSubPalette, 3);
        }
    }
    LoadPalette(&mSubTextPalette, data_020ddb30->GetLocalizedPath("font.NCLR", 0), false);
    InitTextMap(mSubBg1, mSubTextChars, mSubTextPalette, 1);
    if (mType != 0 && mType != 1 && mType != 3) {
        GXS_SetVisiblePlane(GX_PLANEMASK_BG1 | GX_PLANEMASK_BG3);
    } else {
        GXS_SetVisiblePlane(GX_PLANEMASK_BG0 | GX_PLANEMASK_BG1 | GX_PLANEMASK_BG2 | GX_PLANEMASK_OBJ);
    }
}

void NameEntry::Update(fx32 step) {
    mTouch.Read();
    switch (mState) {
        case 0:
            mKeyboard.Update(step);
            UpdateKeyboard();
            break;
        case 1:
            UpdateConfirmation();
            break;
        case 2:
            mAnimation.Tick(FX32_ONE);
            UpdateError();
            break;
    }
}

void NameEntry::UpdateKeyboard() {
    if (mKeyboard.mDone) {
        mState = 1;
        if (mType != 2) {
            bool duplicate = IsDuplicate();
            bool reserved  = IsReserved();
            if (duplicate || reserved) {
                mState = 2;
            }
        }
        LoadDialog(mState);
    }
    if (!mType) {
        mTouch.Check(224, 176, 24, 16, 2);
        if (mTouch.Released() && mTouch.mButton == 2) {
            mState = 4;
            data_020ddbd8->PlaySound(1);
        }
    }
}

bool NameEntry::IsDuplicate() {
    for (u16 i = 0; i <= 15; ++i) {
        cUnit *unit = data_020ddb30->GetUnit(i);
        if (!mType && (i == 0 || i == 1)) {
            continue;
        }
        if (mType == 1 && i == 1) {
            continue;
        }
        if (i == 2 || i == 3 || i == 4) {
            continue;
        }
        if (i >= 5 && i <= 15 && !(unit->mFlags & 1)) {
            continue;
        }
        if (!strcmp(mName, unit->mName)) {
            return true;
        }
    }
    return false;
}

bool NameEntry::IsReserved() {
    LuaScript lua;
    lua.Open();
    lua_settop(lua.mState, 0);
    lua.RunFile("/script/name/nameEntry.lbn");
    u16 count = lua.GetIntField("%s%s", "NameEntryInfo", "Num");
    u16 i;
    for (i = 1; i <= count; ++i) {
        const char *name = lua.GetStringField("%s%d%s", "NameEntryInfo", i, "name");
        if (!strcmp(mName, name)) {
            break;
        }
    }
    lua.Close();
    if (i > count) {
        return false;
    }
    return true;
}

void NameEntry::UpdateConfirmation() {
    mTouch.Check(64, 144, 48, 24, 0);
    mTouch.Check(144, 144, 48, 24, 1);
    if (mTouch.mTouch.flags & MenuTouch::Released) {
        u16 height = mTouch.mHeight;
        u16 width  = mTouch.mWidth;
        u16 y      = mTouch.mY;
        u16 x      = mTouch.mX;
        if (mTouch.InButton(x, y, width, height, mTouch.mTouch.flags & MenuTouch::Released)) {
            if (!mTouch.mButton) {
                data_020ddbd8->PlaySound(0);
                Accept();
            }
            if (mTouch.mButton == 1) {
                data_020ddbd8->PlaySound(1);
                mState = 0;
                LoadDialog(mState);
                mKeyboard.Reset();
            }
        }
    }
}

void NameEntry::UpdateError() {
    if (mTouch.mTouch.flags & MenuTouch::Released) {
        data_020ddbd8->PlaySound(0);
        mState = 0;
        LoadDialog(mState);
        mKeyboard.Reset();
    }
}

static inline void CopyDialog(cNsc &map, cNtrBgScrVrmBlk &screen, cNtrBgChrVrmBlk &chars, u32 palette) {
    u16 stride, width;
    u16 *dst;
    u16 height;
    height   = map.mData->mHeight;
    width    = map.mData->mWidth;
    stride   = screen.mWidth;
    dst      = (u16 *) screen.GetAddress();
    u16 tile = chars.GetTileOffset(2);
    map.CopyRect(dst, 0, 0, stride, 0, 0, width, height, tile, palette);
}

void NameEntry::LoadDialog(u8 state) {
    cBuffer file(0);
    cNsc map(NULL);
    mMainChars.GetTileOffset(2);
    u32 palette = mMainPalette.mFirstPalette;
    switch (state) {
        case 0:
            file.Load(data_020ddb30->Get2DPath("/nameEntry/bg/sis15a0_name_bg1_nsc.bin"));
            map.SetData(file.mData);
            CopyDialog(map, mMainBg2, mMainChars, palette);
            break;
        case 1:
            file.Load(data_020ddb30->Get2DPath("/nameEntry/bg/sis15b0_naka_bg1_nsc.bin"));
            map.SetData(file.mData);
            CopyDialog(map, mMainBg2, mMainChars, palette);
            break;
        case 2:
            file.Load(data_020ddb30->Get2DPath("/nameEntry/bg/sis15b0_naka_bg1_nsc.bin"));
            map.SetData(file.mData);
            CopyDialog(map, mMainBg2, mMainChars, palette);
            break;
    }
}

void NameEntry::Draw(fx32 step) {
    switch (mState) {
        case 0:
        case 4:
            if (mType != 4) {
                DrawSub();
            }
            DrawKeyboardText();
            DrawKeyboardObjects();
            break;
        case 1:
        case 3:
            if (mType != 4) {
                DrawSub();
            }
            DrawConfirmationText();
            DrawConfirmationObjects();
            break;
        case 2:
            if (mType != 4) {
                DrawSub();
            }
            DrawErrorText();
            DrawErrorObjects();
            break;
    }
}

void NameEntry::DrawKeyboardText() {
    MI_CpuClearFast(mText, sizeof(mText));
    DrawMessage(30, mText, &mMessage, 10, 2, 1, 0);
    mKeyboard.DrawText(mText);
}

void NameEntry::DrawKeyboardObjects() {
    if (mType == 0 || mType == 1 || mType == 3) {
        DrawSubCell(&mFaceCells, &mFaceAnimations, 24, 64, mFaceChars, mFacePalette, 0, 0, 0);
    }
    mKeyboard.DrawObjects();
    if (!mType) {
        if (mTouch.Held() && mTouch.mButton == 2) {
            DrawMainCell(&mCells, &mAnimations, 224, 177, mObjChars, mObjPalette, 2, 13, 0);
        } else {
            DrawMainCell(&mCells, &mAnimations, 224, 176, mObjChars, mObjPalette, 2, 12, 0);
        }
    }
}

void NameEntry::DrawConfirmationText() {
    u8 button = 255;
    if (mTouch.Held()) {
        if (mTouch.mButton == 0) {
            button = 0;
        } else {
            button = 1;
        }
    }
    MI_CpuClearFast(mText, sizeof(mText));
    DrawMessage(30, mText, &mMessage, 10, 2, 1, 0);
    int spacing = 24;
    int offset  = 0;
    if (data_020ddb30->mLanguage == 1) {
        spacing = 0;
        offset  = 8;
    }
    DrawMessage(25, mText, &mMessage, 71 + offset, button == 0 ? 151 : 150, 0, spacing);
    offset = 0;
    if (data_020ddb30->mLanguage == 1) {
        offset = 12;
    }
    DrawMessage(26, mText, &mMessage, 151 + offset, button == 1 ? 151 : 150, 0, 0);
    DrawMessage(27, mText, &mMessage, 44, 100, 1, 0);
    DrawName(mName, mText, &mMessage, 44, 58, false);
}

void NameEntry::DrawConfirmationObjects() {
    u8 button = 255;
    if (mTouch.Held()) {
        if (mTouch.mButton == 0) {
            button = 0;
        } else {
            button = 1;
        }
    }
    u8 sequence = button == 0 ? 8 : 7;
    u16 y       = button == 0 ? 145 : 144;
    DrawMainCell(&mCells, &mAnimations, 64, y, mObjChars, mObjPalette, 2, sequence, 0);
    sequence = button == 1 ? 8 : 7;
    y        = button == 1 ? 145 : 144;
    DrawMainCell(&mCells, &mAnimations, 144, y, mObjChars, mObjPalette, 2, sequence, 0);
    if (mType == 0 || mType == 1 || mType == 3) {
        DrawSubCell(&mFaceCells, &mFaceAnimations, 24, 64, mFaceChars, mFacePalette, 0, 0, 0);
    }
}

void NameEntry::DrawErrorText() {
    MI_CpuClearFast(mText, sizeof(mText));
    DrawMessage(30, mText, &mMessage, 10, 2, 1, 0);
    DrawMessage(28, mText, &mMessage, 44, 92, 1, 0);
    DrawMessage(29, mText, &mMessage, 44, 116, 1, 0);
    DrawName(mName, mText, &mMessage, 44, 58, false);
}

void NameEntry::DrawErrorObjects() {
    if (mType == 0 || mType == 1 || mType == 3) {
        DrawSubCell(&mFaceCells, &mFaceAnimations, 24, 64, mFaceChars, mFacePalette, 0, 0, 0);
    }
    DrawMainAnimation(mAnimation, 228, 160, mObjChars, mObjPalette, 0);
}

void NameEntry::DrawSub() {
    MI_CpuClearFast(mText, sizeof(mText));
    switch (mType) {
        case 2:
            DrawMessage(33, mText, &mMessage, 32, 90, 1, 0);
            break;
        case 0:
        case 1:
        case 3: {
            DrawMessage(37, mText, &mMessage, 24, 112, 1, 0);
            s8 base, level;
            s32 hp, sp, job;
            if (!mType) {
                base  = 1;
                level = 1;
                hp    = -1;
                sp    = -1;
                job   = 0;
            } else if (mType == 1) {
                base  = data_020ddb30->mUnits[1].mStats.mBaseLevel;
                level = data_020ddb30->mUnits[1].mStats.mJobLevel;
                hp    = data_020ddb30->mUnits[1].mStats.mMaxHp;
                sp    = data_020ddb30->mUnits[1].mStats.mMaxSp;
                job   = 15;
            } else {
                u8 id       = data_020ddb30->mNameEntryType + 1;
                cUnit *unit = data_020ddb30->GetUnit(id);
                base        = unit->mStats.mBaseLevel;
                level       = unit->mStats.mJobLevel;
                hp          = unit->mStats.mMaxHp;
                sp          = unit->mStats.mMaxSp;
                job         = data_020ddb30->GetUnit(id)->mAppearance.mJob % 17;
            }
            DrawName(mKeyboard.mText, mText, &mMessage, 60, 67, false);
            DrawMessage(job, mText, &MenuManager::GetInstance()->mJobMessage, 60, 83, 1, 0);
            char text[16];
            sprintf(text, "Lv %2d/%2d", base, level);
            DrawString(text, mText, 165, 69, 1, 1, 8);
            if (hp == -1) {
                sprintf(text, "HP    --");
            } else {
                sprintf(text, "HP %5d", hp);
            }
            DrawString(text, mText, 165, 77, 1, 1, 8);
            if (hp == -1) {
                sprintf(text, "SP    --");
            } else {
                sprintf(text, "SP %5d", sp);
            }
            DrawString(text, mText, 165, 85, 1, 1, 8);
            break;
        }
        default:
            return;
    }
    MI_CpuCopyFast(mText, mSubTextChars.GetAddress(), sizeof(mText));
}

void NameEntry::VBlank() {
    MI_CpuCopyFast(MenuManager::GetInstance()->GetMainOam()->mObjects, (void *) HW_OAM, HW_OAM_SIZE);
    MenuManager::GetInstance()->GetMainOam()->Clear();
    MI_CpuCopyFast(MenuManager::GetInstance()->GetSubOam()->mObjects, (void *) HW_DB_OAM, HW_DB_OAM_SIZE);
    MenuManager::GetInstance()->GetSubOam()->Clear();
    MI_CpuCopyFast(mText, mMainTextChars.GetAddress(), sizeof(mText));
}

void NameEntry::Accept() {
    strcpy(mOutput, mName);
    mState = 3;
}

void NameEntry::Unload() {
    UnloadMain();
    if (mType != 4) {
        UnloadSub();
    }
    GX_SetVisiblePlane(GX_PLANEMASK_NONE);
    if (mType != 4) {
        GX_ResetBankForTex();
        GX_ResetBankForBG();
        GX_ResetBankForSubBG();
        GX_ResetBankForSubBGExtPltt();
        GX_DisableBankForTex();
        GX_DisableBankForBG();
        GX_DisableBankForSubBG();
        GX_DisableBankForSubBGExtPltt();
    }
}

void NameEntry::UnloadMain() {
    MI_CpuClearFast(mText, sizeof(mText));
    MI_CpuCopyFast(mText, mMainTextChars.GetAddress(), sizeof(mText));
    mBuffer.Free();
    MenuManager::GetInstance()->GetMainOam()->Clear();
    MI_CpuCopyFast(MenuManager::GetInstance()->GetMainOam()->mObjects, (void *) HW_OAM, HW_OAM_SIZE);
    mCells.Free();
    mAnimations.Free();
    MenuManager::GetInstance()->GetMainObj()->FreeChars(&mObjChars);
    MenuManager::GetInstance()->GetMainObjPalette()->FreePalette(&mObjPalette);
    MenuManager::GetInstance()->GetMainBg()->FreeChars(&mMainTextChars);
    MenuManager::GetInstance()->GetMainBg()->FreeChars(&mMainChars);
    MenuManager::GetInstance()->GetMainBgPalette()->FreePalette(&mMainTextPalette);
    MenuManager::GetInstance()->GetMainBgPalette()->FreePalette(&mMainPalette);
    MenuManager::GetInstance()->GetMainBg()->FreeScreen(&mMainBg1);
    MenuManager::GetInstance()->GetMainBg()->FreeScreen(&mMainBg2);
    MenuManager::GetInstance()->GetMainBg()->FreeScreen(&mMainBg3);
}

void NameEntry::UnloadSub() {
    MenuManager::GetInstance()->GetSubBg()->FreeChars(&mSubTextChars);
    MenuManager::GetInstance()->GetSubBg()->FreeChars(&mSubChars2);
    MenuManager::GetInstance()->GetSubBgPalette()->FreePalette(&mSubTextPalette);
    MenuManager::GetInstance()->GetSubBgPalette()->FreePalette(&mSubPalette);
    if (mType == 0 || mType == 1 || mType == 3) {
        MenuManager::GetInstance()->GetSubBg()->FreeScreen(&mSubBg0);
        MenuManager::GetInstance()->GetSubBg()->FreeScreen(&mSubBg1);
        MenuManager::GetInstance()->GetSubBg()->FreeScreen(&mSubBg2);
        MenuManager::GetInstance()->GetSubObj()->FreeChars(&mFaceChars);
        MenuManager::GetInstance()->GetSubObjPalette()->FreePalette(&mFacePalette);
        mFaceCells.Free();
        mFaceAnimations.Free();
    } else {
        MenuManager::GetInstance()->GetSubBg()->FreeScreen(&mSubBg1);
        MenuManager::GetInstance()->GetSubBg()->FreeScreen(&mSubBg3);
    }
}
