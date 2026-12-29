#pragma once

#include "Graphics/cVecFx32.hpp"
#include "Script/LuaScript.hpp"

class CAdvScript {
public:
    /* 000 (vtable) */
    /* 004 */ LuaScript mLua;
    /* 06C */ u8 mActive;
    /* 070 */ s32 mState;
    /* 074 */ s32 mUnk_74;
    /* 078 */ s32 mUnk_78;
    /* 07C */ s32 mUnk_7C;
    /* 080 */ s32 mUnk_80;
    /* 084 */ cVecFx32 mUnk_84[2];
    /* 0A4 */ u8 mUnk_A4;
    /* 0A8 */ s32 mUnk_A8;
    /* 0AC */ s32 mUnk_AC;
    /* 0B0 */ char mFile[64];
    /* 0F0 */ char mUnk_F0[32];
    /* 110 */ s32 mInitialMemory;
    /* 114 */

    CAdvScript();
    virtual ~CAdvScript();
    void Init();
    void Reset();
    void Update();
    void Start(const char *file);

    bool IsRunning() {
        return mActive == 1 && (mState == 10 || mLua.IsRunning());
    }
};
