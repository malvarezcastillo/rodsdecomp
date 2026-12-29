#pragma once

#include "Graphics/cDisplayObject.hpp"

#include <nnsys/g2d.h>

class cDisplayCellAnim : public cDisplayObject {
public:
    /* 24 */ NNSG2dCellAnimation *mAnimation;
    /* 28 */ u32 mFlipH : 1;
    /* 28 */ u32 mFlipV : 1;
    /* 28 */ u32 mTranslucentDepthUpdate : 1;
    /* 2C */ NNSG2dImageProxy *mImage;
    /* 30 */ NNSG2dImagePaletteProxy *mPalette;
    /* 34 */ cVecFx32 mScale;
    /* 44 */ cVecFx32 mUnk_44;
    /* 54 */ GXRgb mColor;
    /* 56 */ u8 mAlpha;
    /* 57 */ u8 mUnk_57;
    /* 58 */ u32 mUnk_58;
    /* 5C */

    cDisplayCellAnim();
    virtual ~cDisplayCellAnim();
    virtual void UpdateDistance();
    virtual bool IsTranslucent() const;
    virtual bool IsVisible(DisplayManager *manager);
    virtual void Draw(DisplayManager *manager);
    virtual void SetPolygonAttr(DisplayManager *manager);
    virtual void DrawCell(DisplayManager *manager);
    virtual cVecFx32 &GetScale();
    virtual const cVecFx32 &GetScale() const;
    virtual cVecFx32 &vfunc_30();
};

class cDisplayCellAnimEx : public cDisplayCellAnim {
public:
    /* 5C */ cVecFx32 mWorldPosition;
    /* 6C */ u32 mUnk_6C : 1;
    /* 6C */ u32 mUnk_6C_1 : 1;
    /* 70 */ cVecFx32 mUnk_70;
    /* 80 */

    cDisplayCellAnimEx();
    virtual ~cDisplayCellAnimEx();
    virtual cVecFx32 &GetPosition();
    virtual const cVecFx32 &GetPosition() const;
    virtual bool IsVisible(DisplayManager *manager);
    virtual void DrawCell(DisplayManager *manager);
};
