#include "Character/cCharacterManager.hpp"
#include "008_MainEffect/cMainEffect.hpp"
#include "054_FieldMenuMap/cFieldMenuMap.hpp"
#include "Character/JobData.hpp"
#include "Character/SharedTables.hpp"
#include "Character/cChrParam.hpp"
#include "Character/cEnemyBase.hpp"
#include "Character/cEnemyData.hpp"
#include "Character/cFnpcParamDatabase.hpp"
#include "Character/cPlayerBase.hpp"
#include "Graphics/FadeManager.hpp"
#include "Item/Inventory.hpp"
#include "Item/cItemDatabase.hpp"
#include "Map/CMapScript.hpp"
#include "Map/FieldController.hpp"
#include "Map/FieldCursor.hpp"
#include "Map/cMap.hpp"
#include "Menu/MenuManager.hpp"
#include "Menu/ShortcutManager.hpp"
#include "Network/Network.hpp"
#include "Script/CAdvManager.hpp"
#include "Script/CAdvScript.hpp"
#include "Script/CFlag.hpp"
#include "Skill/AttackManager.hpp"
#include "Skill/SkillManager.hpp"
#include "Skill/cSkillDatabase.hpp"
#include "Skill/cSkillInfo.hpp"
#include "Sound/SoundManager.hpp"
#include "System/GameData.hpp"
#include "System/Memory.hpp"
#include "System/Random.hpp"
#include <string.h>

#pragma thumb on

cCharacterManager *gCharacterManager;
// Keep the unreferenced word at 020b5fc4 with the death motion. Only the second word is read.
static const int sDeathMotion[2] = {-5, cCharacter::MOTION_DEAD};
static int sUnk_020c299c         = 90;
static int sUnk_020c2998         = 300;

cCharacterManager::cCharacterManager() {
    mTypeNames.Load("/other/character/CharacterTypeName.bin");
    for (int i = 0; i < 32; ++i) {
        mCharacters[i] = NULL;
    }
    mSpawnPending  = 0;
    mSpawnTimer    = 0;
    mSummonPending = 0;
}

cCharacterManager::~cCharacterManager() {
    DeleteAllCharacters();
}

cCharacterManager *cCharacterManager::GetInstance() {
    if (!gCharacterManager) {
        gCharacterManager = new(0, NULL, 0) cCharacterManager();
    }
    return gCharacterManager;
}

cCharacter *cCharacterManager::CreateCharacter(u8 slot, CharacterAppearance appearance, s32 arg, bool initialize) {
    cCharacter *character;
    int kind = appearance.mKind;
    switch (kind) {
        case CharacterAppearance::KIND_PLAYER:
        case CharacterAppearance::KIND_NPC:
        case CharacterAppearance::KIND_HUMAN_NPC:
            character = new(0, NULL, 0) cPlayerBase(slot, appearance);
            break;
        case CharacterAppearance::KIND_ENEMY:
            character = new(0, NULL, 0) cEnemyBase(slot, appearance);
            break;
    }
    if (initialize) {
        character->vfunc_44(arg);
        character->PlayMotion(cCharacter::MOTION_STAND, FX32_ONE);
    } else if (kind == CharacterAppearance::KIND_PLAYER || kind == CharacterAppearance::KIND_HUMAN_NPC) {
        character->mJob = appearance.mJob % 17;
    }
    mCharacters[slot] = character;
    return character;
}

void cCharacterManager::DeleteCharacter(u8 slot) {
    cCharacter *character = mCharacters[slot];
    if (character) {
        mCharacters[slot] = NULL;
        character->vfunc_48();
        delete character;
    }
}

void cCharacterManager::DeleteAllCharacters() {
    for (int i = 0; i < 32; ++i) {
        DeleteCharacter(i);
    }
}
void cCharacterManager::DeleteNpcs() {
    for (int i = 13; i < 32; ++i) {
        DeleteCharacter(i);
    }
}
void cCharacterManager::DeleteEnemies() {
    for (int i = 3; i < 13; ++i) {
        DeleteCharacter(i);
    }
}

void cCharacterManager::Update(fx32 elapsed) {
    for (int i = 0; i < 32; ++i) {
        if (mCharacters[i]) {
            mCharacters[i]->Update(elapsed);
        }
    }
    UpdateStates(elapsed);
    UpdateNpcMotions(elapsed);
}

void cCharacterManager::UpdateEvents(fx32 elapsed) {
    for (int i = 0; i < 32; ++i) {
        if (mCharacters[i]) {
            mCharacters[i]->UpdateEvent(elapsed);
        }
    }
}

void cCharacterManager::MoveCharacters(fx32 elapsed) {
    Node *list = BuildList();
    CalcMovement(list, elapsed);
    if (!Multiplayer::IsActive()) {
        SeparateCharacters(list);
    }
    ResolveMapCollision(list);
    ApplyMovement(list);
}

void cCharacterManager::CalcMovement(Node *list, fx32 elapsed) {
    for (; list; list = list->mNext) {
        cCharacter *character  = list->mCharacter;
        cVecFx32 &velocity     = character->mKnockback;
        cVecFx32 &movement     = character->mMovement;
        fx32 speed             = character->mSpeed;
        cCondition *conditions = &character->mStats.mConditions;
        if (conditions->HasExclusive()) {
            speed = 0;
        }
        RotateY(movement, velocity.x, velocity.y, velocity.z, character->mDirection);
        character->mUnk_418 = 0;
        character->mUnk_41C = 0;
        movement *= elapsed;
        movement.x = FX_MulInline(movement.x, speed);
        movement.z = FX_MulInline(movement.z, speed);
        if (!character->HasNoGravity()) {
            velocity.y -= 5;
            movement.y += velocity.y;
        }
    }
}

void cCharacterManager::SeparateCharacters(Node *list) {
    if (CAdvManager::GetInstance()->mScript->IsRunning()) {
        return;
    }
    Node *node = list;
    Node *otherNode;
    while (node) {
        cCharacter *character = node->mCharacter;
        if (!character->mBits.mNoCharacterCollision) {
            fx32 height = character->vfunc_3C();
            fx32 radius = character->vfunc_38();
            fx32 x, z;
            bool hit;
            cVecFx32 position = character->GetPosition() + character->mMovement;
            cVecFx32 movement = character->mMovement;
            cMap *map         = cMap::GetInstance();
            Cylinder cylinder = character->GetCylinder();
            if (map->ResolveMovement(&movement, cylinder, movement)) {
                node = node->mNext;
                continue;
            }
            for (otherNode = list; otherNode; otherNode = otherNode->mNext) {
                cCharacter *other = otherNode->mCharacter;
                if (other == character || other->mBits.mNoCharacterCollision) {
                    continue;
                }
                cVecFx32 &otherPosition = other->GetPosition();
                fx32 otherHeight        = other->vfunc_3C();
                if (otherPosition.y >= position.y + height || position.y >= otherPosition.y + otherHeight) {
                    continue;
                }
                fx32 dz             = otherPosition.z - position.z;
                fx32 dx             = otherPosition.x - position.x;
                s64 distanceSquared = (s64) dx * dx + (s64) dz * dz;
                fx32 sum            = radius + other->vfunc_38();
                if (distanceSquared < (s64) sum * sum) {
                    CP_SetSqrt64(distanceSquared);
                    fx32 distance           = CP_GetSqrtResult32();
                    cVecFx32 &otherMovement = other->mMovement;
                    cVecFx32 delta          = otherMovement;
                    if (distance > 0) {
                        fx32 overlap = sum - distance;
                        if (overlap > FX32_CONST(4)) {
                            overlap = FX32_CONST(4);
                        }
                        fx32 factor = FX_Div(overlap, distance);
                        x           = FX_Div(FX_MulInline(dx, factor), FX32_CONST(20));
                        z           = FX_Div(FX_MulInline(dz, factor), FX32_CONST(20));
                    } else {
                        if (sum >= FX32_CONST(4)) {
                            sum = FX32_CONST(4);
                        }
                        VecFx32 random;
                        RotateY(random, 0, 0, sum, Random30() >> 16);
                        x = random.x;
                        z = random.z;
                    }
                    cylinder = other->GetCylinder();
                    delta.x += x;
                    delta.z += z;
                    bool otherHit = map->ResolveMovement(&delta, cylinder, delta);
                    cylinder      = character->GetCylinder();
                    movement.x -= x;
                    movement.z -= z;
                    hit = map->ResolveMovement(&movement, cylinder, movement);
                    if (other->IsImmovable() || otherHit == true) {
                        if (character->IsImmovable() || hit == true) {
                            position.x = character->GetPosition().x;
                            position.z = character->GetPosition().z;
                        } else {
                            position.x = character->GetPosition().x;
                            position.z = character->GetPosition().z;
                            position.x -= x;
                            position.z -= z;
                        }
                    } else if (character->IsImmovable() || hit == true) {
                        otherMovement.x += x;
                        otherMovement.z += z;
                    } else {
                        otherMovement.x += x / 2;
                        otherMovement.z += z / 2;
                        position.x -= x / 2;
                        position.z -= z / 2;
                    }
                    character->SetOverlapping(other->mId, true);
                    other->SetOverlapping(character->mId, true);
                } else {
                    character->SetOverlapping(other->mId, false);
                    other->SetOverlapping(character->mId, false);
                }
            }
            character->mMovement.Set(position - character->GetPosition());
        }
        node = node->mNext;
    }
}

void cCharacterManager::ResolveMapCollision(Node *list) {
    fx32 y;
    cMap *map = cMap::GetInstance();
    for (; list; list = list->mNext) {
        cCharacter *character = list->mCharacter;
        Cylinder cylinder;
        cylinder                = character->GetCylinder();
        const VecFx32 &position = character->GetPosition();
        cVecFx32 &movement      = character->mMovement;
        VecFx32 &delta          = movement;
        cApfBin::Ground ground;
        if (!character->mBits.mNoWallCollision) {
            y             = movement.y;
            movement.y    = 0;
            Cylinder area = cylinder;
            bool hit      = map->ResolveMovement(&delta, area, delta);
            movement.y    = y;
            if (hit) {
                if (character->mBits.mKnockedBack) {
                    character->mBits.mKnockedBack = 0;
                }
                if (character->mSkillId != 0xff) {
                    character->Stand();
                    u8 id                = character->mId;
                    SkillManager *skills = SkillManager::GetInstance();
                    skills->StopDuringMovement(id);
                    if (!character->mId) {
                        FieldCursor::GetInstance()->Reset();
                    }
                }
            }
        }
        cylinder.mPosition = cylinder.mPosition + movement;
        if (!character->mBits.mNoFloor && map->GetGround(&ground, cylinder)) {
            cylinder.mPosition.y     = ground.mHeight + 32;
            character->mKnockback.y  = -96;
            character->mGroundHeight = ground.mHeight;
        } else {
            cylinder.mPosition.y     = position.y;
            character->mKnockback.y  = 0;
            character->mGroundHeight = cylinder.mPosition.y;
        }
        movement.Set(cylinder.mPosition - position);
    }
}

void cCharacterManager::ApplyMovement(Node *list) {
    cMap::GetInstance();
    for (; list; list = list->mNext) {
        cCharacter *character = list->mCharacter;
        cVecFx32 &movement    = character->mMovement;
        movement.x            = character->GetMovementScale().x * movement.x / FX32_ONE;
        movement.y            = character->GetMovementScale().y * movement.y / FX32_ONE;
        movement.z            = character->GetMovementScale().z * movement.z / FX32_ONE;
        if (character->mBits.mFixMotion) {
            movement.Set(0, 0, 0);
        }
        character->Translate(movement);
    }
}

void cCharacterManager::Draw() {
    for (int i = 0; i < 32; ++i) {
        if (mCharacters[i]) {
            mCharacters[i]->Draw();
        }
    }
}
void cCharacterManager::DrawShadows() {
    for (int i = 0; i < 32; ++i) {
        if (mCharacters[i]) {
            mCharacters[i]->DrawShadow();
        }
    }
}

cCharacterManager::Node *cCharacterManager::BuildList() {
    Node *moving      = NULL;
    Node *normal      = NULL;
    Node *stationary  = NULL;
    Node **movingTail = &moving;
    Node **normalTail = &normal;
    cCharacter *character;
    Node *node              = mNodes;
    cCharacter **characters = mCharacters;
    for (int i = 0; i < 32; ++i) {
        character = *characters++;
        if (!character) {
            continue;
        }
        if (character->IsImmovable()) {
            const cVecFx32 &velocity = character->mKnockback;
            if (!velocity.x && !velocity.y && !velocity.z) {
                node->mNext = stationary;
                stationary  = node;
            } else {
                if (!moving) {
                    movingTail = &node->mNext;
                }
                node->mNext = moving;
                moving      = node;
            }
        } else {
            if (!normal) {
                normalTail = &node->mNext;
            }
            node->mNext = normal;
            normal      = node;
        }
        node->mCharacter = character;
        ++node;
    }
    *movingTail = stationary;
    *normalTail = moving;
    return normal;
}

void cCharacterManager::CheckAttacks() {
    if (CAdvManager::GetInstance()->mScript->IsRunning() || FadeManager::GetInstance()->mFading || GetGameData()->mMode == 6 ||
        GetGameData()->GetDungeonSyncPhase() || static_cast<cMainEffect *>(MenuManager::GetInstance()->mMainMenu)->mGameOver ||
        MenuManager::GetInstance()->mWarpState) {
        return;
    }
    int i;
    const AttackData *data;
    AttackManager *attacks = AttackManager::GetInstance();
    SkillManager *skills   = SkillManager::GetInstance();
    for (i = 0; i < 13; ++i) {
        cCharacter *character = GetCharacter(i);
        if (!character || character->GetAppearance().mJob == 84 || character->GetAppearance().mJob == 85 ||
            !character->mStats.GetHp() || character->mHitCooldown > 0) {
            continue;
        }
        u32 mask;
        switch (character->GetAppearance().mKind) {
            case CharacterAppearance::KIND_PLAYER:
                mask = 1;
                break;
            case CharacterAppearance::KIND_ENEMY:
                mask = 2;
                break;
            default:
                mask = 0;
                break;
        }
        Cylinder area = character->GetCylinder();
        fx32 z        = area.mPosition.z;
        fx32 x        = area.mPosition.x;
        for (int j = 0; j < 32; ++j) {
            cAttack *attack = attacks->GetAttack(j);
            if (!attack || !GetCharacter(attack->mSource)) {
                continue;
            }
            data = attack->mData;
            if (!(mask & data->mFlags) || !attack->Intersects(area)) {
                continue;
            }
            const cVecFx32 &origin = attack->GetPosition();
            u16 direction          = FX_Atan2Idx(origin.x - x, origin.z - z);
            s16 index              = attack->mSkillIndex;
            bool hit               = false;
            if (index != 0xff) {
                if (!skills->CanHit(index, character->mId)) {
                    continue;
                }
                hit = true;
                if (!(data->mFlags & 0x8000)) {
                    hit = HitCharacter(i, attack->mSource, index, (u8) j, 0);
                    cVecFx32 position;
                    attack->GetHitPosition(position, direction, area);
                    attack->Hit(position, 0);
                }
                skills->ApplyImpact(index, character->mId, j, hit);
            } else if (!(data->mFlags & 0x8000)) {
                hit = HitCharacter(i, attack->mSource, index, (u8) j, 0);
                cVecFx32 position;
                attack->GetHitPosition(position, direction, area);
                attack->Hit(position, 0);
            }
            if (!(data->mFlags & 0x8000)) {
                if (hit && character->mMotion != cCharacter::MOTION_ATTACK_1 &&
                    character->mMotion != cCharacter::MOTION_ATTACK_2 && character->mMotion != cCharacter::MOTION_SKILL) {
                    character->PlayMotion(cCharacter::MOTION_HIT, FX32_ONE);
                }
                character->mHitCooldown = FX32_CONST(10);
            }
        }
    }
}

