#pragma once

#include "Script/LuaScript.hpp"

class CommonScript {
public:
    /* 00 */ s32 mUnk_00;
    /* 04 */ s32 mUnk_04;
    /* 08 */

    CommonScript();
    static CommonScript *GetInstance();
    void Init();
    void Register(LuaScript *script);
    void RegisterMultiDungeon(LuaScript *script);
    void RegisterFlags(LuaScript *script);
};
