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
    sprintf(path, "/script/dbs/enemylist%s.ldb", data_020ddb30->GetLanguageSuffix(data_020ddb30->mLanguage));
    mBuffer.func_02040528(path);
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
    cAction *character = static_cast<cAction *>(data_020ddb08->GetCharacter(slot));
    Enemy *enemy       = &mEnemies[id];
    u8 flags           = enemy->mFlags;
    if (data_020ddb30->mMapType >= 67 && data_020ddb30->mMapType <= 69) {
        s32 floor = data_020ddb30->mFloor;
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
            appearance.mUnk_24 = 11;
            break;
        case 36:
            appearance.mUnk_24 = 6;
            break;
        case 62:
        case 82:
        case 119:
            appearance.mUnk_24 = 8;
            break;
        case 68:
        case 100:
            appearance.mUnk_24 = 9;
            break;
        case 75:
        case 87:
        case 125:
            appearance.mUnk_24 = 10;
            break;
        default:
            appearance.mUnk_24 = 5;
            break;
    }
    appearance.mUnk_1C = enemy->mUnk_F4;
    character->SetAppearance(appearance);
    strcpy(character->mName, enemy->mName);
    character->mStats.SetBaseLevel(enemy->mLevel);
    s32 hp = enemy->mHp;
    hp     = FX_MulInline(FX32_CONST(hp), hpRate);
    character->mStats.SetMaxHp(hp >> FX32_SHIFT, character->GetAppearance().mUnk_20 == 1);
    character->mStats.SetHp(hp >> FX32_SHIFT);
    character->mStats.SetSp(10000);
    character->mStats.SetMaxSp(10000);
    character->mStats.SetStr(enemy->mStr);
    character->mStats.SetInt(FX_MulInline(FX32_CONST(enemy->mInt), statRate) >> 12);
    character->mStats.SetVit(enemy->mVit);
    character->mStats.SetDex(enemy->mDex);
    character->mStats.SetAgi(enemy->mAgi);
    character->mStats.SetLuk(enemy->mLuk);
    character->mStats.func_02095994(FX_MulInline(FX32_CONST(enemy->mUnk_32), statRate) >> 12);
    character->mStats.func_02095980(FX_MulInline(FX32_CONST(enemy->mUnk_2C), statRate) >> 12);
    character->mStats.func_020959a8(enemy->mUnk_30);
    character->mStats.func_020959e0(enemy->mUnk_36);
    character->mStats.func_02095a3c(enemy->mUnk_A2);
    character->mStats.SetBaseExp(enemy->mBaseExp);
    character->mStats.SetJobExp(enemy->mJobExp);
    character->mStats.func_02095db8(enemy->mUnk_44);
    character->mStats.func_02095dbc(enemy->mUnk_48);
    character->mStats.func_02095dc0(enemy->mUnk_4C);
    character->mStats.func_02095dc4(enemy->mUnk_50);
    character->mStats.func_02095dec(enemy->mElements);
    for (s32 i = 0; i < 17; i++) {
        u8 skill = enemy->mSkills[i];
        u8 level = enemy->mLevels[i];
        if (skill != 0xff) {
            character->mAbilities.AddSkill(skill, level, i, 7, 17, 0);
        }
    }
    character->mIdleDuration = enemy->mUnk_D8;
    character->mWalkDuration = enemy->mUnk_DC;
    character->mAggroRange   = enemy->mUnk_E0;
    character->mUnk_3B8      = enemy->mUnk_E8;
    cVecFx32 scale;
    scale.Set(enemy->mScale, enemy->mScale, FX32_ONE);
    character->mScale   = scale;
    character->mUnk_300 = enemy->mUnk_E4;
    StatModifiers bonuses;
    character->mStats.GetBase(&stats);
    character->mStats.GetBonuses(&bonuses);
    cChrParam::GetInstance()->func_0205cd78(&stats, &bonuses, 0, 0);
    character->mStats.SetBase(&stats);
    character->mStats.func_02095e58(flags);
    character->mUnk_310 = enemy->mUnk_F8;
}

void cEnemyData::PlaySound(s32 event, s32 id) {
    Enemy *enemy = &mEnemies[id];
    if (FadeManager::GetInstance()->mFading || data_020ddb30->GetDungeonSyncPhase()) {
        return;
    }
    switch (event) {
        case 0:
            if (enemy->mSound0) {
                data_020ddbd8->PlaySound(enemy->mSound0, -1);
            }
            break;
        case 1:
            if (enemy->mSound1) {
                data_020ddbd8->PlaySound(enemy->mSound1, -1);
            }
            break;
        case 2:
            if (CAdvManager::GetInstance()->mScript->IsRunning()) {
                return;
            }
            if (enemy->mSound2) {
                data_020ddbd8->PlaySound(enemy->mSound2, -1);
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
    effect.mPosition = data_020ddb08->GetCharacter(slot)->GetPosition();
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
            data_020ddbd8->PlaySound(56, -1);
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
