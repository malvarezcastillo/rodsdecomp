#include "Skill/SkillManager.hpp"
#include "008_MainEffect/cMainEffect.hpp"
#include "Character/cCharacter.hpp"
#include "Effect/EffectManager.hpp"
#include "Item/Inventory.hpp"
#include "Map/FieldController.hpp"
#include "Menu/MenuManager.hpp"
#include "Network/Network.hpp"
#include "Skill/AttackManager.hpp"
#include "Skill/cSkillDatabase.hpp"
#include "System/GameData.hpp"
#include "System/Memory.hpp"

#include <nnsys/g3d.h>

#pragma thumb on

static SkillManager *sInstance;

// Group the unreferenced word before the spear attack with the record to keep it linked.
// The code only refers to the attack at +4.
static const struct {
    /* 00 */ u32 mUnk_00;
    /* 04 */ AttackData mAttack;
    /* 5C */
} sSpearAttack = {
    5, {0, 0, 448, -0x5555555, 0x5555555, 256, {0, 384, 0}, {0, 0, 320}, 384, 0, 0, 40, 0, 0, 10, 0, 0x2, 0, 32, -64}};

// Each pair holds the two sides of one attack. Declaration order preserves the original table layout.
static const AttackData sAttack02[2] = {
    {0, 0, 240, 0, 0, 800, {0, 0, 0}, {0, 0, 0}, 0, 0, 0, 0, 0, 0, 30, 0, 0x12, 0, 0, 0},
    {0, 0, 240, 0, 0, 800, {0, 0, 0}, {0, 0, 0}, 0, 0, 0, 0, 0, 0, 30, 0, 0x11, 0, 0, 0},
};
static const AttackData sAttack11[2] = {
    {0, 0, 1280, 0, 0, 640, {0, 0, 0}, {0, 0, 0}, 0, 0, 0, 0, 0, 0, 50, 0, 0x8002, 0, 0, 0},
    {0, 0, 1280, 0, 0, 640, {0, 0, 0}, {0, 0, 0}, 0, 0, 0, 0, 0, 0, 50, 0, 0x8001, 0, 0, 0},
};
static const AttackData sAttack04[2] = {
    {0, 0, 2720, 0, 0, 640, {0, 0, 0}, {0, 0, 0}, 0, 0, 0, 35, 0, 0, 35, 0, 0x2, 0, 32, -64},
    {0, 0, 2720, 0, 0, 640, {0, 0, 0}, {0, 0, 0}, 0, 0, 0, 35, 0, 0, 35, 0, 0x1, 0, 32, -64},
};
static const AttackData sAttack05[2] = {
    {0, 0, 448, -0x5555555, 0x5555555, 256, {0, 0, 0}, {0, 0, 320}, 0, 0, 0, 0, 0, 0, 16, 0, 0x6, 0, 32, -64},
    {0, 0, 448, -0x5555555, 0x5555555, 256, {0, 0, 0}, {0, 0, 320}, 0, 0, 0, 0, 0, 0, 16, 0, 0x5, 0, 32, -64},
};
static const AttackData sAttack06[2] = {
    {0, 0, 480, 0, 0, 256, {0, 128, 0}, {0, 0, 240}, 0, 0, 0, 0, 0, 0, 60, 0, 0x2, 0, 0, 0},
    {0, 0, 480, 0, 0, 256, {0, 128, 0}, {0, 0, 240}, 0, 0, 0, 0, 0, 0, 60, 0, 0x1, 0, 0, 0},
};
static const AttackData sAttack07[2] = {
    {0, 0, 2400, 0, 0, 640, {0, 0, 0}, {0, 0, 0}, 0, 0, 0, 30, 0, 0, 50, 0, 0x8002, 0, 0, 0},
    {0, 0, 2400, 0, 0, 640, {0, 0, 0}, {0, 0, 0}, 0, 0x5555555, 0, 30, 0, 0, 50, 0, 0x8001, 0, 0, 0},
};
static const AttackData sAttack08[2] = {
    {0, 0, 288, 0, 0, 720, {0, 0, 0}, {0, 0, 0}, 240, 0, 80, 0, 0, 5, 8, 0, 0x12, 0, 0, 0},
    {0, 0, 288, 0, 0, 720, {0, 0, 0}, {0, 0, 0}, 240, 0, 80, 0, 0, 5, 8, 0, 0x11, 0, 0, 0},
};
static const AttackData sAttack18[2] = {
    {0, 0, 1280, 0, 0, 640, {0, 0, 0}, {0, 0, 0}, 0, 0, 0, 0, 0, 0, 60, 0, 0x8003, 0, 0, 0},
    {0, 0, 1280, 0, 0, 640, {0, 0, 0}, {0, 0, 0}, 0, 0, 0, 0, 0, 0, 60, 0, 0x8003, 0, 0, 0},
};
static const AttackData sAttack10[2] = {
    {0, 0, 480, 0, 0, 256, {0, 0, 0}, {0, 0, 288}, 0, 0, 0, 0, 0, 0, 18, 0, 0x6, 0, 0, 0},
    {0, 0, 480, 0, 0, 256, {0, 0, 0}, {0, 0, 288}, 0, 0, 0, 0, 0, 0, 18, 0, 0x5, 0, 0, 0},
};
static const AttackData sAttack09[2] = {
    {0, 0, 3200, 0, 0, 640, {0, 0, 0}, {0, 0, 0}, 640, 0, 0, 20, 0, 0, 120, 0, 0x2, 0, 0, 0},
    {0, 0, 3200, 0, 0, 640, {0, 0, 0}, {0, 0, 0}, 640, 0, 0, 20, 0, 0, 120, 0, 0x1, 0, 0, 0},
};
static const AttackData sAttack12[2] = {
    {0, 0, 1280, 0, 0, 640, {0, 0, 0}, {0, 0, 0}, 0, 0, 0, 0, 0, 0, 10, 0, 0x8001, 0, 0, 0},
    {0, 0, 1280, 0, 0, 640, {0, 0, 0}, {0, 0, 0}, 0, 0, 0, 0, 0, 0, 10, 0, 0x8002, 0, 0, 0},
};
static const AttackData sAttack13[2] = {
    {0, 0, 1600, 0, 0, 640, {0, 0, 0}, {0, 0, 0}, 0, 0, 0, 0, 0, 0, 10, 0, 0x2, 0, 32, -64},
    {0, 0, 1600, 0, 0, 640, {0, 0, 0}, {0, 0, 0}, 0, 0, 0, 0, 0, 0, 10, 0, 0x1, 0, 32, -64},
};
static const AttackData sAttack14[2] = {
    {0, 0, 800, 0, 0, 640, {0, 0, 0}, {0, 0, 0}, 0, 0, 0, 0, 0, 0, 8, 0, 0x2, 0, 0, 0},
    {0, 0, 800, 0, 0, 640, {0, 0, 0}, {0, 0, 0}, 0, 0, 0, 0, 0, 0, 8, 0, 0x1, 0, 0, 0},
};
static const AttackData sAttack03[2] = {
    {0, 0, 480, 0, 0, 640, {0, 0, 0}, {0, -144, 0}, 400, 0, 0, 0, 0, 0, 120, 0, 0x10002, 0, 0, 0},
    {0, 0, 480, 0, 0, 640, {0, 0, 0}, {0, -144, 0}, 400, 0, 0, 0, 0, 0, 120, 0, 0x10001, 0, 0, 0},
};
static const AttackData sAttack16[2] = {
    {0, 0, 4096, 0, 0, 640, {0, 0, 0}, {0, 0, 0}, 0, 0, 0, 0, 0, 0, 30, 0, 0x8002, 0, 0, 0},
    {0, 0, 4096, 0, 0, 640, {0, 0, 0}, {0, 0, 0}, 0, 0, 0, 0, 0, 0, 30, 0, 0x8001, 0, 0, 0},
};
static const AttackData sAttack22[2] = {
    {0, 0, 480, 0, 0, 256, {0, 0, 0}, {0, 0, 256}, 0, 0, 0, 0, 0, 0, 30, 0, 0x2, 0, 0, 0},
    {0, 0, 480, 0, 0, 256, {0, 0, 0}, {0, 0, 256}, 0, 0, 0, 0, 0, 0, 30, 0, 0x1, 0, 0, 0},
};
static const AttackData sAttack01[2] = {
    {0, 0, 480, 0, 0, 128, {0, 0, 0}, {0, -288, 0}, 0, 0, 0, 0, 0, 0, 90, 0, 0x106, 0, 0, 0},
    {0, 0, 480, 0, 0, 128, {0, 0, 0}, {0, -288, 0}, 0, 0, 0, 0, 0, 0, 90, 0, 0x105, 0, 0, 0},
};
static const AttackData sAttack21[2] = {
    {0, 0, 4096, 0, 0, 640, {0, 0, 0}, {0, 0, 0}, 0, 0, 0, 0, 0, 0, 60, 0, 0x86, 0, 0, 0},
    {0, 0, 4096, 0, 0, 640, {0, 0, 0}, {0, 0, 0}, 0, 0, 0, 0, 0, 0, 60, 0, 0x85, 0, 0, 0},
};
static const AttackData sAttack20[2] = {
    {0, 0, 2560, 0, 0, 640, {0, 0, 0}, {0, 0, 0}, 0, 0, 0, 80, 0, 0, 80, 0, 0x2, 0, 32, -64},
    {0, 0, 2560, 0, 0, 256, {0, 0, 0}, {0, 0, 0}, 0, 0, 0, 80, 0, 0, 80, 0, 0x1, 0, 32, -64},
};
static const AttackData sAttack17[2] = {
    {0, 0, 4096, 0, 0, 640, {0, 0, 0}, {0, 0, 0}, 0, 0, 0, 0, 0, 0, 60, 0, 0x82, 0, 0, 0},
    {0, 0, 4096, 0, 0, 640, {0, 0, 0}, {0, 0, 0}, 0, 0, 0, 0, 0, 0, 60, 0, 0x81, 0, 0, 0},
};
static const AttackData sAttack00[2] = {
    {0, 0, 1280, -0xe38e39, 0xe38e39, 448, {-128, 192, 128}, {0, 0, 0}, 0, 0x5555555, 0, 0, 0, 0, 8, 0, 0x42, 0, 0, 0},
    {0, 0, 1280, -0xe38e39, 0xe38e39, 192, {-128, 192, 128}, {0, 0, 0}, 0, 0x5555555, 0, 0, 0, 0, 8, 0, 0x41, 0, 0, 0},
};
static const AttackData sAttack15[2] = {
    {0, 0, 800, 0, 0, 640, {0, 0, 0}, {0, 0, 0}, 0, 0, 0, 0, 0, 0, 8, 0, 0x8002, 0, 0, 0},
    {0, 0, 800, 0, 0, 640, {0, 0, 0}, {0, 0, 0}, 0, 0, 0, 0, 0, 0, 8, 0, 0x8001, 0, 0, 0},
};
static const AttackData sAttack19[2] = {
    {0, 0, 480, 0, 0, 256, {0, 0, 0}, {0, 0, 288}, 0, 0, 0, 0, 0, 0, 18, 0, 0x82, 0, 32, -64},
    {0, 0, 480, 0, 0, 256, {0, 0, 0}, {0, 0, 288}, 0, 0, 0, 0, 0, 0, 18, 0, 0x81, 0, 32, -64},
};

