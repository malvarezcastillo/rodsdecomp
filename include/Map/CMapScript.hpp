#pragma once
#include "System/Nitro.hpp"

class CMapScript {
public:
    /* 00 (vtable) */
    /* 04 */ u8 mUnk_04[0x6C];
    /* 70 */ VecFx32 *mPositions;
    /* 74 */ u8 mUnk_74[0x34];
    /* A8 */ u8 mUnk_A8;
    /* A9 ... */
    virtual ~CMapScript();
    static CMapScript *GetInstance();
    void func_02064d74();
    static void DestroyInstance();
};
