#include "Character/cCharacter.hpp"
#include "Effect/EffectManager.hpp"
#include "Map/FieldController.hpp"
#include "Map/cMap.hpp"
#include "Menu/MenuManager.hpp"
#include "Menu/cFieldMenuMode.hpp"
#include "Script/CFlag.hpp"
#include "Skill/SkillManager.hpp"
#include "Skill/cSkillDatabase.hpp"
#include "Skill/cSkillObject.hpp"
#include "System/GameData.hpp"
#include "System/cTaskManager.hpp"

#include <nnsys/g3d.h>

#pragma thumb on

struct TargetColors {
    /* 00 */ u8 mRgb[5][3];
    /* 0F */
};

// Fake match: no code uses the four halfwords in front of the colors. As a constant of their own, the linker drops them.
static const struct {
    /* 00 */ u16 mUnk_00[4];
    /* 08 */ TargetColors mColors;
    /* 18 */ u16 mChargeFrames[47][3];
    /* 132 */
} sTargetData = {{2, 4, 1, 3},
                 {{{31, 31, 8}, {8, 31, 8}, {8, 8, 31}, {31, 8, 8}, {16, 16, 16}}},
                 {{36, 66, 96},    {48, 78, 108},   {60, 90, 120},   {72, 102, 132},  {84, 114, 144},  {96, 126, 156},
                  {108, 138, 168}, {120, 150, 180}, {132, 162, 192}, {144, 174, 204}, {156, 186, 216}, {168, 198, 228},
                  {36, 72, 108},   {48, 84, 120},   {60, 84, 108},   {72, 96, 120},   {84, 108, 132},  {96, 120, 144},
                  {108, 132, 156}, {120, 144, 168}, {132, 156, 180}, {144, 168, 192}, {156, 192, 228}, {168, 204, 240},
                  {36, 96, 156},   {48, 108, 168},  {60, 84, 108},   {72, 96, 120},   {84, 108, 132},  {96, 120, 144},
                  {108, 132, 156}, {120, 144, 168}, {132, 192, 252}, {144, 204, 264}, {156, 216, 276}, {168, 228, 288},
                  {42, 72, 102},   {54, 84, 114},   {66, 96, 126},   {78, 108, 138},  {90, 120, 150},  {102, 132, 162},
                  {114, 144, 174}, {126, 156, 186}, {138, 168, 198}, {150, 180, 210}, {162, 192, 222}}};

SkillTarget::SkillTarget() :
    mSkill(NULL),
    mSkillId(0),
    mLevel(0),
    mType(0),
    mTime(0),
    mChargeTime(0),
    mLength(0),
    mStarted(false),
    mAiming(0),
    mDragging(0) {}

void SkillTarget::Start(cSkillObject *skill, s16 id, u8 level) {
    cSkillData *data = cSkillDatabase::GetInstance()->GetSkill(id);
    mSkill           = skill;
    mSkillId         = id;
    mLevel           = level;
    mType            = data->GetTargetType();
    mTime            = 0;
    mChargeTime      = 0;
    mStarted         = false;
    mAiming          = 0;
    mLength          = 0;
    mPosition.Set(0, 0, 0);
    mStart.x  = 0;
    mStart.y  = 0;
    mDragging = 0;
}

void SkillTarget::Reset() {
    mSkill      = NULL;
    mSkillId    = 0;
    mLevel      = 0;
    mType       = 0;
    mTime       = 0;
    mChargeTime = 0;
    mAiming     = 0;
    mStarted    = false;
    mLength     = 0;
    mPosition.Set(0, 0, 0);
    mStart.x = 0;
    mStart.y = 0;
}

s32 SkillTarget::Update() {
    s32 result  = 7;
    u16 elapsed = cTaskManager::GetInstance()->mHalfFrameRate ? 2 : 1;
    switch (mType) {
        case cSkillData::EXECUTION_HEAL:
            mSkill->mTarget = mSkill->mCaster;
            result          = 1;
            break;
        case cSkillData::EXECUTION_REVIVE:
        case cSkillData::EXECUTION_TARGET:
            result = TraceLine(elapsed);
            break;
        case cSkillData::EXECUTION_CURE:
            result = CountTaps(elapsed);
            break;
        case cSkillData::EXECUTION_SANCTUARY:
            result = SelectPoints(elapsed);
            break;
        case cSkillData::EXECUTION_RESTORE_HP:
            result = SelectCharacter(elapsed);
            break;
        case cSkillData::EXECUTION_RESTORE_SP:
            result = SelectAlly(elapsed);
            break;
        case cSkillData::EXECUTION_CONDITION:
            result = SelectEnemy(elapsed);
            break;
        case cSkillData::EXECUTION_AREA_CONDITION:
            result = SelectSelf(elapsed);
            break;
        case cSkillData::EXECUTION_ENCHANT_WEAPON:
        case cSkillData::EXECUTION_ATTACK:
            result = ChargeSelf(elapsed);
            break;
        case cSkillData::EXECUTION_BOLTS:
            result = ChargePosition(elapsed);
            break;
        case cSkillData::EXECUTION_WALL:
        case cSkillData::EXECUTION_POSITIONS:
        case cSkillData::EXECUTION_LINE:
        case cSkillData::EXECUTION_HEAVENS_DRIVE:
            result = ChargePoint(elapsed);
            break;
        case cSkillData::EXECUTION_AREA_MAGIC:
            result = DrawLine(elapsed);
            break;
        case cSkillData::EXECUTION_MAGIC_SHOT:
            result = DrawCircle(elapsed);
            break;
        case cSkillData::EXECUTION_FIRE_PILLAR:
            result = SelectPosition(elapsed);
            break;
        case cSkillData::EXECUTION_MAGNUS_EXORCISMUS:
            result = SelectTrap(elapsed);
            break;
        case cSkillData::EXECUTION_REPEATED_ATTACK:
            result = SelectLevel(elapsed);
            break;
    }
    return result;
}

