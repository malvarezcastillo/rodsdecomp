#pragma once

#include "types.h"
#include <stddef.h>

class cCharacter;

class cCharacterManager {
public:
    /* 00 (vtable) */
    /* 04 */ u8 mUnk_04[0x10];
    /* 14 */ cCharacter *mCharacters[32];
    /* 94 ... */

    virtual ~cCharacterManager();
    cCharacter *GetCharacter(u8 slot) {
        return slot != 0xFF ? mCharacters[slot] : NULL;
    }

    void RemovePartyMember(u8 slot);
    void func_020559c8(u8 slot);
    void func_02057260(s32 arg);
    void func_02054b28(s32 characterId, s32 slot, bool arg3);
    void func_0204ff1c();
};

extern cCharacterManager *data_020ddb08;
