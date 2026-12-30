#include "Character/cEnemyData.hpp"
#include "054_FieldMenuMap/cFieldMenuMap.hpp"
#include "Character/cAction.hpp"
#include "Character/cChrParam.hpp"
#include "Effect/EffectManager.hpp"
#include "Graphics/FadeManager.hpp"
#include "Item/Inventory.hpp"
#include "Item/cItemDatabase.hpp"
#include "Menu/MenuManager.hpp"
#include "Script/CAdvManager.hpp"
#include "Script/CAdvScript.hpp"
#include "Sound/SoundManager.hpp"
#include "System/GameData.hpp"
#include "System/Memory.hpp"
#include "System/Random.hpp"

#include <stdio.h>
#include <string.h>

#pragma thumb on

static cEnemyData *sInstance;

cEnemyData::cEnemyData() :
    mBuffer(0) {
    mEnemies = NULL;
    mNames   = NULL;
    mCount   = 0;
}

cEnemyData::~cEnemyData() {
    Free();
}

cEnemyData *cEnemyData::GetInstance() {
    if (!sInstance) {
        sInstance = new(0, NULL, 0) cEnemyData();
    }
    return sInstance;
}

void cEnemyData::Load() {
    char path[64];
    sprintf(path, "/script/dbs/enemylist%s.ldb", gGameData->GetLanguageSuffix(gGameData->mLanguage));
    mBuffer.LoadFile(path);
    u8 *data = mBuffer.mData;
    memcpy(&mCount, data, sizeof(mCount));
    mEnemies = (Enemy *) (data + 4);
    mNames   = (char *) (mEnemies + mCount);
    for (u32 i = 0; i < mCount; ++i) {
        mEnemies[i].mName += (u32) mNames;
    }
}