s32 SkillTarget::TraceLine(u16 elapsed) {
    MenuTouch touch;
    GetTouch(&touch);
    if (!mStarted) {
        if ((touch.flags & MenuTouch::Down) && !(touch.flags & MenuTouch::Held)) {
            mStarted = true;
            mPosition.Set(touch.x << FX32_SHIFT, touch.y << FX32_SHIFT, 0);
            mStart.x = touch.x;
            mStart.y = touch.y;
            SkillManager::GetInstance()->StartDrawing();
        }
    } else {
        s16 id           = mSkillId;
        cSkillData *data = cSkillDatabase::GetInstance()->GetSkill(id);
        mTime += elapsed;
        if ((touch.flags & MenuTouch::Released) || mTime >= data->GetLevel(mLevel)->mInputTime || mLength >= FX32_CONST(50)) {
            s32 result = 7;
            if (mLength >= FX32_CONST(25)) {
                Point end;
                end.x = touch.x;
                end.y = touch.y;
                if (mType == 1) {
                    if (FindEnemy(mStart, end)) {
                        result = 1;
                    }
                } else {
                    if (FindTrap(mStart, end)) {
                        result = 3;
                    }
                }
            }
            SkillManager::GetInstance()->StopDrawing();
            return result;
        }
        cVecFx32 pos;
        pos.Set(touch.x << FX32_SHIFT, touch.y << FX32_SHIFT, 0);
        fx32 length = VEC_Distance(&pos, &mPosition);
        if (length >= FX32_CONST(2)) {
            if (length >= FX32_CONST(50)) {
                SkillManager::GetInstance()->StopDrawing();
                return 7;
            }
            mLength += length;
            mPosition.Set(touch.x << FX32_SHIFT, touch.y << FX32_SHIFT, 0);
        }
    }
    return 0;
}

s32 SkillTarget::CountTaps(u16 elapsed) {
    s32 result               = 0;
    s16 id                   = mSkillId;
    cSkillData *data         = cSkillDatabase::GetInstance()->GetSkill(id);
    cSkillData::Level *level = data->GetLevel(mLevel);
    MenuTouch touch;
    GetTouch(&touch);
    SkillManager *manager = SkillManager::GetInstance();
    if (!mStarted) {
        if ((touch.flags & MenuTouch::Down) && !(touch.flags & MenuTouch::Held)) {
            cCharacter *target = gFieldController->PickEnemyFirst(touch.x, touch.y, NULL, true);
            if (target && target->GetAppearance().mKind == CharacterAppearance::KIND_ENEMY) {
                mSkill->mTarget = target->GetId();
            } else {
                result = 7;
            }
        } else if (touch.flags & MenuTouch::Released) {
            cCharacter *target = gFieldController->PickEnemyFirst(touch.x, touch.y, NULL, true);
            if (target && mSkill->mTarget == target->GetId()) {
                manager->ShowGauge(level->mInputTime, mSkill->mCaster);
                mStarted = true;
            } else if (mSkill->mTarget != -1) {
                result = 7;
            }
        }
    } else {
        mTime += elapsed;
        manager->SetGaugeValue(mTime);
        if (touch.flags & MenuTouch::Released) {
            ++mSkill->mTapCount;
            if (mSkill->mTapCount >= level->mHitCount) {
                manager->HideGauge();
                if (mSkillId == 150) {
                    gCharacterManager->GetCharacter(mSkill->mCaster)->PlayMotion(10, FX32_ONE);
                }
                return 2;
            }
        }
        if (mTime >= level->mInputTime) {
            manager->HideGauge();
            if (mSkill->mTapCount) {
                if (mSkillId == 150) {
                    gCharacterManager->GetCharacter(mSkill->mCaster)->PlayMotion(10, FX32_ONE);
                }
                result = 2;
            } else {
                result = 7;
            }
        }
    }
    return result;
}

