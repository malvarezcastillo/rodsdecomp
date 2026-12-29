#pragma once

#include "Character/cCharacter.hpp"
#include "Graphics/cCell3D.hpp"

class cCell3DCharacter : public cCharacter {
public:
    /* 06C8 */ cCell3D mCells[6];
    /* 1340 */ u8 mUnk_1340[6];
    /* 1346 */ u8 mUnk_1346;
    /* 1347 */ u8 mUnk_1347;
    /* 1348 */ u16 mUnk_1348;
    /* 134C */

    cCell3DCharacter(u8 slot, CharacterAppearance appearance);
    virtual ~cCell3DCharacter();
    virtual cVecFx32 &GetPosition();
    virtual const cVecFx32 &GetPosition() const;
    virtual void Translate(const cVecFx32 &delta);
    virtual inline void vfunc_14(const cVecFx32 &position);
    virtual void SetPosition(const cVecFx32 &position);
    virtual void SetScale(const cVecFx32 &scale);
    virtual cVecFx32 &GetScale();
    virtual cVecFx32 &vfunc_24();
    virtual void vfunc_28(const cVecFx32 &value);
    virtual void vfunc_30();
    virtual void vfunc_44(s32 arg);
    virtual void vfunc_48();
    virtual void LoadParts(u16 id, s32 arg);
    virtual void UnloadParts(s32 arg);
    virtual void UploadTextures(s32 beginLoad);
    virtual bool vfunc_5C(s32 arg);
    virtual void vfunc_60(s32 motion);
    virtual void vfunc_64();
    virtual void SetDirection(u16 angle);
    virtual const ShadowSize *vfunc_84();
    virtual u8 vfunc_90();
    virtual bool vfunc_94();
    virtual bool vfunc_98();
    virtual void Tick(fx32 elapsed);
    virtual void TickPack(fx32 elapsed);
    virtual void Restart();
    virtual bool vfunc_A8(fx32 elapsed);
    virtual void SetColor(GXRgb color);
    virtual GXRgb GetColor();
    virtual void SetAlpha(u8 alpha);
    virtual u8 GetAlpha();
    virtual void SetSpeed(fx32 speed);

    u16 GetSequence(u32 kind, u32 id, u32 part, u32 direction, bool pack);
    s32 GetBank(u32 kind, bool pack);
    u32 MotionMask(u32 kind, u32 id, u32 job, u32 part, s32 mode, u32 requested, u32 *texture);
    u32 func_0204f0cc();
    u32 func_0204f0d0();
    u32 func_0204f0d8();
    u32 func_0204f0e0();
    void UpdateCellOffsets();
    bool UsesEightDirections();
    void SetCellOffset(const cVecFx32 &offset);
    void func_0204e874(const cVecFx32 &value);
    cVecFx32 &GetCellOffset(s32 index);
    u8 func_0204f8c0(s32 id, s32 arg2, s32 arg3, s32 arg4, u8 sound, u8 menu);
    void func_0204e874(const cVecFx32 &value);
    u8 func_0204f8c0(s32 id, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6);
    void func_0204fab8();
    void func_0204fce4();
};

