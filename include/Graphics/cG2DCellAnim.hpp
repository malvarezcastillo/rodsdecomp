#pragma once

#include "System/Nitro.hpp"

#include <nnsys/g2d.h>

class cG2DCellAnim {
public:
    struct Transfer {
        /* 00 */ u32 handle;
        /* 04 */ u32 dst3D;
        /* 08 */ u32 dstMain;
        /* 0C */ u32 dstSub;
        /* 10 */ const void *ncgr;
        /* 14 */ const void *ncbr;
        /* 18 */ u32 size;
        /* 1C */
    };

    /* 00 (vtable) */
    /* 04 */ NNSG2dCellAnimation mAnimation;
    /* 5C */ const NNSG2dCellDataBank *mCells;
    /* 60 */ const NNSG2dAnimBankData *mAnimations;
    /* 64 */ const Transfer *mTransfer;
    /* 68 */ u16 mSequence;
    /* 6C */

    cG2DCellAnim();
    virtual ~cG2DCellAnim();
    void Init(const NNSG2dCellDataBank *cells, const NNSG2dAnimBankData *animations, const Transfer *transfer);
    void Reset();
    void SetSequence(u16 index, bool restart);
    const NNSG2dAnimSequence *GetSequence() const;
    bool IsActive() const;
    void Tick(fx32 step) {
        NNS_G2dTickCellAnimation(&mAnimation, step);
    }
};