s32 SkillTarget::SelectPoints(u16 elapsed) {
    s16 id                   = mSkillId;
    cSkillData *data         = cSkillDatabase::GetInstance()->GetSkill(id);
    cSkillData::Level *level = data->GetLevel(mLevel);
    MenuTouch touch;
    GetTouch(&touch);
    if (mStarted) {
        mTime += elapsed;
        SkillManager::GetInstance()->SetGaugeValue(mTime);
        if (mTime >= level->mInputTime || mSkill->mPointCount >= level->mHitCount) {
            s32 result = 7;
            if (mSkill->mPointCount) {
                result = 5;
            }
            mSkill->ClearEffects();
            SkillManager::GetInstance()->HideGauge();
            return result;
        }
    }
    switch (mDragging) {
        case 0:
            if ((touch.flags & MenuTouch::Down) && !(touch.flags & MenuTouch::Held)) {
                cVecFx32 pos;
                gFieldController->ScreenToWorld(touch.x, touch.y, &pos, 0);
                CreateEffect(pos, mSkill->mPointCount + 185, FX32_CONST(0.5), true);
                if (!mStarted) {
                    s16 caster            = mSkill->mCaster;
                    SkillManager *manager = SkillManager::GetInstance();
                    manager->ShowGauge(level->mInputTime, caster);
                    mStarted = true;
                }
                mDragging = 1;
            }
            break;
        case 1:
            if (touch.flags & MenuTouch::Held) {
                u8 effectId            = mSkill->mEffectIds[mSkill->mPointCount];
                EffectManager *effects = EffectManager::GetInstance();
                cEffect *effect        = effects->GetEffect(effectId);
                cVecFx32 pos;
                gFieldController->ScreenToWorld(touch.x, touch.y, &pos, 0);
                effect->MoveTo(pos);
            } else if (touch.flags & MenuTouch::Released) {
                u8 effectId            = mSkill->mEffectIds[mSkill->mPointCount];
                EffectManager *effects = EffectManager::GetInstance();
                cEffect *effect        = effects->GetEffect(effectId);
                cVecFx32 pos           = effect->GetPosition();
                if (mSkill->SnapToGround(pos)) {
                    mSkill->AddPosition(pos);
                } else {
                    mSkill->RemoveEffect(mSkill->mPointCount);
                }
                mDragging = 0;
            }
            break;
    }
    return 0;
}

s32 SkillTarget::SelectCharacter(u16 elapsed) {
    s32 result       = 0;
    s16 id           = mSkillId;
    cSkillData *data = cSkillDatabase::GetInstance()->GetSkill(id);
    MenuTouch touch;
    GetTouch(&touch);
    if ((touch.flags & MenuTouch::Down) && !(touch.flags & MenuTouch::Held)) {
        result             = 7;
        cCharacter *target = gFieldController->PickCharacter(touch.x, touch.y, NULL, true);
        if (target) {
            if (!target->mBits.mHidden) {
                if (data->GetExecutionType() == cSkillData::EXECUTION_REVIVE && !CanRevive(target->GetId())) {
                    return 7;
                }
                if ((u32) target->GetAppearance().mKind <= CharacterAppearance::KIND_ENEMY) {
                    mSkill->mTarget = target->GetId();
                    result          = 0;
                }
            }
        } else {
            u8 slot = PickPartyMember();
            if (slot) {
                if (data->GetExecutionType() == cSkillData::EXECUTION_REVIVE && !CanRevive(slot)) {
                    return 7;
                }
                cCharacter *character = gCharacterManager->GetCharacter(slot);
                if (!character) {
                    return 7;
                }
                mSkill->mTarget = slot;
                result          = 1;
                if (data->GetExecutionType() == cSkillData::EXECUTION_REVIVE && character->mBits.mHidden) {
                    PositionAlly(slot);
                }
            }
        }
    } else if (touch.flags & MenuTouch::Released) {
        cCharacter *target = gFieldController->PickCharacter(touch.x, touch.y, NULL, true);
        if (target && mSkill->mTarget == target->GetId()) {
            result = 1;
        } else if (mSkill->mTarget != -1) {
            result = 7;
        }
    }
    return result;
}

s32 SkillTarget::SelectAlly(u16 elapsed) {
    s32 result       = 0;
    s16 id           = mSkillId;
    cSkillData *data = cSkillDatabase::GetInstance()->GetSkill(id);
    MenuTouch touch;
    GetTouch(&touch);
    if ((touch.flags & MenuTouch::Down) && !(touch.flags & MenuTouch::Held)) {
        result             = 7;
        cCharacter *target = gFieldController->PickCharacter(touch.x, touch.y, NULL, true);
        if (target && target->GetAppearance().mKind == CharacterAppearance::KIND_PLAYER) {
            if (!target->mBits.mHidden) {
                if (data->GetExecutionType() == cSkillData::EXECUTION_REVIVE && !CanRevive(target->GetId())) {
                    return 7;
                }
                mSkill->mTarget = target->GetId();
                result          = 0;
            }
        } else {
            u8 slot = PickPartyMember();
            if (slot) {
                if (data->GetExecutionType() == cSkillData::EXECUTION_REVIVE && !CanRevive(slot)) {
                    return 7;
                }
                cCharacter *character = gCharacterManager->GetCharacter(slot);
                if (!character) {
                    return 7;
                }
                mSkill->mTarget = slot;
                result          = 1;
                if (data->GetExecutionType() == cSkillData::EXECUTION_REVIVE && character->mBits.mHidden) {
                    PositionAlly(slot);
                }
            }
        }
    } else if (touch.flags & MenuTouch::Released) {
        cCharacter *target = gFieldController->PickCharacter(touch.x, touch.y, NULL, true);
        if (target && mSkill->mTarget == target->GetId()) {
            result = 1;
        } else if (mSkill->mTarget != -1) {
            result = 7;
        }
    }
    return result;
}

