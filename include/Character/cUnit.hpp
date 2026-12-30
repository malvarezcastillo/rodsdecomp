#pragma once

#include "Character/cCharacterManager.hpp"
#include "Character/cChrAbility.hpp"

struct AbilityData {
    /* 00 */ const u8 *mSkillIds;
    /* 04 */ const u8 *mLevels;
    /* 08 */ const u8 *mUses;
    /* 0C */ s32 mCount;
    /* 10 */
};

struct UnitStats {
    /* 00 */ s8 mUnk_00;
    /* 01 */ s8 mBaseLevel;
    /* 02 */ s8 mJobLevel;
    /* 04 */ s32 mHp;
    /* 08 */ s32 mMaxHp;
    /* 0C */ s32 mSp;
    /* 10 */ s32 mMaxSp;
    /* 14 */ u32 mBaseExp;
    /* 18 */ u32 mJobExp;
    /* 1C */ u16 mStatusPoints;
    /* 1E */ u8 mSkillPoints;
    /* 20 */ u16 mStr;
    /* 22 */ u16 mInt;
    /* 24 */ u16 mVit;
    /* 26 */ u16 mAgi;
    /* 28 */ u16 mDex;
    /* 2A */ u16 mLuk;
    /* 2C */ u16 mMinAttack;
    /* 2E */ u16 mMaxAttack;
    /* 30 */ u16 mDefense;
    /* 32 */ u16 mMinMagicAttack;
    /* 34 */ u16 mMaxMagicAttack;
    /* 36 */ u16 mMagicDefense;
    /* 38 */ u16 mHit;
    /* 3A */ u16 mFlee;
    /* 3C */ u16 mPerfectDodge;
    /* 3E */ u16 mCritical;
    /* 40 */ u16 mAttackSpeed;
    /* 44 */
};

struct StatModifiers {
    /* 00 */ s16 mMaxHp;
    /* 02 */ s16 mMaxSp;
    /* 04 */ s16 mStr;
    /* 06 */ s16 mAgi;
    /* 08 */ s16 mVit;
    /* 0A */ s16 mInt;
    /* 0C */ s16 mDex;
    /* 0E */ s16 mLuk;
    /* 10 */ s16 mAttack;
    /* 12 */ s16 mDefense;
    /* 14 */ s16 mMagicAttack;
    /* 16 */ s16 mMaxMagicAttack;
    /* 18 */ s16 mMagicDefense;
    /* 1A */ s16 mHit;
    /* 1C */ s16 mFlee;
    /* 1E */ s16 mPerfectDodge;
    /* 20 */ s16 mCritical;
    /* 22 */ s16 mAttackSpeed;
    /* 24 */
};

struct ElementRates {
    /* 00 */ s16 mValues[10];
    /* 14 */
};

struct UnitSettings {
    enum Element {
        ELEMENT_NEUTRAL = 0,
        ELEMENT_UNDEAD  = 9,
    };

    enum Race {
        RACE_DEMON,
        RACE_FISH,
        RACE_INSECT,
        RACE_PLANT,
        RACE_BRUTE,
        RACE_DEMI_HUMAN,
        RACE_UNDEAD,
        RACE_FORMLESS,
        RACE_DRAGON
    };

    // Also the kind of a day.
    enum CelestialType {
        CELESTIAL_SUN,
        CELESTIAL_MOON,
        CELESTIAL_STAR
    };

    enum PhysicalRate {
        PHYSICAL_SLASH,
        PHYSICAL_BLUNT,
        PHYSICAL_PIERCE
    };

    /* 00 */ Element mElement;
    /* 04 */ s32 mRace;
    /* 08 */ s32 mCelestialType;
    /* 0C */ u16 mPhysicalRates[4];
    /* 14 */ union {
        u16 mElementRateValues[10];
        ElementRates mElementRates;
    };
    /* 28 */ u8 mEnemyFlags;
    /* 2A */ u16 mTrust;
    /* 2C */ u16 mRebirthCount;
    /* 2E */ u16 mInitialStatusPoints;
    /* 30 */ u8 mGrowthIndex;
    /* 34 */ s32 mUnk_34;
    /* 38 */ union {
        u32 mFlags;
        struct {
            u16 mAppearing : 1;
            u16 mSummoned : 1;
            u16 mDead : 1;
            u16 mAnalyzed : 1;
        } mBits;
    };
    /* 3C */
};

class cUnit {
public:
    /* 00 (vtable) */
    /* 04 */ UnitSettings mSettings;
    /* 40 */ UnitStats mStats;
    /* 84 */ StatModifiers mBonuses;
    /* A8 */ Ability mAbilities[26];
    /* 1E0 */ CharacterAppearance mAppearance;
    /* 208 */ s32 mPerson;
    /* 20C */ s32 mTactics;
    /* 210 */ u32 mFlags;
    /* 214 */ u8 mAbilityCount;
    /* 215 */ char mName[32];
    /* 238 */

    cUnit();
    virtual ~cUnit();

    void Init();
    void SetAbilities(cChrAbility *abilities);
    void SetAbilities(AbilityData data);
    void SetAbilities(const Ability *abilities, u8 count);
    void InitSettings(s32 growthIndex);
    UnitStats GetStats() {
        return mStats;
    }
    void GetAppearance(CharacterAppearance *appearance) {
        const CharacterAppearance *src = &mAppearance;
        *appearance                    = *src;
    }
    void SetAppearance(const CharacterAppearance &appearance) {
        mAppearance = appearance;
    }
    CharacterAppearance GetAppearance() {
        return mAppearance;
    }
    UnitSettings GetSettings() {
        return mSettings;
    }
    void SetHpSp(s32 hp, s32 sp);
};
