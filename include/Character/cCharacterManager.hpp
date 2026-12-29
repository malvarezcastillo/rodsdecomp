#pragma once

#include "Text/cStrTbl.hpp"
#include <stddef.h>

class cCharacter;

class cCharacterManager {
public:
    /* 00 (vtable) */
    /* 04 */ cStrTbl mTypeNames;
    /* 14 */ cCharacter *mCharacters[32];
    /* 94 */ u8 mUnk_94[0x100];
    /* 194 */ u8 mUnk_194;
    /* 198 */ s32 mUnk_198;
    /* 19C */ u8 mUnk_19C;
    /* 1A0 */

    cCharacterManager();
    virtual ~cCharacterManager();
    static cCharacterManager *GetInstance();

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
