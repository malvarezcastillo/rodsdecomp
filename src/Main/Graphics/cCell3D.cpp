#include "Graphics/cCell3D.hpp"
#include "Graphics/Renderer.hpp"
#include "System/GameData.hpp"
#include "System/HeapManager.hpp"

#include <stdio.h>
#include <typeinfo>

typedef cG2DFile<NNSG2dCellDataBank, NNS_G2D_BINFILE_SIG_CELL> CellFile;
typedef cG2DFile<NNSG2dAnimBankData, NNS_G2D_BINFILE_SIG_CELLANIM> AnimationFile;
typedef cG2DFile<NNSG2dCharacterData, NNS_G2D_BINFILE_SIG_CHARACTERDATA> CharacterFile;
typedef cG2DFile<NNSG2dPaletteData, NNS_G2D_BINFILE_SIG_PALETTEDATA> PaletteFile;

struct EnemySprite {
    /* 00 */ u32 index;
    /* 04 */ u8 color;
    /* 08 */
};

// Enemy ID to character file and alternate palette. Zero uses the character file's own palette.
static const EnemySprite sEnemies[] = {
    {0, 0},   {0, 2},  {0, 3},   {0, 4},   {0, 5},   {0, 6},   {1, 0},   {1, 1},   {2, 0},   {2, 7},  {3, 0},   {4, 0},
    {5, 0},   {5, 8},  {5, 9},   {6, 0},   {7, 0},   {8, 0},   {9, 0},   {9, 10},  {10, 0},  {11, 0}, {12, 0},  {13, 0},
    {14, 0},  {15, 0}, {15, 12}, {15, 13}, {15, 14}, {16, 0},  {16, 15}, {17, 0},  {17, 16}, {18, 0}, {18, 17}, {19, 0},
    {20, 0},  {21, 0}, {21, 11}, {21, 0},  {22, 0},  {23, 0},  {23, 18}, {24, 0},  {25, 0},  {26, 0}, {27, 0},  {28, 0},
    {29, 0},  {30, 0}, {31, 0},  {32, 0},  {33, 0},  {34, 0},  {35, 0},  {36, 0},  {37, 0},  {38, 0}, {39, 0},  {40, 0},
    {40, 21}, {41, 0}, {42, 0},  {43, 0},  {43, 19}, {43, 20}, {44, 0},  {45, 0},  {46, 0},  {47, 0}, {48, 0},  {49, 0},
    {50, 0},  {51, 0}, {52, 0},  {53, 0},  {15, 0},  {2, 7},   {16, 15}, {54, 0},  {55, 0},  {56, 0}, {42, 0},  {57, 0},
    {58, 0},  {59, 0}, {15, 0},  {53, 0},  {23, 18}, {38, 0},  {37, 0},  {15, 13}, {32, 0},  {11, 0}, {9, 0},   {23, 0},
    {41, 0},  {47, 0}, {51, 0},  {16, 0},  {46, 0},  {17, 16}, {19, 0},  {7, 0},   {29, 0},  {35, 0}, {39, 0},  {34, 0},
    {30, 0},  {29, 0}, {27, 0},  {12, 0},  {40, 21}, {2, 7},   {24, 0},  {27, 0},  {25, 0},  {15, 0}, {16, 15}, {42, 0},
    {49, 0},  {48, 0}, {35, 0},  {39, 0},  {36, 0},  {53, 0},  {51, 0},  {50, 0},  {11, 0},  {24, 0},
};

enum {
    Body,
    Head,
    Accessory,
    Shield,
    Weapon
};

// The unused path survives in the string pool. Its association with mNames is inferred.
bool cCell3D::LoadTypeNames() {
    return mNames.Load("/chr/chr_type_name.bin");
}

bool cCell3D::HasTransfer(int bank) const {
    NNSG2dCellDataBank *cells = this->GetCellBank(bank);
    return cells ? NNS_G2dCellDataBankHasVramTransferData(cells) : FALSE;
}