static const AttackData *const sAttackData[] = {
    sAttack00, sAttack01, sAttack02, sAttack03, sAttack04, sAttack05, sAttack06, sAttack07,
    sAttack08, sAttack09, sAttack10, sAttack11, sAttack12, sAttack13, sAttack14, sAttack15,
    sAttack16, sAttack17, sAttack18, sAttack19, sAttack20, sAttack21, sAttack22,
};

SkillHit::~SkillHit() {}

SkillTrap::~SkillTrap() {}

SkillManager::SkillManager() {
    Init();
}

SkillManager *SkillManager::GetInstance() {
    if (!sInstance) {
        sInstance = new(0, NULL, 0) SkillManager();
    }
    return sInstance;
}

void SkillManager::Init() {
    for (s32 i = 0; i < 32; ++i) {
        mSkills[i].mIndex = i;
    }
    for (u8 i = 0; i < 100; ++i) {
        mPoints[i].Set(0, 0, 0);
    }
    mPointCount = 0;
    mDrawing    = false;
    mShowGauge  = false;
    mGaugeMax   = 0;
    mGaugeValue = 0;
    mGaugeUnit  = 0;
    for (u8 i = 0; i < 3; ++i) {
        mSkillIndices[i] = 0xFF;
        mAttackIds[i]    = 0xFF;
    }
    mBonusElement     = 11;
    mElementBonus     = 0;
    mElementBonusTime = 0;
    mShakeStrength    = 0;
    // The original clears the time twice and leaves the delay alone.
    mShakeTime = 0;
    mShakeTime = 0;
    mShaking   = false;
}