s32 SkillTarget::SelectEnemy(u16 elapsed) {
    s32 result = 0;
    MenuTouch touch;
    GetTouch(&touch);
    if ((touch.flags & MenuTouch::Down) && !(touch.flags & MenuTouch::Held)) {
        cCharacter *target = gFieldController->PickEnemyFirst(touch.x, touch.y, NULL, true);
        if (target && target->GetAppearance().mKind == CharacterAppearance::KIND_ENEMY) {
            mSkill->mTarget = target->GetId();
        } else {
            result = 7;
        }
    } else if (touch.flags & MenuTouch::Released) {
        cCharacter *target = gFieldController->PickEnemyFirst(touch.x, touch.y, NULL, true);
        if (target && mSkill->mTarget == target->GetId()) {
            result = 1;
            if (mSkillId == 86) {
                cCondition *conditions = &target->mStats.mConditions;
                if (conditions->IsActive(cCondition::FREEZE) || conditions->IsActive(cCondition::PETRIFY)) {
                    result = 7;
                }
            }
        } else if (mSkill->mTarget != -1) {
            result = 7;
        }
    }
    return result;
}

s32 SkillTarget::SelectSelf(u16 elapsed) {
    s32 result = 0;
    MenuTouch touch;
    GetTouch(&touch);
    if ((touch.flags & MenuTouch::Down) && !(touch.flags & MenuTouch::Held)) {
        result = 7;
        if (mSkillId == 93) {
            cCharacter *character = gCharacterManager->GetCharacter(mSkill->mCaster);
            if (character->mStats.mConditions.IsActive(cCondition::STEALTH)) {
                mSkill->mTarget = character->GetId();
                return 1;
            }
        }
        cCharacter *target = gFieldController->PickCharacter(touch.x, touch.y, NULL, true);
        if (target && target->mId == mSkill->mCaster) {
            mSkill->mTarget = target->mId;
            result          = 0;
        }
    } else if (touch.flags & MenuTouch::Released) {
        cCharacter *target = gFieldController->PickCharacter(touch.x, touch.y, NULL, true);
        if (target && mSkill->mTarget == target->GetId()) {
            result = 1;
        } else if (mSkill->mTarget != -1) {
            result = 7;
        }
    }
    return result;
}

s32 SkillTarget::ChargeSelf(u16 elapsed) {
    s32 result = 0;

    s16 id           = mSkillId;
    cSkillData *data = cSkillDatabase::GetInstance()->GetSkill(id);
    MenuTouch touch;
    GetTouch(&touch);
    if (!mStarted) {
        if ((touch.flags & MenuTouch::Down) && !(touch.flags & MenuTouch::Held)) {
            cCharacter *target = gFieldController->PickCharacter(touch.x, touch.y, NULL, true);
            if (!target || target->mId != mSkill->mCaster) {
                result = 7;
            } else {
                mSkill->mTarget = target->mId;
                AttachEffect(14);
                if (mSkillId == 128) {
                    target->PlayMotion(cCharacter::MOTION_SKILL, FX32_ONE);
                }
                mStarted = true;
            }
        }
    } else {
        if (touch.flags & MenuTouch::Released) {
            result = 7;
            if (mType != 19) {
                switch (mSkill->mCharge) {
                    case 1:
                    case 2:
                        mSkill->RemoveEffect(0);
                        if (mSkillId == 11) {
                            cVecFx32 pos;
                            pos = gCharacterManager->GetCharacter(mSkill->mTarget)->GetPosition();
                            mSkill->AddPosition(pos);
                            result = 3;
                        } else {
                            result = 1;
                        }
                        break;
                }
            }
            return result;
        }
        cCharacter *target = gFieldController->PickCharacter(touch.x, touch.y, NULL, true);
        if (!target || mSkill->mTarget != target->GetId()) {
            result = 7;
        } else {
            u8 timing = data->GetLevel(mLevel)->mChargeTiming;
            switch (mSkill->mCharge) {
                case 0:
                    mChargeTime += elapsed;
                    if (mChargeTime >= sTargetData.mChargeFrames[timing][0]) {
                        mSkill->RemoveEffect(0);
                        AttachEffect(15);
                        mSkill->mCharge = 1;
                    }
                    break;
                case 1:
                    mChargeTime += elapsed;
                    if (mChargeTime >= sTargetData.mChargeFrames[timing][1]) {
                        mSkill->RemoveEffect(0);
                        AttachEffect(154);
                        mSkill->mCharge = 2;
                    }
                    break;

                case 2:
                    mChargeTime += elapsed;
                    if (mChargeTime >= sTargetData.mChargeFrames[timing][2]) {
                        mSkill->RemoveEffect(0);
                        if (mSkillId == 136) {
                            mType    = 20;
                            mStarted = false;
// Continue targeting with the level selector.
                            result = 0;
                        } else if (mSkillId == 11) {
                            cVecFx32 pos;
                            pos = gCharacterManager->GetCharacter(mSkill->mTarget)->GetPosition();
                            mSkill->AddPosition(pos);
                            result = 3;
                        } else {
                            result = 1;
                        }
                    }
                    break;
                case 3:
                    break;
            }
        }
    }
    return result;
}