bool cCharacterManager::HitCharacter(u8 target, u8 source, u16 index, u8 attack, u8 forceCritical) {
    Damage damage;
    damage.mAmount       = 0;
    damage.mHpChange     = 0;
    damage.mSpChange     = 0;
    damage.mFlags        = 0;
    damage.mCondition    = 0;
    damage.mDuration     = 0;
    damage.mType         = 9;
    damage.mDirection    = 0;
    damage.mDistance     = 0;
    cCharacter *defender = GetCharacter(target);
    cCharacter *attacker = GetCharacter(source);
    if (defender->mStats.mSettings.mBits.mAppearing) {
        return 0;
    }
    if (GetGameData()->mGimmick == 9 && target >= 3) {
        return 0;
    }
    bool magic = false;
    if (index != 0xff) {
        s16 skill = SkillManager::GetInstance()->mSkills[index].mSkillId;
        if (skill == -1) {
            return 0;
        }
        magic = cSkillDatabase::GetInstance()->GetSkill(skill)->GetCategory() >= cSkillData::CATEGORY_MAGIC;
    }
    bool hit;
    if (defender->mStats.mSettings.mEnemyFlags & 0x80) {
        damage.mAmount = 1;
        damage.mType   = 0;
        hit            = true;
    } else if (!magic) {
        hit = CalcPhysicalDamage(target, source, index, attack, forceCritical, &damage);
    } else {
        hit = CalcMagicDamage(target, source, index, &damage);
    }
    if (damage.mAmount <= 0) {
        damage.mAmount = 1;
    }
    if (damage.mAmount >= 30000) {
        damage.mAmount = 30000;
    }
    SendEvent(attacker->mId, defender->mId, damage.mType, damage.mFlags, damage.mAmount, damage.mDirection, damage.mDistance,
              damage.mCondition, damage.mDuration, damage.mHpChange, damage.mSpChange);
    return hit;
}

static inline cSkillObject *GetSkillObject(SkillManager *skills, u16 index) {
    return &skills->mSkills[index];
}

static inline bool HasWeaponElement(const int &element) {
    return element != 10;
}

static inline void SetPhysicalRates(CharacterStats::Values4 &values, const u16 (&physical)[4]) {
    values.mValues[0] = physical[0];
    values.mValues[1] = physical[1];
    values.mValues[2] = physical[2];
    values.mValues[3] = physical[3];
}

bool cCharacterManager::CalcPhysicalDamage(u8 target, u8 source, u16 index, u8 attack, u8 forceCritical, Damage *damage) {
    int amount;
    CharacterAppearance::UnitId targetUnit;
    bool hit;
    bool critical;
    u8 roll;
    bool guaranteed;
    u32 criticalRange;
    s16 flee;
    s16 accuracy;
    s16 hitChance;
    int defense;
    int vit;
    int rate;
    bool applied;
    fx32 accuracyFactor;
    fx32 fleeFactor;
    cCondition *from, *to;
    cChrAbility *abilities;
    SkillManager *skills;
    cSkillDatabase *database;
    Inventory *inventory;
    cChrParam *params;
    u8 guaranteedHitId;
    u8 normalHitId;

    cCharacter *defender             = GetCharacter(target);
    cCharacter *attacker             = GetCharacter(source);
    CharacterStats *fromStats        = &attacker->mStats;
    CharacterStats *toStats          = &defender->mStats;
    from                             = &fromStats->mConditions;
    to                               = &toStats->mConditions;
    abilities                        = &attacker->mAbilities;
    CharacterAppearance::UnitId unit = attacker->GetAppearance().mUnitId;
    targetUnit                       = defender->GetAppearance().mUnitId;
    bool equipped                    = unit >= 0 && unit <= 18 ? true : false;
    bool targetEquipped              = targetUnit >= 0 && targetUnit <= 18 ? true : false;
    skills                           = SkillManager::GetInstance();
    database                         = cSkillDatabase::GetInstance();
    inventory                        = Inventory::GetInstance();
    params                           = cChrParam::GetInstance();
    if (attacker->GetAppearance().mUnitId == 19 && attacker->GetAppearance().mJob == 86) {
        damage->mType = 6;
        return false;
    }
    s16 skill = 0xff;
    if (index != 0xff) {
        skill = GetSkillObject(skills, index)->mSkillId;
    }
    amount   = 0;
    hit      = false;
    critical = false;
    if (to->IsActive(cCondition::AUTO_COUNTER) && index == 0xff && attacker->mAppearance.mWeaponType != 4) {
        roll = RandomRangeInclusive(0, 100);
        if (roll <= to->GetValue(cCondition::AUTO_COUNTER)) {
            damage->mType  = 7;
            damage->mFlags = 4;
            return false;
        }
    }
    if (targetEquipped) {
        int chance = inventory->GetEquipmentBonus(targetUnit, 132, false);
        if (RandomRangeInclusive(1, 100) <= chance) {
            damage->mType = 7;
            return false;
        }
    }
    guaranteed    = false;
    criticalRange = 100;
    if (to->IsActive(cCondition::SLEEP)) {
        criticalRange = params->mSleepCriticalRate;
    }
    if (to->HasExclusive()) {
        guaranteed = true;
    }
    if (equipped) {
        int chance = inventory->GetEquipmentBonus(unit, 134, false);
        if (RandomRangeInclusive(1, 100) < chance) {
            guaranteed = true;
        }
    }
    if (skill == 59 || skill == 94 || skill == 132) {
        guaranteed = true;
    }
    if (forceCritical) {
        damage->mType = defender->GetAppearance().mKind == CharacterAppearance::KIND_PLAYER ? 5 : 4;
        hit           = true;
        critical      = true;
    } else {
        if (!guaranteed && RandomInclusive(100) <= toStats->GetPerfectDodge()) {
            damage->mType = 8;
            return false;
        }
        if (index == 0xff && RandomInclusive(criticalRange) <= fromStats->GetCritical()) {
            damage->mType = defender->GetAppearance().mKind == CharacterAppearance::KIND_PLAYER ? 5 : 4;
            hit           = true;
            critical      = true;
        } else if (guaranteed) {
            if (defender->GetAppearance().mKind == CharacterAppearance::KIND_PLAYER) {
                damage->mType      = 1;
                guaranteedHitId    = defender->mId;
                MenuManager *menus = MenuManager::GetInstance();
                static_cast<cFieldMenuMap *>(menus->mSubMenu)->SetHitTimer(guaranteedHitId, 30);
            } else {
                damage->mType = 0;
            }
            hit = true;
        } else {
            flee     = toStats->GetFlee();
            accuracy = fromStats->GetHit();
            if (from->IsActive(cCondition::BLIND)) {
                accuracyFactor = FX_Div(FX32_CONST(100 - params->mBlindHitDown), FX32_CONST(100));
                accuracy       = FX_MulInline(FX32_CONST(flee), accuracyFactor) >> FX32_SHIFT;
            }
            if (to->IsActive(cCondition::BLIND)) {
                fleeFactor = FX_Div(FX32_CONST(100 - params->mBlindFleeDown), FX32_CONST(100));
                flee       = FX_MulInline(FX32_CONST(accuracy), fleeFactor) >> FX32_SHIFT;
            }
            if (index != 0xff) {
                if (skill == 100) {
                    int level = abilities->GetSkillLevel(104);
                    if (level != 0xff) {
                        accuracy += database->GetSkill(104)->GetLevel(level - 1)->mValue;
                    }
                }
                if (skill == 3) {
                    accuracy += database->GetSkill(3)->GetLevel(GetSkillObject(skills, index)->mLevel)->mValue;
                }
                if (skill == 4) {
                    accuracy += database->GetSkill(3)->GetLevel(GetSkillObject(skills, index)->mLevel)->mValue;
                }
            }
            hitChance = accuracy + 80 - flee;
            if (hitChance < 5) {
                hitChance = 5;
            }
            if (RandomInclusive(100) <= hitChance) {
                if (damage->mType == 9) {
                    if (defender->GetAppearance().mKind == CharacterAppearance::KIND_PLAYER) {
                        damage->mType      = 1;
                        normalHitId        = defender->mId;
                        MenuManager *menus = MenuManager::GetInstance();
                        static_cast<cFieldMenuMap *>(menus->mSubMenu)->SetHitTimer(normalHitId, 30);
                    } else {
                        damage->mType = 0;
                    }
                    hit = true;
                }
            } else {
                damage->mType = 6;
                return false;
            }
        }
    }
    amount += GetAttackBonus(source, target);
    if (skill == 100) {
        int level = abilities->GetSkillLevel(104);
        if (level != 0xff) {
            amount += database->GetSkill(104)->GetLevel(level - 1)->mValue2;
        }
    }
    if (critical) {
        amount += fromStats->GetMaxAttack();
    } else if (from->IsActive(cCondition::MAXIMIZE_POWER)) {
        amount += fromStats->GetMaxAttack();
    } else {
        amount += RandomRangeInclusive(fromStats->GetMinAttack(), fromStats->GetMaxAttack());
    }
    if (index != 0xff) {
        amount = amount * GetSkillObject(skills, index)->mPower / 100;
    }
    if (!critical && !IgnoresDefense(attacker, defender)) {
        vit     = toStats->GetVit();
        defense = toStats->GetDefense() + GetDefenseBonus(source, target);
        if (to->IsActive(cCondition::POISON)) {
            defense -= defense * params->mPoisonDefenseDown / 100;
        } else if (to->IsActive(cCondition::PETRIFY)) {
            defense -= defense * params->mStoneDefenseDown / 100;
        } else if (to->IsActive(cCondition::FREEZE)) {
            defense -= defense * params->mFreezeDefenseDown / 100;
        }
        if (equipped && inventory->GetEquipmentBonus(unit, 101, false)) {
            amount = amount * (defense + vit) / 100;
        } else {
            amount = amount * (100 - defense) / 100 - vit;
            if (!from->IsActive(cCondition::MAXIMIZE_POWER)) {
                amount -= RandomRangeInclusive(0, vit);
            }
        }
    }
    amount += GetWeaponBonus(source);
    int right = 10, left = 10;
    if (index != 0xff) {
        left = right = database->GetSkill(skill)->GetElement();
    }
    if (!HasWeaponElement(right)) {
        GetWeaponElements(&right, &left, source);
    }
    rate = GetElementRate(right, attacker, toStats, targetUnit, targetEquipped);
    if (HasWeaponElement(left)) {
        rate = (rate + GetElementRate(left, attacker, toStats, targetUnit, targetEquipped)) / 2;
    }
    amount = amount * rate / 100;
    CharacterStats::Values4 values;
    SetPhysicalRates(values, toStats->mSettings.mPhysicalRates);
    if (to->IsActive(cCondition::UNDEAD)) {
        int row                                 = 0;
        const CharacterStats::Values4 &physical = params->mConditionRates[row].mPhysical;
        SetPhysicalRates(values, physical.mValues);
    } else if (to->IsActive(cCondition::FREEZE)) {
        int row                                 = 1;
        const CharacterStats::Values4 &physical = params->mConditionRates[row].mPhysical;
        SetPhysicalRates(values, physical.mValues);
    } else if (to->IsActive(cCondition::PETRIFY)) {
        int row                                 = 2;
        const CharacterStats::Values4 &physical = params->mConditionRates[row].mPhysical;
        SetPhysicalRates(values, physical.mValues);
    }
    amount = amount * params->GetPhysicalRate(attacker->GetAppearance().mWeaponType, values) / 100;
    if (equipped) {
        if (index != 0xff) {
            amount = amount * (inventory->GetEquipmentBonus(unit, 95, false) + 100) / 100;
        }
        if (attacker->mAppearance.mWeaponType == 4) {
            amount = amount * (inventory->GetEquipmentBonus(unit, 1, false) + 100) / 100;
        }
    }
    amount = amount * EquipmentRate(attacker, defender, &damage->mHpChange, &damage->mSpChange, hit, false) / 100;
    rate   = GetDamageRate(attacker, defender, amount, false, index);
    if (!rate) {
        damage->mType = 7;
        return false;
    }
    amount = amount * rate / 100;
    if (skill == 45) {
        amount /= 2;
        damage->mFlags = 2;
    }
    if (!damage->mFlags) {
        if (index != 0xff) {
            cSkillObject *conditionSkill = &skills->mSkills[index];
            int condition                = database->GetSkill(skill)->GetCondition();
            if (skill == 58) {
                switch ((u8) RandomRangeInclusive(0, 3)) {
                    case 0:
                        condition = cCondition::POISON;
                        break;
                    case 1:
                        condition = cCondition::SILENCE;
                        break;
                    case 2:
                        condition = cCondition::SLEEP;
                        break;
                    case 3:
                        condition = cCondition::CONFUSION;
                        break;
                }
            }
            if (RollSkillCondition(skill, conditionSkill->mLevel, defender, condition, conditionSkill->mConditionRate,
                                   &damage->mDuration, abilities)) {
                damage->mFlags     = 1;
                damage->mCondition = condition;
            }
        } else {
            if (from->IsActive(cCondition::WEAPON_ELEMENT)) {
                applied       = false;
                int condition = 0;
                switch (from->GetValue(cCondition::WEAPON_ELEMENT)) {
                    case 5:
                        condition = cCondition::POISON;
                        applied = RollSkillCondition(102, 0, defender, condition, from->GetValue2(cCondition::WEAPON_ELEMENT),
                                                     &damage->mDuration, abilities);
                        break;
                    case 7:
                        condition = cCondition::BLIND;
                        applied = RollSkillCondition(159, 0, defender, condition, from->GetValue2(cCondition::WEAPON_ELEMENT),
                                                     &damage->mDuration, abilities);
                        break;
                    case 8:
                        condition = cCondition::SLEEP;
                        applied = RollSkillCondition(173, 0, defender, condition, from->GetValue2(cCondition::WEAPON_ELEMENT),
                                                     &damage->mDuration, abilities);
                        break;
                }
                if (applied) {
                    damage->mCondition = condition;
                    damage->mFlags     = 1;
                }
            }
            damage->mCondition = GetWeaponCondition(attacker, defender, &damage->mDuration, damage->mCondition);
            if (damage->mCondition) {
                damage->mFlags = 1;
            }
        }
    }
    if (index == 0xff && !damage->mFlags) {
        int level = abilities->GetSkillLevel(90);
        if (level != 0xff && (damage->mType == 0 || damage->mType == 4)) {
            ItemType leftType, rightType;
            int leftId, rightId;
            inventory->GetEquippedItem(unit, SLOT_LEFT_HAND, &leftType, &leftId);
            inventory->GetEquippedItem(unit, SLOT_RIGHT_HAND, &rightType, &rightId);
            if (rightType == ITEM_KNIFE || leftType == ITEM_KNIFE || rightType == ITEM_KATAR) {
                u8 chance = database->GetSkill(90)->GetLevel(level - 1)->mValue;
                if ((u8) RandomRangeInclusive(0, 100) <= chance) {
                    damage->mFlags = 2;
                }
            }
        }
    }
    if (equipped) {
        int bonus = inventory->GetEquipmentBonus(unit, 114, false);
        if (bonus > 0 && amount > 0) {
            damage->mHpChange += amount * bonus / 100;
        }
        bonus = inventory->GetEquipmentBonus(unit, 115, false);
        if (bonus > 0 && amount > 0 && RandomRangeInclusive(0, 100) < bonus) {
            damage->mSpChange += amount * 5 / 100;
        }
        bonus = inventory->GetEquipmentBonus(unit, 116, false);
        if (bonus > 0 && fromStats->GetHp() > bonus && RandomRangeInclusive(0, 100) < 50) {
            damage->mHpChange -= bonus;
        }
        bonus = inventory->GetEquipmentBonus(unit, 117, false);
        if (bonus > 0 && RandomRangeInclusive(0, 100) < 50) {
            damage->mSpChange -= bonus;
        }
    }
    if (skill == 160 && amount > 0) {
        damage->mHpChange += database->GetSkill(skill)->GetLevel(GetSkillObject(skills, index)->mLevel)->mValue * amount / 100;
    }
    if (Multiplayer::IsActive() &&
        (skill == 183 || skill == 10 || skill == 15 || skill == 48 || skill == 58 || skill == 113 || skill == 131) &&
        defender->GetAppearance().mJob != 36) {
        cSkillObject *object     = &skills->mSkills[index];
        cSkillData::Level *level = database->GetSkill(skill)->GetLevel(object->mLevel);
        damage->mDistance        = 6;
        if (object->mCharge == 2) {
            damage->mDistance *= level->mChargedValue;
        } else {
            damage->mDistance *= level->mValue;
        }
        if (defender->GetAppearance().mSize == 1) {
            damage->mDistance *= 12;
        } else if (defender->GetAppearance().mSize == 3) {
            damage->mDistance *= 8;
        } else if (defender->GetAppearance().mSize == 4) {
            damage->mDistance *= 6;
        } else {
            damage->mDistance *= 10;
        }
        cAttack *volume = AttackManager::GetInstance()->GetAttack(attack);
        if (volume) {
            if (skill == 113 || skill == 131) {
                cVecFx32 origin    = volume->GetPosition();
                cVecFx32 position  = defender->GetPosition();
                damage->mDirection = FX_Atan2Idx(position.x - origin.x, position.z - origin.z);
            } else {
                damage->mDirection = volume->mDirection;
            }
        }
    }
    damage->mAmount = amount;
    return true;
}

