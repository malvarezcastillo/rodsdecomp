#pragma once

#include "Character/CharacterStats.hpp"
#include "System/cBuffer.hpp"

class cEnemyData {
public:
    struct Enemy {
        /* 000 */ u8 mUnk_00;
        /* 001 */ u8 mLevel;
        /* 002 */ u16 mUnk_02;
        /* 004 */ s32 mHp;
        /* 008 */ s32 mMaxHp;
        /* 00C */ s32 mSp;
        /* 010 */ s32 mMaxSp;
        /* 014 */ u32 mBaseExp;
        /* 018 */ u32 mJobExp;
        /* 01C */ s32 mUnk_1C;
        /* 020 */ s16 mStr;
        /* 022 */ u16 mInt;
        /* 024 */ s16 mVit;
        /* 026 */ s16 mAgi;
        /* 028 */ s16 mDex;
        /* 02A */ s16 mLuk;
        /* 02C */ u16 mMinAttack;
        /* 02E */ s16 mUnk_2E;
        /* 030 */ s16 mDefense;
        /* 032 */ u16 mMaxAttack;
        /* 034 */ s16 mUnk_34;
        /* 036 */ s16 mMagicDefense;
        /* 038 */ u8 mUnk_38[0xC];
        /* 044 */ s32 mElement;
        /* 048 */ s32 mRace;
        /* 04C */ s32 mCelestialType;
        /* 050 */ CharacterStats::Values4 mPhysicalRates;
        /* 058 */ ElementRates mElementRates;
        /* 06C */ u8 mUnk_6C[0x14];
        /* 080 */ u8 mSkills[17];
        /* 091 */ u8 mLevels[17];
        /* 0A2 */ u8 mAttackSpeed;
        /* 0A3 */ u8 mFlags;
        /* 0A4 */ const char *mName;
        /* 0A8 */ s16 mDropTypes[8];
        /* 0B8 */ s16 mDropIds[8];
        /* 0C8 */ s16 mDropRates[8];
        /* 0D8 */ s32 mIdleDuration;
        /* 0DC */ s32 mWalkDuration;
        /* 0E0 */ s32 mAggroRange;
        /* 0E4 */ fx32 mMoveSpeed;
        /* 0E8 */ fx32 mFloatHeight;
        /* 0EC */ fx32 mScale;
        /* 0F0 */ s32 mCursorHeight;
        /* 0F4 */ s32 mSize;
        /* 0F8 */ s32 mAttackTiming;
        /* 0FC */ s16 mAttackSound;
        /* 0FE */ s16 mDeathSound;
        /* 100 */ s32 mMoveSound;
        /* 104 */
    };

    /* 00 (vtable) */
    /* 04 */ cBuffer mBuffer;
    /* 10 */ Enemy *mEnemies;
    /* 14 */ u32 mCount;
    /* 18 */ char *mNames;
    /* 1C */

    cEnemyData();
    virtual ~cEnemyData();
    static cEnemyData *GetInstance();
    void Load();
    void Apply(u8 slot, u8 id);
    void PlaySound(s32 event, s32 id);
    bool DropItem(s32 id, s32 bonus, s32 slot);
    bool StealItem(s32 id);
    void Free();
};