s32 SkillTarget::ChargePosition(u16 elapsed) {
    s32 result               = 0;
    s16 id                   = mSkillId;
    cSkillData *data         = cSkillDatabase::GetInstance()->GetSkill(id);
    cSkillData::Level *level = data->GetLevel(mLevel);
    MenuTouch touch;
    GetTouch(&touch);
    if (!mStarted) {
        if ((touch.flags & MenuTouch::Down) && !(touch.flags & MenuTouch::Held)) {
            cCharacter *target = gFieldController->PickCharacter(touch.x, touch.y, NULL, true);
            if (!target || target->mId != mSkill->mCaster) {
                result = 7;
            } else {
                mSkill->mTarget = target->mId;
                AttachEffect(14);
                if (mSkillId == 133) {
                    target->PlayMotion(13, FX32_ONE);
                }
                mStarted = true;
            }
        }
    } else {
        if (mAiming) {
            mTime += elapsed;
            if ((touch.flags & MenuTouch::Released) || mTime >= level->mInputTime) {
                cVecFx32 pos;
                gFieldController->ScreenToWorld(touch.x, touch.y, &pos, 0);
                cCharacter *character = gCharacterManager->GetCharacter(mSkill->mCaster);
                cVecFx32 direction(pos - character->GetPosition());
                direction.Normalize();
                direction *= FX32_ONE * 5 / 32;
                pos.Set(character->GetPosition() + direction);
                mSkill->AddPosition(pos);
                mSkill->RemoveEffect(0);
                result = 3;
            }
            return result;
        }
        if (touch.flags & MenuTouch::Released) {
            mSkill->RemoveEffect(0);
            return 7;
        }
        cCharacter *target = gFieldController->PickCharacter(touch.x, touch.y, NULL, true);
        if (!target || mSkill->mTarget != target->GetId()) {
            switch (mSkill->mCharge) {
                case 1:
                case 2:
                    mAiming = 1;
                    break;
                default:
                    result = 7;
                    mSkill->RemoveEffect(0);
            }
        } else {
            u8 timing = level->mChargeTiming;
            switch (mSkill->mCharge) {
                case 0:
                    mChargeTime += elapsed;
                    if (mChargeTime >= sTargetData.mChargeFrames[timing][0]) {
                        mSkill->RemoveEffect(0);
                        AttachEffect(15);
                        mSkill->mCharge = 1;
                    }
                    break;
                case 1:
                    mChargeTime += elapsed;
                    if (mChargeTime >= sTargetData.mChargeFrames[timing][1]) {
                        mSkill->RemoveEffect(0);
                        AttachEffect(154);
                        mSkill->mCharge = 2;
                    }
                    break;

                case 2:
                case 3:
                    break;
            }
        }
    }
    return result;
}

s32 SkillTarget::ChargePoint(u16 elapsed) {
    s16 id                   = mSkillId;
    cSkillData *data         = cSkillDatabase::GetInstance()->GetSkill(id);
    cSkillData::Level *level = data->GetLevel(mLevel);
    MenuTouch touch;
    GetTouch(&touch);
    if (!mStarted) {
        if ((touch.flags & MenuTouch::Down) && !(touch.flags & MenuTouch::Held)) {
            cVecFx32 pos;
            gFieldController->ScreenToWorld(touch.x, touch.y, &pos, 0);
            CreateEffect(pos, 12, FX32_CONST(0.5), false);
            mStarted = true;
        }
    } else {
        if (touch.flags & MenuTouch::Held) {
            u8 effectId            = mSkill->mEffectIds[0];
            EffectManager *effects = EffectManager::GetInstance();
            cEffect *effect        = effects->GetEffect(effectId);
            cVecFx32 pos;
            gFieldController->ScreenToWorld(touch.x, touch.y, &pos, 0);
            effect->MoveTo(pos);
        } else if (touch.flags & MenuTouch::Released) {
            s32 result = 7;
            if (mSkillId == 129) {
                if (mSkill->mCharge == 3) {
                    u8 effectId            = mSkill->mEffectIds[0];
                    EffectManager *effects = EffectManager::GetInstance();
                    cEffect *effect        = effects->GetEffect(effectId);
                    cVecFx32 pos           = effect->GetPosition();
                    if (mSkill->SnapToGround(pos)) {
                        mSkill->AddPosition(pos);
                        result = 3;
                    }
                    mSkill->mCharge = 2;
                }
            } else {
                switch (mSkill->mCharge) {
                    case 1:
                    case 2: {
                        u8 effectId            = mSkill->mEffectIds[0];
                        EffectManager *effects = EffectManager::GetInstance();
                        cEffect *effect        = effects->GetEffect(effectId);
                        cVecFx32 pos           = effect->GetPosition();
                        cCharacter *target = gFieldController->PickEnemyFirst(touch.previousX, touch.previousY, NULL, true);
                        if (target && target->GetAppearance().mKind == CharacterAppearance::KIND_ENEMY) {
                            pos = target->GetPosition();
                        }
                        if (mSkill->SnapToGround(pos)) {
                            mSkill->AddPosition(pos);
                            result = 3;
                        }
                    } break;
                }
            }
            mSkill->RemoveEffect(0);
            return result;
        }
        u8 timing = level->mChargeTiming;
        switch (mSkill->mCharge) {
            case 0:
                mChargeTime += elapsed;
                if (mChargeTime >= sTargetData.mChargeFrames[timing][0]) {
                    if (mSkillId != 129) {
                        mSkill->RemoveEffect(0);
                        cVecFx32 pos;
                        gFieldController->ScreenToWorld(touch.x, touch.y, &pos, 0);
                        CreateEffect(pos, 13, FX32_CONST(0.5), false);
                    }
                    mSkill->mCharge = 1;
                }
                break;
            case 1:
                mChargeTime += elapsed;
                if (mChargeTime >= sTargetData.mChargeFrames[timing][1]) {
                    if (mSkillId != 129) {
                        mSkill->RemoveEffect(0);
                        cVecFx32 pos;
                        gFieldController->ScreenToWorld(touch.x, touch.y, &pos, 0);
                        fx32 scale = FX32_CONST(0.5);
                        if (mType == 13) {
                            scale = FX32_ONE;
                        }
                        CreateEffect(pos, 153, scale, false);
                    }
                    mSkill->mCharge = 2;
                }
                break;
            case 2:
                if (mSkillId == 129) {
                    mChargeTime += elapsed;
                    if (mChargeTime >= sTargetData.mChargeFrames[timing][2]) {
                        mSkill->RemoveEffect(0);
                        cVecFx32 pos;
                        gFieldController->ScreenToWorld(touch.x, touch.y, &pos, 0);
                        CreateEffect(pos, 153, FX32_CONST(0.5), false);
                        mSkill->mCharge = 3;
                    }
                }
                break;
            case 3:
                break;
        }
    }
    return 0;
}