void SkillManager::UpdateTargeting() {
    for (s32 i = 0; i < 32; ++i) {
        mSkills[i].UpdateTargeting();
    }
}

void SkillManager::Update() {
    for (s32 i = 0; i < 32; ++i) {
        mSkills[i].Update();
    }
    UpdateTraps();
    if (mElementBonusTime) {
        --mElementBonusTime;
        if (mElementBonusTime == 0) {
            mBonusElement = 11;
            mElementBonus = 0;
        }
    }
    if (mShaking) {
        if (mShakeDelay > 0) {
            mShakeDelay -= FX32_ONE;
            return;
        }
        cVecFx32 shake;
        mShakeTime -= FX32_ONE;
        if (mShakeTime <= 0) {
            mShakeTime = 0;
            shake.Set(0, 0, 0);
            mShaking = false;
        } else {
            mShakeTime -= FX32_ONE;
            if (mShakeTime <= 0) {
                mShakeTime = 0;
            }
            fx32 x      = FX_SinIdx((u16) FX_MulInline(mShakeTime, 0x5555));
            fx32 y      = FX_CosIdx((u16) FX_MulInline(mShakeTime, 0x3333));
            fx32 factor = mShakeTime > FX32_CONST(0.2) ? FX32_ONE : FX_MulInline(mShakeTime, FX32_CONST(0.2));
            shake.x     = FX_MulInline(x, FX32_CONST(0.2));
            shake.y     = FX_MulInline(y, FX32_CONST(0.2));
            shake.x     = FX_MulInline(shake.x, mShakeStrength);
            shake.y     = FX_MulInline(shake.y, mShakeStrength);
            shake.x     = FX_MulInline(shake.x, factor);
            shake.y     = FX_MulInline(shake.y, factor);
            shake.z     = shake.x;
            shake.x     = FX_MulInline(shake.x, FX32_CONST(0.25));
            shake.z     = FX_MulInline(shake.z, FX32_CONST(0.1));
        }
        gGameData->mCamera.mShake.Set(shake);
    }
}

