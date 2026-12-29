#pragma once

#include "Text/cStrTbl.hpp"
#include <stddef.h>

class cCharacter;
class cVecFx32;
class CharacterStats;
struct UnitStats;
struct ElementRates;
struct UnitSettings;
struct Ability;
class cChrAbility;

struct CharacterAppearance {
    enum UnitId {
        NETWORK_UNIT_BASE = 16
    };
    /* 00 */ UnitId mUnk_00;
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
    struct Node {
        /* 00 */ cCharacter *mCharacter;
        /* 04 */ Node *mNext;
        /* 08 */
    };

    /* 00 (vtable) */
    /* 04 */ cStrTbl mTypeNames;
    /* 14 */ cCharacter *mCharacters[32];
    /* 94 */ Node mNodes[32];
    /* 194 */ u8 mSpawnPending;
    /* 198 */ s32 mSpawnTimer;
    /* 19C */ u8 mSummonPending;
    /* 1A0 */

    cCharacterManager();
    virtual ~cCharacterManager();
    static cCharacterManager *GetInstance();
    void GenerateRecruit(CharacterAppearance *appearance, UnitStats *stats, UnitSettings *settings, cChrAbility *abilities,
                         Ability *skills, s32 *arg, s32 level);

    cCharacter *GetCharacter(u8 slot) {
        return slot != 0xFF ? mCharacters[slot] : NULL;
    }

    void Update(fx32 elapsed);
    void func_0204ff80(fx32 elapsed);
    void func_0204ffa0(fx32 elapsed);
    void CalcMovement(Node *list, fx32 elapsed);
    void SeparateCharacters(Node *list);
    void ResolveMapCollision(Node *list);
    void ApplyMovement(Node *list);
    void func_02053eb8(fx32 elapsed);
    void func_0205460c(fx32 elapsed);
    cCharacter *ReplaceCharacter(CharacterAppearance appearance, u8 slot, s32 mode, bool initialize);
    void func_020506a0();
    void func_020506bc();
    Node *BuildList();
    void func_02050760();
    bool func_02050a38(u8 target, u8 source, u16 index, u8 attack, u8 arg);
    bool func_020522a0(s32 skill, u8 level, cCharacter *target, s32 condition, u16 rate, s32 *duration,
                       cChrAbility *abilities);
    struct Damage {
        /* 00 */ int mAmount;
        /* 04 */ int mHpChange;
        /* 08 */ int mSpChange;
        /* 0C */ int mFlags;
        /* 10 */ int mCondition;
        /* 14 */ int mDuration;
        /* 18 */ int mType;
        /* 1C */ u16 mDirection;
        /* 1E */ u16 mDistance;
        /* 20 */
    };
    bool CalcPhysicalDamage(u8 target, u8 source, u16 index, u8 attack, u8 arg, Damage *damage);
    bool CalcMagicDamage(u8 target, u8 source, u16 index, Damage *damage);

    void GetWeaponElements(int *right, int *left, u8 slot);
    bool IgnoresDefense(cCharacter *attacker, cCharacter *defender);
    void AdjustElementRates(ElementRates *rates, u16 unit);
    int GetElementRate(int element, cCharacter *attacker, CharacterStats *target, CharacterAppearance::UnitId unit,
                       bool equipped);
    int GetWeaponBonus(u8 source);
    int GetAttackBonus(u8 source, u8 target);
    int GetDefenseBonus(u8 source, u8 target);
    int GetWeaponCondition(cCharacter *attacker, cCharacter *target, int *duration, int condition);
    int GetDamageRate(cCharacter *attacker, cCharacter *target, int amount, bool magic, u16 index);
    int EquipmentRate(cCharacter *attacker, cCharacter *target, int *hp, int *sp, bool hit, bool magic);

    bool RollCondition(u8 unit, int condition, int rate, int resistance, int duration, u16 luck);

    inline void RaiseBaseLevel(cCharacter *character, CharacterStats *stats, UnitStats &base);
    inline void RaiseJobLevel(cCharacter *character, CharacterStats *stats);
    void RaiseStats(UnitStats *base, s32 job, s32 levels, u8 growth);
    void RaiseSkill(s32 job, cChrAbility *abilities, s32 person);

    void func_0205347c(u8 source, u8 target, s32 arg3, s32 arg4, s16 amount, u16 arg6, u16 arg7, s16 condition, s16 duration,
                       s16 arg10, s16 arg11);
    void func_020535b4(u8 source, u8 target, s32 arg3, s32 arg4, s16 amount, s16 arg6, s16 arg7, s16 condition, s16 duration);
    u8 LoadUnit(s32 type, u8 id, s32 arg, CharacterAppearance *appearance);
    cCharacter *CreateCharacter(u8 slot, CharacterAppearance appearance, s32 arg, bool initialize);
    void DeleteCharacter(u8 slot);
    void AddExp(u8 slot, s32 amount, bool job, bool arg);
    void JobChange(s32 slot, s32 job);
    int GetStatusPointTotal(int level);
    void SetHidden(bool hidden);
    cCharacter *FindNearestEnemy(const cVecFx32 &position);
    void func_02055148(u16 slot);
    void func_020558bc(s32 arg);
    void func_02055cc8(u8 slot);
    void func_02055fa0(u8 slot);
    void RemovePartyMember(u8 slot);
    void func_020559c8(u8 slot);
    void func_02055fc4(CharacterStats *stats);
    fx32 func_020566b0(s32 type, s32 person, cChrAbility *abilities);
    fx32 func_020567c4(s32 type, s32 person, cChrAbility *abilities);
    cCharacter *FindEnemy(s32 job);
    void CopyConditions(u8 source, u8 target);
    void func_02057260(s32 arg);
    void func_02057280();
    void func_02054b28(s32 characterId, u8 slot, bool initialize);
    void func_0204ff1c();
    void DeleteEnemies();
    void func_020559a4(u8 slot);
    void DeleteAllCharacters();
    void func_02054e58(u8 slot);
    void func_02055070(u16 slot);
    void func_02055400();
    void func_0205540c(s32 arg);
};

extern cCharacterManager *data_020ddb08;