s32 SkillTarget::DrawLine(u16 elapsed) {
    s16 id           = mSkillId;
    cSkillData *data = cSkillDatabase::GetInstance()->GetSkill(id);
    MenuTouch touch;
    GetTouch(&touch);
    SkillManager *manager = SkillManager::GetInstance();
    if (!mStarted) {
        if ((touch.flags & MenuTouch::Down) && !(touch.flags & MenuTouch::Held)) {
            mStarted = true;
            manager->StartDrawing();
            mPosition.Set(touch.x << FX32_SHIFT, touch.y << FX32_SHIFT, 0);
            manager->AddPoint(touch.x, touch.y);
        }
    } else {
        mTime += elapsed;
        if ((touch.flags & MenuTouch::Released) || mTime >= data->GetLevel(mLevel)->mInputTime || mLength >= FX32_CONST(50)) {
            s32 result = 7;
            if (mLength >= FX32_CONST(25) && GetLinePoints()) {
                result = 4;
            }
            manager->StopDrawing();
            return result;
        }
        cVecFx32 pos;
        pos.Set(touch.x << FX32_SHIFT, touch.y << FX32_SHIFT, 0);
        fx32 length = VEC_Distance(&pos, &mPosition);
        if (length >= FX32_CONST(2)) {
            if (length >= FX32_CONST(50)) {
                manager->StopDrawing();
                return 7;
            }
            mLength += length;
            mPosition.Set(touch.x << FX32_SHIFT, touch.y << FX32_SHIFT, 0);
            manager->AddPoint(touch.x, touch.y);
        }
    }
    return 0;
}

s32 SkillTarget::DrawCircle(u16 elapsed) {
    s16 id           = mSkillId;
    cSkillData *data = cSkillDatabase::GetInstance()->GetSkill(id);
    MenuTouch touch;
    GetTouch(&touch);
    SkillManager *manager = SkillManager::GetInstance();
    if (!mStarted) {
        if ((touch.flags & MenuTouch::Down) && !(touch.flags & MenuTouch::Held)) {
            mStarted = true;
            manager->StartDrawing();
            mPosition.Set(touch.x << FX32_SHIFT, touch.y << FX32_SHIFT, 0);
            manager->AddPoint(touch.x, touch.y);

            mStart.x = touch.x;
            mStart.y = touch.y;
        }
    } else {
        mTime += elapsed;
        if (mLength > FX32_CONST(80) && touch.previousX > mStart.x - 12 && touch.previousX < mStart.x + 12 &&
            touch.previousY > mStart.y - 12 && touch.previousY < mStart.y + 12) {
            cVecFx32 center;
            fx32 radius;
            manager->AddPoint(touch.previousX, touch.previousY);
            if (manager->GetCircle(&center, &radius)) {
                s32 result = 7;
                if (mSkill->SnapToGround(center)) {
                    mSkill->AddPosition(center);
                    if (radius < FX32_CONST(0.5)) {
                        radius = FX32_CONST(0.5);
                    } else if (radius < FX32_CONST(0.6)) {
                        radius = FX32_CONST(0.6);
                    } else if (radius < FX32_CONST(0.7)) {
                        radius = FX32_CONST(0.7);
                    } else {
                        radius = FX32_CONST(0.8);
                    }
                    mSkill->mRadius = radius;
                    result          = 6;
                }
                manager->StopDrawing();
                return result;
            }
        }
        if ((touch.flags & MenuTouch::Released) || mTime >= data->GetLevel(mLevel)->mInputTime || mLength > FX32_CONST(300)) {
            manager->StopDrawing();
            return 7;
        }
        cVecFx32 pos;
        pos.Set(touch.x << FX32_SHIFT, touch.y << FX32_SHIFT, 0);
        fx32 length = VEC_Distance(&pos, &mPosition);
        if (length >= FX32_CONST(2)) {
            mLength += length;
            mPosition.Set(touch.x << FX32_SHIFT, touch.y << FX32_SHIFT, 0);
            manager->AddPoint(touch.x, touch.y);
        }
    }
    return 0;
}