void SkillManager::Draw() {
    if (mDrawing) {
        s16 value = 0;
        MenuManager::GetInstance()->GetMainMenu()->DrawStroke(13, 1, &value, 100);
    }
    if (mShowGauge) {
        s32 progress          = mGaugeValue * 100 / mGaugeMax;
        fx32 percent          = FX32_CONST(progress);
        cCharacter *character = gCharacterManager->GetCharacter(mGaugeUnit);
        if (character) {
            s32 x = 0, y = 0;
            cVecFx32 position = character->GetPosition();
            NNS_G3dWorldPosToScrPos(&position, &x, &y);
            x -= 16;
            y += 8;
            static_cast<cMainEffect *>(MenuManager::GetInstance()->GetMainMenu())
                ->DrawGauge(percent, FX32_CONST(x), FX32_CONST(y), FX32_CONST(32), FX32_CONST(3), 31, 16, 8, 31);
        } else {
            HideGauge();
        }
    }
}

void SkillManager::UpdateHits() {
    for (s32 i = 0; i < 16; ++i) {
        mHits[i].Update();
    }
}

void SkillManager::ApplyImpact(s32 index, s16 target, s16 attack, bool flag) {
    mSkills[index].ApplyImpact(target, attack, flag);
}

bool SkillManager::CanHit(s32 index, s32 target) {
    return mSkills[index].CanHit(target);
}

void SkillManager::StopAll() {
    for (u8 i = 0; i < 3; ++i) {
        if (mAttackIds[i] != 0xFF) {
            AttackManager *manager = AttackManager::GetInstance();
            cAttack *attack        = manager->GetAttack(mAttackIds[i]);
            if (attack) {
                attack->mRemove = 1;
            }
        }
        mSkillIndices[i] = 0xFF;
        mAttackIds[i]    = 0xFF;
    }
    for (u8 i = 0; i < 32; ++i) {
        mSkills[i].Stop();
    }
    for (u8 i = 0; i < 16; ++i) {
        mHits[i].Stop();
    }
    for (u8 i = 0; i < 3; ++i) {
        mTraps[i].Stop();
    }
    mShaking   = false;
    mShakeTime = 0;
}

s32 SkillManager::StartSkill(s16 skillId, u8 level, s16 caster) {
    for (s32 i = 0; i < 32; i++) {
        if (mSkills[i].mState == 0) {
            mSkills[i].Start(skillId, level, caster);
            return i;
        }
    }
    return -1;
}

