#pragma once

#include "Graphics/cNitroCharacter.hpp"
#include "Menu/cMenuManager.hpp"
#include "System/GameData.hpp"

void LoadObjChars(cNtrObjChrVrmMngr *manager, cNtrObjChrVrmBlk *block, MenuCharacters *file);
void LoadObjPalette(cNtrPltRamMngr *manager, cNtrPltRamBlk *block, MenuPalette *file);

inline void LoadSubPalette(cNtrPltRamBlk *block, const char *path) {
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
        cMenuManager::GetInstance()->GetSubBgPalette()->Allocate(block, size);
    }
    MI_CpuCopyFast(data->pRawData, block->GetAddress(), size);
}

inline void LoadSubBgPalette(cMenuManager *menu, cNtrPltRamBlk *block, cBuffer &buffer, const char *path) {
    buffer.Load(data_020ddb30->Get2DPath(path));
    cNcl palette(buffer.mData);
    u32 size = palette.GetSize();
    menu->GetSubBgPalette()->Allocate(block, size);
    MI_CpuCopyFast(palette.GetColors(), block->GetAddress(), size);
}

inline void LoadSubBgChars(cMenuManager *menu, cNtrBgChrVrmBlk *block, cBuffer &buffer, const char *path, u32 layers) {
    buffer.Load(data_020ddb30->Get2DPath(path));
    cNcg chars(buffer.mData);
    u32 size = chars.GetSize();
    menu->GetSubBg()->AllocateChars(block, layers, size);
    MI_CpuCopyFast(chars.GetTiles(), block->GetAddress(), size);
}

inline void LoadBgScreen(cBuffer &buffer, const char *path, cNtrBgScrVrmBlk &screen, cNtrBgChrVrmBlk &chars,
                         cNtrPltRamBlk &palette, u32 layer) {
    buffer.Load(data_020ddb30->Get2DPath(path));
    cNsc map(buffer.mData);
    // The game queries the offset twice for each screen.
    chars.GetTileOffset(layer);
    u16 stride, width, height;
    height    = map.mData->mHeight;
    width     = map.mData->mWidth;
    stride    = screen.mWidth;
    void *dst = screen.GetAddress();
    u16 tile  = chars.GetTileOffset(layer);
    map.CopyRect(dst, 0, 0, stride, 0, 0, width, height, tile, palette.mFirstPalette);
}

inline void InitTextTiles(cMenuManager *menu, cNtrBgScrVrmBlk &screen, cNtrBgChrVrmBlk &blank, cNtrBgChrVrmBlk &text,
                          cNtrPltRamBlk &palette) {
    if (!blank.IsAllocated()) {
        menu->GetSubBg()->AllocateTiles(&blank, 1, 1);
    }
    MI_CpuClearFast(blank.GetAddress(), blank.GetSize());
    MI_CpuFill16(screen.GetAddress(), blank.GetTileOffset(0), screen.GetSize());
    u16 *map = (u16 *) screen.GetAddress();
    u16 tile = text.GetTileOffset(0) | (palette.mFirstPalette << 12);
    for (s32 i = 0; i < 32 * 24; ++i) {
        map[i] = tile + i;
    }
}

inline void DrawSubCell(MenuCells *cells, MenuAnimations *animations, s16 x, s16 y, const cNtrObjChrVrmBlk &chars,
                        const cNtrPltRamBlk &colors, int priority, u16 sequence, u16 frame) {
    u16 tile;
    u8 palette         = colors.mFirstPalette;
    tile               = chars.mTileOffset;
    cMenuManager *menu = cMenuManager::GetInstance();
    menu->GetSubOam()->DrawCell(cells, animations, x, y, tile, palette, priority, sequence, frame);
}