s32 SkillTarget::SelectPosition(u16 elapsed) {
    s32 result = 0;
    MenuTouch touch;
    GetTouch(&touch);
    if (!mStarted) {
        if ((touch.flags & MenuTouch::Down) && !(touch.flags & MenuTouch::Held)) {
            mStarted = true;
        }
    } else if (touch.flags & MenuTouch::Released) {
        s16 id           = mSkillId;
        cSkillData *data = cSkillDatabase::GetInstance()->GetSkill(id);
        result           = 7;
        if (data->GetCategory() != cSkillData::CATEGORY_TRAP || !SkillManager::GetInstance()->FindTrap(touch.x, touch.y)) {
            cVecFx32 pos;
            gFieldController->ScreenToWorld(touch.x, touch.y, &pos, 0);
            if (mSkill->SnapToGround(pos)) {
                mSkill->AddPosition(pos);
                result = 3;
            }
        }
    }
    return result;
}

s32 SkillTarget::SelectTrap(u16 elapsed) {
    s32 result = 0;
    MenuTouch touch;
    GetTouch(&touch);
    if (!mStarted) {
        if ((touch.flags & MenuTouch::Down) && !(touch.flags & MenuTouch::Held)) {
            mStarted = true;
        }
    } else if (touch.flags & MenuTouch::Released) {
        SkillTrap *trap = SkillManager::GetInstance()->FindTrap(touch.x, touch.y);
        if (trap) {
            cVecFx32 pos = trap->GetPosition();
            mSkill->AddPosition(pos);
            result = 3;
        } else {
            result = 7;
        }
    }
    return result;
}

s32 SkillTarget::SelectLevel(u16 elapsed) {
    s32 result             = 0;
    s16 id                 = mSkillId;
    cSkillData *data       = cSkillDatabase::GetInstance()->GetSkill(id);
    EffectManager *effects = EffectManager::GetInstance();
    MenuTouch touch;
    GetTouch(&touch);
    if (!mStarted) {
        TargetColors colors = sTargetData.mColors;
        EffectParams params;
        cVecFx32 offset(0, 0, 0);
        params.Init();
        params.mId    = 12;
        params.mScale = FX32_CONST(0.4);
        params.mDepthOffset += FX32_CONST(3);
        params.mFlags         = 0x1000;
        cCharacter *character = gCharacterManager->GetCharacter(mSkill->mCaster);
        offset.y -= FX_MulInline(character->vfunc_3C(), FX32_CONST(0.25));
        offset.x -= 840;
        u8 i;
        for (i = 0; i < mLevel + 1; i++) {
            params.mColor         = GX_RGB(colors.mRgb[i][0], colors.mRgb[i][1], colors.mRgb[i][2]);
            mSkill->mEffectIds[i] = effects->AttachEffect(&params, mSkill->mCaster, offset, false);
            offset.x += 560;
        }
        for (; i < 4; i++) {
            params.mColor         = GX_RGB(colors.mRgb[4][0], colors.mRgb[4][1], colors.mRgb[4][2]);
            mSkill->mEffectIds[i] = effects->AttachEffect(&params, mSkill->mCaster, offset, false);
            offset.x += 560;
        }
        mStarted = true;
    } else {
        mTime += elapsed;
        if (mTime >= 600) {
            mSkill->ClearEffects();
            return 7;
        }
        if ((touch.flags & MenuTouch::Down) && !(touch.flags & MenuTouch::Held)) {
            cCharacter *character = gCharacterManager->GetCharacter(mSkill->mCaster);
            cVecFx32 pos;
            pos = character->GetPosition();
            pos.y -= FX_MulInline(character->vfunc_3C(), FX32_CONST(0.25));
            pos.x -= 840;
            s32 x = 0, y = 0;
            result = 7;
            for (u8 i = 0; i < mLevel + 1; i++) {
                NNS_G3dWorldPosToScrPos(&pos, &x, &y);
                if (touch.x > x - 8 && touch.x < x + 8 && touch.y > y - 8 && touch.y < y + 8) {
                    mSkill->mCharge = i;
                    result          = 1;
                    break;
                }
                pos.x += 560;
            }
            mSkill->ClearEffects();
        }
    }
    return result;
}

void SkillTarget::CreateEffect(const cVecFx32 &position, u16 id, fx32 scale, bool append) {
    EffectParams params;
    params.Init();
    params.mId    = id;
    params.mScale = scale;
    params.mDepthOffset += FX32_CONST(3);
    u8 effect = EffectManager::GetInstance()->CreateEffect(&params, position, false);
    if (append) {
        mSkill->AddEffect(effect);
    } else {
        mSkill->mEffectIds[0] = effect;
    }
}

