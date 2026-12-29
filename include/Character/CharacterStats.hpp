#pragma once

#include "Character/cCondition.hpp"
#include "Character/cUnit.hpp"

struct StatModifiers {
    /* 00 */ s16 mUnk_00;
    /* 02 */ s16 mUnk_02;
    /* 04 */ s16 mUnk_04;
    /* 06 */ s16 mAgi;
    /* 08 */ s16 mVit;
    /* 0A */ s16 mInt;
    /* 0C */ s16 mDex;
    /* 0E */ s16 mLuk;
    /* 10 */ s16 mUnk_10;
    /* 12 */ s16 mUnk_12;
    /* 14 */ s16 mUnk_14;
    /* 16 */ s16 mUnk_16;
    /* 18 */ s16 mUnk_18;
    /* 1A */ s16 mUnk_1A;
    /* 1C */ s16 mUnk_1C;
    /* 1E */ s16 mUnk_1E;
    /* 20 */ s16 mUnk_20;
    /* 22 */ s16 mUnk_22;
    /* 24 */
};

class CharacterStats {
public:
    struct Values4 {
        /* 00 */ u16 mValues[4];
        /* 08 */
    };

    struct Values10 {
        /* 00 */ s16 mValues[10];
        /* 14 */
    };

    /* 000 */ UnitStats mBase;
    /* 044 */ UnitSettings mSettings;
    /* 080 */ StatModifiers mBonuses;
    /* 0A4 */ StatModifiers mRates;
    /* 0C8 */ cCondition mConditions;
    /* 150 */ u8 mBaseLevelsGained;
    /* 151 */ u8 mJobLevelsGained;
    /* 154 */ u32 mExpGained;
    /* 158 */ u8 mUnk_158;
    /* 159 */ u8 mUnk_159;
    /* 15C */ s32 mUnk_15C;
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
    void SetBaseLevel(s8 value);
    u8 AddBaseLevel(s8 amount);
    u8 GetJobLevel();
    void SetJobLevel(s8 value);
    u8 AddJobLevel(s8 amount);
    void SetBaseExp(u32 value);
    bool AddBaseExp(u32 amount);
    void SetJobExp(u32 value);
    bool AddJobExp(s32 job, u32 amount);
    void SetStatusPoints(u16 value);
    u16 AddStatusPoints(s16 amount);

    void SetSkillPoints(u8 value);
    u8 AddSkillPoints(s8 amount);
    void SetStr(u16 value);
    void SetAgi(u16 value);
    void SetVit(u16 value);
    void SetInt(u16 value);
    void SetDex(u16 value);
    void SetLuk(u16 value);
    void func_02095980(u16 value);
    void func_02095994(u16 value);
    void func_020959a8(u16 value);
    void func_020959b8(u16 value);
    void func_020959cc(u16 value);
    void func_020959e0(u16 value);
    void func_020959f4(u16 value);
    void func_02095a08(u16 value);
    void func_02095a1c(u16 value);
    void func_02095a2c(u16 value);
    void func_02095a3c(u16 value);

    u8 GetHpPercent();
    u8 GetSpPercent();
    void UpdateConditions(fx32 elapsed);
    void func_02095aa8(bool enabled);
    u16 GetAgi();
    u16 GetVit();
    u16 GetInt();
    u16 GetDex();
    u16 GetLuk();
    u16 func_02095bb0();
    u16 func_02095be0();
    u16 func_02095c10();
    u16 func_02095c3c();
    u16 func_02095c68();
    u16 func_02095c98();
    u16 func_02095cc8();
    u16 func_02095cf8();
    u16 func_02095d28();
    u16 func_02095d58();
    u16 func_02095d88();

    void func_02095db8(s32 value);
    void func_02095dbc(s32 value);
    void func_02095dc0(s32 value);
    void func_02095dc4(Values4 values);
    void func_02095dec(Values10 values);
    void func_02095e58(u8 value);
    void func_02095e60(s16 trust);
    void SetTrust(s16 trust);
    void SetTrustLevel(s16 level);
    void func_02095ee4(u16 value);
    void Refresh(s32 hp, s32 sp);
};
