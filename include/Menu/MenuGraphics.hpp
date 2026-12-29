#pragma once

#include "Graphics/cNitroCharacter.hpp"
#include "Menu/MenuManager.hpp"
#include "Menu/cFieldMenuMode.hpp"
#include "System/GameData.hpp"

enum MenuButtonSequence {
    MAIN_MENU_BUTTON          = 4,
    MAIN_MENU_BUTTON_DOWN     = 5,
    SHORTCUT_BUTTON           = 7,
    SHORTCUT_BUTTON_DOWN      = 8,
    DETAILS_BUTTON            = 9,
    DETAILS_BUTTON_DOWN       = 10,
    MAIN_MENU_BUTTON_DISABLED = 13,
    DIALOG_BUTTON             = 17,
    DIALOG_BUTTON_DOWN        = 18,
    ACTION_BUTTON             = 91,
    ACTION_BUTTON_DOWN        = 92,
    DETAILS_BUTTON_DISABLED   = 142
};

inline MenuButtonSequence GetButtonSequence(u8 index, MenuButtonSequence normal, MenuButtonSequence pressed) {
    u8 sequence = MenuManager::GetInstance()->GetButtonState(index) ? pressed : normal;
    return (MenuButtonSequence) sequence;
}

struct PaletteTiming {
    /* 00 */ u8 frames[8];
    /* 08 */
};

void LoadObjChars(cNtrObjChrVrmMngr *manager, cNtrObjChrVrmBlk *block, MenuCharacters *file);
void LoadObjChars(cNtrObjChrVrmMngr *manager, cNtrObjChrVrmBlk *block, NNSG2dCharacterData *data);
void LoadObjPalette(cNtrPltRamMngr *manager, cNtrPltRamBlk *block, void *file, NNSG2dPaletteData *data);
void LoadObjPalette(cNtrPltRamMngr *manager, cNtrPltRamBlk *block, MenuPalette *file);

template <bool Main> inline void LoadMenuPalette(cNtrPltRamBlk *block, const char *path) {
    MenuPalette file;
    file.Load(path);
    NNSG2dPaletteData *data = file.mData;
    NNSG2dPaletteCompressInfo *info;
    u32 size;
    if (!NNS_G2dGetUnpackedPaletteCompressInfo(file.mBuffer.mData, &info)) {
        size = data->szByte;
    } else {
        size = info->numPalette * 32;
    }
    if (!block->IsAllocated()) {
        MenuManager *menu = MenuManager::GetInstance();
        (Main ? menu->GetMainBgPalette() : menu->GetSubBgPalette())->Allocate(block, size);
    }
    MI_CpuCopyFast(data->pRawData, block->GetAddress(), size);
}

inline void LoadSubPalette(cNtrPltRamBlk *block, const char *path) {
    LoadMenuPalette<false>(block, path);
}

inline void LoadMainPalette(cNtrPltRamBlk *block, const char *path) {
    LoadMenuPalette<true>(block, path);
}

inline void CopyMainBgPalette(MenuManager *menu, cNtrPltRamBlk &block, cNcl &palette) {
    s32 size = palette.GetSize();
    menu->GetMainBgPalette()->Allocate(&block, size);
    MI_CpuCopyFast(palette.GetColors(), block.GetAddress(), size);
}

inline void CopyMainBgChars(MenuManager *menu, cNtrBgChrVrmBlk &block, cNcg &chars, u32 layers) {
    s32 size = chars.GetSize();
    menu->GetMainBg()->AllocateChars(&block, layers, size);
    MI_CpuCopyFast(chars.GetTiles(), block.GetAddress(), size);
}

inline void CopyMainBgPalette(cNtrPltRamBlk &block, cNcl &palette) {
    s32 size = palette.GetSize();
    MenuManager::GetInstance()->GetMainBgPalette()->Allocate(&block, size);
    MI_CpuCopyFast(palette.GetColors(), block.GetAddress(), size);
}

inline void CopyMainBgChars(cNtrBgChrVrmBlk &block, cNcg &chars, u32 layers) {
    s32 size = chars.GetSize();
    MenuManager::GetInstance()->GetMainBg()->AllocateChars(&block, layers, size);
    MI_CpuCopyFast(chars.GetTiles(), block.GetAddress(), size);
}

inline void CopySubBgPalette(MenuManager *menu, cNtrPltRamBlk &block, cNcl &palette) {
    u32 size = palette.GetSize();
    menu->GetSubBgPalette()->Allocate(&block, size);
    MI_CpuCopyFast(palette.GetColors(), block.GetAddress(), size);
}

inline void CopySubBgChars(MenuManager *menu, cNtrBgChrVrmBlk &block, cNcg &chars, u32 layers) {
    u32 size = chars.GetSize();
    menu->GetSubBg()->AllocateChars(&block, layers, size);
    MI_CpuCopyFast(chars.GetTiles(), block.GetAddress(), size);
}

