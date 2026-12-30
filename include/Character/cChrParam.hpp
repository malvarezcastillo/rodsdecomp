#pragma once

#include "Character/CharacterStats.hpp"
#include "System/cBuffer.hpp"
#include "types.h"

struct EquipmentSet;

class cChrParam {
public:
    struct ConditionRates {
        /* 00 */ CharacterStats::Values4 mPhysical;
        /* 08 */ ElementRates mElement;
        /* 1C */
    };

    struct AttackRanges {
        /* 00 */ fx32 mBase[4];
        /* 10 */ fx32 mPersonReduction[7];
        /* 2C */
    };
    struct Job {
        /* 00 */ fx32 mHpPerLevel;
        /* 04 */ fx32 mHpGrowth;
        /* 08 */ fx32 mSpPerLevel;
        /* 0C */ fx32 mAttackSpeed[13];
        /* 40 */
    };

    /* 000 (vtable) */
    /* 004 */ u8 mBaseExpCount;
    /* 005 */ u8 mNoviceExpCount;
    /* 006 */ u8 mFirstJobExpCount;
    /* 007 */ u8 mSecondJobExpCount;
    /* 008 */ u32 *mBaseExp;
    /* 00C */ u32 *mNoviceExp;
    /* 010 */ u32 *mFirstJobExp;
    /* 014 */ u32 *mSecondJobExp;
    /* 018 */ u8 *mStatusPoints;
    /* 01C */ u32 mUnitCount;
    /* 020 */ u32 mAppearanceCount;
    /* 024 */ UnitStats *mStats;
    /* 028 */ CharacterAppearance *mAppearances;
    /* 02C */ CharacterAppearance *mExtraAppearances;
    /* 030 */ AbilityData *mAbilities;
    /* 034 */ u8 *mPersons;
    /* 038 */ s32 *mGrowthIndices;
    /* 03C */ Job *mJobs;
    /* 040 */ s16 mTrustChanges[6];
    /* 04C */ u16 mTrustThresholds[5];
    /* 056 */ u16 mTrustChances[5];
    /* 060 */ s16 mFameThresholds[17];
    /* 082 */ ConditionRates mConditionRates[3];
    /* 0D8 */ u32 mHpDrainInterval;
    /* 0DC */ u32 mHpDrainPercent;
    /* 0E0 */ u32 mHpDrainLimit;
    /* 0E4 */ u32 mPoisonDefenseDown;
    /* 0E8 */ u32 mBlindHitDown;
    /* 0EC */ u32 mBlindFleeDown;
    /* 0F0 */ u32 mCurseSpeedRate;
    /* 0F4 */ u32 mStoneMagicDefenseUp;
    /* 0F8 */ u32 mStoneDefenseDown;
    /* 0FC */ u32 mFreezeMagicDefenseUp;
    /* 100 */ u32 mFreezeDefenseDown;
    /* 104 */ u32 mSleepCriticalRate;
    /* 108 */ AttackRanges mAttackRanges;
    /* 134 */ s16 mJobLevelCaps[6];
    /* 140 */ s32 mRebirthStatusPoints[21];
    /* 194 */ cBuffer mBuffer;
    /* 1A0 */

    cChrParam();
    virtual ~cChrParam();
    static cChrParam *GetInstance();
    void Load();
    void Free();
    s16 GetElementRate(s32 index, ElementRates values);
    s16 GetPhysicalRate(s32 index, CharacterStats::Values4 values);
    void CalcAttack(UnitStats *stats, StatModifiers *mods, StatModifiers *rates, bool ranged);
    void CalcMagicAttack(UnitStats *stats, StatModifiers *mods, StatModifiers *rates);
    void CalcHit(UnitStats *stats, StatModifiers *mods, StatModifiers *rates);
    void CalcFlee(UnitStats *stats, StatModifiers *mods, StatModifiers *rates);
    void CalcPerfectDodge(UnitStats *stats, StatModifiers *mods, StatModifiers *rates);
    void CalcCritical(UnitStats *stats, StatModifiers *mods, StatModifiers *rates);
    void CalcAttackSpeed(UnitStats *stats, StatModifiers *mods, StatModifiers *rates, s32 job, s32 left, s32 right);
    void CalcMaxHp(UnitStats *stats, StatModifiers *mods, StatModifiers *rates, s32 job, bool refill);
    void CalcMaxSp(UnitStats *stats, StatModifiers *mods, StatModifiers *rates, s32 job, bool refill);
    void CalcCharacterStats(UnitStats *stats, StatModifiers *bonuses, StatModifiers *rates, s32 slot, bool ranged,
                            bool refill);
    void CalcEnemyStats(UnitStats *stats, StatModifiers *bonuses, StatModifiers *rates, s32 arg4);
    void CalcBonuses(StatModifiers *bonuses, s32 slot, EquipmentSet *equipment, bool useParty, bool skipConditions,
                     bool includeEquipment);
    void AddEquipmentRates(StatModifiers *rates, u32 id, EquipmentSet *equipment);
    void CalcRates(StatModifiers *rates, s32 slot, EquipmentSet *equipment, bool useParty);
    void CalcRateBonuses(UnitStats *stats, StatModifiers *mods, StatModifiers *rates, StatModifiers *out);
    void UpdateStatChange(UnitStats *stats, UnitStats *base, UnitStats *out, s32 slot);
    void SetJobBonuses(StatModifiers *mods, s32 job, s32 jobLevel);
    void AddSkillBonuses(s32 job, StatModifiers *mods, cChrAbility *abilities);
    void AddEquipmentBonuses(StatModifiers *mods, s32 unit, EquipmentSet *equipment);
    void CalcStats(UnitStats *stats, StatModifiers *mods, StatModifiers *rates, s32 job, s32 left, s32 right, bool ranged,
                   bool refill);
    s32 GetTrustLevel(u16 trust);

    u8 GetMaxBaseLevel() {
        return mBaseExpCount + 1;
    }

    u8 GetMaxJobLevel(s32 job, s32 rank) {
        if (job == 0) {
            return mNoviceExpCount + 1;
        }
        if (job < 8) {
            return mFirstJobExpCount + 1;
        }
        const s16 *caps = mJobLevelCaps;
        if (rank == 0) {
            return caps[0];
        }
        if (rank == 1) {
            return caps[1];
        }
        if (rank == 2) {
            return caps[2];
        }
        if (rank == 3) {
            return caps[3];
        }
        if (rank == 4) {
            return caps[4];
        }
        return caps[5];
    }

    u32 GetBaseExp(u8 level) {
        return level >= mBaseExpCount ? mBaseExp[mBaseExpCount - 1] : mBaseExp[level - 1];
    }

    s32 GetStatusPoints(u8 level) {
        return level >= mBaseExpCount ? mStatusPoints[mBaseExpCount - 1] : mStatusPoints[level - 1];
    }

    u32 GetJobExp(s32 job, s32 level) {
        if (job == 0) {
            return level - 1 >= mNoviceExpCount ? mNoviceExp[mNoviceExpCount - 1] : mNoviceExp[level - 1];
        }
        if (job < 8) {
            return level - 1 >= mFirstJobExpCount ? mFirstJobExp[mFirstJobExpCount - 1] : mFirstJobExp[level - 1];
        }
        return level - 1 >= mSecondJobExpCount ? mSecondJobExp[mSecondJobExpCount - 1] : mSecondJobExp[level - 1];
    }
};