void cCell3D::LoadPalette(u32 kind, u32 id, u32 part, u32 head) {
    if (mPlttKey) {
        return;
    }
    char path[128];
    switch (kind) {
        case 2:
            if (part == Body) {
                sprintf(path, "/chr/npc/npc_%02x.NCLR", id);
            }
            break;
        case 1:
            switch (part) {
                case Body:
                    if (!this->GetEnemyColor(id)) {
                        sprintf(path, "/chr/enemy/enm_%02x.NCLR", this->GetEnemyIndex(id));
                    } else {
                        sprintf(path, "/chr/enemyexcol/excol%02x.NCLR", this->GetEnemyColor(id) - 1);
                    }
                    break;
                case 5:
                    sprintf(path, "/chr/enemy/enm_%02x.NCLR", id);
                    break;
            }
            break;
        case 0:
        case 3:
            switch (part) {
                case Body:
                    sprintf(path, "/chr/body/body_%02x.NCLR", id);
                    break;
                case Head:
                    sprintf(path, "/chr/head/head_%02x.NCLR", head);
                    break;
                case Accessory:
                    sprintf(path, "/chr/acce/%02x/acce_%02x.NCLR", id, id);
                    break;
                case Shield:
                    sprintf(path, "/chr/shield/shield_%02x.NCLR", id);
                    break;
                case Weapon:
                case 5:
                    sprintf(path, "/chr/weapon/weapon_%02x.NCLR", id);
                    break;
            }
            break;
        case 4:
            sprintf(path, "/chr/emotion/emo_%02x.NCLR", id);
            break;
    }
    mPaletteFile = data_020ddb30->mCellFiles.Load(path, CellFileCache::Palette, 0);
    if (mPaletteFile == -1) {
        return;
    }
    PaletteFile *file          = static_cast<PaletteFile *>(data_020ddb30->mCellFiles.mEntries[mPaletteFile].mFile);
    NNSG2dPaletteData *palette = file->mData;
    NNSG2dPaletteCompressInfo *compressed;
    u32 size;
    if (NNS_G2dGetUnpackedPaletteCompressInfo(file->mBuffer.mData, &compressed)) {
        size = compressed->numPalette * 32;
    } else {
        size = palette->szByte;
    }
    mPlttKey = NNS_GfdAllocPlttVram(size, FALSE, 0);
    if (GX_GetDefaultDMA() != GX_DMA_NOT_USE) {
        DC_StoreRange(palette->pRawData, size);
    }
    mPaletteProxy.fmt          = palette->fmt;
    mPaletteProxy.bExtendedPlt = palette->bExtendedPlt;
    NNS_G2dSetImagePaletteLocation(&mPaletteProxy, NNS_G2D_VRAM_TYPE_3DMAIN, NNS_GfdGetPlttKeyAddr(mPlttKey));
}

u32 cCell3D::GetEnemyIndex(u32 id) const {
    return sEnemies[id].index;
}

u8 cCell3D::GetEnemyColor(u32 id) const {
    return sEnemies[id].color;
}

void cCell3D::FreePalette() {
    if (mPlttKey) {
        NNS_GfdFreePlttVram(mPlttKey);
        mPlttKey = 0;
        NNS_G2dInitImagePaletteProxy(&mPaletteProxy);
    }
    data_020ddb30->mCellFiles.Release(mPaletteFile);
}

cCell3D::cCell3D() :
    mUnk_A8(0),
    mUnk_B4(0) {
    mKind = mId = 0xffff;
    mPart       = 0xffff;
    mTexKey     = 0;
    NNS_G2dInitImageProxy(&mImageProxy);
    mTransfer.handle  = NNS_G2D_INVALID_CELL_TRANSFER_STATE_HANDLE;
    mTransfer.dst3D   = -1;
    mTransfer.dstMain = -1;
    mTransfer.dstSub  = -1;
    mTransfer.ncgr    = NULL;
    mTransfer.ncbr    = NULL;
    mTransfer.size    = 0;
    mSequence         = 0xffff;
    mBank             = 0xffff;
    mDirection        = 0xff;
    mFlags            = 0;
    mAnimation        = &mCellAnim.mAnimation;
    mTexKey           = 0;
    NNS_G2dInitImageProxy(&mImageProxy);
    mPlttKey = 0;
    NNS_G2dInitImagePaletteProxy(&mPaletteProxy);
    for (int i = 0; i < 2; i++) {
        mCells[i]      = -1;
        mCharacters[i] = -1;
        mAnimations[i] = -1;
    }
    mPaletteFile = -1;
    mPack        = -1;
    mDrawShadow  = false;
    mDrawSprite  = true;
}

