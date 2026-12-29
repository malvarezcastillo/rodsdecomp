#pragma once

#include "Graphics/cDisplayRenderObj.hpp"
#include "System/cBuffer.hpp"

class cModel : public cDisplayRenderObj {
public:
    /* 060 */ NNSG3dRenderObj mModel;
    /* 0B4 */ cBuffer mAnimations[5];
    /* 0F0 */ u32 mUnk_F0;
    /* 0F4 */ u8 mUnk_F4;
    /* 0F5 */ u8 mUnk_F5;
    /* 0F6 */ u8 mUnk_F6;
    /* 0F7 */ u8 mUnk_F7;
    /* 0F8 */ u32 mUnk_F8 : 1;
    /* 0F8 */ u32 mUnk_F8_1 : 1;
    /* 0F8 */ u32 mUnk_F8_2 : 1;
    /* 0FC */ bool mVisible;
    /* 100 */ fx32 mFrame;
    /* 104 */ fx32 mUnk_104;
    /* 108 */

    cModel();
    virtual ~cModel();
    void Advance(fx32 elapsed);
};