bool cCharacterManager::CalcMagicDamage(u8 target, u8 source, u16 index, Damage *damage) {
    Inventory *inventory;
    SkillManager *skills;
    int amount;
    cCharacter *defender             = GetCharacter(target);
    cCharacter *attacker             = GetCharacter(source);
    CharacterStats *stats            = &defender->mStats;
    cCondition *conditions           = &stats->mConditions;
    cChrAbility *abilities           = &attacker->mAbilities;
    CharacterAppearance info         = defender->GetAppearance();
    CharacterAppearance::UnitId unit = info.mUnitId;
    bool equipped                    = unit >= 0 && unit <= 18;
    skills                           = SkillManager::GetInstance();
    cSkillDatabase *database         = cSkillDatabase::GetInstance();
    inventory                        = Inventory::GetInstance();
    cChrParam *params                = cChrParam::GetInstance();
    s16 skill;
    skill = GetSkillObject(skills, index)->mSkillId;
    if (equipped) {
        int chance = inventory->GetEquipmentBonus(unit, 133, false);
        if (RandomRangeInclusive(1, 100) <= chance) {
            damage->mType = 7;
            return false;
        }
    }
    amount      = RandomRangeInclusive(attacker->mStats.GetMinMagicAttack(), attacker->mStats.GetMaxMagicAttack());
    int defense = stats->GetMagicDefense();
    if (conditions->IsActive(cCondition::PETRIFY)) {
        defense += defense * params->mStoneMagicDefenseUp / 100;
    } else if (conditions->IsActive(cCondition::FREEZE)) {
        defense += defense * params->mFreezeMagicDefenseUp / 100;
    }
    int factor = 100 - defense;
    if (factor <= 1) {
        factor = 1;
    }
    amount           = amount * factor / 100;
    int intelligence = stats->GetInt();
    amount -= intelligence + stats->GetVit() / 2;
    amount = GetElementRate(database->GetSkill(skill)->GetElement(), attacker, &defender->mStats, info.mUnitId, equipped) *
             amount / 100;
    amount    = EquipmentRate(attacker, defender, &damage->mHpChange, &damage->mSpChange, false, true) * amount / 100;
    int scale = 100;
    if (index != 0xff) {
        scale = GetSkillObject(skills, index)->mPower;
    }
    amount = amount * scale / 100;
    if (skill == 28 && defender->mStats.mSettings.mElement == UnitSettings::ELEMENT_UNDEAD) {
        amount += database->GetSkill(skill)->GetLevel(GetSkillObject(skills, index)->mLevel)->mValue2 * amount / 100;
    }
    int rate = GetDamageRate(attacker, defender, amount, true, index);
    if (!rate) {
        damage->mType = 7;
        return false;
    }
    amount = amount * rate / 100;
    if (amount > 0) {
        damage->mType   = defender->GetAppearance().mKind == CharacterAppearance::KIND_PLAYER ? 1 : 0;
        damage->mAmount = amount;
    } else {
        damage->mType = 7;
        return false;
    }
    u8 level           = GetSkillObject(skills, index)->mLevel;
    damage->mCondition = database->GetSkill(skill)->GetCondition();
    if (RollSkillCondition((s32) skill, level, defender, damage->mCondition, GetSkillObject(skills, index)->mConditionRate,
                           &damage->mDuration, abilities)) {
        damage->mFlags = 1;
    }
    return true;
}

void cCharacterManager::GetWeaponElements(int *right, int *left, u8 slot) {
    cCharacter *character  = GetCharacter(slot);
    CharacterStats *stats  = &character->mStats;
    cCondition *conditions = &stats->mConditions;
    int unit               = character->GetAppearance().mUnitId;
    int equipped           = unit >= 0 && unit <= 18 ? 1 : 0;
    if (conditions->IsActive(cCondition::WEAPON_ELEMENT)) {
        int value = conditions->GetValue(cCondition::WEAPON_ELEMENT);
        *right    = value;
        *left     = value;
        return;
    }
    if (equipped) {
        Equipment main = *Inventory::GetInstance()->GetEquippedData(unit, SLOT_RIGHT_HAND);
        *right         = main.mType ? cItemDatabase::GetInstance()->GetItem((ItemType) main.mType, main.mId)->GetElement() : 0;
        Equipment sub  = *Inventory::GetInstance()->GetEquippedData(unit, SLOT_LEFT_HAND);
        if (sub.mType && sub.mType >= ITEM_KNIFE && sub.mType <= ITEM_ARROW) {
            *left = cItemDatabase::GetInstance()->GetItem((ItemType) sub.mType, sub.mId)->GetElement();
        }
        if (sub.mType == ITEM_ARROW) {
            if (*right != 6) {
                *right = *left;
            }
            *left = 10;
        }
    } else {
        *right = stats->mSettings.mElement;
    }
}

bool cCharacterManager::IgnoresDefense(cCharacter *attacker, cCharacter *defender) {
    bool ignore = false;
    int unit    = attacker->GetAppearance().mUnitId;
    if (unit >= 0 && unit <= 18) {
        switch (defender->mStats.mSettings.mRace) {
            case UnitSettings::RACE_DEMON:
                if (Inventory::GetInstance()->GetEquipmentBonus(unit, 122, false) > 0) {
                    ignore = true;
                }
                break;
            case UnitSettings::RACE_PLANT:
                if (Inventory::GetInstance()->GetEquipmentBonus(unit, 123, false) > 0) {
                    ignore = true;
                }
                break;
            case UnitSettings::RACE_BRUTE:
                if (Inventory::GetInstance()->GetEquipmentBonus(unit, 124, false) > 0) {
                    ignore = true;
                }
                break;
            case UnitSettings::RACE_DEMI_HUMAN:
                if (Inventory::GetInstance()->GetEquipmentBonus(unit, 125, false) > 0) {
                    ignore = true;
                }
                break;
            case UnitSettings::RACE_DRAGON:
                if (Inventory::GetInstance()->GetEquipmentBonus(unit, 126, false) > 0) {
                    ignore = true;
                }
                break;
        }
        if (defender->mStats.mSettings.mElement == UnitSettings::ELEMENT_UNDEAD &&
            Inventory::GetInstance()->GetEquipmentBonus(unit, 121, false) > 0) {
            ignore = true;
        }
    }
    return ignore;
}

void cCharacterManager::AdjustElementRates(ElementRates *rates, u16 unit) {
    if (unit <= 18) {
        if (Inventory::GetInstance()->GetEquipmentBonus(unit, 128, false)) {
            rates->mValues[1] -= 80;
            rates->mValues[3] += 80;
        } else if (Inventory::GetInstance()->GetEquipmentBonus(unit, 129, false)) {
            rates->mValues[3] -= 80;
            rates->mValues[1] += 80;
        } else if (Inventory::GetInstance()->GetEquipmentBonus(unit, 130, false)) {
            rates->mValues[4] -= 80;
            rates->mValues[2] += 80;
        } else if (Inventory::GetInstance()->GetEquipmentBonus(unit, 131, false)) {
            rates->mValues[2] -= 80;
            rates->mValues[4] += 80;
        }
    }
}

static inline void CopyRates(ElementRates &dst, const ElementRates &src) {
    dst.mValues[0] = src.mValues[0];
    dst.mValues[1] = src.mValues[1];
    dst.mValues[2] = src.mValues[2];
    dst.mValues[3] = src.mValues[3];
    dst.mValues[4] = src.mValues[4];
    dst.mValues[5] = src.mValues[5];
    dst.mValues[6] = src.mValues[6];
    dst.mValues[7] = src.mValues[7];
    dst.mValues[8] = src.mValues[8];
    dst.mValues[9] = src.mValues[9];
}

int cCharacterManager::GetElementRate(int element, cCharacter *attacker, CharacterStats *target,
                                      CharacterAppearance::UnitId unit, bool equipped) {
    int source;
    cChrParam *params      = cChrParam::GetInstance();
    Inventory *inventory   = Inventory::GetInstance();
    cChrAbility *abilities = &attacker->mAbilities;
    cCondition *conditions = &target->mConditions;
    source                 = attacker->GetAppearance().mUnitId;
    ElementRates rates     = target->mSettings.mElementRates;
    if (conditions->IsActive(cCondition::UNDEAD)) {
        const ElementRates *row = &params->mConditionRates[0].mElement;
        CopyRates(rates, *row);
    } else if (conditions->IsActive(cCondition::FREEZE)) {
        int index               = 1;
        const ElementRates *row = &params->mConditionRates[index].mElement;
        CopyRates(rates, *row);
    } else if (conditions->IsActive(cCondition::PETRIFY)) {
        int index               = 2;
        const ElementRates *row = &params->mConditionRates[index].mElement;
        CopyRates(rates, *row);
    } else if (equipped) {
        AdjustElementRates(&rates, unit);
    }
    int rate = params->GetElementRate(element, rates);
    rate += SkillManager::GetInstance()->GetElementBonus(element);
    if (element == 3 || element == 0) {
        int level = abilities->GetSkillLevel(119);
        if (level != 0xff) {
            rate -= cSkillDatabase::GetInstance()->GetSkill(119)->GetLevel(level - 1)->mValue;
        }
    }
    if (source >= 0 && source <= 18) {
        if (element == 1) {
            rate += inventory->GetEquipmentBonus(source, 96, false);
        }
        if (element == 6) {
            rate += inventory->GetEquipmentBonus(source, 97, false);
        }
    }
    return rate;
}

int cCharacterManager::GetWeaponBonus(u8 source) {
    if (source >= 3) {
        return 0;
    }
    cCharacter *character  = GetCharacter(source);
    cChrAbility *abilities = &character->mAbilities;
    int unit               = character->GetAppearance().mUnitId;
    int bonus              = 0;
    ItemType left, right;
    int leftId, rightId;
    Inventory::GetInstance()->GetEquippedItem(unit, SLOT_LEFT_HAND, &left, &leftId);
    Inventory::GetInstance()->GetEquippedItem(unit, SLOT_RIGHT_HAND, &right, &rightId);
    switch (right) {
        case ITEM_KNIFE:
        case ITEM_1H_SWORD: {
            int level = abilities->GetSkillLevel(0);
            if (level != 0xff) {
                bonus = cSkillDatabase::GetInstance()->GetSkill(0)->GetLevel(level - 1)->mValue;
            }
        }
            {
                int level = abilities->GetSkillLevel(152);
                if (level != 0xff) {
                    bonus = cSkillDatabase::GetInstance()->GetSkill(152)->GetLevel(level - 1)->mValue;
                }
            }
            break;
        case ITEM_2H_SWORD: {
            int level = abilities->GetSkillLevel(1);
            if (level != 0xff) {
                bonus = cSkillDatabase::GetInstance()->GetSkill(1)->GetLevel(level - 1)->mValue;
            }
        }
            {
                int level = abilities->GetSkillLevel(153);
                if (level != 0xff) {
                    bonus = cSkillDatabase::GetInstance()->GetSkill(153)->GetLevel(level - 1)->mValue;
                }
            }
            break;
        case ITEM_1H_SPEAR:
        case ITEM_2H_SPEAR: {
            int level = abilities->GetSkillLevel(8);
            if (level != 0xff) {
                bonus = cSkillDatabase::GetInstance()->GetSkill(8)->GetLevel(level - 1)->mValue;
            }
        } break;
        case ITEM_CLUB: {
            int level = abilities->GetSkillLevel(76);
            if (level != 0xff) {
                bonus = cSkillDatabase::GetInstance()->GetSkill(76)->GetLevel(level - 1)->mValue;
            }
        } break;
        case ITEM_KATAR: {
            int level = abilities->GetSkillLevel(99);
            if (level != 0xff) {
                bonus = cSkillDatabase::GetInstance()->GetSkill(99)->GetLevel(level - 1)->mValue;
            }
        } break;
        case ITEM_TYPE_COUNT: {
            int level = abilities->GetSkillLevel(128);
            if (level != 0xff) {
                bonus = cSkillDatabase::GetInstance()->GetSkill(128)->GetLevel(level - 1)->mValue2;
            }
        } break;
        case ITEM_1H_AX:
        case ITEM_2H_AX: {
            int level = abilities->GetSkillLevel(154);
            if (level != 0xff) {
                bonus = cSkillDatabase::GetInstance()->GetSkill(154)->GetLevel(level - 1)->mValue;
            }
        } break;
    }
    return bonus;
}

int cCharacterManager::GetAttackBonus(u8 source, u8 target) {
    if (source >= 3) {
        return 0;
    }
    cCharacter *attacker   = GetCharacter(source);
    cCharacter *defender   = GetCharacter(target);
    cChrAbility *abilities = &attacker->mAbilities;
    int bonus              = 0;
    switch (defender->mStats.mSettings.mRace) {
        case UnitSettings::RACE_INSECT:
        case UnitSettings::RACE_BRUTE: {
            int level = abilities->GetSkillLevel(49);
            if (level != 0xff) {
                bonus = cSkillDatabase::GetInstance()->GetSkill(49)->GetLevel(level - 1)->mValue;
            }
        } break;
        case UnitSettings::RACE_DEMON:
        case UnitSettings::RACE_UNDEAD: {
            int level = abilities->GetSkillLevel(66);
            if (level != 0xff) {
                bonus = cSkillDatabase::GetInstance()->GetSkill(66)->GetLevel(level - 1)->mValue;
            }
        } break;
    }
    return bonus;
}

int cCharacterManager::GetDefenseBonus(u8 source, u8 target) {
    if (target >= 3) {
        return 0;
    }
    cCharacter *attacker   = GetCharacter(source);
    cCharacter *defender   = GetCharacter(target);
    cChrAbility *abilities = &defender->mAbilities;
    int bonus              = 0;
    switch (attacker->mStats.mSettings.mRace) {
        case UnitSettings::RACE_DEMON:
        case UnitSettings::RACE_UNDEAD: {
            int level = abilities->GetSkillLevel(65);
            if (level != 0xff) {
                bonus = cSkillDatabase::GetInstance()->GetSkill(65)->GetLevel(level - 1)->mValue;
            }
        } break;
    }
    return bonus;
}

static inline int DurationFactor(int resistance) {
    int factor = 100 - resistance;
    if (factor < 0) {
        factor = 0;
    }
    return factor;
}