cCell3D::~cCell3D() {
    if (mTexKey) {
        NNS_GfdFreeTexVram(mTexKey);
    }
    if (mTransfer.handle != NNS_G2D_INVALID_CELL_TRANSFER_STATE_HANDLE) {
        NNS_G2dFreeCellTransferStateHandle(mTransfer.handle);
    }
}

NNSG2dImageProxy *cCell3D::GetImage() {
    if (mKind != 0xffff && mReady) {
        return &mImageProxy;
    }
    return NULL;
}

NNSG2dImagePaletteProxy *cCell3D::GetPalette() {
    if (mKind != 0xffff && mReady && mPlttKey) {
        return &mPaletteProxy;
    }
    return NULL;
}

void cCell3D::AllocateTexture(u32 kind, u32 id, u32 part, u8 slot) {
    mKind    = kind;
    mId      = id;
    mPart    = part;
    u32 size = 0;
    if (mUsesPack) {
        NNSG2dCellDataBank *cells = mPackAnim.GetCellBank();
        if (NNS_G2dCellDataBankHasVramTransferData(cells)) {
            size += NNS_G2dGetSizeRequiredVramTransferCellDataBank(cells);
        }
    } else {
        for (int i = 0; i < 2; ++i) {
            NNSG2dCellDataBank *cells = this->GetCellBank(i);
            if (cells && NNS_G2dCellDataBankHasVramTransferData(cells)) {
                size += NNS_G2dGetSizeRequiredVramTransferCellDataBank(cells);
            }
        }
    }
    if (!size || mTexKey) {
        return;
    }
    mTexKey           = NNS_GfdAllocTexVram(size, FALSE, 0);
    mTransfer.handle  = NNS_G2dGetNewCellTransferStateHandle();
    mTransfer.dst3D   = NNS_GfdGetTexKeyAddr(mTexKey);
    mTransfer.dstMain = -1;
    mTransfer.dstSub  = -1;
    mTransfer.ncgr    = NULL;
}

static inline int CellHeap(u32 part) {
    int heap = gHeapManager.mHeaps[3].mSpace ? 3 : 0;
    if (part == Head) {
        heap = 0;
    } else if (part != Accessory && part != Weapon && part != Shield) {
        heap = 0;
    }
    return heap;
}

void cCell3D::LoadFiles(u32 kind, u32 id, u32 part, int bank, u32 variant, u32 slot) {
    mUsesPack = false;
    if (kind != 0 && kind != 3) {
        bank = 0;
    }
    int heap = CellHeap(part);
    char path[128];
    this->GetPath(path, kind, id, part, bank, variant, slot, "NCER");
    mCells[bank] = data_020ddb30->mCellFiles.Load(path, CellFileCache::Cells, heap);
    this->GetPath(path, kind, id, part, bank, variant, slot, "NANR");
    mAnimations[bank] = data_020ddb30->mCellFiles.Load(path, CellFileCache::Animations, heap);
    this->GetPath(path, kind, id, part, bank, variant, slot, "NCBR");
    mCharacters[bank] = data_020ddb30->mCellFiles.Load(path, CellFileCache::Characters, heap);
    if (!NNS_G2dCellDataBankHasVramTransferData(this->GetCellBank(bank))) {
        NNSG2dCharacterData *data     = this->GetCharData(bank);
        mTexKey                       = NNS_GfdAllocTexVram(this->GetCharData(bank)->szByte, FALSE, 0);
        mImageProxy.attr.sizeS        = (GXTexSizeS) data->W;
        mImageProxy.attr.sizeT        = (GXTexSizeT) data->H;
        mImageProxy.attr.fmt          = data->pixelFmt;
        mImageProxy.attr.bExtendedPlt = FALSE;
        mImageProxy.attr.plttUse      = GX_TEXPLTTCOLOR0_TRNS;
        mImageProxy.attr.mappingType  = data->mapingType;
        NNS_G2dSetImageLocation(&mImageProxy, NNS_G2D_VRAM_TYPE_3DMAIN, NNS_GfdGetTexKeyAddr(mTexKey));
        if (GX_GetDefaultDMA() != GX_DMA_NOT_USE) {
            DC_StoreRange(data->pRawData, data->szByte);
        }
    }
}

