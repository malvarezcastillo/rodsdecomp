#pragma once

#include "Graphics/cDisplayObject.hpp"

#include <nnsys/g2d.h>

class cDisplayCellAnim : public cDisplayObject {
public:
    /* 24 */ NNSG2dCellAnimation *mAnimation;
    /* 28 */ u32 mFlipH : 1;
    /* 28 */ u32 mFlipV : 1;
    /* 28 */ u32 mFog : 1;
    /* 2C */ NNSG2dImageProxy *mImage;
    /* 30 */ NNSG2dImagePaletteProxy *mPalette;
    /* 34 */ cVecFx32 mScale;
    /* 44 */ cVecFx32 mMovementScale;
    /* 54 */ GXRgb mColor;
    /* 56 */ u8 mAlpha;
    /* 57 */ u8 mPaletteOffset;
    /* 58 */ u32 mUnk_58;
    /* 5C */

    cDisplayCellAnim();
    virtual ~cDisplayCellAnim();
    virtual void UpdateDistance();
    virtual bool IsTranslucent() const;
    virtual bool IsVisible(DisplayList *manager);
    virtual void Draw(DisplayList *manager);
    virtual void SetPolygonAttr(DisplayList *manager);
    virtual void DrawCell(DisplayList *manager);
    virtual cVecFx32 &GetScale();
    virtual const cVecFx32 &GetScale() const;
    virtual cVecFx32 &GetMovementScale();
};

class cDisplayCellAnimEx : public cDisplayCellAnim {
public:
    /* 5C */ cVecFx32 mWorldPosition;
    /* 6C */ u32 mDrawShadow : 1;
    /* 6C */ u32 mDrawSprite : 1;
    /* 70 */ cVecFx32 mOffset;
    /* 80 */

    cVecFx32 &GetOffset() {
        return mOffset;
    }
    cDisplayCellAnimEx();
    virtual ~cDisplayCellAnimEx();
    virtual cVecFx32 &GetPosition();
    virtual const cVecFx32 &GetPosition() const;
    virtual bool IsVisible(DisplayList *manager);
    virtual void DrawCell(DisplayList *manager);
};
