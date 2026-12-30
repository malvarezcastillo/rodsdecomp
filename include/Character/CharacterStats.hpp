#pragma once

#include "Character/cCondition.hpp"
#include "Character/cUnit.hpp"

class CharacterStats {
public:
    struct Values4 {
        /* 00 */ u16 mValues[4];
        /* 08 */
    };

    /* 000 */ UnitStats mBase;
    /* 044 */ UnitSettings mSettings;
    /* 080 */ StatModifiers mBonuses;
    /* 0A4 */ StatModifiers mRates;
    /* 0C8 */ cCondition mConditions;
    /* 150 */ u8 mBaseLevelsGained;
    /* 151 */ u8 mJobLevelsGained;
    /* 154 */ u32 mExpGained;
    /* 158 */ u8 mStatsRaised;
    /* 159 */ u8 mStatsLowered;
    /* 15C */ s32 mGaugeTime;
    /* 160 */

    CharacterStats();
    ~CharacterStats();

    void ResetModifiers();
    void Init();

    void GetBase(UnitStats *out);
    void SetBase(const UnitStats *src);
    void GetSettings(UnitSettings *out);
    void SetSettings(const UnitSettings *src);
    void GetBonuses(StatModifiers *out);
    void SetBonuses(const StatModifiers *src);
    void GetRates(StatModifiers *out);
    void SetRates(const StatModifiers *src);

    s32 GetHp();
    void SetHp(s32 value);
    s32 AddHp(s32 amount);
    s32 GetMaxHp();
    void SetMaxHp(s32 value, bool highLimit);
    void SetSp(s32 value);
    s32 AddSp(s32 amount);
    void SetMaxSp(s32 value);

    u8 GetBaseLevel();
    void SetBaseLevel(u8 value);
    u8 AddBaseLevel(s8 amount);
    u8 GetJobLevel();
    void SetJobLevel(s8 value);
    u8 AddJobLevel(s8 amount);
    void SetBaseExp(u32 value);
    bool AddBaseExp(u32 amount);
    void SetJobExp(u32 value);
    bool AddJobExp(s32 job, u32 amount);
    void SetStatusPoints(s16 value);
    u16 AddStatusPoints(s16 amount);

    void SetSkillPoints(u8 value);
    u8 AddSkillPoints(s8 amount);
    void SetStr(s16 value);
    void SetAgi(s16 value);
    void SetVit(s16 value);
    void SetInt(s16 value);
    void SetDex(s16 value);
    void SetLuk(s16 value);
    void SetMinAttack(s16 value);
    void SetMaxAttack(s16 value);
    void SetDefense(s16 value);
    void SetMinMagicAttack(u16 value);
    void SetMaxMagicAttack(u16 value);
    void SetMagicDefense(s16 value);
    void SetHit(u16 value);
    void SetFlee(u16 value);
    void SetPerfectDodge(u16 value);
    void SetCritical(u16 value);
    void SetAttackSpeed(u16 value);

    u8 GetHpPercent();
    u8 GetSpPercent();
    void UpdateConditions(fx32 elapsed);
    void SetDead(bool enabled);
    u16 GetAgi();
    u16 GetVit();
    u16 GetInt();
    u16 GetDex();
    u16 GetLuk();
    u16 GetHit();
    u16 GetFlee();
    u16 GetPerfectDodge();
    u16 GetCritical();
    u16 GetAttackSpeed();
    u16 GetMaxAttack();
    u16 GetMinAttack();
    u16 GetDefense();
    u16 GetMaxMagicAttack();
    u16 GetMinMagicAttack();
    u16 GetMagicDefense();

    void SetElement(s32 value);
    void SetRace(s32 value);
    void SetCelestialType(s32 value);
    void SetPhysicalRates(Values4 values);
    void SetElementRates(ElementRates values);
    void SetEnemyFlags(u8 value);
    void UpdateTrust(s16 trust);
    void SetTrust(s16 trust);
    void SetTrustLevel(s32 level);
    void SetRebirthCount(u16 value);
    void Refresh(s32 hp, s32 sp);
};