void cCell3D::LoadPack(u32 id, u32 part, u32 variant, u32 slot) {
    mUsesPack = true;
    int heap  = CellHeap(part);
    char path[128];
    switch (part) {
        case Body:
            sprintf(path, "/chrex/body/%02x/b%02x.cepk", id, id);
            break;
        case Head:
            sprintf(path, "/chrex/head/%02x/h%02x_%02x.cepk", id, id, variant + slot * 17);
            break;
        case Accessory:
            sprintf(path, "/chrex/acce/%02x/a%02x_%02x.cepk", id, id, variant + slot * 17);
            break;
    }
    mPack = data_020ddb30->mCellPacks.Load(path, heap);
    mPackAnim.SetPack(data_020ddb30->mCellPacks.mEntries[mPack].mPack);
    if (mPackAnim.SetSequence(0, 0)) {
        this->InitPackEntry();
    }
    mCellAnim.SetSequence(0, true);
}

void cCell3D::GetPath(char *path, u32 kind, u32 id, u32 part, int bank, u32 variant, u32 slot, const char *extension) const {
    switch (kind) {
        case 0:
        case 3:
            switch (part) {
                case Body:
                    sprintf(path, "/chr/body/body_%02x_%02x.%s", id, bank, extension);
                    break;
                case Head:
                    sprintf(path, "/chr/head/%02x/head_%02x_%02x_%02x.%s", id, id, variant, bank, extension);
                    break;
                case Accessory:
                    sprintf(path, "/chr/acce/%02x/acce_%02x_%02x_%02x.%s", id, id, variant + slot * 17, bank, extension);
                    break;
                case Shield:
                    sprintf(path, "/chr/shield/shield_%02x.%s", id, extension);
                    break;
                case Weapon:
                case 5:
                    sprintf(path, "/chr/weapon/weapon_%02x.%s", id, extension);
                    break;
            }
            break;
        case 1:
            switch (part) {
                case Body:
                    sprintf(path, "/chr/enemy/enm_%02x.%s", this->GetEnemyIndex(id), extension);
                    break;
                case 5:
                    sprintf(path, "/chr/enemy/enm_%02x.%s", id, extension);
                    break;
            }
            break;
        case 2:
            sprintf(path, "/chr/npc/npc_%02x.%s", id, extension);
            break;
        case 4:
            sprintf(path, "/chr/emotion/emo_%02x.%s", id, extension);
            break;
    }
}

void cCell3D::FreeFiles() {
    data_020ddb30->mCellFiles.Release(mCells[0]);
    data_020ddb30->mCellFiles.Release(mCells[1]);
    data_020ddb30->mCellFiles.Release(mAnimations[0]);
    data_020ddb30->mCellFiles.Release(mAnimations[1]);
    data_020ddb30->mCellFiles.Release(mCharacters[0]);
    data_020ddb30->mCellFiles.Release(mCharacters[1]);
    data_020ddb30->mCellPacks.Release(mPack);
    this->FreePalette();
    for (int i = 0; i < 2; ++i) {
        mCells[i]      = -1;
        mCharacters[i] = -1;
        mAnimations[i] = -1;
    }
    mPaletteFile = -1;
    mPack        = -1;
    mKind        = 0xffff;
}

