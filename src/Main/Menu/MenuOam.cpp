#include "Menu/MenuOam.hpp"
#include "Graphics/Oam.hpp"

static const u8 sHeights[] = {8, 16, 32, 64, 8, 8, 16, 32, 16, 32, 32, 64};
// The width table has eight trailing zero bytes before the next referenced object. They may be padding.
static const u8 sWidths[20] = {8, 16, 32, 64, 16, 32, 32, 64, 8, 8, 16, 32};

MenuOam::MenuOam() {
    this->Clear();
}

void MenuOam::Clear() {
    mCount            = 0;
    mPreviousCount    = 128;
    mFirstAffine      = 0;
    mLastAffine       = 0;
    mUsedAffine       = 0;
    GXOamAttr *object = mObjects;
    for (u32 i = 0; i < 128; i++, object++) {
        object->attr01 = GX_OAM_EFFECT_NODISPLAY;
        object->attr23 = 0;
    }
}

bool MenuOam::SetAffine(const MtxFx22 *matrices, u8 first, u8 count) {
    u32 mask = ((1u << count) - 1) << first;
    if (mUsedAffine & mask) {
        return false;
    }
    GXOamAffine *out = (GXOamAffine *) mObjects + first;
    for (int i = 0; i < count; i++) {
        G2_SetOBJAffine(out, matrices);
        out++;
        matrices++;
    }
    if (first < mFirstAffine) {
        mFirstAffine = first;
    }
    u8 last = first + count - 1;
    if (last > mLastAffine) {
        mLastAffine = last;
    }
    mUsedAffine |= mask;
    return true;
}

bool MenuOam::SetAffine(const MtxFx22 *matrices, const MtxFx22 *transforms, u8 first, u8 count) {
    u32 mask = ((1u << count) - 1) << first;
    if (mUsedAffine & mask) {
        return false;
    }
    GXOamAffine *out = (GXOamAffine *) mObjects + first;
    MtxFx22 *dest    = mMatrices + first;
    for (int i = 0; i < count; i++) {
        G2_SetOBJAffine(out, matrices);
        out++;
        matrices++;
        *dest = *transforms;
        dest++;
        transforms++;
    }
    if (first < mFirstAffine) {
        mFirstAffine = first;
    }
    u8 last = first + count - 1;
    if (last > mLastAffine) {
        mLastAffine = last;
    }
    mUsedAffine |= mask;
    return true;
}

u32 MenuOam::EndFrame() {
    int affineCount = (mLastAffine + 1) * sizeof(GXOamAffine) / sizeof(GXOamAttr);
    int i;
    for (i = mCount; i < mPreviousCount; i++) {
        mObjects[i].attr01 = GX_OAM_EFFECT_NODISPLAY;
        mObjects[i].attr2  = 0;
    }
    mPreviousCount = mCount;
    mCount         = 0;
    mFirstAffine   = 0;
    mLastAffine    = 0;
    mUsedAffine    = 0;
    return (affineCount > i ? affineCount : i) * sizeof(GXOamAttr);
}

enum {
    Clip        = 4,
    FlipH       = 0x40,
    FlipV       = 0x80,
    FlipMask    = FlipH | FlipV,
    FlipInPlace = 0x2000
};

static inline bool OnScreen(int x, int y, int size, u32 affine) {
    int shift = affine == GX_OAM_EFFECT_AFFINE_DOUBLE ? 1 : 0;
    if (y + (sHeights[size] << shift) <= 0 || y >= 192) {
        return false;
    }
    if (x + (sWidths[size] << shift) <= 0 || x >= 256) {
        return false;
    }
    return true;
}

