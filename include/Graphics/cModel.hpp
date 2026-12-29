#pragma once

#include "Graphics/cDisplayRenderObj.hpp"
#include "Graphics/cModelResource.hpp"

class cModel : public cDisplayRenderObj {
public:
    /* 060 */ NNSG3dRenderObj mModel;
    /* 0B4 */ cBuffer mAnimations[5];
    /* 0F0 */ u32 mTypeIndex;
    /* 0F4 */ u8 mResourceIndex;
    /* 0F5 */ u8 mModelIndex;
    /* 0F6 */ u8 mMotionId;
    /* 0F7 */ u8 mMotionMask;
    /* 0F8 */ u32 mPlaying : 1;
    /* 0F8 */ u32 mLoop : 1;
    /* 0F8 */ u32 mPaused : 1;
    /* 0FC */ bool mVisible;
    /* 100 */ fx32 mFrame;
    /* 104 */ fx32 mDuration;
    /* 108 */

    cModel();
    virtual ~cModel();
    const char *GetName() const;
    cModelResourceManager *GetManager() const;
    void Init(u32 type, u8 resource, u8 index);
    void Reset();
    void SetMotion(u32 index);
    void SetMotionId(u8 id);
    void Play();
    void Stop();
    void TogglePause();
    void SetFrame(fx32 frame);
    void Advance(fx32 elapsed);
};