void cEnemyData::Apply(u8 slot, u8 id) {
    const fx32 rates[10][2] = {
        {FX32_CONST(1.5), FX32_CONST(1.2)}, {FX32_CONST(1.5), FX32_CONST(1.2)}, {FX32_CONST(1.5), FX32_CONST(1.2)},
        {FX32_CONST(1.5), FX32_CONST(1.2)}, {FX32_CONST(1.5), FX32_CONST(1.5)}, {FX32_CONST(2), FX32_CONST(1.5)},
        {FX32_CONST(3), FX32_CONST(2)},     {FX32_CONST(3), FX32_CONST(2)},     {FX32_CONST(4), FX32_CONST(2)},
        {FX32_CONST(5), FX32_CONST(2.5)},
    };
    UnitStats stats;
    fx32 hpRate        = FX32_ONE;
    fx32 statRate      = FX32_ONE;
    cAction *character = static_cast<cAction *>(gCharacterManager->GetCharacter(slot));
    Enemy *enemy       = &mEnemies[id];
    u8 flags           = enemy->mFlags;
    if (gGameData->mMapType >= GameData::MAP_TOWER_LOW && gGameData->mMapType <= GameData::MAP_TOWER_HIGH) {
        s32 floor = gGameData->mFloor;
        hpRate    = rates[(floor - 1) / 5][0];
        statRate  = rates[(floor - 1) / 5][1];
        if (floor > 20) {
            flags |= 2;
        }
    }
    CharacterAppearance appearance = character->GetAppearance();
    switch (appearance.mJob) {
        case 84:
        case 85:
            appearance.mWeaponType = 11;
            break;
        case 36:
            appearance.mWeaponType = 6;
            break;
        case 62:
        case 82:
        case 119:
            appearance.mWeaponType = 8;
            break;
        case 68:
        case 100:
            appearance.mWeaponType = 9;
            break;
        case 75:
        case 87:
        case 125:
            appearance.mWeaponType = 10;
            break;
        default:
            appearance.mWeaponType = 5;
            break;
    }
    appearance.mSize = enemy->mSize;
    character->SetAppearance(appearance);
    strcpy(character->mName, enemy->mName);
    character->mStats.SetBaseLevel(enemy->mLevel);
    s32 hp = enemy->mHp;
    hp     = FX_MulInline(FX32_CONST(hp), hpRate);
    character->mStats.SetMaxHp(hp >> FX32_SHIFT, character->GetAppearance().mKind == CharacterAppearance::KIND_ENEMY);
    character->mStats.SetHp(hp >> FX32_SHIFT);
    character->mStats.SetSp(10000);
    character->mStats.SetMaxSp(10000);
    character->mStats.SetStr(enemy->mStr);
    character->mStats.SetInt(FX_MulInline(FX32_CONST(enemy->mInt), statRate) >> 12);
    character->mStats.SetVit(enemy->mVit);
    character->mStats.SetDex(enemy->mDex);
    character->mStats.SetAgi(enemy->mAgi);
    character->mStats.SetLuk(enemy->mLuk);
    character->mStats.SetMaxAttack(FX_MulInline(FX32_CONST(enemy->mMaxAttack), statRate) >> 12);
    character->mStats.SetMinAttack(FX_MulInline(FX32_CONST(enemy->mMinAttack), statRate) >> 12);
    character->mStats.SetDefense(enemy->mDefense);
    character->mStats.SetMagicDefense(enemy->mMagicDefense);
    character->mStats.SetAttackSpeed(enemy->mAttackSpeed);
    character->mStats.SetBaseExp(enemy->mBaseExp);
    character->mStats.SetJobExp(enemy->mJobExp);
    character->mStats.SetElement(enemy->mElement);
    character->mStats.SetRace(enemy->mRace);
    character->mStats.SetCelestialType(enemy->mCelestialType);
    character->mStats.SetPhysicalRates(enemy->mPhysicalRates);
    character->mStats.SetElementRates(enemy->mElementRates);
    for (s32 i = 0; i < 17; i++) {
        u8 skill = enemy->mSkills[i];
        u8 level = enemy->mLevels[i];
        if (skill != 0xff) {
            character->mAbilities.AddSkill(skill, level, i, 7, 17, 0);
        }
    }
    character->mIdleDuration = enemy->mIdleDuration;
    character->mWalkDuration = enemy->mWalkDuration;
    character->mAggroRange   = enemy->mAggroRange;
    character->mFloatHeight  = enemy->mFloatHeight;
    cVecFx32 scale;
    scale.Set(enemy->mScale, enemy->mScale, FX32_ONE);
    character->mScale     = scale;
    character->mMoveSpeed = enemy->mMoveSpeed;
    StatModifiers bonuses;
    character->mStats.GetBase(&stats);
    character->mStats.GetBonuses(&bonuses);
    cChrParam::GetInstance()->CalcEnemyStats(&stats, &bonuses, 0, 0);
    character->mStats.SetBase(&stats);
    character->mStats.SetEnemyFlags(flags);
    character->mAttackTiming = enemy->mAttackTiming;
}

void cEnemyData::PlaySound(s32 event, s32 id) {
    Enemy *enemy = &mEnemies[id];
    if (FadeManager::GetInstance()->mFading || gGameData->GetDungeonSyncPhase()) {
        return;
    }
    switch (event) {
        case 0:
            if (enemy->mAttackSound) {
                gSoundManager->PlaySound(enemy->mAttackSound, -1);
            }
            break;
        case 1:
            if (enemy->mDeathSound) {
                gSoundManager->PlaySound(enemy->mDeathSound, -1);
            }
            break;
        case 2:
            if (CAdvManager::GetInstance()->mScript->IsRunning()) {
                return;
            }
            if (enemy->mMoveSound) {
                gSoundManager->PlaySound(enemy->mMoveSound, -1);
            }
            break;
    }
}

static inline cFieldMenuMap *GetFieldMap() {
    return static_cast<cFieldMenuMap *>(MenuManager::GetInstance()->GetSubMenu());
}