s32 SkillManager::StartSkill(s16 skillId, u8 level, s16 caster, s16 target, const cVecFx32 &position) {
    for (s32 i = 0; i < 32; i++) {
        if (mSkills[i].mState == 0) {
            mSkills[i].Start(skillId, level, caster, target, position);
            return i;
        }
    }
    return -1;
}

s32 SkillManager::StartSkill(s16 skillId, u8 level, s16 caster, s16 target, const cVecFx32 *positions, u32 count, u16 arg,
                             fx32 radius, u8 tier) {
    for (s32 i = 0; i < 32; i++) {
        if (mSkills[i].mState == 0) {
            mSkills[i].Start(skillId, level, caster, target, positions, count, arg, radius, tier);
            return i;
        }
    }
    return -1;
}

bool SkillManager::StartHit(u8 source, u8 target, cSkillObject *skill, s16 interval, u8 count) {
    for (s32 i = 0; i < 16; ++i) {
        if (!mHits[i].IsActive()) {
            mHits[i].Start(source, target, skill, interval, count);
            return true;
        }
    }
    return false;
}

bool SkillManager::StartTrap(cSkillObject *skill, const cVecFx32 &position, s16 skillId, u16 lifetime, u8 side) {
    s16 caster = skill->mCaster;
    for (s32 i = 0; i < 3; ++i) {
        if (mTraps[i].mSkill && mTraps[i].mCaster == caster) {
            mTraps[i].Stop();
        }
    }
    for (s32 i = 0; i < 3; ++i) {
        if (!mTraps[i].mSkill) {
            mTraps[i].Start(skill, position, skillId, lifetime, side);
            return true;
        }
    }
    return false;
}

void SkillManager::UpdateTraps() {
    for (s32 i = 0; i < 3; ++i) {
        if (mTraps[i].mSkill) {
            mTraps[i].Update();
        }
    }
}

void SkillManager::CheckTraps() {
    for (s32 i = 0; i < 3; ++i) {
        if (mTraps[i].mSkill) {
            for (s32 j = 0; j < 32; ++j) {
                cCharacter *character = gCharacterManager->GetCharacter(j);
                if (!character) {
                    continue;
                }
                Cylinder area;
                area    = character->GetCylinder();
                u8 side = character->GetAppearance().mKind == CharacterAppearance::KIND_PLAYER ? 0 : 1;
                if (mTraps[i].Intersects(area, side)) {
                    mTraps[i].Trigger();
                    break;
                }
            }
        }
    }
}

SkillTrap *SkillManager::FindTrap(s32 x, s32 y) {
    for (s32 i = 0; i < 3; ++i) {
        if (!mTraps[i].mSkill) {
            continue;
        }
        if (mTraps[i].ContainsPoint(x, y)) {
            return &mTraps[i];
        }
    }
    return NULL;
}

SkillTrap *SkillManager::FindTrap(const cVecFx32 &position) {
    for (s32 i = 0; i < 3; ++i) {
        if (!mTraps[i].mSkill) {
            continue;
        }
        if (mTraps[i].GetPosition() == position) {
            return &mTraps[i];
        }
    }
    return NULL;
}

cVecFx32 SkillTrap::GetPosition() {
    return cVecFx32(mArea.mPosition);
}

void SkillManager::TriggerTraps(const cVecFx32 &position, fx32 radius, fx32 height, u8 side) {
    Cylinder area;
    area.mPosition = position;
    area.mRadius   = radius;
    area.mHeight   = height;
    for (s32 i = 0; i < 3; ++i) {
        if (mTraps[i].mSkill && mTraps[i].Intersects(area, side)) {
            mTraps[i].mFuse = 8;
        }
    }
}

void SkillManager::StartDrawing() {
    static_cast<cMainEffect *>(MenuManager::GetInstance()->GetMainMenu())->ShowStrokes();
    mDrawing = true;
    ClearPoints();
}

void SkillManager::StopDrawing() {
    if (mDrawing) {
        static_cast<cMainEffect *>(MenuManager::GetInstance()->GetMainMenu())->HideStrokes();
        mDrawing = false;
    }
}

void SkillManager::ClearPoints() {
    for (u8 i = 0; i < 100; ++i) {
        mPoints[i].Set(0, 0, 0);
    }
    mPointCount = 0;
}