bool cCharacterManager::RollSkillCondition(s32 skill, u8 level, cCharacter *target, s32 condition, u16 rate, s32 *duration,
                                           cChrAbility *abilities) {
    if (!condition) {
        return false;
    }
    cSkillData::Level *data = cSkillDatabase::GetInstance()->GetSkill(skill)->GetLevel(level);
    int chance              = rate;
    if (skill == 3) {
        int rank = abilities->GetSkillLevel(6);
        if (rank != 0xff) {
            chance = cSkillDatabase::GetInstance()->GetSkill(6)->GetLevel(rank - 1)->mValue;
        }
    }
    if (!chance) {
        return false;
    }
    u8 unit;
    int dex, mdef, intelligence, vit;
    CharacterStats *stats = &target->mStats;
    unit                  = target->GetAppearance().mUnitId;
    if ((stats->mSettings.mEnemyFlags & 16) && condition <= cCondition::LAST_AILMENT) {
        return false;
    }
    vit          = stats->GetVit();
    u16 luk      = stats->GetLuk();
    intelligence = stats->GetInt();
    mdef         = stats->GetMagicDefense();
    dex          = stats->GetDex();
    int agi      = stats->GetAgi();
    switch (condition) {
        case cCondition::POISON:
            *duration = 600 * DurationFactor(vit);
            *duration /= 100;
            return RollCondition(unit, cCondition::POISON, chance, vit, *duration, luk);
        case cCondition::SILENCE:
            *duration = 300 * DurationFactor(luk);
            *duration /= 100;
            return RollCondition(unit, cCondition::SILENCE, chance, luk, *duration, luk);
        case cCondition::STUN:
            *duration = 30 * DurationFactor(vit);
            *duration /= 100;
            return RollCondition(unit, cCondition::STUN, chance, vit, *duration, luk);
        case cCondition::CURSE:
            *duration = 300 * DurationFactor(luk);
            *duration /= 100;
            return RollCondition(unit, cCondition::CURSE, chance, luk, *duration, luk);
        case cCondition::SLEEP:
            *duration = 300 * DurationFactor(intelligence);
            *duration /= 100;
            return RollCondition(unit, cCondition::SLEEP, chance, intelligence, *duration, luk);
        case cCondition::PETRIFY:
            *duration = (340 - mdef) / 2;
            return RollCondition(unit, cCondition::PETRIFY, chance, mdef, *duration, luk);
        case cCondition::FREEZE:
            if (skill == 53) {
                return false;
            }
            *duration = data->mConditionDuration / 60;
            *duration = *duration * 10 * DurationFactor(mdef);
            *duration /= 100;
            return RollCondition(unit, cCondition::FREEZE, chance, mdef, *duration, luk);
        case cCondition::CONFUSION:
            *duration = 300 * DurationFactor(intelligence);
            *duration /= 100;
            return RollCondition(unit, cCondition::CONFUSION, chance, intelligence, *duration, luk);
        case cCondition::BLIND:
            *duration = 300 * DurationFactor(dex);
            *duration /= 100;
            return RollCondition(unit, cCondition::BLIND, chance, dex, *duration, luk);
        case cCondition::UNDEAD:
            *duration = 300 * DurationFactor(vit);
            *duration /= 100;
            return RollCondition(unit, cCondition::UNDEAD, chance, vit, *duration, luk);
        case cCondition::ANKLE_SNARE:
            *duration = data->mConditionDuration / 6 - agi;
            if (*duration < 10) {
                *duration = 10;
            }
            return true;
        default:
            *duration = data->mConditionDuration / 6;
            return true;
    }
}

int cCharacterManager::GetWeaponCondition(cCharacter *attacker, cCharacter *target, int *duration, int condition) {
    u8 unit;
    int source;
    int dex, vit, intelligence, mdef;
    source = attacker->GetAppearance().mUnitId;
    if (source < 0 || source > 18) {
        return 0;
    }
    const u8 priorities[11] = {0, 4, 1, 3, 5, 2, 6, 7, 9, 10, 8};
    u32 priority            = 0;
    if (condition <= cCondition::LAST_AILMENT) {
        priority = priorities[condition];
    }
    CharacterStats *stats = &target->mStats;
    unit                  = target->GetAppearance().mUnitId;
    if (stats->mSettings.mEnemyFlags & 16) {
        return 0;
    }
    vit          = stats->GetVit();
    u16 luk      = stats->GetLuk();
    intelligence = stats->GetInt();
    mdef         = stats->GetMagicDefense();
    dex          = stats->GetDex();
    int chance;
    chance = Inventory::GetInstance()->GetEquipmentBonus(source, 58, false);
    if (chance > 0) {
        *duration = 30 * DurationFactor(vit);
        *duration /= 100;
        if (RollCondition(unit, cCondition::STUN, chance, vit, *duration, luk)) {
            return 9;
        }
    }
    if (priority > priorities[8]) {
        return condition;
    }
    chance = Inventory::GetInstance()->GetEquipmentBonus(source, 57, false);
    if (chance > 0) {
        *duration = 10;
        *duration = *duration * 10 * DurationFactor(mdef);
        *duration /= 100;
        if (RollCondition(unit, cCondition::FREEZE, chance, mdef, *duration, luk)) {
            return 8;
        }
    }
    if (priority > priorities[10]) {
        return condition;
    }
    chance = Inventory::GetInstance()->GetEquipmentBonus(source, 59, false);
    if (chance > 0) {
        *duration = 300 * DurationFactor(intelligence);
        *duration /= 100;
        if (RollCondition(unit, cCondition::SLEEP, chance, intelligence, *duration, luk)) {
            return 10;
        }
    }
    if (priority > priorities[7]) {
        return condition;
    }
    chance = Inventory::GetInstance()->GetEquipmentBonus(source, 56, false);
    if (chance > 0) {
        *duration = 170 * mdef;
        *duration /= 20;
        if (RollCondition(unit, cCondition::PETRIFY, chance, mdef, *duration, luk)) {
            return 7;
        }
    }
    if (priority > priorities[6]) {
        return condition;
    }
    chance = Inventory::GetInstance()->GetEquipmentBonus(source, 55, false);
    if (chance > 0) {
        *duration = 300 * DurationFactor(vit);
        *duration /= 100;
        if (RollCondition(unit, cCondition::UNDEAD, chance, vit, *duration, luk)) {
            return 6;
        }
    }
    if (priority > priorities[4]) {
        return condition;
    }
    chance = Inventory::GetInstance()->GetEquipmentBonus(source, 53, false);
    if (chance > 0) {
        *duration = 300 * DurationFactor(luk);
        *duration /= 100;
        if (RollCondition(unit, cCondition::CURSE, chance, luk, *duration, luk)) {
            return 4;
        }
    }
    if (priority > priorities[1]) {
        return condition;
    }
    chance = Inventory::GetInstance()->GetEquipmentBonus(source, 50, false);
    if (chance > 0) {
        *duration = 600 * DurationFactor(vit);
        *duration /= 100;
        if (RollCondition(unit, cCondition::POISON, chance, vit, *duration, luk)) {
            return 1;
        }
    }
    if (priority > priorities[3]) {
        return condition;
    }
    chance = Inventory::GetInstance()->GetEquipmentBonus(source, 52, false);
    if (chance > 0) {
        *duration = 300 * DurationFactor(dex);
        *duration /= 100;
        if (RollCondition(unit, cCondition::BLIND, chance, dex, *duration, luk)) {
            return 3;
        }
    }
    if (priority > priorities[5]) {
        return condition;
    }
    chance = Inventory::GetInstance()->GetEquipmentBonus(source, 54, false);
    if (chance > 0) {
        *duration = 300 * DurationFactor(intelligence);
        *duration /= 100;
        if (RollCondition(unit, cCondition::CONFUSION, chance, intelligence, *duration, luk)) {
            return 5;
        }
    }
    if (priority > priorities[2]) {
        return condition;
    }
    chance = Inventory::GetInstance()->GetEquipmentBonus(source, 51, false);
    if (chance > 0) {
        *duration = 300 * DurationFactor(luk);
        *duration /= 100;
        if (RollCondition(unit, cCondition::SILENCE, chance, luk, *duration, luk)) {
            return 2;
        }
    }
    return 0;
}

bool cCharacterManager::RollCondition(u8 unit, int condition, int rate, int resistance, int duration, u16 luck) {
    if (condition < cCondition::FIRST_AILMENT || condition > cCondition::LAST_AILMENT || resistance >= 100 || duration <= 0) {
        return false;
    }
    int bonus = 0;
    if (unit <= 18) {
        switch (condition) {
            case cCondition::POISON:
                bonus += Inventory::GetInstance()->GetEquipmentBonus(unit, 60, false);
                break;
            case cCondition::SILENCE:
                bonus += Inventory::GetInstance()->GetEquipmentBonus(unit, 61, false);
                bonus += Inventory::GetInstance()->GetEquipmentBonus(unit, 103, false);
                break;
            case cCondition::STUN:
                bonus += Inventory::GetInstance()->GetEquipmentBonus(unit, 68, false);
                bonus += Inventory::GetInstance()->GetEquipmentBonus(unit, 103, false);
                bonus += Inventory::GetInstance()->GetEquipmentBonus(unit, 130, false);
                break;
            case cCondition::CURSE:
                bonus += Inventory::GetInstance()->GetEquipmentBonus(unit, 63, false);
                break;
            case cCondition::SLEEP:
                bonus += Inventory::GetInstance()->GetEquipmentBonus(unit, 69, false);
                bonus += Inventory::GetInstance()->GetEquipmentBonus(unit, 103, false);
                bonus += Inventory::GetInstance()->GetEquipmentBonus(unit, 131, false);
                break;
            case cCondition::PETRIFY:
                bonus += Inventory::GetInstance()->GetEquipmentBonus(unit, 66, false);
                bonus += Inventory::GetInstance()->GetEquipmentBonus(unit, 103, false);
                bonus += Inventory::GetInstance()->GetEquipmentBonus(unit, 129, false);
                break;
            case cCondition::FREEZE:
                bonus += Inventory::GetInstance()->GetEquipmentBonus(unit, 67, false);
                bonus += Inventory::GetInstance()->GetEquipmentBonus(unit, 128, false);
                break;
            case cCondition::CONFUSION:
                bonus += Inventory::GetInstance()->GetEquipmentBonus(unit, 64, false);
                break;
            case cCondition::BLIND:
                bonus += Inventory::GetInstance()->GetEquipmentBonus(unit, 62, false);
                break;
            case cCondition::UNDEAD:
                bonus += Inventory::GetInstance()->GetEquipmentBonus(unit, 65, false);
                break;
        }
    }
    rate = rate * (100 - resistance) / 100;
    rate -= (FX_MulInline(FX32_CONST(luck), FX32_CONST(0.2)) >> FX32_SHIFT);
    rate -= bonus;
    if (rate < 0) {
        rate = 0;
    }
    return rate >= (u8) RandomRangeInclusive(1, 100);
}

int cCharacterManager::GetDamageRate(cCharacter *attacker, cCharacter *target, int amount, bool magic, u16 index) {
    bool melee, valid;
    int rate               = 100;
    CharacterStats *source = &attacker->mStats;
    CharacterStats *dest   = &target->mStats;
    cCondition *from       = &source->mConditions;
    cCondition *to         = &dest->mConditions;
    if (to->IsActive(cCondition::CELESTIAL_HEAT)) {
        int type = source->mSettings.mCelestialType;
        if (type == to->GetValue2(cCondition::CELESTIAL_HEAT)) {
            rate -= to->GetValue(cCondition::CELESTIAL_HEAT);
        }
    }
    if (from->IsActive(cCondition::CELESTIAL_WRATH)) {
        int type = dest->mSettings.mCelestialType;
        if (type == from->GetValue2(cCondition::CELESTIAL_WRATH)) {
            rate += from->GetValue(cCondition::CELESTIAL_WRATH);
        }
    }
    if (to->IsActive(cCondition::LEX_AETERNA)) {
        rate *= 2;
        to->RequestRemoval(cCondition::LEX_AETERNA);
    }
    if (!magic) {
        if (to->IsActive(cCondition::ENERGY_COAT)) {
            int maximum = target->mStats.mBase.mMaxSp;
            int sp      = to->GetValue2(cCondition::ENERGY_COAT) * maximum / 1000;
            if (target->mStats.mBase.mSp >= sp) {
                target->mStats.AddSp(-sp);
                rate -= to->GetValue(cCondition::ENERGY_COAT);
            } else {
                to->RequestRemoval(cCondition::ENERGY_COAT);
            }
        }
        melee = true;
        if (index != 0xff) {
            int skill        = SkillManager::GetInstance()->mSkills[index].mSkillId;
            cSkillData *data = cSkillDatabase::GetInstance()->mSkills;
            if (data[skill].GetExecutionType() == cSkillData::EXECUTION_SHOT ||
                data[skill].GetExecutionType() == cSkillData::EXECUTION_BLITZ_BEAT) {
                melee = false;
            }
        } else if (attacker->mAppearance.mWeaponType == 4) {
            melee = false;
        }
        if (to->IsActive(cCondition::SAFETY_WALL) && melee) {
            return 0;
        }
        if (to->IsActive(cCondition::PNEUMA) && !melee) {
            return 0;
        }
        if (to->IsActive(cCondition::STEALTH)) {
            valid = false;
            if (index != 0xff) {
                int skill        = SkillManager::GetInstance()->mSkills[index].mSkillId;
                cSkillData *data = cSkillDatabase::GetInstance()->mSkills;
                if (data[skill].GetElement() == 2) {
                    valid = true;
                }
                if (data[skill].GetExecutionType() == cSkillData::EXECUTION_REVEAL_HIDDEN) {
                    valid = true;
                }
                if (skill == 113) {
                    valid = true;
                }
            } else if (source->mSettings.mRace == UnitSettings::RACE_DEMON ||
                       source->mSettings.mRace == UnitSettings::RACE_INSECT || (source->mSettings.mEnemyFlags & 16)) {
                valid = true;
            }
            if (!valid) {
                return 0;
            }
        }
        if (to->IsActive(cCondition::KYRIE_ELEISON)) {
            rate = 0;
        }
    } else if (to->IsActive(cCondition::STEALTH)) {
        int unit = target->GetAppearance().mUnitId;
        if (unit >= 0 && unit <= 18 && Inventory::GetInstance()->GetEquipmentBonus(unit, 133, false) > 0) {
            return 0;
        }
        int skill        = SkillManager::GetInstance()->mSkills[index].mSkillId;
        cSkillData *data = cSkillDatabase::GetInstance()->mSkills;
        if (data[skill].GetElement() != 2 && data[skill].GetExecutionType() != cSkillData::EXECUTION_REVEAL_HIDDEN) {
            rate = 0;
        }
    }
    return rate;
}

