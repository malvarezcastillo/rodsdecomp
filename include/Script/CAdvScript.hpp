#pragma once

#include "Graphics/cVecFx32.hpp"
#include "Script/LuaScript.hpp"

class CAdvScript {
public:
    enum State {
        READY                = 0,
        WAIT_DECIDE          = 1,
        WAIT_MESSAGE         = 2,
        WAIT_TIME            = 3,
        WAIT_FADE            = 4,
        WAIT_CAMERA_DISTANCE = 6,
        WAIT_CAMERA_MOVE     = 7,
        WAIT_CAMERA_SHAKE    = 8,
        WAIT_UNIT_MOVE       = 9,
        CHANGE_SCRIPT        = 10,
        WAIT_MAP_CHANGE      = 11,
        WAIT_MAP_MOTION      = 12,
        WAIT_UNIT_MOTION     = 13,
        WAIT_NAME_ENTRY      = 14,
        WAIT_GUILD_MENU      = 15,
        WAIT_SHOP_MENU       = 16,
        WAIT_MULTI_START     = 17,
        WAIT_MULTI_LOTIN     = 18,
        WAIT_UNIT_ALPHA      = 19,
        WAIT_2D_EFFECT       = 20,
        WAIT_BRANCH          = 21,
        WAIT_QUEST_VIEW      = 22,
        WAIT_BRIGHTNESS      = 23,
    };

    /* 000 (vtable) */
    /* 004 */ LuaScript mLua;
    /* 06C */ u8 mActive;
    /* 070 */ State mState;
    /* 074 */ s32 mWaitId;
    /* 078 */ fx32 mWaitTime;
    /* 07C */ fx32 mMoveTime;
    /* 080 */ fx32 mMoveDuration;
    /* 084 */ cVecFx32 mCameraPath[2];
    /* 0A4 */ bool mLoopShake;
    /* 0A8 */ fx32 mShakeTime;
    /* 0AC */ fx32 mShakeStrength;
    /* 0B0 */ char mFile[64];
    /* 0F0 */ char mCallback[32];
    /* 110 */ s32 mInitialMemory;
    /* 114 */

    CAdvScript();
    virtual ~CAdvScript();
    s32 Init();
    void Reset();
    void Start(const char *file);
    void Update();
    void Start(const char *file);
    void WaitDecide();
    void MoveCamera(fx32 duration, fx32 x, fx32 y, fx32 z);
    void ShakeCamera(fx32 duration, fx32 strength);

    bool IsRunning() {
        return mActive == 1 && (mState == CHANGE_SCRIPT || mLua.IsRunning());
    }
};