inline void CopyBgScreen(cNsc &map, cNtrBgScrVrmBlk &screen, cNtrBgChrVrmBlk &chars, cNtrPltRamBlk &palette, u32 layer,
                         bool queryOffset = true) {
    // Some menus query the tile offset twice.
    if (queryOffset) {
        chars.GetTileOffset(layer);
    }
    u16 height, width, stride;
    height    = map.GetHeight();
    width     = map.GetWidth();
    stride    = screen.GetWidth();
    void *dst = screen.GetAddress();
    u16 tile  = chars.GetTileOffset(layer);
    map.CopyRect(dst, 0, 0, stride, 0, 0, width, height, tile, palette.mFirstPalette);
}

inline void InitTextTiles(cNtrBgScrVrmBlk &screen, cNtrBgChrVrmBlk &blank, cNtrBgChrVrmBlk &text, cNtrPltRamBlk &palette) {
    MI_CpuClearFast(blank.GetAddress(), blank.GetSize());
    MI_CpuFill16(screen.GetAddress(), blank.GetTileOffset(0), screen.GetSize());
    u16 *map = (u16 *) screen.GetAddress();
    u16 tile = text.GetTileOffset(0) | (palette.mFirstPalette << 12);
    for (s32 i = 0; i < 32 * 24; ++i) {
        map[i] = tile + i;
    }
}

inline void InitTextMap(cNtrBgScrVrmBlk &screen, cNtrBgChrVrmBlk &text, cNtrPltRamBlk &palette, u8 layer, u32 rows = 24) {
    u16 *map = (u16 *) screen.GetAddress();
    u16 tile = text.GetTileOffset(layer);
    u16 i    = 0;
    tile |= palette.mFirstPalette << 12;
    for (; i < 32 * rows; ++i) {
        map[i] = tile + i;
    }
}

inline void DrawMainAnimation(cG2DCellAnim &anim, s16 x, s16 y, const cNtrObjChrVrmBlk &chars, const cNtrPltRamBlk &colors,
                              int priority) {
    u16 tile;
    u8 palette        = colors.mFirstPalette;
    tile              = chars.mTileOffset;
    MenuManager *menu = MenuManager::GetInstance();
    menu->GetMainOam()->DrawAnimation(&anim, x, y, tile, palette, priority);
}

inline void DrawMainCell(MenuCells *cells, MenuAnimations *animations, s16 x, s16 y, const cNtrObjChrVrmBlk &chars,
                         const cNtrPltRamBlk &colors, int priority, u16 sequence, u16 frame) {
    u16 tile;
    u8 palette        = colors.mFirstPalette;
    tile              = chars.mTileOffset;
    MenuManager *menu = MenuManager::GetInstance();
    menu->GetMainOam()->DrawCell(cells, animations, x, y, tile, palette, priority, sequence, frame);
}

inline void DrawMainCell(MenuCells *cells, MenuAnimations *animations, s16 x, s16 y, u16 tile, u8 palette, int priority,
                         u16 sequence, u16 frame) {
    MenuManager::GetInstance()->GetMainOam()->DrawCell(cells, animations, x, y, tile, palette, priority, sequence, frame);
}

inline void DrawDetailsButton(u8 index, const bool &switching, MenuCells *cells, MenuAnimations *animations,
                              const cNtrObjChrVrmBlk &chars, const cNtrPltRamBlk &colors) {
    bool details = false;
    if (MenuManager::GetInstance()->GetButtonState(index) || switching ||
        MenuManager::GetInstance()->GetSubMenu()->mMenuId == 6) {
        details = true;
    }
    u8 sequence;
    if (!MenuManager::GetInstance()->mUnk_EDA[2] && !details) {
        sequence = DETAILS_BUTTON_DISABLED;
    } else {
        sequence = details ? DETAILS_BUTTON_DOWN : DETAILS_BUTTON;
    }
    DrawMainCell(cells, animations, 224, 0, chars.mTileOffset, colors.mFirstPalette, 2, sequence, 0);
}

inline void DrawSubCell(MenuCells *cells, MenuAnimations *animations, s16 x, s16 y, const cNtrObjChrVrmBlk &chars,
                        const cNtrPltRamBlk &colors, int priority, u16 sequence, u16 frame) {
    u16 tile;
    u8 palette        = colors.mFirstPalette;
    tile              = chars.mTileOffset;
    MenuManager *menu = MenuManager::GetInstance();
    menu->GetSubOam()->DrawCell(cells, animations, x, y, tile, palette, priority, sequence, frame);
}

u16 DrawTouchStroke(void *tiles, u16 tileOffset, s32 color, s32 size, u16 limit);