int cCharacterManager::EquipmentRate(cCharacter *attacker, cCharacter *target, int *hp, int *sp, bool hit, bool magic) {
    int rate             = 100;
    CharacterStats *from = &attacker->mStats;
    CharacterStats *to   = &target->mStats;
    int source           = attacker->GetAppearance().mUnitId;
    int unit             = target->GetAppearance().mUnitId;
    Inventory *inventory = Inventory::GetInstance();
    if (source >= 0 && source <= 18) {
        switch (target->mStats.mSettings.mElement) {
            case 0:
                rate += inventory->GetEquipmentBonus(source, 3, false);
                break;
            case 1:
                rate += inventory->GetEquipmentBonus(source, 4, false);
                rate += inventory->GetEquipmentBonus(source, 100, false);
                break;
            case 2:
                rate += inventory->GetEquipmentBonus(source, 5, false);
                rate += inventory->GetEquipmentBonus(source, 100, false);
                break;
            case 3:
                rate += inventory->GetEquipmentBonus(source, 6, false);
                rate += inventory->GetEquipmentBonus(source, 100, false);
                break;
            case 4:
                rate += inventory->GetEquipmentBonus(source, 7, false);
                rate += inventory->GetEquipmentBonus(source, 100, false);
                break;
            case 5:
                rate += inventory->GetEquipmentBonus(source, 8, false);
                break;
            case 6:
                rate += inventory->GetEquipmentBonus(source, 9, false);
                break;
            case 7:
                rate += inventory->GetEquipmentBonus(source, 10, false);
                break;
            case 8:
                rate += inventory->GetEquipmentBonus(source, 11, false);
                break;
            case 9:
                rate += inventory->GetEquipmentBonus(source, 12, false);
                break;
        }
        *hp = 0;
        *sp = 0;
        if (!magic) {
            if (hit) {
                *sp = inventory->GetEquipmentBonus(source, 104, false);
            }
            if (RandomRangeInclusive(1, 100) <= 5) {
                int bonus = inventory->GetEquipmentBonus(source, 118, false);
                *hp += attacker->mStats.GetMaxHp() * bonus / 100;
            }
        }
        switch (target->mStats.mSettings.mRace) {
            case UnitSettings::RACE_DEMON:
                rate += inventory->GetEquipmentBonus(source, 13, false);
                if (!magic) {
                    if (RandomRangeInclusive(1, 100) <= inventory->GetEquipmentBonus(source, 111, false)) {
                        rate += 100;
                    }
                    if (hit) {
                        *sp += inventory->GetEquipmentBonus(source, 105, false);
                    }
                }
                break;
            case UnitSettings::RACE_FISH:
                rate += inventory->GetEquipmentBonus(source, 14, false);
                if (!magic) {
                    if (hit) {
                        *sp += inventory->GetEquipmentBonus(source, 106, false);
                    }
                }
                break;
            case UnitSettings::RACE_INSECT:
                rate += inventory->GetEquipmentBonus(source, 15, false);
                break;
            case UnitSettings::RACE_PLANT:
                rate += inventory->GetEquipmentBonus(source, 16, false);
                if (!magic) {
                    if (hit) {
                        *sp += inventory->GetEquipmentBonus(source, 106, false);
                    }
                }
                break;
            case UnitSettings::RACE_BRUTE:
                rate += inventory->GetEquipmentBonus(source, 17, false);
                if (!magic) {
                    if (RandomRangeInclusive(1, 100) <= inventory->GetEquipmentBonus(source, 112, false)) {
                        rate += 100;
                    }
                }
                break;
            case UnitSettings::RACE_DEMI_HUMAN:
                rate += inventory->GetEquipmentBonus(source, 18, false);
                if (!magic) {
                    if (RandomRangeInclusive(1, 100) <= inventory->GetEquipmentBonus(source, 113, false)) {
                        rate += 100;
                    }
                    if (hit) {
                        *sp += inventory->GetEquipmentBonus(source, 107, false);
                    }
                }
                break;
            case UnitSettings::RACE_UNDEAD:
                rate += inventory->GetEquipmentBonus(source, 19, false);
                if (!magic) {
                    if (RandomRangeInclusive(1, 100) <= inventory->GetEquipmentBonus(source, 110, false)) {
                        rate += 100;
                    }
                    if (hit) {
                        *sp += inventory->GetEquipmentBonus(source, 108, false);
                    }
                }
                break;
            case UnitSettings::RACE_FORMLESS:
                rate += inventory->GetEquipmentBonus(source, 20, false);
                break;
            case UnitSettings::RACE_DRAGON:
                rate += inventory->GetEquipmentBonus(source, 21, false);
                if (!magic) {
                    if (hit) {
                        *sp += inventory->GetEquipmentBonus(source, 109, false);
                    }
                }
                break;
        }
        switch (target->GetAppearance().mSize) {
            case 1:
                rate += inventory->GetEquipmentBonus(source, 22, false);
                break;
            case 0:
            case 2:
            case 5:
                rate += inventory->GetEquipmentBonus(source, 23, false);
                break;
            case 3:
            case 4:
                rate += inventory->GetEquipmentBonus(source, 24, false);
                break;
        }
        if (to->mSettings.mEnemyFlags & 16) {
            rate += inventory->GetEquipmentBonus(source, 25, false);
        } else {
            rate += inventory->GetEquipmentBonus(source, 26, false);
        }
        // Original bug: both tests read the same field, so the bonus of the Girl's Diary against the Bongun (enemy 44) never
        // applies.
        if (target->GetAppearance().mJob == 1 && target->GetAppearance().mJob == 44) {
            rate += inventory->GetEquipmentBonus(source, 99, false);
        }
    }
    if (unit >= 0 && unit <= 18) {
        switch (attacker->mStats.mSettings.mElement) {
            case 0:
                rate += inventory->GetEquipmentBonus(unit, 27, false);
                break;
            case 1:
                rate += inventory->GetEquipmentBonus(unit, 28, false);
                break;
            case 2:
                rate += inventory->GetEquipmentBonus(unit, 29, false);
                break;
            case 3:
                rate += inventory->GetEquipmentBonus(unit, 30, false);
                break;
            case 4:
                rate += inventory->GetEquipmentBonus(unit, 31, false);
                break;
            case 5:
                rate += inventory->GetEquipmentBonus(unit, 32, false);
                break;
            case 6:
                rate += inventory->GetEquipmentBonus(unit, 33, false);
                break;
            case 7:
                rate += inventory->GetEquipmentBonus(unit, 34, false);
                break;
            case 8:
                rate += inventory->GetEquipmentBonus(unit, 35, false);
                break;
            case 9:
                rate += inventory->GetEquipmentBonus(unit, 36, false);
                break;
        }
        switch (attacker->mStats.mSettings.mRace) {
            case UnitSettings::RACE_DEMON:
                rate += inventory->GetEquipmentBonus(unit, 37, false);
                break;
            case UnitSettings::RACE_FISH:
                rate += inventory->GetEquipmentBonus(unit, 38, false);
                break;
            case UnitSettings::RACE_INSECT:
                rate += inventory->GetEquipmentBonus(unit, 39, false);
                break;
            case UnitSettings::RACE_PLANT:
                rate += inventory->GetEquipmentBonus(unit, 40, false);
                break;
            case UnitSettings::RACE_BRUTE:
                rate += inventory->GetEquipmentBonus(unit, 41, false);
                break;
            case UnitSettings::RACE_DEMI_HUMAN:
                rate += inventory->GetEquipmentBonus(unit, 42, false);
                break;
            case UnitSettings::RACE_UNDEAD:
                rate += inventory->GetEquipmentBonus(unit, 43, false);
                break;
            case UnitSettings::RACE_FORMLESS:
                rate += inventory->GetEquipmentBonus(unit, 44, false);
                break;
            case UnitSettings::RACE_DRAGON:
                rate += inventory->GetEquipmentBonus(unit, 45, false);
                break;
        }
        if (from->mSettings.mEnemyFlags & 16) {
            rate += inventory->GetEquipmentBonus(unit, 46, false);
        } else {
            rate += inventory->GetEquipmentBonus(unit, 47, false);
        }
    }
    return rate;
}

void cCharacterManager::SendEvent(u8 source, u8 target, s32 type, s32 flags, s16 amount, u16 direction, u16 distance,
                                  s16 condition, s16 duration, s16 hp, s16 sp) {
    bool send = false;
    if (Multiplayer::IsActive()) {
        if (!Multiplayer::GetLocalPlayerId()) {
            if (source == Multiplayer::GetLocalPlayerId() || source >= 3) {
                send = true;
            }
        } else if (source == Multiplayer::GetLocalPlayerId()) {
            send = true;
        }
    } else {
        send = true;
    }
    if (send) {
        u8 sequence = 0;
        if (Multiplayer::IsActive()) {
            Multiplayer *multi = Multiplayer::GetInstance();
            sequence           = multi->GetEventSequence();
            multi->AddEvent(source, target, type, flags, amount, direction, distance, condition, duration, hp, sp);
        }
        Network::GetInstance()->SendEvent(sequence, source, target, type, flags, amount, direction, distance, condition,
                                          duration, hp, sp);
    }
}

void cCharacterManager::ApplyEvent(u8 source, u8 target, s32 type, s32 flags, s16 amount, s16 condition, s16 duration, s16 hp,
                                   s16 sp) {
    if (CAdvManager::GetInstance()->mScript->IsRunning() || FadeManager::GetInstance()->mFading || GetGameData()->mMode == 6 ||
        GetGameData()->GetDungeonSyncPhase()) {
        return;
    }
    s16 offset = 0;
    bool hit;
    int i;
    GameData *game;
    CharacterStats *stats;
    game                 = gGameData;
    cCharacter *defender = GetCharacter(target);
    if (!defender) {
        return;
    }
    stats                = &defender->mStats;
    cAction *action      = dynamic_cast<cAction *>(defender);
    cCharacter *attacker = GetCharacter(source);
    if (!attacker) {
        return;
    }
    cAction *sourceAction = dynamic_cast<cAction *>(attacker);
    hit                   = false;
    if (target >= 3) {
        stats->mGaugeTime = FX32_CONST(45);
    }
    if (flags == 9) {
        stats->mConditions.Add(condition, FX32_CONST(60 * duration / 10), 0, 0);
        MenuManager::GetInstance()->mSubMenu->mRedraw = true;
        return;
    }
    if (type < 6) {
        if (target < 3 && !MenuManager::GetInstance()->mSubMenu->mMenuId) {
            u8 slot            = defender->mId;
            MenuManager *menus = MenuManager::GetInstance();
            static_cast<cFieldMenuMap *>(menus->mSubMenu)->SetHitTimer(slot, 30);
        }
        if (type != 7) {
            if (defender->GetAppearance().mJob == 80) {
                cAction *first  = static_cast<cAction *>(FindEnemy(84));
                cAction *second = static_cast<cAction *>(FindEnemy(85));
                if (!first->mPart.mState) {
                    first->SetPartState(7);
                }
                if (!second->mPart.mState) {
                    second->SetPartState(7);
                }
            }
            cCondition *conditions = &stats->mConditions;
            conditions->RequestRemoval(cCondition::CONFUSION);
            conditions->RequestRemoval(cCondition::SLEEP);
            conditions->RequestRemoval(cCondition::PETRIFY);
            conditions->RequestRemoval(cCondition::FREEZE);
            conditions->RequestRemoval(cCondition::STEALTH);
            conditions->RequestRemoval(cCondition::AUTO_COUNTER);
        }
        stats->AddHp(-amount);
        if (action && attacker->GetAppearance().mKind == CharacterAppearance::KIND_PLAYER) {
            action->AddThreat(attacker->mId, FX32_CONST(amount));
            action->mThreatTimer = 150;
        }
        if (sourceAction && attacker->GetAppearance().mKind == CharacterAppearance::KIND_ENEMY) {
            sourceAction->AddThreat(defender->mId, FX32_CONST(-amount));
        }
        hit = true;
    } else if (defender->GetAppearance().mKind == CharacterAppearance::KIND_ENEMY) {
        action->AddThreat(attacker->mId, FX32_CONST(5));
    }
    CharacterStats *from = &attacker->mStats;
    from->mConditions.RequestRemoval(cCondition::STEALTH);
    defender->AddDamageNumber((u16) amount, type, 0);
    if (hp) {
        from->AddHp(hp);
        if (hp > 0) {
            ++offset;
            attacker->AddDamageNumber((u16) hp, 2, 0);
        } else {
            ++offset;
            attacker->AddDamageNumber((u16) (s16) -hp, 1, 0);
        }
    }
    if (sp) {
        from->AddSp(sp);
        if (sp > 0) {
            attacker->AddDamageNumber((u16) sp, 3, (u16) (15 * offset));
        }
    }
    MenuManager::GetInstance()->mSubMenu->mRedraw = true;
    if (hit && attacker->GetAppearance().mKind == CharacterAppearance::KIND_PLAYER) {
        Equipment weapon    = *Inventory::GetInstance()->GetEquippedData(attacker->GetAppearance().mUnitId, 0);
        const u8 sounds[12] = {25, 26, 26, 27, 27, 28, 28, 29, 30, 31, 25, 29};
        if (!weapon.mType) {
            gSoundManager->PlaySound(29);
        } else {
            gSoundManager->PlaySound(sounds[weapon.mType - ITEM_KNIFE]);
        }
    }
    if (!stats->GetHp() && defender->IsDead() == false) {
        u16 local = Multiplayer::GetLocalPlayerId();
        if (defender->mId == local && stats->mConditions.IsActive(cCondition::AUTO_COUNTER)) {
            SkillManager::GetInstance()->HideGauge();
            defender->mBits.mInputLocked = 0;
        }
        if (stats->mConditions.IsActive(cCondition::STEALTH)) {
            defender->mBits.mHiding = 0;
            defender->mBits.mHidden = 0;
            if (!(stats->mSettings.mEnemyFlags & 32)) {
                defender->mBits.mShadowHidden = 0;
            }
            defender->mBits.mNoCharacterCollision = 0;
        }
        cCondition *conditions = &stats->mConditions;
        for (int i = 0; i < cCondition::COUNT; ++i) {
            conditions->RequestRemoval(i);
            conditions->Remove(i);
        }
        defender->Die(0, sDeathMotion[1]);
        defender->mBits.mShadowHidden = 1;
        defender->mHitCooldown        = FX32_CONST(10);
        if (defender->mManual == 1) {
            action->mActionState = 4;
            action->SetManualAction(0);
            action->mCurrentAction = 0;
            action->mActionTimer   = FX32_CONST(30);
            FieldCursor::GetInstance()->Reset();
        }
        defender->mBits.mFixMotion = 1;
        if (defender->mId) {
            cChrParam *params = cChrParam::GetInstance();
            stats->UpdateTrust(stats->mSettings.mTrust + params->mTrustChanges[5]);
        }
        if (defender->GetAppearance().mKind == CharacterAppearance::KIND_ENEMY) {
            int job = defender->GetAppearance().mJob;
            cEnemyData::GetInstance()->PlaySound(1, (u8) job);
            SkillManager::GetInstance()->StopDuplicates(0xff, 23, target);
            SkillManager::GetInstance()->StopDuplicates(0xff, 31, target);
            SkillManager::GetInstance()->StopDuplicates(0xff, 21, target);
            SkillManager::GetInstance()->StopDuplicates(0xff, 72, target);
        }
        if (game->mMapType >= GameData::MAP_TOWER_LOW && game->mMapType <= GameData::MAP_TOWER_HIGH &&
            !game->mMultiplayerMode) {
            int alive = 0;
            for (int i = 0; i < 3; ++i) {
                cCharacter *member = GetCharacter(i);
                if (member && member->IsDead() == false) {
                    ++alive;
                }
            }
            if (!alive) {
                for (int i = 0; i < 3; ++i) {
                    cCharacter *member = GetCharacter(i);
                    if (member && member->IsDead() == true) {
                        member->mStats.SetDead(true);
                        member->Revive(member->mStats.GetMaxHp(), false);
                    }
                }
                static_cast<cMainEffect *>(MenuManager::GetInstance()->mMainMenu)->StartMultiGameOver();
            }
        } else if (!game->mMultiplayerMode && defender->mId == 0) {
            static_cast<cMainEffect *>(MenuManager::GetInstance()->mMainMenu)->ShowGameOver();
            SkillManager::GetInstance()->StopAll();
            EffectManager::GetInstance()->RemoveSkillEffects();
            AttackManager::GetInstance()->Clear();
            EffectManager::GetInstance()->RemoveTransientEffects();
            for (int i = 1; i < 3; ++i) {
                cAction *member = static_cast<cAction *>(GetCharacter(i));
                if (member && member->IsDead() == false) {
                    member->SetThink(cAction::THINK_STOP);
                    member->Stand();
                }
            }
            for (i = 3; i < 32; ++i) {
                cAction *enemy = static_cast<cAction *>(GetCharacter(i));
                if (enemy) {
                    for (int j = 0; j < 3; ++j) {
                        enemy->mThreat[j] = 0;
                    }
                    enemy->SetThink(cAction::THINK_STOP);
                    enemy->Stand();
                }
            }
            game->mFlags->Set(GameData::FLAG_NO_AI);
        }
        return;
    }
    switch (flags) {
        case 1:
            stats->mConditions.Add(condition, FX32_CONST(60 * duration / 10), 0, 0);
            break;
        case 2:
            defender->QueueEvent(source, amount, type, FX32_CONST(5));
            break;
        case 4: {
            stats->mConditions.RequestRemoval(cCondition::AUTO_COUNTER);
            cVecFx32 origin   = attacker->GetPosition();
            cVecFx32 position = defender->GetPosition();
            defender->SetDirection(FX_Atan2Idx(origin.x - position.x, origin.z - position.z));
            static_cast<cAction *>(defender)->mMotionCount = 1;
            attacker->QueueEvent(target, -1, type, FX32_CONST(8));
            break;
        }
    }
}

static inline void StopFieldMovement() {
    u8 slot         = Multiplayer::GetLocalPlayerId();
    cAction *player = static_cast<cAction *>(gCharacterManager->GetCharacter(slot));
    if (player) {
        player->mBits.mBattleStance = 0;
        player->mActionState        = 0;
        FieldCursor::GetInstance()->ClearTouch();
        gFieldController->mIgnoreMoves = true;
    }
    gFieldController->mMenuEnabled = true;
}

