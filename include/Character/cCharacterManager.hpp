#pragma once

#include "types.h"

class cCharacter;

class cCharacterManager {
public:
    /* 00 (vtable) */
    /* 04 */ u8 mUnk_04[0x10];
    /* 14 */ cCharacter *mCharacters[32];
    /* 94 ... */

    virtual ~cCharacterManager();
    void func_02054b28(s32 characterId, s32 slot, bool arg3);
    void func_0204ff1c();
};

extern cCharacterManager *data_020ddb08;
