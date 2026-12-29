#pragma once
#include "Graphics/cVecFx32.hpp"

class CMapScript {
public:
    /* 00 (vtable) */
    /* 04 */ u8 mUnk_04[0x6C];
    /* 70 */ VecFx32 *mPositions;
    /* 74 */ u8 mUnk_74[0x34];
    /* A8 */ u8 mUnk_A8;
    /* A9 */ u8 mUnk_A9[0xF];
    /* B8 */ s32 mUnk_B8;
    /* BC */ u8 mUnk_BC[9];
    /* C5 */ bool mStopMotions;
    /* C6 ... */
    virtual ~CMapScript();
    static CMapScript *GetInstance();
    void LoadType(const char *file);
    void Load(const char *typeFile, const char *mapFile);
    void Free();
    void func_02064988(cVecFx32 &position);
    void func_02064a3c(const cVecFx32 &position);
    void func_02064c44(const cVecFx32 &position);
    void RemoveEffects();
    void func_02064d74();
    void func_0206506c();
    static void DestroyInstance();
};