void SkillTarget::AttachEffect(u16 id) {
    EffectParams params;
    cVecFx32 offset(0, 0, 0);
    params.Init();
    params.mId = id;
    params.mDepthOffset += FX32_CONST(0.8);
    params.mFlags          = 0x1000;
    s16 target             = mSkill->mTarget;
    EffectManager *effects = EffectManager::GetInstance();
    mSkill->mEffectIds[0]  = effects->AttachEffect(&params, target, offset, false);
}

bool SkillTarget::FindEnemy(const Point &start, const Point &end) {
    cCharacter *target;
    Point points[5];
    points[0]   = start;
    points[1]   = end;
    points[2].x = (points[0].x + points[1].x) / 2;
    points[2].y = (points[0].y + points[1].y) / 2;
    points[3].x = (points[0].x + points[2].x) / 2;
    points[3].y = (points[0].y + points[2].y) / 2;
    points[4].x = (points[1].x + points[2].x) / 2;
    points[4].y = (points[1].y + points[2].y) / 2;
    for (u8 i = 0; i < 5; ++i) {
        target = gFieldController->PickEnemyFirst(points[i].x, points[i].y, NULL, true);
        if (target && target->GetAppearance().mKind == CharacterAppearance::KIND_ENEMY) {
            cVecFx32 pos = target->GetPosition();
            if (mSkill->SnapToGround(pos)) {
                mSkill->mTarget = target->GetId();
                return true;
            }
        }
    }
    return false;
}

bool SkillTarget::FindTrap(const Point &start, const Point &end) {
    Point points[5];
    points[0]   = start;
    points[1]   = end;
    points[2].x = (points[0].x + points[1].x) / 2;
    points[2].y = (points[0].y + points[1].y) / 2;
    points[3].x = (points[0].x + points[2].x) / 2;
    points[3].y = (points[0].y + points[2].y) / 2;
    points[4].x = (points[1].x + points[2].x) / 2;
    points[4].y = (points[1].y + points[2].y) / 2;
    for (u8 i = 0; i < 5; ++i) {

        SkillManager *manager = SkillManager::GetInstance();
        SkillTrap *trap       = manager->FindTrap(points[i].x, points[i].y);
        if (trap) {
            cVecFx32 pos = trap->GetPosition();
            mSkill->AddPosition(pos);
            return true;
        }
    }
    return false;
}

bool SkillTarget::GetLinePoints() {
    bool result = false;
    cVecFx32 pos;
    SkillManager *manager = SkillManager::GetInstance();
    u8 count              = manager->mPointCount;
    if (count < 3) {
        return false;
    }
    pos = manager->GetPoint((u8) (count / 2));
    if (mSkill->SnapToGround(pos)) {
        mSkill->AddPosition(pos);
        result = true;
    }
    pos = manager->GetPoint(0);
    if (mSkill->SnapToGround(pos)) {
        mSkill->AddPosition(pos);
        result = true;
    }
    pos = manager->GetPoint((u8) (count - 1));
    if (mSkill->SnapToGround(pos)) {
        mSkill->AddPosition(pos);
        result = true;
    }
    return result;
}

u8 SkillTarget::PickPartyMember() {
    if (gGameData->mMultiplayerMode) {
        return 0;
    }
    if (gGameData->mFlags->Test(GameData::FLAG_NO_PARTY_PICKING)) {
        return 0;
    }
    MenuTouch touch;
    GetTouch(&touch);
    u8 result = 0;
    for (u8 i = 0; i < 2; ++i) {
        if (MenuManager::GetInstance()->mMainMenu->HitButton(&touch, i + 10)) {
            result = i + 1;
            break;
        }
    }
    return result;
}

void SkillTarget::PositionAlly(u8 slot) {
    cCharacter *target    = gCharacterManager->GetCharacter(slot);
    cCharacter *character = gCharacterManager->GetCharacter(mSkill->mCaster);
    u16 direction         = cCharacter::Direction4(character->mDirection + 0x8000);
    fx32 radius           = FX32_ONE / 32;
    radius += character->vfunc_34();
    fx32 other    = target->vfunc_34();
    VecFx32 start = character->GetPosition();
    VecFx32 end   = {0, 0, 0};
    RotateY(end, 0, 0, radius + other, direction);
    VEC_Add(&start, &end, &end);
    cApfBin::WallHit hit;
// SetPosition receives the address four bytes before the vector, as for the VecFx32 base of cVecFx32.
    if (!cMap::GetInstance()->IntersectWalls(&hit, start, end)) {
        target->SetPosition(static_cast<const cVecFx32 &>(end));
    }
}

bool SkillTarget::CanRevive(u8 slot) {
    cCharacter *character = gCharacterManager->GetCharacter(slot);
    if (!character) {
        return false;
    }
    s32 side = character->GetAppearance().mKind;
    if (side == CharacterAppearance::KIND_PLAYER) {
        if (!character->mStats.GetHp()) {
            return true;
        }
    } else if (side == CharacterAppearance::KIND_ENEMY) {
        if (mSkillId != 81) {
            return false;
        }
        if (character->mStats.mSettings.mElement == UnitSettings::ELEMENT_UNDEAD && character->mStats.GetHp() > 0) {
            return true;
        }
    }
    return false;
}
