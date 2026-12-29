#pragma once

#include "Character/CharacterStats.hpp"
#include "types.h"

struct EquipmentSet;

class cChrParam {
public:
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
    /* 01C */ u8 mUnk_1C[8];
    /* 024 */ UnitStats *mStats;
    /* 028 */ CharacterAppearance *mAppearances;
    /* 02C */ u8 mUnk_2C[4];
    /* 030 */ AbilityData *mAbilities;
    /* 034 */ u8 *mUnk_34;
    /* 038 */ s32 *mGrowthIndices;
    /* 03C */ u8 mUnk_3C[4];
    /* 040 */ s16 mUnk_40;
    /* 042 */ u8 mUnk_42[10];
    /* 04C */ u16 mTrustThresholds[5];
    /* 056 */ u8 mUnk_56[10];
    /* 060 */ s16 mFameThresholds[17];
    /* 082 */ u8 mUnk_82[0x56];
    /* 0D8 */ u32 mHpDrainInterval;
    /* 0DC */ u32 mHpDrainPercent;
    /* 0E0 */ u32 mHpDrainLimit;
    /* 0E4 */ u8 mUnk_E4[0xC];
    /* 0F0 */ u32 mUnk_F0;
    /* 0F4 */ u8 mUnk_F4[0x40];
    /* 134 */ s16 mJobLevelCaps[6];
    /* 140 ... */

    cChrParam();
    virtual ~cChrParam();
    static cChrParam *GetInstance();
    s16 func_0205c310(s32 index, ElementRates values);
    void func_0205cbd4(UnitStats *stats, StatModifiers *bonuses, StatModifiers *rates, u8 slot, bool arg5, s32 arg6);
    void func_0205cd78(UnitStats *stats, StatModifiers *bonuses, StatModifiers *rates, s32 arg4);
    void func_0205cdb8(StatModifiers *bonuses, s32 slot, EquipmentSet *equipment, bool arg4, bool arg5, bool arg6);
    void func_0205d954(StatModifiers *rates, u32 id, s32 arg3);
    void func_0205da28(StatModifiers *rates, s32 slot, EquipmentSet *equipment, bool useParty);
    void func_0205dae0(UnitStats *stats, StatModifiers *mods, StatModifiers *rates, StatModifiers *out);
    void func_0205dc98(UnitStats *stats, UnitStats *base, s32 arg3, u8 slot);
    void func_0205cffc(StatModifiers *mods, s32 job, s8 jobLevel);
    void func_0205d19c(s32 job, StatModifiers *mods, cChrAbility *abilities);
    void func_0205d328(StatModifiers *mods, s32 unit, s32 arg);
    void func_0205ccdc(UnitStats *stats, StatModifiers *mods, StatModifiers *rates, s32 job, s32 left, s32 right, bool special,
                       bool arg);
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
