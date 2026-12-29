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

    enum Kind {
        KIND_PLAYER,
        KIND_ENEMY,
        KIND_NPC,
        KIND_HUMAN_NPC // drawn with the parts of a player
    };

    /* 00 */ UnitId mUnitId;
    /* 04 */ s32 mJob;
    /* 08 */ s32 mHead;
    /* 0C */ s32 mPalette;
    /* 10 */ s32 mWeapon;
    /* 14 */ s32 mShield;
    /* 18 */ s32 mHeadgear;
    /* 1C */ s32 mSize;
    /* 20 */ s32 mKind;
    /* 24 */ s32 mWeaponType;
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
    void UpdateEvents(fx32 elapsed);
    void MoveCharacters(fx32 elapsed);
    void CalcMovement(Node *list, fx32 elapsed);
    void SeparateCharacters(Node *list);
    void ResolveMapCollision(Node *list);
    void ApplyMovement(Node *list);
    void UpdateStates(fx32 elapsed);
    void UpdateNpcMotions(fx32 elapsed);
    cCharacter *ReplaceCharacter(CharacterAppearance appearance, u8 slot, s32 mode, bool initialize);
    void Draw();
    void DrawShadows();
    Node *BuildList();
    void CheckAttacks();
    bool HitCharacter(u8 target, u8 source, u16 index, u8 attack, u8 forceCritical);
    bool RollSkillCondition(s32 skill, u8 level, cCharacter *target, s32 condition, u16 rate, s32 *duration,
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

    void SendEvent(u8 source, u8 target, s32 type, s32 flags, s16 amount, u16 direction, u16 distance, s16 condition,
                   s16 duration, s16 hp, s16 sp);
    void ApplyEvent(u8 source, u8 target, s32 type, s32 flags, s16 amount, s16 condition, s16 duration, s16 hp, s16 sp);
    u8 LoadUnit(s32 type, u8 id, s32 arg, CharacterAppearance *appearance);
    cCharacter *CreateCharacter(u8 slot, CharacterAppearance appearance, s32 arg, bool initialize);
    void DeleteCharacter(u8 slot);
    void AddExp(u8 slot, s32 amount, bool job, bool show);
    void JobChange(s32 slot, s32 job);
    int GetStatusPointTotal(int level);
    void SetHidden(bool hidden);
    cCharacter *FindNearestEnemy(const cVecFx32 &position);
    void CopyToLeader(u16 slot);
    void RestoreParty(s32 arg);
    void SaveNetworkUnit(u8 slot);
    void ActivateEnemy(u8 slot);
    void RemovePartyMember(u8 slot);
    void SaveUnit(u8 slot);
    void GiveExp(CharacterStats *stats);
    fx32 GetAttackRange(s32 type, s32 person, cChrAbility *abilities);
    fx32 GetRetreatRange(s32 type, s32 person, cChrAbility *abilities);
    cCharacter *FindEnemy(s32 job);
    void CopyConditions(u8 source, u8 target);
    void UploadTextures(s32 arg);
    void ClearSpawns();
    void AddPartyMember(s32 characterId, u8 slot, bool initialize);
    void DeleteNpcs();
    void DeleteEnemies();
    void StorePartyMember(u8 slot);
    void DeleteAllCharacters();
    void CreateNetworkUnit(u8 slot);
    void CopyLeaderAbilities(u16 slot);
    void CreateLocalParty();
    void CreateNetworkParty(s32 connected);
};

extern cCharacterManager *gCharacterManager;