void cCell3D::FreeTexture() {
    mKind = 0xffff;
    mId   = 0xffff;
    mPart = 0xffff;
    NNS_G2dInitImageProxy(&mImageProxy);
    if (mTexKey) {
        NNS_GfdFreeTexVram(mTexKey);
        mTexKey = 0;
    }
    if (mTransfer.handle != NNS_G2D_INVALID_CELL_TRANSFER_STATE_HANDLE) {
        NNS_G2dFreeCellTransferStateHandle(mTransfer.handle);
        mTransfer.handle = NNS_G2D_INVALID_CELL_TRANSFER_STATE_HANDLE;
    }
    mTransfer.dst3D   = -1;
    mTransfer.dstMain = -1;
    mTransfer.dstSub  = -1;
    mTransfer.ncgr    = NULL;
    mTransfer.ncbr    = NULL;
    mTransfer.size    = 0;
    mSequence         = 0xffff;
    mBank             = 0xffff;
    mDirection        = 0xff;
    mReady            = false;
    mFlipH            = false;
}

static inline bool FlipDirection(u8 direction) {
    // Directions 1, 2 and 6 use a mirrored sprite. The direction is one-based.
    u8 index  = direction + 0xff;
    bool flip = false;
    if (index <= 5) {
        if ((1 << index) & 0x23) {
            flip = true;
        } else {
            flip = false;
        }
    }
    return flip;
}

void cCell3D::SetAnimation(u16 sequence, u8 direction, int bank) {
    if (mSequence == sequence && mBank == bank && mDirection == direction) {
        this->Restart();
        return;
    }
    if (mSequence == sequence && mBank == bank) {
        this->SetDirection(sequence, direction);
        this->Restart();
        return;
    }
    if (!mUsesPack) {
        if (this->HasTransfer(bank)) {
            NNSG2dCharacterData *data = this->GetCharData(bank);
            NNS_G2dInitImageProxy(&mImageProxy);
            NNS_G2dLoadImageVramTransfer(data, mTransfer.dst3D, NNS_G2D_VRAM_TYPE_3DMAIN, &mImageProxy);
            mTransfer.ncbr            = data->pRawData;
            mTransfer.size            = data->szByte;
            NNSG2dCellDataBank *cells = this->GetCellBank(bank);
            mCellAnim.Init(cells, this->GetAnimBank(bank), &mTransfer);
        } else {
            NNSG2dCellDataBank *cells = this->GetCellBank(bank);
            mCellAnim.Init(cells, this->GetAnimBank(bank), NULL);
        }
    } else {
        mPackAnim.SetNextSequence(sequence);
    }
    if (mUsesPack) {
        mFlipH = FlipDirection(direction);
        mReady = true;
    } else {
        bool flip = FlipDirection(direction);
        mCellAnim.SetSequence(sequence, true);
        mFlipH = flip;
        mReady = true;
    }
    mSequence  = sequence;
    mBank      = bank;
    mDirection = direction;
}

void cCell3D::SetDirection(u32 sequence, u8 direction) {
    if (mDirection == direction) {
        return;
    }
    if (mSequence != 0xffff) {
        if (!mUsesPack) {
            if (mReady) {
                NNSG2dAnimController *controller = this->GetController();
                mCellAnim.SetSequence(sequence, true);
                this->SetFrame(0);
                controller->currentTime = 0;
            } else {
                mCellAnim.SetSequence(sequence, true);
                mReady = true;
            }
            mFlipH = FlipDirection(direction);
        } else {
            if (mReady) {
                mPackAnim.SetNextSequence(sequence);
            } else {
                mPackAnim.SetNextSequence(sequence);
                mReady = true;
            }
            mFlipH = FlipDirection(direction);
        }
    }
    mDirection = direction;
}

void cCell3D::ResetAnimation() {
    mSequence  = 0xffff;
    mBank      = 0xffff;
    mDirection = 0xff;
    mReady     = false;
}

