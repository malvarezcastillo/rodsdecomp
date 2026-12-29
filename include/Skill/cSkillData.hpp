#pragma once

#include "types.h"

class cSkillData {
public:
    struct Level {
        /* 00 */ u16 mUnk_00;
        /* 02 */ u16 mUnk_02;
        /* 04 */ u16 mUnk_04;
        /* 06 */ u16 mUnk_06;
        /* 08 */ u16 mUnk_08;
        /* 0A */ u16 mUnk_0A;
        /* 0C */ u16 mUnk_0C;
        /* 0E */ u16 mUnk_0E;
        /* 10 */ u16 mUnk_10;
        /* 12 */ u8 mUnk_12;
        /* 13 */ u8 mInputTime;
        /* 14 */ u8 mChargeTiming;
        /* 15 */ u8 mUnk_15;
        /* 16 */ u8 mUnk_16;
        /* 17 */ u8 mSpCost;
        /* 18 */
    };

    /* 00 (vtable) */
    /* 04 */ const char *mName;
    /* 08 */ Level mLevels[8];
    /* C8 */ u8 mUnk_C8;
    /* C9 */ u8 mUnk_C9;
    /* CA */ u8 mUnk_CA;
    /* CB */ u8 mUnk_CB;
    /* CC */ u16 mUnk_CC;
    /* CE */ u16 mUnk_CE;
    /* D0 */ u16 mUnk_D0;
    /* D2 */ u16 mUnk_D2;
    /* D4 */ u16 mUnk_D4;
    /* D6 */ u16 mUnk_D6;
    /* D8 */ u8 mUnk_D8;
    /* D9 */ u8 mUnk_D9;
    /* DA */ u8 mUnk_DA[14];
    /* E8 */ u8 mUnk_E8;
    /* EC */ u32 mUnk_EC;
    /* F0 */ u8 mUnk_F0;
    /* F1 */ u8 mUnk_F1;
    /* F2 */ u8 mUnk_F2;
    /* F3 */ u8 mMaxLevel;
    /* F4 */

    cSkillData() {}
    virtual ~cSkillData() {}

    // The inline virtuals declared without bodies are emitted in earlier files.
    virtual const char *GetName() {
        return mName;
    }
    virtual u8 vfunc_0C() {
        return mUnk_C8;
    }
    virtual inline u8 vfunc_10();
    virtual inline u8 vfunc_14();
    virtual inline u8 vfunc_18();
    virtual u16 vfunc_1C() {
        return mUnk_CC;
    }
    virtual u16 vfunc_20() {
        return mUnk_CE;
    }
    virtual u16 vfunc_24() {
        return mUnk_D0;
    }
    virtual u16 vfunc_28() {
        return mUnk_D2;
    }
    virtual u16 vfunc_2C() {
        return mUnk_D4;
    }
    virtual u16 vfunc_30() {
        return mUnk_D6;
    }
    virtual u8 vfunc_34() {
        return mUnk_D8;
    }
    virtual u8 vfunc_38() {
        return mUnk_D9;
    }
    virtual inline u8 vfunc_3C(s32 index);
    virtual u8 vfunc_40() {
        return mUnk_E8;
    }
    virtual u32 vfunc_44() {
        return mUnk_EC;
    }
    virtual u8 vfunc_48() {
        return mUnk_F0;
    }
    virtual u8 vfunc_4C() {
        return mUnk_F1;
    }
    virtual inline u8 vfunc_50();
    virtual inline u8 GetMaxLevel();
    virtual inline Level *GetLevel(s32 index);

    virtual void SetName(const char *value) {
        mName = value;
    }
    virtual void vfunc_60(u8 value) {
        mUnk_C8 = value;
    }
    virtual void vfunc_64(u8 value) {
        mUnk_C9 = value;
    }
    virtual void vfunc_68(u8 value) {
        mUnk_CA = value;
    }
    virtual void vfunc_6C(u8 value) {
        mUnk_CB = value;
    }
    virtual void vfunc_70(u16 value) {
        mUnk_CC = value;
    }
    virtual void vfunc_74(u16 value) {
        mUnk_CE = value;
    }
    virtual void vfunc_78(u16 value) {
        mUnk_D0 = value;
    }
    virtual void vfunc_7C(u16 value) {
        mUnk_D2 = value;
    }
    virtual void vfunc_80(u16 value) {
        mUnk_D4 = value;
    }
    virtual void vfunc_84(u16 value) {
        mUnk_D6 = value;
    }
    virtual void vfunc_88(u8 value) {
        mUnk_D8 = value;
    }
    virtual void vfunc_8C(u8 value) {
        mUnk_D9 = value;
    }
    virtual void vfunc_90(u8 value, s32 index) {
        mUnk_DA[index] = value;
    }
    virtual void vfunc_94(u8 value) {
        mUnk_E8 = value;
    }
    virtual void vfunc_98(u32 value) {
        mUnk_EC = value;
    }
    virtual void vfunc_9C(u8 value) {
        mUnk_F0 = value;
    }
    virtual void vfunc_A0(u8 value) {
        mUnk_F1 = value;
    }
    virtual void vfunc_A4(u8 value) {
        mUnk_F2 = value;
    }
    virtual void SetMaxLevel(u8 value) {
        mMaxLevel = value;
    }
    virtual void SetLevel(s32 index, const Level &level) {
        mLevels[index].mUnk_00       = level.mUnk_00;
        mLevels[index].mUnk_02       = level.mUnk_02;
        mLevels[index].mUnk_04       = level.mUnk_04;
        mLevels[index].mUnk_06       = level.mUnk_06;
        mLevels[index].mUnk_08       = level.mUnk_08;
        mLevels[index].mUnk_0A       = level.mUnk_0A;
        mLevels[index].mUnk_0C       = level.mUnk_0C;
        mLevels[index].mUnk_0E       = level.mUnk_0E;
        mLevels[index].mUnk_10       = level.mUnk_10;
        mLevels[index].mUnk_12       = level.mUnk_12;
        mLevels[index].mInputTime    = level.mInputTime;
        mLevels[index].mChargeTiming = level.mChargeTiming;
        mLevels[index].mUnk_15       = level.mUnk_15;
        mLevels[index].mUnk_16       = level.mUnk_16;
        mLevels[index].mSpCost       = level.mSpCost;
    }

    virtual const char *UnresolveName(const char *names) {
        const char *name = mName;
        mName -= (u32) names;
        return name;
    }

    virtual void ResolveName(const char *names) {
        mName += (u32) names;
    }
};
