#include "Menu/MenuGraphics.hpp"
#include "Graphics/cG2DCellAnim.hpp"

#pragma thumb on

void LoadObjChars(cNtrObjChrVrmMngr *manager, cNtrObjChrVrmBlk *block, MenuCharacters *file) {
    LoadObjChars(manager, block, file->mData);
}

void LoadObjChars(cNtrObjChrVrmMngr *manager, cNtrObjChrVrmBlk *block, NNSG2dCharacterData *data) {
    u32 size = data->szByte;
    if (!block->IsAllocated()) {
        manager->AllocateTexture(block, size, data->pixelFmt);
    }
    MI_CpuCopyFast(data->pRawData, block->GetAddress(), size);
}

void LoadObjPalette(cNtrPltRamMngr *manager, cNtrPltRamBlk *block, MenuPalette *file) {
    LoadObjPalette(manager, block, file->mBuffer.mData, file->mData);
}

void LoadObjPalette(cNtrPltRamMngr *manager, cNtrPltRamBlk *block, void *file, NNSG2dPaletteData *data) {
    NNSG2dPaletteCompressInfo *info;
    u32 size;
    if (NNS_G2dGetUnpackedPaletteCompressInfo(file, &info)) {
        if (data->fmt == GX_TEXFMT_PLTT256) {
            size = info->numPalette * 512;
        } else {
            size = info->numPalette * 32;
        }
    } else {
        size = data->szByte;
    }
    if (!block->IsAllocated()) {
        manager->Allocate(block, size);
    }
    MI_CpuCopyFast(data->pRawData, block->GetAddress(), size);
}

static u16 GetCellParams(MenuOam::Params *params, s16 x, s16 y, u16 tile, u8 palette, int priority,
                         const NNSG2dAnimSequence *sequence, u16 frame) {
    NNSG2dAnimFrameData *frames     = sequence->pAnmFrameArray;
    const NNSG2dAnimFrameData *data = &frames[frame];
    u16 index;
    switch (NNS_G2dGetAnimSequenceElementType(sequence)) {
        case NNS_G2D_ANIMELEMENT_INDEX_SRT: {
            const NNSG2dAnimDataSRT *entry = (const NNSG2dAnimDataSRT *) data->pContent;
            params->x                      = entry->px;
            params->y                      = entry->py;
            index                          = entry->index;
            break;
        }
        case NNS_G2D_ANIMELEMENT_INDEX_T: {
            const NNSG2dAnimDataT *entry = (const NNSG2dAnimDataT *) data->pContent;
            params->x                    = entry->px;
            params->y                    = entry->py;
            index                        = entry->index;
            break;
        }
        default:
            params->x = params->y = 0;
            index                 = *(const NNSG2dAnimData *) data->pContent;
            break;
    }
    params->x += x;
    params->y += y;
    params->affineIndex = 0;
    params->palette     = palette;
    params->tile        = tile;
    params->flags       = priority;
    return index;
}

int MenuOam::DrawCell(MenuCells *cells, MenuAnimations *animations, s16 x, s16 y, u16 tile, u8 palette, int priority,
                      u16 sequence, u16 frame) {
    if (y < -64 || y > 256 || x < -256 || x > 512) {
        return mCount;
    }
    const NNSG2dCellDataBank *bank = cells->mData;
    const NNSG2dAnimSequence *anim = NNS_G2dGetAnimSequenceByIdx(animations->mData, sequence);
    Params params;
    u16 index                  = GetCellParams(&params, x, y, tile, palette, priority, anim, frame);
    const NNSG2dCellData *cell = NNS_G2dGetCellDataByIdx(bank, index);
    return this->AddCell(&params, cell->pOamAttrArray, cell->numOAMAttrs);
}

int MenuOam::DrawAnimation(cG2DCellAnim *animation, s16 x, s16 y, u16 tile, u8 palette, int priority) {
    const NNSG2dAnimSequence *anim = animation->GetSequence();
    u16 frame                      = NNS_G2dGetAnimCtrlCurrentFrame(&animation->mAnimation.animCtrl);
    Params params;
    GetCellParams(&params, x, y, tile, palette, priority, anim, frame);
    const NNSG2dCellData *cell = animation->mAnimation.pCurrentCell;
    return this->AddCell(&params, cell->pOamAttrArray, cell->numOAMAttrs);
}
