#pragma once

#include "Character/CharacterStats.hpp"
#include "Character/cCharacterManager.hpp"
#include "Graphics/cBase3DObject.hpp"

class cCharacter : public cBase3DObject {
public:
    /* 004 */ CharacterStats mStats;
    /* 164 */ cChrAbility mAbilities;
    /* 180 */ CharacterAppearance mAppearance;
    /* 1A8 */ u8 mUnk_1A8[8];
    /* 1B0 */ u8 mId;
    /* 1B1 */ u8 mUnk_1B1[0x14F];
    /* 300 */ fx32 mUnk_300;
    /* 304 */ u8 mUnk_304[0xC];
    /* 310 */ s32 mUnk_310;
    /* 164 */ u8 mUnk_164[0x1B0];
    /* 164 */ u8 mUnk_164[0x1C];
    /* 180 */ CharacterAppearance mAppearance;
    /* 1A8 */ s32 mUnk_1A8;
    /* 1AC */ u8 mUnk_1AC[0x168];
    /* 314 */ u8 mEffectId;
    /* 315 */ u8 mUnk_315[0x8F];
    /* 3A4 */ s32 mUnk_3A4;
    /* 3A8 */ s32 mUnk_3A8;
    /* 3AC */ u8 mUnk_3AC[0xC];
    /* 3B8 */ fx32 mUnk_3B8;
    /* 3BC */ cVecFx32 mScale;
    /* 3CC */ u8 mUnk_3CC[0x40];
    /* 40C */ u32 mFlags;
    /* 410 */ u8 mUnk_410[0x40];
    /* 450 */ fx32 mUnk_450;
    /* 454 */ u8 mUnk_454[0x30];
    /* 484 */ char mName[64];
    /* 4C4 */ u8 mUnk_4C4[0x24];
    /* 4E8 */ u8 mUnk_4E8[10][0x30];
    /* 6C8 */

    virtual s32 vfunc_34();
    virtual s32 vfunc_38();
    virtual s32 vfunc_3C();
    virtual s32 vfunc_40();
    virtual void vfunc_44();
    virtual void vfunc_48();
    virtual void vfunc_4C();
    virtual void vfunc_50();
    virtual void vfunc_54();
    virtual void vfunc_58(s32 value);
    virtual bool vfunc_5C(s32 arg);
    virtual void vfunc_60();
    virtual void vfunc_64();
    virtual u8 vfunc_68();
    virtual u8 vfunc_6C();
    virtual u8 vfunc_70();
    virtual void vfunc_74();

    CharacterAppearance GetAppearance() {
        return mAppearance;
    }
    void SetAppearance(CharacterAppearance appearance) {
        mAppearance = appearance;
    }

    u8 GetId() {
        return mId;
    }
    bool IsType4() {
        return mAppearance.mUnk_24 == 4;
    }
    void SetFlag(u32 flag) {
        mFlags |= flag;
    }
    void ClearFlag(u32 flag) {
        mFlags &= ~flag;
    }
    bool func_0204be30(s32 arg, fx32 rate);
    /* 3AC */ u8 mUnk_3AC[0xD8];
    /* 484 */ char mName[32];
    /* 4A4 ... */
};
