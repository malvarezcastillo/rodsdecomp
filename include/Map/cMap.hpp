#pragma once

#include "Graphics/cBase3DObject.hpp"

class cMap : public cBase3DObject {
public:
    struct Motion {
        /* 000 */ u8 mUnk_00[0xF8];
        /* 0F8 */ u32 mActive : 1;
        /* 0FC ... */
    };

    static cMap *GetInstance();
    Motion *GetMotion(u8 index);
    void StartMotion(u16 index);
    void StopMotion(u16 index);
    void ShowModel(u16 index, bool visible);
    static void CreateMultiDungeon();
    void func_0204aa0c(bool arg);
};