fx32 cCell3D::GetElapsed() {
    fx32 time;
    u32 frames = 0;
    u16 frame;
    NNSG2dAnimController *controller;

    if (mUsesPack) {
        return mPackAnim.GetElapsed();
    }
    controller                         = this->GetController();
    frame                              = NNS_G2dGetAnimCtrlCurrentFrame(controller);
    time                               = controller->currentTime;
    const NNSG2dAnimSequence *sequence = this->GetSequence();
    for (u16 i = 0; i < frame; i++) {
        frames += sequence->pAnmFrameArray[i].frames;
    }
    return time + frames * FX32_ONE;
}

bool cCell3D::IsVisible(DisplayList *manager) {
    if (mReady && cDisplayCellAnimEx::IsVisible(manager)) {
        const NNSG2dCellData *cell = this->GetCell();
        if (NNS_G2dCellHasBR(cell)) {
            const cVecFx32 &pos                = cDisplayObject::GetPosition();
            NNSG2dAnimController *controller   = this->GetController();
            const NNSG2dAnimSequence *sequence = this->GetSequence();
            u16 frame                          = NNS_G2dGetAnimCtrlCurrentFrame(controller);
            NNSG2dAnimFrameData *frames        = sequence->pAnmFrameArray;
            fx32 x, y;
            switch (NNS_G2dGetAnimSequenceElementType(sequence)) {
                case NNS_G2D_ANIMELEMENT_INDEX_SRT: {
                    NNSG2dAnimDataSRT *entry = (NNSG2dAnimDataSRT *) frames[frame].pContent;
                    x                        = entry->px * FX32_ONE;
                    y                        = entry->py * FX32_ONE;
                    break;
                }
                case NNS_G2D_ANIMELEMENT_INDEX_T: {
                    NNSG2dAnimDataT *entry = (NNSG2dAnimDataT *) frames[frame].pContent;
                    x                      = entry->px * FX32_ONE;
                    y                      = entry->py * FX32_ONE;
                    break;
                }
                default:
                    x = y = 0;
                    break;
            }
            const NNSG2dCellBoundingRectS16 *bounds = NNS_G2dGetCellBoundingRect(cell);
            fx32 left, right, top, bottom;
            fx32 px = pos.x;
            if (!mFlipH) {
                left  = x + px * 256 + bounds->minX * FX32_ONE;
                right = x + px * 256 + (bounds->maxX + 256) * FX32_ONE;
            } else {
                left  = x + px * 256 - (bounds->maxX + 1) * FX32_ONE;
                right = x + px * 256 - (bounds->minX - 255) * FX32_ONE;
            }
            if (right < 0 || left >= 256 * FX32_ONE) {
                return false;
            }
            fx32 py = pos.y;
            if (!mFlipV) {
                top    = y + py * 256 + (bounds->minY - 250) * FX32_ONE;
                bottom = y + py * 256 + (bounds->maxY + 400) * FX32_ONE;
            } else {
                top    = y + py * 256 - (bounds->maxY + 273) * FX32_ONE;
                bottom = y + py * 256 - (bounds->minY + 1) * FX32_ONE;
            }
            if (bottom < 0 || top >= 192 * FX32_ONE) {
                return false;
            }
        }
        mImage   = this->GetImage();
        mPalette = this->GetPalette();
        return true;
    }
    return false;
}

struct CellPolygon {
    /* 00 */ u32 attr;
    /* 04 */ fx32 zOffset;
    /* 08 */
};

static const CellPolygon *sPolygons = NULL;
static fx32 sSavedZ;

static void BeforeOam(NNSG2dRendererInstance *renderer, NNSG2dRenderSurface *, const NNSG2dCellData *cell, u16 index,
                      const MtxFx32 *) {
    sSavedZ                    = renderer->rendererCore.mtxFor3DGE._32;
    u16 palette                = cell->pOamAttrArray[index].attr2 >> 12;
    const CellPolygon &polygon = sPolygons[palette];
    reg_G3_POLYGON_ATTR        = polygon.attr;
    renderer->rendererCore.mtxFor3DGE._32 += polygon.zOffset;
}

static void AfterOam(NNSG2dRendererInstance *renderer, NNSG2dRenderSurface *, const NNSG2dCellData *, u16, const MtxFx32 *) {
    renderer->rendererCore.mtxFor3DGE._32 = sSavedZ;
}