int MenuOam::AddObjects(const Params *params, const u16 *src, int count, int stride) {
    if (params->y < -64 || params->y > 256 || params->x < -256 || params->x > 512) {
        return 128 - mCount;
    }
    u16 tile       = (params->tile & GX_OAM_ATTR2_NAME_MASK) | ((params->palette << 12) & 0xf000);
    u32 flags      = params->flags;
    u32 effect     = flags & (GX_OAM_ATTR01_RSENABLE_MASK | FlipMask);
    bool transform = effect == (GX_OAM_EFFECT_AFFINE | FlipMask) || effect == (GX_OAM_EFFECT_AFFINE_DOUBLE | FlipMask);
    s16 xBase      = params->x;
    s16 yBase      = params->y;
    GXOamAttr *out = mObjects + mCount;
    u16 available  = 128 - mCount;
    u16 remaining  = available < count ? available : count;
    if (transform) {
        flags &= ~(GX_OAM_ATTR01_RSENABLE_MASK | FlipMask);
        if ((effect & GX_OAM_ATTR01_RSENABLE_MASK) == GX_OAM_EFFECT_AFFINE_DOUBLE) {
            flags |= GX_OAM_EFFECT_AFFINE_DOUBLE;
        } else {
            flags |= GX_OAM_EFFECT_AFFINE;
        }
    }
    if (remaining) {
        while (remaining) {
            --remaining;
            u16 a0     = src[0];
            u16 a1     = src[1];
            u16 a2     = src[2];
            u32 affine = flags & GX_OAM_ATTR01_RSENABLE_MASK;
            if (transform) {
                out->attr01 = a0 | ((u32) a1 << 16);
                out->attr2  = a2;
                if (affine) {
                    TransformOam(out, &mMatrices[out->rsParam + params->affineIndex], affine == GX_OAM_EFFECT_AFFINE_DOUBLE);
                } else if (out->rsMode) {
                    TransformOam(out, &mMatrices[out->rsParam + params->affineIndex], out->rsMode == 3);
                }
                a0 = out->attr0;
                a1 = out->attr1;
                a2 = out->attr2;
            }
            src += stride;
            u32 attr = (flags & GX_OAM_ATTR01_MOSAIC_MASK) |
                       ((flags & GX_OAM_ATTR01_MODE_MASK) |
                        ((a0 | ((u32) a1 << 16)) & ~(GX_OAM_ATTR01_Y_MASK | GX_OAM_ATTR01_X_MASK |
                                                     GX_OAM_ATTR01_RSENABLE_MASK | GX_OAM_ATTR01_MOSAIC_MASK)));
            int y    = (s8) a0;
            int x    = (s32) ((u32) a1 << 23) >> 23;
            u32 size = (attr >> 30) | ((attr & GX_OAM_ATTR01_SHAPE_MASK) >> 12);
            if (!affine) {
                if (flags & FlipMask) {
                    if (flags & FlipInPlace) {
                        attr ^= ((flags & FlipMask) >> 6) << 28;
                    } else {
                        if (flags & FlipV) {
                            attr ^= GX_OAM_ATTR01_VF_MASK;
                            y = -(y + sHeights[size]);
                        }
                        if (flags & FlipH) {
                            attr ^= GX_OAM_ATTR01_HF_MASK;
                            x = -(x + sWidths[size]);
                        }
                    }
                }
                u32 mode = a0 & GX_OAM_ATTR01_RSENABLE_MASK;
                if (mode && mode != GX_OAM_EFFECT_NODISPLAY) {
                    if ((a0 & GX_OAM_EFFECT_AFFINE) == GX_OAM_EFFECT_AFFINE) {
                        attr |= GX_OAM_EFFECT_AFFINE;
                    } else {
                        attr |= GX_OAM_EFFECT_AFFINE_DOUBLE;
                    }
                    attr += params->affineIndex << GX_OAM_ATTR01_RS_SHIFT;
                }
            } else if (affine & GX_OAM_EFFECT_AFFINE) {
                if (affine == GX_OAM_EFFECT_AFFINE_DOUBLE) {
                    if (!transform) {
                        y -= (u32) sHeights[size] >> 1;
                        x -= (u32) sWidths[size] >> 1;
                    }
                    attr |= GX_OAM_EFFECT_AFFINE_DOUBLE;
                } else {
                    attr |= GX_OAM_EFFECT_AFFINE;
                }
                attr += params->affineIndex << GX_OAM_ATTR01_RS_SHIFT;
            }
            y += yBase;
            x += xBase;
            if (flags & Clip) {
                if (!OnScreen(x, y, size, affine)) {
                    continue;
                }
            }
            out->attr01 = attr | ((((u32) x << 16) & GX_OAM_ATTR01_X_MASK) | (y & GX_OAM_ATTR01_Y_MASK));
            out->attr2  = (a2 & (u16) ~GX_OAM_ATTR2_PRIORITY_MASK) + tile + ((flags & 3) << 10);
            ++out;
            ++mCount;
        }
    }
    return 128 - mCount;
}

int MenuOam::AddCell(const Params *params, const NNSG2dCellOAMAttrData *objects, int count) {
    return this->AddObjects(params, (const u16 *) objects, count, 3);
}

int MenuOam::AddOam(const Params *params, const GXOamAttr *objects, int count) {
    return this->AddObjects(params, (const u16 *) objects, count, 4);
}