void SkillManager::AddPoint(s32 x, s32 y) {
    cVecFx32 position;
    gFieldController->ScreenToWorld(x, y, &position, 0);
    mPoints[mPointCount] = position;
    if (mPointCount < 99) {
        mPointCount++;
    }
}

bool SkillManager::GetCircle(cVecFx32 *center, fx32 *radius) {
    mPointCount--;
    if (mPointCount < 5) {
        return false;
    }
    cVecFx32 mid(0, 0, 0);
    cVecFx32 other(0, 0, 0);
    cVecFx32 first;
    first         = mPoints[0];
    other         = mPoints[1];
    fx32 diameter = VEC_Distance(&first, &other);
    u8 farthest   = 1;
    for (s32 i = 2; i < mPointCount - 1; ++i) {
        other         = mPoints[i];
        fx32 distance = VEC_Distance(&first, &other);
        if (distance > diameter) {
            diameter = distance;
            farthest = i;
        }
    }
    mid   = mPoints[0];
    other = mPoints[farthest];
    if (center) {
        mid.Add(other);
        mid /= FX32_CONST(2);
        *center = mid;
    }
    if (radius) {
        *radius = diameter / 2;
    }
    return true;
}

void SkillManager::ShowGauge(u16 value, s16 slot) {
    mGaugeMax   = value;
    mGaugeUnit  = slot;
    mGaugeValue = 0;
    mShowGauge  = true;
}

void SkillManager::HideGauge() {
    mShowGauge = false;
}

void SkillManager::SetGaugeValue(u16 value) {
    mGaugeValue = value;
}

const AttackData *SkillManager::GetAttackData(u8 index, u8 caster) {
    cCharacter *character = gCharacterManager->GetCharacter(caster);
    u8 side               = character->GetAppearance().mKind == CharacterAppearance::KIND_PLAYER ? 0 : 1;
    if (side == 0 && index == 0) {
        ItemType type = ITEM_CONSUMPTION;
        s32 unit      = character->GetAppearance().mUnitId;
        Inventory::GetInstance()->GetEquippedItem(unit, SLOT_RIGHT_HAND, &type, NULL);
        if (type == ITEM_1H_SPEAR || type == ITEM_2H_SPEAR) {
            return &sSpearAttack.mAttack;
        }
    }
    return &sAttackData[index][side];
}

void SkillManager::StopDuplicates(u8 index, s16 skillId, s16 caster) {
    u8 i;
    for (i = 0; i < 32; ++i) {
        if (i == index) {
            continue;
        }
        cSkillObject *skill = &mSkills[i];
        if (caster == skill->mCaster && skillId == skill->mSkillId) {
            skill->Stop();
            EffectManager::GetInstance()->RemoveSkillEffects(caster, skillId);
            AttackManager::GetInstance()->RemoveSkillAttacks(caster, skillId);
        }
    }
}

void SkillManager::SetAttack(s32 slot, u8 skill, u8 attack) {
    mSkillIndices[slot] = skill;
    mAttackIds[slot]    = attack;
}

void SkillManager::StopAttack(s32 slot) {
    if (mSkillIndices[slot] != 0xFF) {
        if (mAttackIds[slot] != 0xFF) {
            AttackManager *manager = AttackManager::GetInstance();
            cAttack *attack        = manager->GetAttack(mAttackIds[slot]);
            if (attack) {
                attack->mRemove = 1;
            }
        }
        mSkills[mSkillIndices[slot]].Stop();
    }
}

void SkillManager::SetElementBonus(u8 element, u16 bonus, u16 time) {
    mBonusElement     = element;
    mElementBonus     = bonus;
    mElementBonusTime = time;
}

u16 SkillManager::GetElementBonus(u8 element) {
    if (mBonusElement == 11) {
        return 0;
    }
    if (element == mBonusElement) {
        return mElementBonus;
    }
    return 0;
}

void SkillManager::ShakeCamera(fx32 duration, fx32 strength, fx32 delay) {
    mShaking       = true;
    mShakeTime     = duration;
    mShakeStrength = strength;
    mShakeDelay    = delay;
}

