#pragma once

#include "Graphics/cDisplayObject.hpp"

#include <nnsys/g3d.h>

class cDisplayRenderObj : public cDisplayObject {
public:
    /* 24 */ NNSG3dRenderObj *mRenderObj;
    /* 28 */ cVecFx32 mScale;
    /* 38 */ MtxFx33 mRotation;
    /* 5C */ u8 mAlpha;
    /* 5D */ union {
        /* 5D */ u8 mFlags;
        struct {
            /* 5D */ u8 mTranslucent : 1;
            /* 5D */ u8 mSkipBoxTest : 1;
        };
    };
    /* 5E */ GXRgb mColor;
    /* 60 */

    cDisplayRenderObj();
    virtual ~cDisplayRenderObj();
    virtual void UpdateDistance();
    virtual bool IsTranslucent() const;
    virtual bool IsVisible(DisplayList *manager);
    virtual void Draw(DisplayList *manager);
};