bool cEnemyData::DropItem(s32 id, s32 bonus, s32 slot) {
    Enemy *enemy = &mEnemies[id];
    s16 total    = 0;
    s16 roll     = RandomRangeInclusive(0, 100);
    EffectSpawn effect;
    effect.mParams.Init();
    effect.mPosition = gCharacterManager->GetCharacter(slot)->GetPosition();
    for (s32 i = 0; i < 8; i++) {
        if (enemy->mDropIds[i] == -1) {
            continue;
        }
        total += enemy->mDropRates[i];
        if (roll <= (i == 0 ? total : total + bonus)) {
            bool added;
            if (enemy->mDropTypes[i] >= ITEM_KNIFE && enemy->mDropTypes[i] <= ITEM_ACCESSORY) {
                Inventory *inventory = Inventory::GetInstance();
                added                = inventory->AddEquipment((ItemType) enemy->mDropTypes[i], enemy->mDropIds[i], true);
                effect.mParams.mId   = 231;
            } else if (enemy->mDropTypes[i] == ITEM_CARD) {
                Inventory *inventory = Inventory::GetInstance();
                added                = inventory->AddCard(enemy->mDropIds[i], 1, true);
                effect.mParams.mId   = 233;
            } else {
                Inventory *inventory = Inventory::GetInstance();
                added                = inventory->AddItem((ItemType) enemy->mDropTypes[i], enemy->mDropIds[i], 1, true, true);
                effect.mParams.mId   = 232;
            }
            const char *name =
                cItemDatabase::GetInstance()->GetItem((ItemType) enemy->mDropTypes[i], enemy->mDropIds[i])->GetName();
            if (added) {
                GetFieldMap()->ShowMessage(2, name, 0);
            } else if (enemy->mDropTypes[i] >= ITEM_KNIFE && enemy->mDropTypes[i] <= ITEM_ACCESSORY) {
                GetFieldMap()->ShowMessage(9, name, 0);
            } else {
                GetFieldMap()->ShowMessage(10, name, 0);
            }
            EffectManager::GetInstance()->CreateEffect(&effect.mParams, effect.mPosition, false);
            gSoundManager->PlaySound(56, -1);
            return true;
        }
    }
    return false;
}

bool cEnemyData::StealItem(s32 id) {
    Enemy *enemy  = &mEnemies[id];
    u8 indices[8] = {};
    u8 count      = 0;
    for (u8 i = 2; i < 8; i++) {
        if (enemy->mDropIds[i] != -1) {
            indices[count] = i;
            ++count;
        }
    }
    if (!count) {
        GetFieldMap()->ShowMessage(17, NULL, 0);
        return false;
    }
    u8 index;
    if (count == 1) {
        index = indices[0];
    } else {
        index = indices[(u16) RandomRangeInclusive(0, count - 1)];
    }
    if (enemy->mDropTypes[index] >= ITEM_KNIFE && enemy->mDropTypes[index] <= ITEM_ACCESSORY) {
        Inventory *inventory = Inventory::GetInstance();
        if (inventory->AddEquipment((ItemType) enemy->mDropTypes[index], enemy->mDropIds[index], true)) {
            cItemBase *item =
                cItemDatabase::GetInstance()->GetItem((ItemType) enemy->mDropTypes[index], enemy->mDropIds[index]);
            cFieldMenuMap *map = GetFieldMap();
            map->ShowMessage(2, item->GetName(), 0);
        } else {
            GetFieldMap()->ShowMessage(9, NULL, 0);
        }
    } else {
        Inventory *inventory = Inventory::GetInstance();
        bool added           = inventory->AddItem((ItemType) enemy->mDropTypes[index], enemy->mDropIds[index], 1, true, true);
        const char *name =
            cItemDatabase::GetInstance()->GetItem((ItemType) enemy->mDropTypes[index], enemy->mDropIds[index])->GetName();
        if (added) {
            GetFieldMap()->ShowMessage(2, name, 0);
        } else {
            GetFieldMap()->ShowMessage(10, name, 0);
        }
    }
    return true;
}

void cEnemyData::Free() {
    if (mEnemies) {
        delete[] mEnemies;
        mEnemies = NULL;
    }
    mNames = NULL;
    mCount = 0;
}