void cCell3D::SetPolygonAttr(DisplayList *manager) {}

static inline u32 PolygonAttr(int polygon, int alpha) {
    if (alpha >= 31) {
        return GX_PACK_POLYGONATTR_PARAM(0, GX_POLYGONMODE_MODULATE, GX_CULL_NONE, 0, 31, GX_POLYGON_ATTR_MISC_FAR_CLIPPING);
    }
    return GX_PACK_POLYGONATTR_PARAM(0, GX_POLYGONMODE_MODULATE, GX_CULL_NONE, polygon, alpha,
                                     GX_POLYGON_ATTR_MISC_FAR_CLIPPING);
}

void cCell3D::DrawCell(DisplayList *manager) {
    CellPolygon polygons[8];
    u32 opacity         = 0;
    s32 polygon         = manager->NextPolygon();
    polygons[0].attr    = mAlpha >= 31 ? GX_PACK_POLYGONATTR_PARAM(0, GX_POLYGONMODE_MODULATE, GX_CULL_NONE, 0, 31,
                                                                   GX_POLYGON_ATTR_MISC_FAR_CLIPPING)
                                       : GX_PACK_POLYGONATTR_PARAM(0, GX_POLYGONMODE_MODULATE, GX_CULL_NONE, polygon, mAlpha,
                                                                   GX_POLYGON_ATTR_MISC_FAR_CLIPPING);
    polygons[0].zOffset = 0;
    for (int i = 1; i < 8; i++) {
        int alpha        = ((16 - (opacity & 15)) * mAlpha + 8) >> 4;
        polygons[i].attr = PolygonAttr(polygon, alpha);
        opacity >>= 4;
    }
    for (int i = 1; i < 8; i++) {
        polygons[i].zOffset = 0x100;
    }
    sPolygons                                = polygons;
    manager->mSurface.pBeforeDrawOamBackFunc = BeforeOam;
    manager->mSurface.pAfterDrawOamBackFunc  = AfterOam;
    cDisplayCellAnimEx::DrawCell(manager);
    manager->mSurface.pBeforeDrawOamBackFunc = NULL;
    manager->mSurface.pAfterDrawOamBackFunc  = NULL;
    sPolygons                                = NULL;
}

void cCell3D::UploadTexture() {
    for (int i = 0; i < 2; i++) {
        NNSG2dCellDataBank *cells = this->GetCellBank(i);
        if (cells && !NNS_G2dCellDataBankHasVramTransferData(cells)) {
            NNSG2dCharacterData *data = this->GetCharData(i);
            if (data) {
                GX_LoadTex(data->pRawData, NNS_GfdGetTexKeyAddr(mTexKey), data->szByte);
            }
        }
    }
    PaletteFile *file          = static_cast<PaletteFile *>(data_020ddb30->mCellFiles.mEntries[mPaletteFile].mFile);
    NNSG2dPaletteData *palette = file->mData;
    if (palette) {
        GX_LoadTexPltt(palette->pRawData, NNS_GfdGetPlttKeyAddr(mPlttKey), NNS_GfdGetPlttKeySize(mPlttKey));
    }
}

NNSG2dAnimController *cCell3D::GetController() {
    return NNS_G2dGetCellAnimationAnimCtrl(&mCellAnim.mAnimation);
}

const NNSG2dCellData *cCell3D::GetCell() const {
    return mReady ? NNS_G2dGetCellAnimationCurrentCell(&mCellAnim.mAnimation) : NULL;
}

const NNSG2dAnimSequence *cCell3D::GetSequence() const {
    return mReady ? mCellAnim.GetSequence() : NULL;
}

void cCell3D::SetFrame(u16 frame) {
    if (mReady) {
        NNS_G2dSetCellAnimationCurrentFrame(&mCellAnim.mAnimation, frame);
    }
}

void cCell3D::SetSpeed(fx32 speed) {
    if (mUsesPack) {
        if (mReady) {
            mPackAnim.SetSpeed(speed);
        }
    } else {
        if (mReady) {
            NNS_G2dSetCellAnimationSpeed(&mCellAnim.mAnimation, speed);
        }
    }
}

