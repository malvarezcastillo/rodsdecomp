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
        /* 008 */ u8 mUnk_08[0xC];
        /* 014 */ u32 mBaseExp;
        /* 018 */ u32 mJobExp;
        /* 01C */ s32 mUnk_1C;
        /* 020 */ s16 mStr;
        /* 022 */ u16 mInt;
        /* 024 */ s16 mVit;
        /* 026 */ s16 mAgi;
        /* 028 */ s16 mDex;
        /* 02A */ s16 mLuk;
        /* 02C */ u16 mUnk_2C;
        /* 02E */ s16 mUnk_2E;
        /* 030 */ s16 mUnk_30;
        /* 032 */ u16 mUnk_32;
        /* 034 */ s16 mUnk_34;
        /* 036 */ s16 mUnk_36;
        /* 038 */ u8 mUnk_38[0xC];
        /* 044 */ s32 mUnk_44;
        /* 048 */ s32 mUnk_48;
        /* 04C */ s32 mUnk_4C;
        /* 050 */ CharacterStats::Values4 mUnk_50;
        /* 058 */ ElementRates mElements;
        /* 06C */ u8 mUnk_6C[0x14];
        /* 080 */ u8 mSkills[17];
        /* 091 */ u8 mLevels[17];
        /* 0A2 */ u8 mUnk_A2;
        /* 0A3 */ u8 mFlags;
        /* 0A4 */ const char *mName;
        /* 0A8 */ s16 mDropTypes[8];
        /* 0B8 */ s16 mDropIds[8];
        /* 0C8 */ s16 mDropRates[8];
        /* 0D8 */ s32 mUnk_D8;
        /* 0DC */ s32 mUnk_DC;
        /* 0E0 */ s32 mUnk_E0;
        /* 0E4 */ fx32 mUnk_E4;
        /* 0E8 */ fx32 mUnk_E8;
        /* 0EC */ fx32 mScale;
        /* 0F0 */ s32 mUnk_F0;
        /* 0F4 */ s32 mUnk_F4;
        /* 0F8 */ s32 mUnk_F8;
        /* 0FC */ s16 mSound0;
        /* 0FE */ s16 mSound1;
        /* 100 */ s32 mSound2;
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
    void Apply(u8 slot, s32 id);
    void PlaySound(s32 event, s32 id);
    bool DropItem(s32 id, s32 bonus, s32 slot);
    bool StealItem(s32 id);
    void Free();
};
