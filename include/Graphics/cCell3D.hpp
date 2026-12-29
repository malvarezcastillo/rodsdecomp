#pragma once

#include "Graphics/cCellPack.hpp"
#include "Graphics/cDisplayCellAnim.hpp"
#include "Graphics/cG2DCellAnim.hpp"
#include "Text/cStrTbl.hpp"

#include <nnsys/gfd.h>

class cCell3D : public cDisplayCellAnimEx {
public:
    /* 080 */ u32 mUnk_80;
    /* 084 */ u32 mUnk_84;
    /* 088 */ u32 mUnk_88;
    /* 08C */ s32 mUnk_8C[2];
    /* 094 */ s32 mUnk_94[2];
    /* 09C */ s32 mUnk_9C[2];
    /* 0A4 */ s32 mUnk_A4;
    /* 0A8 */ cBuffer mUnk_A8;
    /* 0B4 */ cBuffer mUnk_B4;
    /* 0C0 */ cStrTbl mNames;
    /* 0D0 */ s32 mUnk_D0;
    /* 0D4 */ NNSGfdPlttKey mPlttKey;
    /* 0D8 */ NNSG2dImagePaletteProxy mPaletteProxy;
    /* 0EC */ NNSGfdTexKey mTexKey;
    /* 0F0 */ NNSG2dImageProxy mImageProxy;
    /* 114 */ cG2DCellAnim::Transfer mTransfer;
    /* 130 */ cG2DCellAnim mCellAnim;
    /* 19C */ cCepkAnim mPackAnim;
    /* 20C */ u16 mUnk_20C;
    /* 20E */ u16 mUnk_20E;
    /* 210 */ u16 mUnk_210;
    /* 212 */ u8 mUnk_212;
    /* 213 */ u8 mFlags;
    /* 214 */

    cCell3D();
    virtual ~cCell3D();
    virtual bool IsVisible(DisplayManager *manager);
    virtual void SetPolygonAttr(DisplayManager *manager);
    virtual void DrawCell(DisplayManager *manager);
};
