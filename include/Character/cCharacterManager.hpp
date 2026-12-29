#pragma once

#include "Text/cStrTbl.hpp"
#include <stddef.h>

class cCharacter;
struct UnitStats;
struct UnitSettings;
struct Ability;
class cChrAbility;

struct CharacterAppearance {
    /* 00 */ s32 mUnk_00;
    /* 04 */ s32 mJob;
    /* 08 */ s32 mUnk_08;
    /* 0C */ s32 mUnk_0C;
    /* 10 */ s32 mUnk_10;
    /* 14 */ s32 mUnk_14;
    /* 18 */ s32 mUnk_18;
    /* 1C */ s32 mUnk_1C;
    /* 20 */ s32 mUnk_20;
    /* 24 */ s32 mUnk_24;
    /* 28 */
};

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
    void GenerateRecruit(CharacterAppearance *appearance, UnitStats *stats, UnitSettings *settings, cChrAbility *abilities,
                         Ability *skills, s32 *arg, s32 level);

    cCharacter *GetCharacter(u8 slot) {
        return slot != 0xFF ? mCharacters[slot] : NULL;
    }

    s32 func_02050a38(u8 target, u8 source, u16 arg, s32 arg4, s32 arg5);
    s32 LoadUnit(s32 type, u8 id, s32 arg, CharacterAppearance *appearance);
    cCharacter *CreateCharacter(u8 slot, CharacterAppearance appearance, s32 arg, bool initialize);
    void DeleteCharacter(u8 slot);
    void AddExp(u8 slot, s32 amount, bool job, bool arg);
    void JobChange(s32 slot, s32 job);
    void func_02055148(u16 slot);
    void func_020558bc(s32 arg);
    void func_02055cc8(u8 slot);
    void RemovePartyMember(u8 slot);
    void func_020559c8(u8 slot);
    fx32 func_020566b0(s32 type, s32 person, cChrAbility *abilities);
    void func_02057260(s32 arg);
    void func_02054b28(s32 characterId, s32 slot, bool arg3);
    void func_0204ff1c();
    void func_020559a4(u8 slot);
    void DeleteAllCharacters();
    void func_02054e58(u8 slot);
    void func_02055070(u8 slot);
    void func_02055400();
    void func_0205540c(s32 arg);
};

extern cCharacterManager *data_020ddb08;