void cCell3D::Tick(fx32 elapsed) {
    if (mReady && !mPaused) {
        NNS_G2dTickCellAnimation(&mCellAnim.mAnimation, elapsed);
    }
}

void cCell3D::TickPack(fx32 elapsed) {
    if (!mUsesPack) {
        return;
    }
    int sequence = mPackAnim.GetNextSequence();
    if (sequence != -1 && mPackAnim.SetSequence(sequence, 0)) {
        this->InitPackEntry();
        mCellAnim.SetSequence(0, true);
    }
    if (mReady && !mPaused && mPackAnim.Update(elapsed)) {
        this->InitPackEntry();
        mCellAnim.SetSequence(0, true);
    }
}

bool cCell3D::IsActive() const {
    if (mUsesPack) {
        return mReady && mPackAnim.GetLoops() < 1;
    } else {
        return mReady && mCellAnim.IsActive();
    }
}

void cCell3D::Restart() {
    if (mReady) {
        mPaused = false;
        NNS_G2dRestartCellAnimation(&mCellAnim.mAnimation);
    }
}

void cCell3D::Stop() {}

NNSG2dCellDataBank *cCell3D::GetCellBank(int bank) const {
    int index = mCells[bank];
    if (index == -1) {
        return NULL;
    }
    return static_cast<CellFile *>(data_020ddb30->mCellFiles.mEntries[index].mFile)->mData;
}

NNSG2dAnimBankData *cCell3D::GetAnimBank(int bank) const {
    int index = mAnimations[bank];
    if (index == -1) {
        return NULL;
    }
    return static_cast<AnimationFile *>(data_020ddb30->mCellFiles.mEntries[index].mFile)->mData;
}

NNSG2dCharacterData *cCell3D::GetCharData(int bank) const {
    int index = mCharacters[bank];
    if (index == -1) {
        return NULL;
    }
    return static_cast<CharacterFile *>(data_020ddb30->mCellFiles.mEntries[index].mFile)->mData;
}

void cCell3D::InitPackEntry() {
    if (mTexKey) {
        NNS_GfdFreeTexVram(mTexKey);
        mTexKey = 0;
    }
    if (mTransfer.handle != NNS_G2D_INVALID_CELL_TRANSFER_STATE_HANDLE) {
        NNS_G2dFreeCellTransferStateHandle(mTransfer.handle);
        mTransfer.handle = NNS_G2D_INVALID_CELL_TRANSFER_STATE_HANDLE;
    }
    NNSG2dCellDataBank *cells = mPackAnim.GetCellBank();
    if (NNS_G2dCellDataBankHasVramTransferData(cells)) {
        u32 size = 0;
        size += NNS_G2dGetSizeRequiredVramTransferCellDataBank(cells);
        mTexKey                   = NNS_GfdAllocTexVram(size, FALSE, 0);
        mTransfer.handle          = NNS_G2dGetNewCellTransferStateHandle();
        mTransfer.dst3D           = NNS_GfdGetTexKeyAddr(mTexKey);
        mTransfer.dstMain         = -1;
        mTransfer.dstSub          = -1;
        mTransfer.ncgr            = NULL;
        NNSG2dCharacterData *data = mPackAnim.GetCharData();
        NNS_G2dInitImageProxy(&mImageProxy);
        NNS_G2dLoadImageVramTransfer(data, mTransfer.dst3D, NNS_G2D_VRAM_TYPE_3DMAIN, &mImageProxy);
        mTransfer.ncbr = data->pRawData;
        mTransfer.size = data->szByte;
        mCellAnim.Init(cells, mPackAnim.GetAnimBank(), &mTransfer);
    } else {
        mCellAnim.Init(cells, mPackAnim.GetAnimBank(), NULL);
    }
}

// Fake match: without the buffer type reference the RTTI records appear in a different order. The original referred to the
// type of one more class, but the function that did so is not in the ROM.
extern const std::type_info *const gCellTypes[] = {&typeid(cBuffer)};