class cAction : public cCell3DCharacter {
public:
    /* 134A */ u8 mUnk_134A[2];
    /* 134C */ s32 mUnk_134C;
    /* 1350 */ s32 mUnk_1350;
    /* 1354 */ u8 mUnk_1354[8];
    /* 135C */ s32 mUnk_135C;
    /* 1360 */ u8 mUnk_1360[4];
    /* 1364 */ s8 mTargetId;
    /* 1368 */ cVecFx32 mUnk_1368;
    /* 1378 */ u8 mUnk_1378;
    /* 1379 */ u8 mUnk_1379;
    /* 137A */ u8 mUnk_137A;
    /* 137B */ u8 mUnk_137B;
    /* 137C */ u8 mUnk_137C[8];
    /* 1384 */ fx32 mThreat[3];
    /* 1390 */ u16 mUnk_1390;
    /* 1392 */ u16 mUnk_1392;
    /* 1394 */ u8 mUnk_1394[4];
    /* 1398 */ fx32 mTargetDistance;
    /* 139C */ s32 mUnk_139C;
    /* 13A0 */ u16 mUnk_13A0;
    /* 13A2 */ u8 mUnk_13A2[10];
    /* 13AC */ s32 mUnk_13AC;
    /* 13B0 */ s32 mUnk_13B0;
    /* 13B4 */ s32 mUnk_13B4;
    /* 13B8 */ u8 mUnk_13B8[4];
    /* 13BC */ s32 mUnk_13BC;
    /* 13C0 */ s32 mUnk_13C0;
    /* 13C4 */ u8 mUnk_13C4[4];
    /* 13C8 */ u8 mUnk_13C8;
    /* 13CA */ u16 mUnk_13CA;
    /* 13CC */ u16 mUnk_13CC;
    /* 13CE */ u16 mUnk_13CE;
    /* 13D0 */ u16 mSkillDelay;
    /* 13D2 */ s16 mUnk_13D2;
    /* 13D4 */ s32 mUnk_13D4;
    /* 13D8 */ u8 mUnk_13D8;
    /* 13D9 */ u8 mUnk_13D9[15];
    /* 13E8 */ u8 mUnk_13E8;
    /* 13E9 */ s8 mUnk_13E9;
    /* 13EC */ s32 mUnk_13EC;
    /* 13F0 */ u8 mUnk_13F0;
    /* 13F1 */ u8 mUnk_13F1;
    /* 13F2 */ u8 mUnk_13F2[2];
    /* 13F4 */ u8 mUnk_13F4;
    /* 13F5 */ s8 mUnk_13F5;
    /* 13F8 */ s32 mUnk_13F8;
    /* 13FC */ u8 mUnk_13FC;
    /* 13FD */ u8 mUnk_13FD;
    /* 13FE */ u8 mUnk_13FE;
    /* 13FF */ u8 mUnk_13FF;
    /* 1400 */ s32 mUnk_1400;
    /* 1404 */ u8 mUnk_1404;
    /* 1405 */ u8 mUnk_1405[3];
    /* 1408 */ s32 mUnk_1408;
    /* 140C */ u8 mUnk_140C[0xC];
    /* 140C */ u8 mUnk_140C[0xc];
    /* 1418 */ cVecFx32 mUnk_1418;
    /* 1428 */ u8 mUnk_1428[0x10];
    /* 1438 */ s32 mUnk_1438;
    /* 143C */ u8 mUnk_143C;
    /* 143E */ u16 mUnk_143E;
    /* 1440 */ u8 mUnk_1440;
    /* 1442 */ u16 mUnk_1442;
    /* 1444 */ u8 mUnk_1444;
    /* 1448 */ s32 mUnk_1448;
    /* 144C */ s32 mUnk_144C;
    /* 1450 */ s32 mUnk_1450;
    /* 1454 */ u16 mUnk_1454;
    /* 1458 */ s32 mUnk_1458;
    /* 145C */

    cAction(u8 slot, CharacterAppearance appearance);
    virtual ~cAction();
    virtual bool vfunc_88(fx32 elapsed);
    virtual void vfunc_88();
    virtual void vfunc_8C(fx32 elapsed);
    virtual bool vfunc_A8(fx32 elapsed);
    virtual void vfunc_CC(fx32 elapsed);
    virtual s32 vfunc_D8();
    virtual s32 vfunc_DC() = 0;
    virtual s32 vfunc_E0() = 0;
    virtual s32 vfunc_E4() = 0;
    virtual s32 vfunc_E8() = 0;
    virtual bool vfunc_EC(fx32 elapsed);

    void AdvanceMotion() {
        if (++mUnk_1346 == mUnk_1347) {
            vfunc_74();
            s16 count = mUnk_13D2 - 1;
            if (count >= 0) {
                mUnk_13D2 = count;
            }
        } else {
            vfunc_64();
        }
    }

    void func_020a8db4(u8 slot);
    void func_020a9080();
    void func_020a9110();
    void func_020a918c(s32 arg1, s32 arg2, s32 arg3);
    void AddThreat(u8 slot, fx32 amount);
    void SetThreat(u8 slot, fx32 amount);
    s32 GetThreatTarget();
    void func_020ad184();
    void func_020aa87c(u8 arg);
    void func_020aaa00(cVecFx32 pos, s32 speed);
    void func_020aaaa0(s32 target, fx32 speed, bool arg);
    void func_020aaaac(s32 target, fx32 speed, fx32 arg, bool flag);
    void func_020aac08(u8 type, s8 target, s32 arg, u8 flag, fx32 value);
    void func_020aac64(u8 type, u16 arg, fx32 value);
    void SetThink(u8 value);
    void Move(cVecFx32 pos, fx32 speed, bool arg3, bool arg4, bool arg5);
    void func_020ae228(u8 arg);
};
