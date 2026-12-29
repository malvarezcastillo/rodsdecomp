#pragma once

#include "Skill/SkillHit.hpp"
#include "Skill/SkillTrap.hpp"
#include "Skill/cSkillObject.hpp"

struct AttackData;

class SkillManager {
public:
    /* 0000 */ cSkillObject mSkills[32];
    /* 5000 */ SkillHit mHits[16];
    /* 50C0 */ SkillTrap mTraps[3];
    /* 512C */ bool mDrawing;
    /* 512D */ bool mShowGauge;
    /* 512E */ u16 mGaugeMax;
    /* 5130 */ u16 mGaugeValue;
    /* 5132 */ s16 mGaugeUnit;
    /* 5134 */ u8 mPointCount;
    /* 5138 */ cVecFx32 mPoints[100];
    /* 5778 */ u8 mSkillIndices[3];
    /* 577B */ u8 mAttackIds[3];
    /* 577E */ u8 mUnk_577E;
    /* 5780 */ u16 mUnk_5780;
    /* 5782 */ u16 mTimer;
    /* 5784 */ fx32 mShakeStrength;
    /* 5788 */ fx32 mShakeTime;
    /* 578C */ fx32 mShakeDelay;
    /* 5790 */ bool mShaking;
    /* 5794 */

    SkillManager();
    static SkillManager *GetInstance();
    void Init();
    void func_02099480();
    void Update();
    void Draw();
    void UpdateHits();
    void func_02099880(s32 index, s32 target, s32 attack, bool flag);
    void func_020998a0(s32 index, s32 arg);
    void func_020998b4();
    s32 StartSkill(s16 skillId, u8 level, s16 caster);
    s32 StartSkill(s16 skillId, u8 level, s16 caster, s16 target, const cVecFx32 &position);
    s32 StartSkill(s16 skillId, u8 level, s16 caster, s16 target, const cVecFx32 *positions, u32 count, u16 arg, fx32 radius,
                   u8 tier);
    bool StartHit(u8 source, u8 target, cSkillObject *skill, s16 interval, u8 count);
    bool StartTrap(cSkillObject *skill, const cVecFx32 &position, s16 skillId, u16 lifetime, u8 side);
    void UpdateTraps();
    void CheckTraps();
    SkillTrap *FindTrap(s32 x, s32 y);
    SkillTrap *FindTrap(const cVecFx32 &position);
    void TriggerTraps(const cVecFx32 &position, fx32 radius, fx32 height, u8 side);
    void StartDrawing();
    void StopDrawing();
    void ClearPoints();
    void AddPoint(s32 x, s32 y);
    bool GetCircle(cVecFx32 *center, fx32 *radius);
    cVecFx32 &GetPoint(u8 index) {
        return mPoints[index];
    }
    void ShowGauge(u16 value, s16 slot);
    void HideGauge();
    void SetGaugeValue(u16 value);
    const AttackData *GetAttackData(u8 index, u8 caster);
    void StopDuplicates(u8 index, s16 skillId, s16 caster);
    void SetAttack(s32 slot, u8 skill, u8 attack);
    void StopAttack(s32 slot);
    void func_0209a0ac(u8 id, u16 value, u16 time);
    u16 func_0209a0c4(u8 id);
    void ShakeCamera(fx32 duration, fx32 strength, fx32 delay);
    bool CanUse(s32 skillId, u8 level, u8 caster, bool remote, u8 tier);
    u16 func_0209a42c(s32 skillId, u8 level, u8 tier);
    void func_0209a4b8(s32 caster);
};