bool SkillManager::CanUse(s32 skillId, u8 level, u8 caster, bool remote, u8 tier) {
    cSkillData *data      = cSkillDatabase::GetInstance()->GetSkill(skillId);
    cCharacter *character = gCharacterManager->GetCharacter(caster);
    if (!character) {
        return false;
    }
    if (tier == 5) {
        tier = character->mAbilities.GetSkillTier(skillId);
    }
    u16 cost               = GetSpCost(skillId, level, tier);
    cCondition *conditions = &character->mStats.mConditions;
    if (conditions->IsActive(cCondition::STEALTH)) {
        if (skillId == 93) {
            cost = 0;
        } else if (skillId != 101) {
            return false;
        }
    }
    u32 unit = character->GetAppearance().mUnitId;
    if ((s32) unit >= 0 && (s32) unit <= 18 && Inventory::GetInstance()->GetEquipmentBonus(unit, 120, false) > 0) {
        cost *= 2;
    }
    if (character->GetAppearance().mKind != CharacterAppearance::KIND_ENEMY && cost > character->mStats.mBase.mSp) {
        return false;
    }
    if (conditions->IsActive(cCondition::SILENCE)) {
        return false;
    }
    if (character->GetAppearance().mKind == CharacterAppearance::KIND_PLAYER && data->GetWeaponMask() != 0x1FFF) {
        u8 weapon     = 0;
        ItemType type = ITEM_CONSUMPTION;
        Inventory::GetInstance()->GetEquippedItem(unit, SLOT_RIGHT_HAND, &type, NULL);
        if (type >= ITEM_KNIFE && type <= ITEM_BOOK) {
            weapon = type - ITEM_CARD;
        }
        if (!(data->GetWeaponMask() & (1 << weapon))) {
            return false;
        }
        if (data->GetWeaponMask() == 0x400 && skillId != 58) {
            Inventory::GetInstance()->GetEquippedItem(unit, SLOT_LEFT_HAND, &type, NULL);
            if (type != ITEM_ARROW) {
                return false;
            }
        }
    }
    s32 value = gGameData->mDayKind;
    switch (skillId) {
        case 101:
            if (!conditions->IsActive(cCondition::STEALTH)) {
                return false;
            }
            if (!conditions->GetValue(cCondition::STEALTH)) {
                return false;
            }
            break;
        case 111:
            if (character->GetAppearance().mKind == CharacterAppearance::KIND_PLAYER && !remote) {
                u32 price    = data->GetLevel(level)->mValue;
                s32 discount = character->mAbilities.GetSkillLevel(124);
                if (discount != 0xFF) {
                    u16 rate = cSkillDatabase::GetInstance()->GetSkill(124)->GetLevel(discount - 1)->mValue;
                    price    = price * (100 - rate) / 100;
                }
                if (Inventory::GetInstance()->mZeny < price) {
                    return false;
                }
            }
            break;
        case 143:
            if (!remote && value != UnitSettings::CELESTIAL_SUN) {
                return false;
            }
            break;
        case 144:
            if (!remote && value != UnitSettings::CELESTIAL_MOON) {
                return false;
            }
            break;
        case 145:
            if (!remote && value != UnitSettings::CELESTIAL_STAR) {
                return false;
            }
            break;
        case 73:
            if (!gGameData->CanUseButterfly()) {
                return false;
            }
            break;
        case 29:
        case 74:
        case 87:
            if (caster >= 3) {
                return false;
            }
            break;
        case 92: {
            bool multi = Multiplayer::IsActive();
            if (multi) {
                return false;
            }
            s32 type = gGameData->mMapType;
            if (type >= GameData::MAP_TOWER_LOW && type <= GameData::MAP_TOWER_LOBBY) {
                return false;
            }
            break;
        }
    }
    return true;
}

u16 SkillManager::GetSpCost(s32 skillId, u8 level, u8 tier) {
    u16 cost = cSkillDatabase::GetInstance()->GetSkill(skillId)->GetLevel(level)->mSpCost;
    if (cost == 0) {
        return cost;
    }
    switch (tier) {
        case 0:
            cost = cost * 50 / 100;
            break;
        case 1:
            cost = cost * 70 / 100;
            break;
        case 2:
            cost = cost * 80 / 100;
            break;
        case 3:
            cost = cost * 90 / 100;
            break;
        case 4:
            break;
    }
    if (cost < 1) {
        cost = 1;
    }
    return cost;
}

void SkillManager::StopDuringMovement(s32 caster) {
    for (u8 i = 0; i < 32; ++i) {
        if (mSkills[i].mState == 3 && mSkills[i].mCaster == caster) {
            mSkills[i].Stop();
        }
    }
}