void cCharacterManager::UpdateStates(fx32 elapsed) {
    for (int i = 0; i < 32; ++i) {
        cCharacter *character = GetCharacter(i);
        if (!character) {
            continue;
        }
        if (character->IsDead() == true) {
            if (i >= 3 && character->GetAppearance().mJob != 80) {
                if (character->GetAlpha()) {
                    int alpha = character->GetAlpha() - 1;
                    character->SetAlpha(alpha);
                } else if (character->vfunc_C8()) {
                    if (!static_cast<cMainEffect *>(MenuManager::GetInstance()->mMainMenu)->mGameOver &&
                        character->mScriptFile[0]) {
                        StopFieldMovement();
                        if (!GetGameData()->mMultiplayerMode) {
                            CAdvManager::GetInstance()->mScript->Start(character->mScriptFile);
                        }
                        SkillManager::GetInstance()->StopAll();
                        EffectManager::GetInstance()->RemoveSkillEffects();
                        AttackManager::GetInstance()->Clear();
                    }
                    if (!character->mStats.mSettings.mBits.mSummoned) {
                        CMapScript *map = CMapScript::GetInstance();
                        if (map->mSpawned) {
                            --map->mSpawned;
                        }
                    } else {
                        CMapScript *map = CMapScript::GetInstance();
                        if (map->mSummoned) {
                            --map->mSummoned;
                        }
                    }
                    DeleteCharacter(i);
                } else {
                    character->mBits.mNoCharacterCollision = 1;
                }
            }
            if (character->GetAppearance().mJob == 80 && !character->mStats.mSettings.mBits.mSummoned &&
                character->mScriptFile[0]) {
                StopFieldMovement();
                CAdvManager::GetInstance()->mScript->Start(character->mScriptFile);
                character->mStats.mSettings.mBits.mSummoned = 1;
                EffectManager::GetInstance()->RemoveTransientEffects();
                SkillManager::GetInstance()->StopAll();
                EffectManager::GetInstance()->RemoveSkillEffects();
                AttackManager::GetInstance()->Clear();
            }
        } else if (i < 3 && character->mMotion == cCharacter::MOTION_DEAD) {
            cCharacter *member = GetCharacter(i);
            if (member->mTarget == character) {
                member->mTarget       = NULL;
                member->mBits.mUnk_12 = 0;
                FieldCursor::GetInstance()->Reset();
            }
        }
        bool appearing = character->mStats.mSettings.mBits.mAppearing ? true : false;
        if (appearing == true && i >= 3) {
            if (character->GetAlpha() != 31) {
                int alpha = character->GetAlpha() + 1;
                character->SetAlpha(alpha);
            } else {
                character->mBits.mNoCharacterCollision       = 0;
                character->mStats.mSettings.mBits.mAppearing = 0;
            }
        }
    }
    if (mSpawnPending) {
        if (mSpawnTimer <= 0) {
            CMapScript::GetInstance()->RespawnEnemy();
            mSpawnPending = 0;
            mSpawnTimer   = 0;
        } else {
            mSpawnTimer -= elapsed;
        }
    } else if (!GetGameData()->mFlags->Test(GameData::FLAG_NO_SPAWNS)) {
        u8 count = CMapScript::GetInstance()->mSpawnCount;
        if (CMapScript::GetInstance()->mSpawned < count) {
            mSpawnPending = 1;
            mSpawnTimer   = FX32_CONST(60 * (u8) CMapScript::GetInstance()->mSpawnTime);
        }
    }
    if (mSummonPending) {
        if (!GetGameData()->mFlags->Test(GameData::FLAG_NO_SUMMONS)) {
            u8 limit = CMapScript::GetInstance()->mSummonCount;
            if (CMapScript::GetInstance()->mSummoned < limit) {
                u8 spawned = CMapScript::GetInstance()->mSummoned;
                u8 count   = CMapScript::GetInstance()->mSummonCount;
                CMapScript::GetInstance()->SummonEnemies(count - spawned);
            }
        }
        mSummonPending = 0;
    }
    if (CAdvManager::GetInstance()->mScript->IsRunning()) {
        return;
    }
    cSkillDatabase *database = cSkillDatabase::GetInstance();
    bool recover;
    Network *network = Network::GetInstance();
    for (int i = 0; i < 3; ++i) {
        if (GetGameData()->mMultiplayerMode && i != Multiplayer::GetLocalPlayerId()) {
            continue;
        }
        cCharacter *character = GetCharacter(i);
        if (!character) {
            continue;
        }
        CharacterStats *stats = &character->mStats;
        if (stats->mSettings.mBits.mDead) {
            continue;
        }
        fx32 interval = FX32_CONST(300);
        if (stats->mConditions.IsActive(cCondition::MAGNIFICAT)) {
            interval = (u32) interval / 2;
        }
        if (character->mSpRegenTime >= interval) {
            int sp    = stats->mBase.mInt / 5 + 1 + stats->mBase.mMaxSp / 100;
            int level = character->mAbilities.GetSkillLevel(20);
            if (level != 0xff) {
                sp += database->GetSkill(20)->GetLevel(level - 1)->mValue;
            }
            level = character->mAbilities.GetSkillLevel(77);
            if (level != 0xff) {
                sp += database->GetSkill(77)->GetLevel(level - 1)->mValue;
            }
            level = character->mAbilities.GetSkillLevel(167);
            if (level != 0xff) {
                sp += database->GetSkill(167)->GetLevel(level - 1)->mValue;
            }
            int unit  = character->GetAppearance().mUnitId;
            int bonus = Inventory::GetInstance()->GetEquipmentBonus(unit, 49, false);
            if (bonus > 0) {
                sp = sp * (bonus + 100) / 100;
            }
            network->SendRegen(i, 0, sp);
            character->mSpRegenTime = 0;
            MenuManager::GetInstance()->RedrawFieldMenu();
        } else if (!stats->mConditions.IsActive(cCondition::MAXIMIZE_POWER) &&
                   !stats->mConditions.IsActive(cCondition::STEALTH)) {
            int unit = character->GetAppearance().mUnitId;
            if (!Inventory::GetInstance()->GetEquipmentBonus(unit, 119, false)) {
                character->mSpRegenTime += elapsed;
            }
        }
        int hp    = 0;
        recover   = false;
        int level = character->mAbilities.GetSkillLevel(2);
        if (level != 0xff) {
            hp = database->GetSkill(2)->GetLevel(level - 1)->mValue;
            if (character->mEventMoveState == 1) {
                level = character->mAbilities.GetSkillLevel(7);
                if (level != 0xff) {
                    hp          = database->GetSkill(7)->GetLevel(level - 1)->mValue * hp / 100;
                    bool moving = character->mRegenMoving ? true : false;
                    if (moving == false) {
                        character->mHpRegenTime = 0;
                    }
                    recover                 = true;
                    character->mRegenMoving = recover;
                }
            } else {
                bool moving = character->mRegenMoving ? true : false;
                if (moving == true) {
                    character->mHpRegenTime = 0;
                }
                character->mRegenMoving = 0;
                recover                 = true;
            }
        }
        if (!stats->mConditions.IsActive(cCondition::POISON) && recover) {
            if (character->mHpRegenTime >= FX32_CONST(300)) {
                stats->GetHp();
                int vit     = stats->mBase.mVit;
                int maximum = stats->GetMaxHp();
                int regen   = vit / 5 + maximum / 100;
                regen += hp;
                network->SendRegen(i, regen, 0);
                character->mHpRegenTime = 0;
                MenuManager::GetInstance()->RedrawFieldMenu();
            } else {
                fx32 next               = elapsed + character->mHpRegenTime;
                character->mHpRegenTime = next;
            }
        }
    }
}

void cCharacterManager::UpdateNpcMotions(fx32 elapsed) {
    for (int i = 0; i < 32; ++i) {
        cCharacter *character = GetCharacter(i);
        if (!character) {
            continue;
        }
        int job = character->GetAppearance().mJob;
        if (((job >= 18 && job <= 22) || job == 69) && character->GetAppearance().mKind == CharacterAppearance::KIND_NPC &&
            !CAdvManager::GetInstance()->mScript->IsRunning()) {
            if (character->mNpcMotionTime >= FX32_CONST(200)) {
                character->PlayMotion(14, FX32_ONE);
                character->mNpcMotionTime = 0;
            }
            character->mNpcMotionTime += elapsed;
        }
    }
}

cCharacter *cCharacterManager::ReplaceCharacter(CharacterAppearance appearance, u8 slot, s32 mode, bool initialize) {
    cVecFx32 position;
    cCharacter *character = GetCharacter(slot);
    if (character) {
        position = character->GetPosition();
    }
    if (character) {
        DeleteCharacter(slot);
    }
    int arg = 0;
    if (appearance.mKind == CharacterAppearance::KIND_NPC) {
        arg = 3;
    } else if (appearance.mKind == CharacterAppearance::KIND_ENEMY) {
        arg = 1;
    } else if (mode != 5) {
        arg = mode;
    } else {
        GameData *game = GetGameData();
        switch (gMapCategories[(u8) game->mMapType]) {
            case GameData::CATEGORY_GUILD:
                if (game->mProgress == 506) {
                    arg = 1;
                }
                break;
            case GameData::CATEGORY_TOWN:
            case 5:
            case GameData::CATEGORY_HOTEL:
            case GameData::CATEGORY_ITEM_SHOP:
            case GameData::CATEGORY_WEAPON_SHOP:
            case GameData::CATEGORY_SMITHY:
            case GameData::CATEGORY_BAR:
            case 11:
                arg = 0;
                break;
            case GameData::CATEGORY_FIELD:
            case GameData::CATEGORY_DUNGEON:
                arg = 1;
                break;
            case 12:
                arg = 2;
                break;
        }
    }
    character = CreateCharacter(slot, appearance, arg, initialize);
    character->Stand();
    character->Translate(position);
    if (!slot && !Multiplayer::IsActive()) {
        character->mManual = 1;
    } else if (slot < 3) {
        switch (character->GetAppearance().mUnitId) {
            case 0:
            case 16:
            case 17:
            case 18:
                character->mManual = 1;
                break;
            default:
                character->vfunc_58(1);
                static_cast<cAction *>(character)->SetThink(cAction::THINK_FOLLOW);
                break;
        }
    } else if (slot < 13 && slot >= 3) {
        character->vfunc_58(1);
    } else if (slot >= 13) {
        character->mManual = 1;
    }
    return character;
}

u8 cCharacterManager::LoadUnit(s32 type, u8 id, s32 arg, CharacterAppearance *appearance) {
    u8 slot = 0xff;
    CharacterAppearance data;
    data.mUnitId = (CharacterAppearance::UnitId) type;
    if (appearance) {
        data = *appearance;
    } else {
        data.mJob        = id;
        data.mHead       = 0;
        data.mWeapon     = 0xffff;
        data.mHeadgear   = 0xffff;
        data.mShield     = 0xffff;
        data.mPalette    = 0;
        data.mSize       = 1;
        data.mWeaponType = 0;
    }
    int first, last;
    cCharacter *character;
    switch (type) {
        case 19:
            data.mKind = CharacterAppearance::KIND_ENEMY;
            first      = 3;
            last       = 13;
            break;
        case 20:
            data.mKind = CharacterAppearance::KIND_NPC;
            first      = 13;
            last       = 32;
            break;
        case 21:
            data.mKind = CharacterAppearance::KIND_HUMAN_NPC;
            first      = 13;
            last       = 32;
            if (id >= 90 && id <= 109) {
                cChrParam *params = cChrParam::GetInstance();
                id -= 90;
                data = params->mExtraAppearances[id];
            }
            break;
        default:
            first = 13;
            last  = 32;
            GetGameData()->GetUnit(type)->GetAppearance(&data);

            ItemType left, right, head;
            int leftId, rightId, headId;
            Inventory::GetInstance()->GetEquippedItem(type, SLOT_LEFT_HAND, &left, &leftId);
            Inventory::GetInstance()->GetEquippedItem(type, SLOT_RIGHT_HAND, &right, &rightId);
            gJobData.SetWeaponAppearance(data.mJob, left, leftId, right, &data);
            if (Inventory::GetInstance()->GetEquippedItem(type, SLOT_HELMET, &head, &headId)) {
                data.mHeadgear = gJobData.GetHeadgear(headId);
            }
            data.mKind = CharacterAppearance::KIND_HUMAN_NPC;
            break;
    }
    for (; first < last; first++) {
        int i = first;
        if (GetCharacter(i)) {
            continue;
        }
        ReplaceCharacter(data, i, arg, true);
        character = GetCharacter(i);
        if (data.mKind == CharacterAppearance::KIND_ENEMY) {
            cEnemyData::GetInstance()->Apply(i, data.mJob);
            if (character->mStats.mSettings.mEnemyFlags & 32) {
                character->mBits.mShadowHidden = 1;
            }
            if ((character->mStats.mSettings.mEnemyFlags & 128) || character->GetAppearance().mJob == 36) {
                character->mBits.mImmovable = 1;
            }
            if (character->GetAppearance().mJob == 84 || character->GetAppearance().mJob == 85) {
                static_cast<cAction *>(character)->InitPart();
            }
        } else if (data.mKind == CharacterAppearance::KIND_NPC || data.mKind == CharacterAppearance::KIND_HUMAN_NPC) {
            character->mBits.mImmovable = 1;
        }
        slot = i;
        break;
    }
    return slot;
}

static inline void AddUnitSkills(cCharacter *character, cUnit *unit) {
    u8 count         = unit->mAbilityCount;
    Ability *ability = unit->mAbilities;
    for (int i = 0; i < count; ++i, ++ability) {
        int index = gJobData.GetSkillIndex(character->mJob, ability->mSkillId);
        if (index != 0xff) {
            character->mAbilities.AddSkill(ability->mSkillId, ability->mLevel, index, character->mPerson, character->mJob,
                                           ability->mUses);
        }
    }
}

void cCharacterManager::AddPartyMember(s32 characterId, u8 slot, bool initialize) {
    if (characterId == -1) {
        return;
    }
    u8 id       = characterId;
    cUnit *unit = GetGameData()->GetUnit(id);
    unit->mFlags |= 1;
    unit->mFlags &= ~2;
    if (GetCharacter(slot)) {
        RemovePartyMember(slot);
    }
    CharacterAppearance appearance = unit->GetAppearance();

    ItemType left, right, head;
    int leftId, rightId, headId;
    Inventory::GetInstance()->GetEquippedItem(characterId, SLOT_LEFT_HAND, &left, &leftId);
    Inventory::GetInstance()->GetEquippedItem(characterId, SLOT_RIGHT_HAND, &right, &rightId);
    gJobData.SetWeaponAppearance(appearance.mJob, left, leftId, right, &appearance);
    if (Inventory::GetInstance()->GetEquippedItem(characterId, SLOT_HELMET, &head, &headId)) {
        appearance.mHeadgear = gJobData.GetHeadgear(headId);
    }
    cAction *character = static_cast<cAction *>(ReplaceCharacter(appearance, slot, 5, initialize));
    Inventory::GetInstance()->UpdateBonuses(characterId, NULL);
    UnitStats base        = unit->GetStats();
    StatModifiers bonuses = unit->mBonuses;
    StatModifiers rates;
    MI_CpuFill16(&rates, 100, sizeof(rates));
    base.mUnk_00 = slot;
    character->mStats.SetBase(&base);
    character->mStats.SetBonuses(&bonuses);
    cChrParam::GetInstance()->CalcBonuses(&bonuses, slot, NULL, true, false, true);
    cChrParam::GetInstance()->CalcRates(&rates, slot, NULL, true);
    bool ranged       = character->UsesBow();
    cChrParam *params = cChrParam::GetInstance();
    params->CalcCharacterStats(&base, &bonuses, &rates, slot, ranged, false);
    character->mStats.SetSettings(&unit->mSettings);
    character->mStats.SetBase(&base);
    character->mStats.SetBonuses(&bonuses);
    character->mPerson  = unit->mPerson;
    character->mTactics = unit->mTactics;
    AddUnitSkills(character, unit);
    strcpy(character->mName, unit->mName);
    cVecFx32 position(GetGameData()->mSavedPositions[slot]);
    character->SetPosition(position);
    character->mAggroRange   = sUnk_020c2998;
    character->mIdleDuration = sUnk_020c299c;
    GameData *game           = GetGameData();
    game->SetOption(1, game->IsOptionEnabled(8));
    GetGameData()->SetOption(2, true);
    GetGameData()->SetOption(4, true);
    if (characterId && character) {
        u8 category = gMapCategories[(u8) GetGameData()->mMapType];
        bool hidden = false;
        if (character->mStats.mSettings.mBits.mDead) {
            character->mEventMoveState = 4;
            hidden                     = true;
        } else if (category != GameData::CATEGORY_FIELD && category != GameData::CATEGORY_DUNGEON) {
            hidden = true;
        }
        if (hidden) {
            character->mBits.mHidden               = 1;
            character->mBits.mNoCharacterCollision = 1;
            character->mBits.mShadowHidden         = 1;
            character->SetThink(cAction::THINK_STOP);
        }
    }
    GetGameData()->mPartyIds[slot] = id;
    Inventory::GetInstance()->UpdateStackLimit();
}

void cCharacterManager::CreateNetworkUnit(u8 slot) {
    GameData *game                 = GetGameData();
    u8 gender                      = game->mGender;
    u8 hair                        = game->mFace;
    u8 color                       = game->mColor;
    cUnit leader                   = *game->GetUnit(0);
    CharacterAppearance appearance = leader.GetAppearance();
    appearance.mHead               = hair + 23 * gender;
    appearance.mPalette            = color + 8 * gender;
    appearance.mJob += 17 * gender;
    int id             = slot + 16;
    appearance.mUnitId = (CharacterAppearance::UnitId) id;
    cUnit *unit        = game->mUnits + (u8) id;
    *unit              = leader;
    strcpy(unit->mName, GetGameData()->mLoginName);
    unit->SetAppearance(appearance);
    Inventory::GetInstance()->CopyEquipmentSet(id, 0);
}

void cCharacterManager::CopyLeaderAbilities(u16 slot) {
    GameData *game = GetGameData();
    cUnit leader   = *game->GetUnit(0);
    game->GetUnit(slot + 16)->SetAbilities(leader.mAbilities, leader.mAbilityCount);
}

void cCharacterManager::CopyToLeader(u16 slot) {
    int id                         = slot + 16;
    GameData *game                 = GetGameData();
    cUnit *unit                    = game->GetUnit(id);
    cUnit *leader                  = game->GetUnit(0);
    cCharacter *character          = GetCharacter(slot);
    CharacterAppearance appearance = leader->GetAppearance();
    appearance.mHeadgear           = character->GetAppearance().mHeadgear;
    leader->SetAppearance(appearance);
    const UnitSettings *settings = &unit->mSettings;
    leader->mSettings            = *settings;
    const UnitStats *base        = &unit->mStats;
    leader->mStats               = *base;
    const StatModifiers *bonuses = &unit->mBonuses;
    leader->mBonuses             = *bonuses;
    leader->mPerson              = unit->mPerson;
    leader->SetAbilities(unit->mAbilities, unit->mAbilityCount);
    Inventory::GetInstance()->CopyToLeader(id);
}

void cCharacterManager::CreateLocalParty() {
    CreateNetworkParty(0);
}

void cCharacterManager::CreateNetworkParty(s32 connected) {
    int i;
    cUnit unit;
    cUnit leader;
    for (u32 i = 0; i < 3; i++) {
        if (GetCharacter(i)) {
            RemovePartyMember(i);
        }
    }
    for (i = 0; i < 3u; i++) {
        if ((connected && Multiplayer::GetInstance()->IsConnected(i)) || (!connected && !i)) {
            GameData *game = GetGameData();
            unit           = *game->GetUnit(i + 16);
            leader         = *game->GetUnit(0);
            if (i == Multiplayer::GetLocalPlayerId()) {
                unit.mSettings = leader.mSettings;
            } else {
                unit.InitSettings(0);
            }
            CharacterAppearance appearance;
            appearance = unit.mAppearance;

            ItemType left, right;
            int leftId, rightId;
            Inventory::GetInstance()->GetEquippedItem(i + CharacterAppearance::NETWORK_UNIT_BASE, SLOT_LEFT_HAND, &left,
                                                      &leftId);
            Inventory::GetInstance()->GetEquippedItem(i + CharacterAppearance::NETWORK_UNIT_BASE, SLOT_RIGHT_HAND, &right,
                                                      &rightId);
            gJobData.SetWeaponAppearance(appearance.mJob, left, leftId, right, &appearance);

            cCharacter *character = ReplaceCharacter(appearance, i, 5, true);
            Inventory::GetInstance()->UpdateBonuses(i + CharacterAppearance::NETWORK_UNIT_BASE, NULL);
            UnitStats base        = unit.GetStats();
            StatModifiers bonuses = unit.mBonuses;
            StatModifiers rates;
            MI_CpuFill16(&rates, 100, sizeof(rates));
            character->mStats.SetBase(&base);
            character->mStats.SetBonuses(&bonuses);
            cChrParam::GetInstance()->CalcBonuses(&bonuses, i, NULL, false, false, true);
            cChrParam::GetInstance()->CalcRates(&rates, i, NULL, false);
            bool ranged       = character->UsesBow();
            cChrParam *params = cChrParam::GetInstance();
            params->CalcCharacterStats(&base, &bonuses, &rates, i, ranged, true);
            AddUnitSkills(character, &unit);
            character->mStats.SetSettings(&unit.mSettings);
            character->mStats.SetBase(&base);
            character->mStats.SetBonuses(&bonuses);
            character->mStats.SetRates(&rates);
            if (connected) {
                character->mStats.Refresh(0xffff, 0xffff);
            }
            strcpy(character->mName, unit.mName);
            character->mManual               = 1;
            GetGameData()->mPartyIds[(u8) i] = i + 16;
        }
    }
    if (connected) {
        u16 slot = 0;
        switch (GetGameData()->mMultiplayerMode) {
            case 0:
                break;
            case 1:
                slot = LocalWireless::GetInstance()->mCharacter;
                break;
            case 2:
                slot = WifiConnection::GetInstance()->mCharacter;
                break;
        }
        if (slot != 0xffff && !Multiplayer::GetInstance()->IsConnected(slot)) {
            AddPartyMember(0, 0, true);
            AddPartyMember(0, 1, true);
            AddPartyMember(0, 2, true);
        }
    }
}

void cCharacterManager::RestoreParty(s32) {
    RemovePartyMember(0);
    RemovePartyMember(1);
    RemovePartyMember(2);
    GameData *game = GetGameData();
    memcpy(game->mPartyIds, game->mSavedPartyIds, sizeof(game->mPartyIds));
    AddPartyMember(GetGameData()->mPartyIds[0], 0, true);
    AddPartyMember(GetGameData()->mPartyIds[1], 1, true);
    AddPartyMember(GetGameData()->mPartyIds[2], 2, true);
}

void cCharacterManager::RemovePartyMember(u8 slot) {
    GetGameData()->SavePosition(slot);
    if (GetCharacter(slot)) {
        int unit = GetCharacter(slot)->GetAppearance().mUnitId;
        Inventory::GetInstance()->RemoveBonuses(unit);
    }
    SaveUnit(slot);
    DeleteCharacter(slot);
    GetGameData()->mPartyIds[slot] = -1;
}

void cCharacterManager::StorePartyMember(u8 slot) {
    GetGameData()->SavePosition(slot);
    SaveUnit(slot);
    DeleteCharacter(slot);
}

void cCharacterManager::SaveUnit(u8 slot) {
    // The original compares the zero-extended ID with -1.
    u8 id = GetGameData()->mPartyIds[slot];
    if (id == -1) {
        return;
    }
    if (id >= 16 && id <= 18 && slot != Multiplayer::GetLocalPlayerId()) {
        return;
    }

    cUnit *unit           = GetGameData()->GetUnit(id);
    cCharacter *character = GetCharacter(slot);
    if (character) {
        UnitStats base;
        UnitSettings settings;
        StatModifiers bonuses;
        character->mStats.GetSettings(&settings);
        character->mStats.GetBase(&base);
        character->mStats.GetBonuses(&bonuses);
        unit->mSettings = settings;
        unit->mStats    = base;
        unit->mBonuses  = bonuses;
        unit->mPerson   = character->mPerson;
        unit->mTactics  = character->mTactics;
        unit->SetAppearance(character->GetAppearance());
        unit->SetAbilities(&character->mAbilities);
        strcpy(unit->mName, character->mName);
    }
    Inventory::GetInstance()->UpdateStackLimit();
}

void cCharacterManager::SaveNetworkUnit(u8 slot) {
    // The original compares the zero-extended ID with -1.
    u8 id = GetGameData()->mPartyIds[slot];
    if (id == -1) {
        return;
    }

    cUnit *unit           = GetGameData()->GetUnit(id);
    cCharacter *character = GetCharacter(slot);
    if (character) {
        UnitStats base;
        UnitSettings settings;
        StatModifiers bonuses;
        character->mStats.GetSettings(&settings);
        character->mStats.GetBase(&base);
        character->mStats.GetBonuses(&bonuses);
        unit->mSettings = settings;
        unit->mStats    = base;
        unit->mBonuses  = bonuses;
        unit->mPerson   = character->mPerson;
        unit->mTactics  = character->mTactics;
        unit->SetAppearance(character->GetAppearance());
        unit->SetAbilities(&character->mAbilities);
        strcpy(unit->mName, character->mName);
    }
    Inventory::GetInstance()->UpdateStackLimit();
}

void cCharacterManager::ActivateEnemy(u8 slot) {
    cAction *character = static_cast<cAction *>(GetCharacter(slot));
    character->vfunc_58(1);
    character->SetThink(cAction::THINK_FIGHT);
}

inline void cCharacterManager::RaiseBaseLevel(cCharacter *character, CharacterStats *stats, UnitStats &base) {
    stats->GetBase(&base);
    base.mBaseLevel -= stats->mBaseLevelsGained;
    RaiseStats(&base, character->mJob, stats->mBaseLevelsGained, stats->mSettings.mGrowthIndex);
    stats->SetBase(&base);
    for (int i = 0; i < stats->mBaseLevelsGained; ++i) {
        cChrParam *params = cChrParam::GetInstance();
        stats->UpdateTrust(stats->mSettings.mTrust + params->mTrustChanges[4]);
    }
    stats->mBaseLevelsGained = 0;
}

inline void cCharacterManager::RaiseJobLevel(cCharacter *character, CharacterStats *stats) {
    int job          = character->mJob;
    cSkillInfo *info = cSkillInfo::GetInstance();
    info->Load((s16) job);
    for (int i = 0; i < stats->mJobLevelsGained; ++i) {
        RaiseSkill(character->mJob, &character->mAbilities, character->mPerson);
        cChrParam *params = cChrParam::GetInstance();
        stats->UpdateTrust(stats->mSettings.mTrust + params->mTrustChanges[4]);
    }
    cSkillInfo::GetInstance()->DestroyInstance();
    stats->mJobLevelsGained = 0;
}

static inline void LevelEffect(cCharacter *character, int effect, int sound) {
    cVecFx32 offset(0, 0, 0);
    EffectParams params;
    params.mType           = EffectParams::Particle;
    params.mModelType      = 0;
    params.mId             = 0;
    params.mAlpha          = 31;
    params.mColor          = GX_RGB(31, 31, 31);
    params.mRotationX      = 0;
    params.mRotationY      = 0;
    params.mRotationZ      = 0;
    params.mScale          = FX32_ONE;
    params.mDepthOffset    = FX32_CONST(0.6);
    params.mSpeed          = FX32_ONE;
    params.mStartFrame     = 0;
    params.mFlags          = 0x1000;
    u8 id                  = character->mId;
    EffectManager *manager = EffectManager::GetInstance();
    manager->AttachEffect(&params, id, offset, false, 2, effect);
    gSoundManager->PlaySound(sound);
}

void cCharacterManager::GiveExp(CharacterStats *enemy) {
    int kind = GetGameData()->mDayKind;
    for (int i = 0; i < 3; i++) {
        cCharacter *character = GetCharacter(i);
        if (!character) {
            continue;
        }
        CharacterStats *stats  = &character->mStats;
        cChrAbility *abilities = &character->mAbilities;
        if (stats->mSettings.mBits.mDead) {
            continue;
        }
        int bonus = 0;
        if (kind == UnitSettings::CELESTIAL_STAR) {
            if (enemy->mSettings.mCelestialType == UnitSettings::CELESTIAL_STAR) {
                int level = abilities->GetSkillLevel(148);
                if (level != 0xff) {
                    bonus = cSkillDatabase::GetInstance()->GetSkill(148)->GetLevel(level - 1)->mValue;
                }
            }
        } else if (!kind) {
            if (!enemy->mSettings.mCelestialType) {
                int level = abilities->GetSkillLevel(146);
                if (level != 0xff) {
                    bonus = cSkillDatabase::GetInstance()->GetSkill(146)->GetLevel(level - 1)->mValue;
                }
            }
        } else if (enemy->mSettings.mCelestialType == UnitSettings::CELESTIAL_MOON) {
            int level = abilities->GetSkillLevel(147);
            if (level != 0xff) {
                bonus = cSkillDatabase::GetInstance()->GetSkill(147)->GetLevel(level - 1)->mValue;
            }
        }
        bool baseUp = stats->AddBaseExp((100u + bonus) * enemy->mBase.mBaseExp / 100);
        if (baseUp) {
            if (i != Multiplayer::GetLocalPlayerId()) {
                UnitStats before;
                RaiseBaseLevel(character, stats, before);
            }
            static_cast<cFieldMenuMap *>(MenuManager::GetInstance()->mSubMenu)->ShowMessage(15, character->mName, 0);
        }
        bool jobUp = stats->AddJobExp(character->mJob, (bonus + 100) * enemy->mBase.mJobExp / 100);
        if (jobUp) {
            if (i != Multiplayer::GetLocalPlayerId()) {
                RaiseJobLevel(character, stats);
            }
            static_cast<cFieldMenuMap *>(MenuManager::GetInstance()->mSubMenu)->ShowMessage(16, character->mName, 0);
        }
        if (baseUp == true || jobUp == true) {
            UnitStats base;
            StatModifiers bonuses, rates;
            stats->GetBase(&base);
            stats->GetRates(&rates);
            u8 id             = character->GetId();
            cChrParam *params = cChrParam::GetInstance();
            params->CalcBonuses(&bonuses, id, NULL, true, false, true);
            bool ranged = character->UsesBow();
            id          = character->mId;
            params      = cChrParam::GetInstance();
            params->CalcCharacterStats(&base, &bonuses, &rates, id, ranged, baseUp);
            stats->SetBase(&base);
            stats->SetBonuses(&bonuses);
        }
        if (baseUp) {
            LevelEffect(character, 10, 60);
        } else if (jobUp) {
            LevelEffect(character, 11, 59);
        }
        SaveUnit(i);
    }
}

void cCharacterManager::AddExp(u8 slot, s32 amount, bool job, bool show) {
    cCharacter *character = GetCharacter(slot);
    if (!character) {
        return;
    }
    CharacterStats *stats = &character->mStats;
    if (stats->mSettings.mBits.mDead) {
        return;
    }
    if (!job) {
        if (stats->AddBaseExp(amount)) {
            if (character->mId != Multiplayer::GetLocalPlayerId()) {
                UnitStats before;
                RaiseBaseLevel(character, stats, before);
            }
            UnitStats base;
            StatModifiers bonuses, rates;
            stats->GetBase(&base);
            stats->GetRates(&rates);
            u8 id             = character->GetId();
            cChrParam *params = cChrParam::GetInstance();
            params->CalcBonuses(&bonuses, id, NULL, true, false, true);
            bool ranged = character->UsesBow();
            id          = character->mId;
            params      = cChrParam::GetInstance();
            params->CalcCharacterStats(&base, &bonuses, &rates, id, ranged, !job);
            stats->SetBase(&base);
            stats->SetBonuses(&bonuses);
            if (show) {
                LevelEffect(character, 10, 60);
            }
        }
    } else if (stats->AddJobExp(character->mJob, amount)) {
        if (character->mId != Multiplayer::GetLocalPlayerId()) {
            RaiseJobLevel(character, stats);
        }
        if (show) {
            LevelEffect(character, 11, 59);
        }
    }
    SaveUnit(slot);
}

fx32 cCharacterManager::GetAttackRange(s32 type, s32 person, cChrAbility *abilities) {
    cChrParam::AttackRanges ranges = cChrParam::GetInstance()->mAttackRanges;
    fx32 range                     = 0;
    switch (type) {
        case 0:
        case 1:
        case 2:
        case 5:
        case 7:
        case 8:
        case 11:
            range = ranges.mBase[0];
            break;
        case 3:
        case 6:
            range = ranges.mBase[1];
            break;
        case 4: {
            range     = ranges.mBase[2] - FX32_CONST(2);
            u32 level = abilities->GetSkillLevel(43);
            if (level != 0xff) {
                range +=
                    FX32_CONST(cSkillDatabase::GetInstance()->GetSkill(43)->GetLevel(static_cast<int>(level - 1))->mValue2);
            }
            break;
        }
        case 9:
        case 10:
        case 12:
            range = ranges.mBase[3];
            break;
    }
    range -= ranges.mPersonReduction[person];
    if (range < FX32_ONE) {
        range = FX32_ONE;
    }
    return FX_MulInline(range, FX32_CONST(80));
}

fx32 cCharacterManager::GetRetreatRange(s32 type, s32 person, cChrAbility *abilities) {
    if (type != 4) {
        return GetAttackRange(type, person, abilities);
    }
    cChrParam::AttackRanges ranges = cChrParam::GetInstance()->mAttackRanges;
    fx32 range                     = ranges.mBase[2] - FX32_CONST(2);
    range -= ranges.mPersonReduction[person];
    if (range < FX32_ONE) {
        range = FX32_ONE;
    }
    return FX_MulInline(range, FX32_CONST(80));
}

void cCharacterManager::JobChange(s32 slot, s32 job) {
    cUnit *unit                    = GetGameData()->GetUnit(slot);
    CharacterAppearance appearance = unit->GetAppearance();
    UnitStats base                 = unit->GetStats();
    UnitSettings settings          = unit->GetSettings();
    unit->mTactics                 = 6;
    int previous                   = appearance.mJob % 17;
    int gender                     = appearance.mJob >= 17 && appearance.mJob < 34 ? 1 : 0;
    int next                       = job + gender * 17;
    bool promotion                 = false;
    if (!job) {
        u8 level = base.mBaseLevel;
        if (level >= 50) {
            level = 50;
        }
        base.mStatusPoints = cChrParam::GetInstance()->mRebirthStatusPoints[level - 30];
        base.mStatusPoints += settings.mInitialStatusPoints;
        if (base.mStatusPoints > 9999) {
            base.mStatusPoints = 9999;
        }
        settings.mInitialStatusPoints = base.mStatusPoints;
        base.mSkillPoints             = 0;
        base.mBaseLevel               = 1;
        base.mBaseExp                 = 0;
        base.mJobLevel                = 1;
        base.mStr                     = 1;
        base.mInt                     = 1;
        base.mDex                     = 1;
        base.mVit                     = 1;
        base.mAgi                     = 1;
        base.mLuk                     = 1;
        settings.mRebirthCount++;
    } else if (job <= 7 || job == 15 || job == 16) {
        if (!previous) {
            base.mJobLevel    = 1;
            base.mSkillPoints = 1;
        } else {
            base.mBaseLevel /= 2;
            if (!base.mBaseLevel) {
                base.mBaseLevel = 1;
            }
            base.mBaseExp      = 0;
            base.mJobLevel     = 1;
            base.mStatusPoints = GetStatusPointTotal(base.mBaseLevel);
            base.mStatusPoints += settings.mInitialStatusPoints;
            base.mSkillPoints = 1;
            base.mStr         = 1;
            base.mInt         = 1;
            base.mDex         = 1;
            base.mVit         = 1;
            base.mAgi         = 1;
            base.mLuk         = 1;
        }
    } else if (previous - 1 == job - 8) {
        promotion      = true;
        base.mJobLevel = 1;
    } else {
        base.mBaseLevel /= 2;
        if (!base.mBaseLevel) {
            base.mBaseLevel = 1;
        }
        base.mBaseExp      = 0;
        base.mJobLevel     = 1;
        base.mStatusPoints = GetStatusPointTotal(base.mBaseLevel);
        base.mStatusPoints += settings.mInitialStatusPoints;
        base.mSkillPoints = 1;
        base.mStr         = 1;
        base.mInt         = 1;
        base.mDex         = 1;
        base.mVit         = 1;
        base.mAgi         = 1;
        base.mLuk         = 1;
    }
    appearance.mJob      = next;
    appearance.mWeapon   = 0xffff;
    appearance.mShield   = 0xffff;
    appearance.mHeadgear = 0xffff;
    base.mJobExp         = 0;
    unit->SetAppearance(appearance);
    unit->mStats    = base;
    unit->mSettings = settings;
    if (!Inventory::GetInstance()->Unequip(slot, SLOT_RIGHT_HAND)) {
        Inventory::GetInstance()->BreakEquipment(slot, SLOT_RIGHT_HAND);
    }
    if (!Inventory::GetInstance()->Unequip(slot, SLOT_LEFT_HAND)) {
        Inventory::GetInstance()->BreakEquipment(slot, SLOT_LEFT_HAND);
    }
    if (!Inventory::GetInstance()->Unequip(slot, SLOT_HELMET)) {
        Inventory::GetInstance()->BreakEquipment(slot, SLOT_HELMET);
    }
    if (!Inventory::GetInstance()->Unequip(slot, SLOT_ARMOR)) {
        Inventory::GetInstance()->BreakEquipment(slot, SLOT_ARMOR);
    }
    if (!Inventory::GetInstance()->Unequip(slot, SLOT_CLOAK)) {
        Inventory::GetInstance()->BreakEquipment(slot, SLOT_CLOAK);
    }
    if (!Inventory::GetInstance()->Unequip(slot, SLOT_SHOES)) {
        Inventory::GetInstance()->BreakEquipment(slot, SLOT_SHOES);
    }
    if (!Inventory::GetInstance()->Unequip(slot, SLOT_ACCESSORY_1)) {
        Inventory::GetInstance()->BreakEquipment(slot, SLOT_ACCESSORY_1);
    }
    if (!Inventory::GetInstance()->Unequip(slot, SLOT_ACCESSORY_2)) {
        Inventory::GetInstance()->BreakEquipment(slot, SLOT_ACCESSORY_2);
    }
    if (slot == 0 && !promotion) {
        ShortcutManager::GetInstance()->ClearType(0);
    }
    Inventory::GetInstance()->UpdateStackLimit();
}

int cCharacterManager::GetStatusPointTotal(int level) {
    int points = 0;
    for (int i = 1; i < level; i++) {
        points += cChrParam::GetInstance()->GetStatusPoints(i);
    }
    return points;
}

void cCharacterManager::GenerateRecruit(CharacterAppearance *appearance, UnitStats *stats, UnitSettings *settings,
                                        cChrAbility *abilities, Ability *skills, s32 *person, s32 level) {
    StatModifiers bonuses;
    abilities->Clear();
    appearance->mUnitId     = (CharacterAppearance::UnitId) 21;
    appearance->mWeapon     = 0xffff;
    appearance->mShield     = 0xffff;
    appearance->mHeadgear   = 0xffff;
    appearance->mSize       = 0;
    appearance->mKind       = CharacterAppearance::KIND_PLAYER;
    appearance->mWeaponType = 0;
    int gender              = RandomInclusive(1);
    int job                 = 6;
    if (GetGameData()->mFlags->Test(1845) && GetGameData()->mFlags->Test(1835)) {
        job += 2;
    }
    job = RandomInclusive(job) + 1;
    if (job >= 8) {
        job += 7;
    }
    int hair  = RandomInclusive(22);
    int color = RandomInclusive(7);
    // Original bug: RaiseStats finds the group of a job in another way than (job - 1) / 2, so the numbers don't fit. Jobs 2
    // and 3 can get the growth of the next group, and jobs 5, 6 and 15 never use some of theirs.
    const u8 counts[9] = {4, 3, 2, 3, 3, 3, 3, 1, 1};
    u8 growth          = RandomRangeInclusive(0, counts[(job - 1) / 2] - 1);
    *person            = RandomRangeInclusive(0, 6);
    u8 baseDiff        = RandomRangeInclusive(0, 2);
    s16 baseLevel      = level - baseDiff;
    if (baseLevel <= 0) {
        baseLevel = 1;
    }
    settings->mElement                                      = UnitSettings::ELEMENT_NEUTRAL;
    settings->mRace                                         = UnitSettings::RACE_DEMI_HUMAN;
    settings->mCelestialType                                = UnitSettings::CELESTIAL_SUN;
    settings->mPhysicalRates[UnitSettings::PHYSICAL_SLASH]  = 100;
    settings->mPhysicalRates[UnitSettings::PHYSICAL_BLUNT]  = 100;
    settings->mPhysicalRates[UnitSettings::PHYSICAL_PIERCE] = 100;
    settings->mElementRateValues[0]                         = 100;
    settings->mElementRateValues[1]                         = 100;
    settings->mElementRateValues[2]                         = 100;
    settings->mElementRateValues[3]                         = 100;
    settings->mElementRateValues[4]                         = 100;
    settings->mElementRateValues[5]                         = 100;
    settings->mElementRateValues[6]                         = 100;
    settings->mElementRateValues[7]                         = 100;
    settings->mElementRateValues[8]                         = 100;
    settings->mElementRateValues[9]                         = 100;
    settings->mEnemyFlags                                   = 0;
    settings->mFlags                                        = 0;
    settings->mTrust                                        = 0;
    settings->mRebirthCount                                 = 0;
    settings->mInitialStatusPoints                          = 48;
    settings->mUnk_34                                       = 0;
    settings->mGrowthIndex                                  = 0;
    settings->mTrust                                        = 300;
    settings->mGrowthIndex                                  = growth;
    appearance->mJob                                        = job + gender * 17;
    appearance->mHead                                       = hair + gender * 23;
    appearance->mPalette                                    = color + gender * 8;
    stats->mStr                                             = 1;
    stats->mInt                                             = 1;
    stats->mVit                                             = 1;
    stats->mAgi                                             = 1;
    stats->mDex                                             = 1;
    stats->mLuk                                             = 1;
    stats->mDefense                                         = 0;
    stats->mMagicDefense                                    = 0;
    stats->mBaseLevel                                       = 1;
    RaiseStats(stats, job, 24, growth);
    stats->mBaseLevel = 1;
    stats->mBaseExp   = 0;
    stats->mJobExp    = 0;
    RaiseStats(stats, job, baseLevel - 1, growth);
    int levels;
    u8 jobDiff   = RandomRangeInclusive(0, 6);
    s16 jobLevel = level - jobDiff;
    if (jobLevel <= 0) {
        jobLevel = 1;
    }
    cSkillInfo::GetInstance()->Load((s16) job);
    levels = jobLevel - 1;
    for (int i = 0; i < levels; ++i) {
        RaiseSkill(job, abilities, *person);
    }
    stats->mJobLevel = jobLevel;
    cSkillInfo::GetInstance()->DestroyInstance();
    abilities->CopyAbilities(skills, 2);
    memset(&bonuses, 0, sizeof(bonuses));
    cChrParam::GetInstance()->SetJobBonuses(&bonuses, job, stats->mJobLevel);
    cChrParam::GetInstance()->CalcStats(stats, &bonuses, NULL, job, ITEM_TYPE_COUNT, ITEM_TYPE_COUNT,
                                        appearance->mWeaponType == 4, true);
}

void cCharacterManager::RaiseStats(UnitStats *base, s32 job, s32 levels, u8 growth) {
    const int groups[17] = {6, 0, 1, 2, 3, 4, 5, 6, 0, 1, 2, 3, 4, 5, 6, 7, 8};
    for (int i = 0; i < levels; i++) {
        if (base->mBaseLevel >= 46) {
            cFnpcParamDatabase::GetInstance()->RaiseStats(base, groups[job], growth);
        }
        cFnpcParamDatabase::GetInstance()->RaiseStats(base, groups[job], growth);
        ++base->mBaseLevel;
    }
}

void cCharacterManager::RaiseSkill(s32 job, cChrAbility *abilities, s32 person) {
    struct Candidate {
        /* 00 */ int mSkillId;
        /* 04 */ u8 mLevel;
        /* 05 */ u8 mIndex;
        /* 06 */ u8 mWeight;
        /* 08 */ u16 mUses;
        /* 0C */
    };
    Candidate candidates[26];
    u8 count       = 0;
    int total      = 0;
    int skillCount = gJobData.GetSkillCount(job);
    u8 column;
    int group;
    int id;

    int i = 0;
    if (skillCount > 0) {
        group = 7 * person;
        do {
            id         = gJobData.GetSkillId(job, (u8) i);
            int result = cSkillInfo::GetInstance()->CheckRequirements(id, abilities, job);
            if (result != 1 && result != 2 && result != 3) {
                continue;
            }
            int rank = 0;
            if (job >= 8) {
                rank = 1;
            }
            // Original bug: cChrAbility::AddSkill reads the weight at person + 7 * rank. This reads 7 * person * rank, which
            // ignores the person for the first jobs, and leaves the table for person 2 and up.
            column = rank * group;

            candidates[count].mSkillId = id;
            candidates[count].mLevel   = abilities->GetSkillLevel(candidates[count].mSkillId);
            candidates[count].mUses    = abilities->GetSkillUses(candidates[count].mSkillId);
            if (candidates[count].mLevel == 0xff) {
                candidates[count].mLevel = 0;
            }
            if (cSkillDatabase::GetInstance()->GetSkill(id)->GetMaxLevel() > candidates[count].mLevel) {
                candidates[count].mWeight =
                    candidates[count].mLevel + cSkillDatabase::GetInstance()->GetSkill(id)->GetWeight(column);
                candidates[count].mIndex = i;
                total += candidates[count].mWeight;
                ++count;
            }
        } while (++i < skillCount);
    }
    int roll = RandomRangeInclusive(0, total);
    int sum  = 0;
    for (int i = 0; i < count; ++i) {
        sum += candidates[i].mWeight;
        if (roll <= sum) {
            abilities->AddSkill(candidates[i].mSkillId, candidates[i].mLevel + 1, candidates[i].mIndex, person, job,
                                candidates[i].mUses);
            return;
        }
    }
}

void cCharacterManager::SetHidden(bool hidden) {
    for (int i = 0; i < 32; ++i) {
        cCharacter *character = mCharacters[i];
        if (character) {
            character->mBits.mHidden = hidden;
            if (hidden == true || !(character->mStats.mSettings.mEnemyFlags & 32)) {
                character->mBits.mShadowHidden = hidden;
            }
        }
    }
}

cCharacter *cCharacterManager::FindEnemy(int job) {
    for (int i = 0; i < 32; ++i) {
        cCharacter *character = mCharacters[i];
        if (character && character->GetAppearance().mKind == CharacterAppearance::KIND_ENEMY &&
            job == character->GetAppearance().mJob) {
            return character;
        }
    }
    return NULL;
}

cCharacter *cCharacterManager::FindNearestEnemy(const cVecFx32 &position) {
    fx32 nearest = FX32_CONST(0.8);
    int selected = 0xff;
    for (u16 i = 3; i < 13; ++i) {
        cCharacter *enemy = mCharacters[i];
        if (enemy && enemy->mStats.GetHp() > 0 && !enemy->mStats.mConditions.IsActive(cCondition::STEALTH)) {
            fx32 distance = VEC_Distance(&enemy->GetPosition(), &position);
            if (distance < nearest) {
                nearest  = distance;
                selected = i;
            }
        }
    }
    return selected != 0xff ? mCharacters[selected] : NULL;
}

void cCharacterManager::CopyConditions(u8 source, u8 target) {
    cCharacter *from = GetCharacter(source);
    cCharacter *to   = GetCharacter(target);
    if (!from || !to) {
        return;
    }
    cCondition *old        = &from->mStats.mConditions;
    cCondition *conditions = &to->mStats.mConditions;
    to->ClearEffect();
    for (int i = 1; i < 11; ++i) {
        conditions->RequestRemoval(i);
        u8 effect = conditions->GetEffect(conditions->mPending);
        if (effect != 0xff) {
            EffectManager::GetInstance()->RemoveEffect(effect);
            conditions->SetEffect(conditions->mCurrent, 0xff);
        }
        conditions->Remove(i);
    }
    for (cCondition::Entry *p = old->mAilments; p; p = p->mNext) {
        conditions->Add(p->mId, FX32_CONST(120), 0, 0);
    }
}

void cCharacterManager::UploadTextures(s32 arg) {
    for (int i = 0; i < 32; ++i) {
        if (mCharacters[i]) {
            mCharacters[i]->UploadTextures(arg);
        }
    }
}

void cCharacterManager::ClearSpawns() {
    mSpawnPending  = 0;
    mSpawnTimer    = 0;
    mSummonPending = 0;
}
