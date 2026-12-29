#include "Script/CommonScript.hpp"
#include "054_FieldMenuMap/cFieldMenuMap.hpp"
#include "Character/cCharacter.hpp"
#include "Character/cChrParam.hpp"
#include "Guild/cGuildManager.hpp"
#include "Item/Inventory.hpp"
#include "Map/cMap.hpp"
#include "Menu/MenuManager.hpp"
#include "Script/CAdvManager.hpp"
#include "Script/CAdvScript.hpp"
#include "Script/CFlag.hpp"
#include "Sound/SoundManager.hpp"
#include "System/GameData.hpp"
#include "System/Memory.hpp"
#include "System/Random.hpp"

#include <stdio.h>
#include <string.h>

#pragma thumb on

extern const char *gCharacterNames[];

static CommonScript *sInstance;

extern "C" {
int Lua_OnGameFlag(lua_State *state);
int Lua_OffGameFlag(lua_State *state);
int Lua_CheckGameFlag(lua_State *state);
int Lua_SetGameProgress(lua_State *state);
int Lua_GetGameProgress(lua_State *state);
int Lua_SetMapFlag(lua_State *state);
int Lua_DispMapModel(lua_State *state);
int Lua_GetRand(lua_State *state);
int Lua_GetRandF(lua_State *state);
int Lua_PlayBgm(lua_State *state);
int Lua_PlaySe(lua_State *state);
int Lua_StopBgm(lua_State *state);
int Lua_StopSe(lua_State *state);
int Lua_SetBgmVolume(lua_State *state);
int Lua_SetSeVolume(lua_State *state);
int Lua_SetFieldBgmNo(lua_State *state);
int Lua_AddItem(lua_State *state);
int Lua_SubItem(lua_State *state);
int Lua_GetItemNum(lua_State *state);
int Lua_CheckItemAdd(lua_State *state);
int Lua_GetMoney(lua_State *state);
int Lua_SetMoney(lua_State *state);
int Lua_AddMoney(lua_State *state);
int Lua_PartyIn(lua_State *state);
int Lua_PartyOut(lua_State *state);
int Lua_GuildPartyIn(lua_State *state);
int Lua_GuildPartyOut(lua_State *state);
int Lua_IsGuildMember(lua_State *state);
int Lua_HideParty(lua_State *state);
int Lua_RegistFieldStartScript(lua_State *state);
int Lua_RegistEnemyAnnihilationScript(lua_State *state);
int Lua_GetGuildFame(lua_State *state);
int Lua_AddGuildFame(lua_State *state);
int Lua_SetGuildFame(lua_State *state);
int Lua_GetQuestID(lua_State *state);
int Lua_SetQuestID(lua_State *state);
int Lua_SearchPartyMember(lua_State *state);
int Lua_GetBaseLevel(lua_State *state);
int Lua_GetGuildBaseLevel(lua_State *state);
int Lua_GetJobLevel(lua_State *state);
int Lua_GetGuildJobLevel(lua_State *state);
int Lua_GetJob(lua_State *state);
int Lua_GetGuildJob(lua_State *state);
int Lua_GetTrust(lua_State *state);
int Lua_GetGuildTrustLv(lua_State *state);
int Lua_SetGuildTrustLv(lua_State *state);
int Lua_GetTrustLv(lua_State *state);
int Lua_GetInviteLimitNum(lua_State *state);
int Lua_GetPerson(lua_State *state);
int Lua_GetChrType(lua_State *state);
int Lua_GetChrSex(lua_State *state);
int Lua_IsBestOfFreind(lua_State *state);
int Lua_SetBestOfFreind(lua_State *state);
int Lua_IsNoClassChange(lua_State *state);
int Lua_SetNoClassChange(lua_State *state);
int Lua_IsAllNoClassChangeCheck(lua_State *state);
int Lua_AllClearNoClassChange(lua_State *state);
int Lua_ResetMultiDungeonParam(lua_State *state);
int Lua_CreateMultiDungeon(lua_State *state);
int Lua_SetMultiDungeonFloor(lua_State *state);
int Lua_GetMultiDungeonFloor(lua_State *state);
int Lua_GetMultiDungeonType(lua_State *state);
int Lua_GetMultiDungeonNo(lua_State *state);
int Lua_GetMultiDungeonStart(lua_State *state);
int Lua_GetMultiDungeonGoal(lua_State *state);
int Lua_GetMultiDungeonArea(lua_State *state);
int Lua_GetMultiDungeonRoute(lua_State *state);
int Lua_GetMultiDungeonEnemy(lua_State *state);
int Lua_GetMultiDungeonGimmick(lua_State *state);
int Lua_SetWorkValue(lua_State *state);
int Lua_GetWorkValue(lua_State *state);
int Lua_UnitStatusRefresh(lua_State *state);
int Lua_AllStatusRefresh(lua_State *state);
int Lua_UnitStatusDying(lua_State *state);
}

CommonScript::CommonScript() :
    mUnk_00(0),
    mUnk_04(0) {}

CommonScript *CommonScript::GetInstance() {
    if (!sInstance) {
        sInstance = new(0, NULL, 0) CommonScript();
    }
    return sInstance;
}

void CommonScript::Init() {}

void CommonScript::Register(LuaScript *script) {
    RegisterFlags(script);
    script->Register("GetRand", Lua_GetRand);
    script->Register("GetRandF", Lua_GetRandF);
    script->Register("PlayBgm", Lua_PlayBgm);
    script->Register("PlaySe", Lua_PlaySe);
    script->Register("StopBgm", Lua_StopBgm);
    script->Register("StopSe", Lua_StopSe);
    script->Register("SetBgmVolume", Lua_SetBgmVolume);
    script->Register("SetSeVolume", Lua_SetSeVolume);
    script->Register("SetFieldBgmNo", Lua_SetFieldBgmNo);
    script->Register("AddItem", Lua_AddItem);
    script->Register("SubItem", Lua_SubItem);
    script->Register("GetItemNum", Lua_GetItemNum);
    script->Register("CheckItemAdd", Lua_CheckItemAdd);
    script->Register("GetMoney", Lua_GetMoney);
    script->Register("SetMoney", Lua_SetMoney);
    script->Register("AddMoney", Lua_AddMoney);
    script->Register("PartyIn", Lua_PartyIn);
    script->Register("PartyOut", Lua_PartyOut);
    script->Register("HideParty", Lua_HideParty);
    script->Register("GuildPartyIn", Lua_GuildPartyIn);
    script->Register("GuildPartyOut", Lua_GuildPartyOut);
    script->Register("IsGuildMember", Lua_IsGuildMember);
    script->Register("RegistFieldStartScript", Lua_RegistFieldStartScript);
    script->Register("RegistEnemyAnnihilationScript", Lua_RegistEnemyAnnihilationScript);
    script->Register("GetGuildFame", Lua_GetGuildFame);
    script->Register("AddGuildFame", Lua_AddGuildFame);
    script->Register("SetGuildFame", Lua_SetGuildFame);
    script->Register("GetQuestID", Lua_GetQuestID);
    script->Register("SetQuestID", Lua_SetQuestID);
    script->Register("SearchPartyMember", Lua_SearchPartyMember);
    script->Register("GetBaseLevel", Lua_GetBaseLevel);
    script->Register("GetJobLevel", Lua_GetJobLevel);
    script->Register("GetGuildBaseLevel", Lua_GetGuildBaseLevel);
    script->Register("GetGuildJobLevel", Lua_GetGuildJobLevel);
    script->Register("GetJob", Lua_GetJob);
    script->Register("GetGuildJob", Lua_GetGuildJob);
    script->Register("GetTrust", Lua_GetTrust);
    script->Register("GetTrustLv", Lua_GetTrustLv);
    script->Register("GetGuildTrustLv", Lua_GetGuildTrustLv);
    script->Register("SetGuildTrustLv", Lua_SetGuildTrustLv);
    script->Register("GetInviteLimitNum", Lua_GetInviteLimitNum);
    script->Register("GetPerson", Lua_GetPerson);
    script->Register("GetChrType", Lua_GetChrType);
    script->Register("GetChrSex", Lua_GetChrSex);
    script->Register("IsBestOfFreind", Lua_IsBestOfFreind);
    script->Register("SetBestOfFreind", Lua_SetBestOfFreind);
    script->Register("IsNoClassChange", Lua_IsNoClassChange);
    script->Register("SetNoClassChange", Lua_SetNoClassChange);
    script->Register("IsAllNoClassChangeCheck", Lua_IsAllNoClassChangeCheck);
    script->Register("AllClearNoClassChange", Lua_AllClearNoClassChange);
    script->Register("SetMapFlag", Lua_SetMapFlag);
    script->Register("DispMapModel", Lua_DispMapModel);
    script->Register("SetWorkValue", Lua_SetWorkValue);
    script->Register("GetWorkValue", Lua_GetWorkValue);
    script->Register("UnitStatusRefresh", Lua_UnitStatusRefresh);
    script->Register("AllStatusRefresh", Lua_AllStatusRefresh);
    script->Register("UnitStatusDying", Lua_UnitStatusDying);
}

void CommonScript::RegisterMultiDungeon(LuaScript *script) {
    script->Register("ResetMultiDungeonParam", Lua_ResetMultiDungeonParam);
    script->Register("CreateMultiDungeon", Lua_CreateMultiDungeon);
    script->Register("SetMultiDungeonFloor", Lua_SetMultiDungeonFloor);
    script->Register("GetMultiDungeonFloor", Lua_GetMultiDungeonFloor);
    script->Register("GetMultiDungeonType", Lua_GetMultiDungeonType);
    script->Register("GetMultiDungeonNo", Lua_GetMultiDungeonNo);
    script->Register("GetMultiDungeonStart", Lua_GetMultiDungeonStart);
    script->Register("GetMultiDungeonGoal", Lua_GetMultiDungeonGoal);
    script->Register("GetMultiDungeonArea", Lua_GetMultiDungeonArea);
    script->Register("GetMultiDungeonRoute", Lua_GetMultiDungeonRoute);
    script->Register("GetMultiDungeonEnemy", Lua_GetMultiDungeonEnemy);
    script->Register("GetMultiDungeonGimmick", Lua_GetMultiDungeonGimmick);
}

void CommonScript::RegisterFlags(LuaScript *script) {
    script->Register("OnGameFlag", Lua_OnGameFlag);
    script->Register("OffGameFlag", Lua_OffGameFlag);
    script->Register("CheckGameFlag", Lua_CheckGameFlag);
    script->Register("SetGameProgress", Lua_SetGameProgress);
    script->Register("GetGameProgress", Lua_GetGameProgress);
}

int Lua_OnGameFlag(lua_State *state) {
    LuaScript script(state);
    data_020ddb30->mFlags->Set(script.GetInt(1));
    return 0;
}

int Lua_OffGameFlag(lua_State *state) {
    LuaScript script(state);
    data_020ddb30->mFlags->Clear(script.GetInt(1));
    return 0;
}

int Lua_CheckGameFlag(lua_State *state) {
    LuaScript script(state);
    script.PushBool(data_020ddb30->mFlags->Test(script.GetInt(1)));
    return 1;
}

int Lua_SetGameProgress(lua_State *state) {
    LuaScript script(state);
    data_020ddb30->mProgress = script.GetInt(1);
    return 0;
}

int Lua_GetGameProgress(lua_State *state) {
    LuaScript script(state);
    script.PushInt(data_020ddb30->mProgress);
    return 1;
}

int Lua_SetMapFlag(lua_State *state) {
    LuaScript script(state);
    s32 map = script.GetInt(1);
    data_020ddb30->mMapFlags->Set(map);
    if (map == data_020ddb30->mMapType && MenuManager::GetInstance()->GetSubMenu()->mMenuId == 0) {
        u8 number           = data_020ddb30->mMapNo;
        cFieldMenuMap *menu = static_cast<cFieldMenuMap *>(MenuManager::GetInstance()->GetSubMenu());
        menu->func_ov054_0215e3f4(map, number, true);
    }
    return 0;
}

int Lua_DispMapModel(lua_State *state) {
    LuaScript script(state);
    bool visible = script.GetBool(2);
    s32 index    = script.GetInt(1);
    cMap::GetInstance()->ShowModel(index, visible);
    return 0;
}

int Lua_GetRand(lua_State *state) {
    LuaScript script(state);
    s32 argc   = script.GetCount();
    s32 result = 0;
    switch (argc) {
        case 0:
            result = Random30();
            break;
        case 1:
            result = RandomInclusive(script.GetInt(1));
            break;
        case 2:
            result = RandomRangeInclusive(script.GetInt(1), script.GetInt(2));
            break;
    }
    script.PushInt(result);
    return 1;
}

int Lua_GetRandF(lua_State *state) {
    LuaScript script(state);
    s32 argc     = script.GetCount();
    float result = 0;
    switch (argc) {
        case 0:
            result = Random30() / float(0x40000000);
            break;
        case 1: {
            float max = script.GetFloat(1);
            result    = max * (Random30() / float(0x40000000));
            break;
        }
        case 2: {
            float min, max;
            max = script.GetFloat(2);
            min = script.GetFloat(1);
            if (min > max) {
                float swap = min;
                min        = max;
                max        = swap;
            }
            float fraction = Random30() / float(0x40000000);
            float range    = max - min;
            result         = min + range * fraction;
            break;
        }
    }
    script.PushFloat(result);
    return 1;
}

int Lua_PlayBgm(lua_State *state) {
    LuaScript script(state);
    s32 count  = script.GetCount();
    s32 id     = script.GetInt(1);
    s32 volume = count < 2 ? 127 : script.GetInt(2);
    data_020ddbd8->SetBgmVolume(volume, 0);
    data_020ddbd8->PlayBgm(id, false);
    return 0;
}

int Lua_PlaySe(lua_State *state) {
    LuaScript script(state);
    s32 count   = script.GetCount();
    s32 id      = script.GetInt(1);
    s32 volume  = count > 1 ? script.GetInt(2) : 127;
    s32 channel = data_020ddbd8->PlaySound(id, -1);
    if (channel != -1) {
        data_020ddbd8->SetSoundVolume(volume, channel);
    }
    script.PushInt(channel);
    return 1;
}

int Lua_StopBgm(lua_State *state) {
    LuaScript script(state);
    s32 fade = script.GetCount() == 0 ? 0 : script.GetInt(1);
    data_020ddbd8->StopBgm(fade);
    return 0;
}

int Lua_StopSe(lua_State *state) {
    LuaScript script(state);
    s32 count   = script.GetCount();
    s32 channel = count > 0 ? script.GetInt(1) : -1;
    s32 fade    = count > 1 ? script.GetInt(2) : 0;
    data_020ddbd8->StopSound(fade, channel);
    return 0;
}

int Lua_SetBgmVolume(lua_State *state) {
    LuaScript script(state);
    s32 count  = script.GetCount();
    s32 volume = script.GetInt(1);
    s32 fade   = count < 2 ? 0 : script.GetInt(2);
    data_020ddbd8->SetBgmVolume(volume, fade);
    return 0;
}

int Lua_SetSeVolume(lua_State *state) {
    LuaScript script(state);
    s32 channel = script.GetInt(1);
    s32 volume  = script.GetInt(2);
    data_020ddbd8->SetSoundVolume(volume, channel);
    return 0;
}

int Lua_SetFieldBgmNo(lua_State *state) {
    LuaScript script(state);
    data_020ddb30->mFieldBgm = script.GetInt(1);
    return 0;
}

int Lua_AddItem(lua_State *state) {
    LuaScript script(state);
    ItemType type = (ItemType) script.GetInt(1);
    s32 id        = script.GetInt(2);
    s32 quantity  = script.GetInt(3);
    Inventory::GetInstance()->AddItem(type, id, quantity, true, true);
    return 0;
}

int Lua_SubItem(lua_State *state) {
    LuaScript script(state);
    ItemType type = (ItemType) script.GetInt(1);
    s32 id        = script.GetInt(2);
    s32 quantity  = script.GetInt(3);
    Inventory::GetInstance()->RemoveItem(type, id, quantity, 1);
    return 0;
}

int Lua_GetItemNum(lua_State *state) {
    LuaScript script(state);
    ItemType type = (ItemType) script.GetInt(1);
    s32 id        = script.GetInt(2);
    if (type == ITEM_CARD) {
        script.PushInt(Inventory::GetInstance()->GetCardQuantity(id));
    } else {
        script.PushInt(Inventory::GetInstance()->GetQuantity(type, id, 1));
    }
    return 1;
}

int Lua_CheckItemAdd(lua_State *state) {
    LuaScript script(state);
    s32 count     = script.GetCount();
    ItemType type = (ItemType) script.GetInt(1);
    s32 id        = script.GetInt(2);
    s32 quantity  = script.GetInt(3);
    bool details  = count < 4 ? false : script.GetBool(4);
    s32 available = 0;
    script.PushInt(Inventory::GetInstance()->CheckItemAdd(type, id, quantity, &available, 1));
    if (details) {
        // The script receives only the top value in either case.
        script.PushInt(available);
    }
    return 1;
}

int Lua_GetMoney(lua_State *state) {
    LuaScript script(state);
    script.PushInt(Inventory::GetInstance()->mZeny);
    return 1;
}

int Lua_SetMoney(lua_State *state) {
    LuaScript script(state);
    s32 money = script.GetInt(1);
    Inventory::GetInstance()->SetMoney(money);
    return 0;
}

int Lua_AddMoney(lua_State *state) {
    LuaScript script(state);
    s32 amount = script.GetInt(1);
    if (amount >= 0) {
        // The retail code formats this amount even though it never displays it here.
        char text[16];
        sprintf(text, "%dZeny", amount);
        Inventory::GetInstance()->AddMoney(amount);
    } else {
        Inventory::GetInstance()->SubtractMoney(-amount);
    }
    return 0;
}

int Lua_PartyIn(lua_State *state) {
    LuaScript script(state);
    s32 slot = script.GetInt(1);
    s32 id   = script.GetInt(2);
    data_020ddb08->func_02054b28(id, (u8) slot, true);
    MenuManager::GetInstance()->func_02061738();
    return 0;
}

int Lua_PartyOut(lua_State *state) {
    LuaScript script(state);
    data_020ddb08->RemovePartyMember(script.GetInt(1));
    MenuManager::GetInstance()->func_02061738();
    return 0;
}

int Lua_GuildPartyIn(lua_State *state) {
    // Keep the IDs unsigned and the range checks signed for the original register allocation.
    LuaScript script(state);
    u32 id = script.GetInt(1);
    if ((s32) id >= 22) {
        cGuildManager *guild = cGuildManager::GetInstance();
        u32 count            = data_020ddb30->func_02074208();
        if (count >= guild->GetMemberLimit(NULL)) {
            return 0;
        }
        for (u32 i = 5; (s32) i < 16; ++i) {
            cUnit *unit = data_020ddb30->GetUnit(i);
            u8 index    = id - 17;
            if ((unit->mFlags & 1) || (unit->mFlags & 2)) {
                continue;
            }
            CharacterAppearance appearance = cChrParam::GetInstance()->mAppearances[index];
            appearance.mUnk_00             = static_cast<CharacterAppearance::UnitId>(i);
            UnitStats stats                = cChrParam::GetInstance()->mStats[index];
            const AbilityData *abilities   = cChrParam::GetInstance()->mAbilities;
            AbilityData skills             = abilities[index];
            const u8 *args                 = cChrParam::GetInstance()->mUnk_34;
            s32 arg                        = args[index];
            const s32 *growthIndices       = cChrParam::GetInstance()->mGrowthIndices;
            s32 growth                     = growthIndices[index];
            Inventory::GetInstance()->CopyEquipment(id, i);
            Inventory::GetInstance()->func_02094860(i, NULL);
            StatModifiers mods;
            ItemType left, right;
            memset(&mods, 0, sizeof(mods));
            cChrParam *params = cChrParam::GetInstance();
            s32 job           = appearance.mJob;
            job %= 17;
            s32 jobLevel = stats.mJobLevel;
            // Fake match: keeping the signed byte conversion avoids rescheduling the next equipment lookup.
            params->func_0205cffc(&mods, job, (s8) jobLevel);
            cChrParam::GetInstance()->func_0205d328(&mods, i, NULL);
            Inventory::GetInstance()->GetEquippedItem(i, SLOT_LEFT_HAND, &left, NULL);
            Inventory::GetInstance()->GetEquippedItem(i, SLOT_RIGHT_HAND, &right, NULL);
            cChrParam::GetInstance()->func_0205ccdc(&stats, &mods, NULL, job, left, right, appearance.mUnk_24 == 4, true);
            unit->mAppearance = appearance;
            unit->mUnk_208    = arg;
            unit->mUnk_20C    = 6;
            unit->InitSettings(growth);
            unit->mStats = stats;
            unit->SetAbilities(skills);
            strcpy(unit->mName, gCharacterNames[id + 26 * data_020ddb30->mLanguage]);
            unit->mFlags |= 4;
            Inventory::GetInstance()->func_020947bc(i);
            id = i;
            break;
        }
    }
    cUnit *unit = data_020ddb30->GetUnit(id);
    unit->mFlags |= 1;
    unit->mFlags &= ~2;
    script.PushInt(id);
    return 1;
}

int Lua_GuildPartyOut(lua_State *state) {
    LuaScript script(state);
    s32 id      = script.GetInt(1);
    cUnit *unit = data_020ddb30->GetUnit(id);
    unit->mFlags &= ~1;
    unit->mFlags |= 2;
    for (s32 i = 0; i < 3; i++) {
        cCharacter *character = data_020ddb08->GetCharacter(i);
        if (character && id == character->GetAppearance().mUnk_00) {
            data_020ddb08->RemovePartyMember(i);
            MenuManager::GetInstance()->func_02061738();
            break;
        }
    }
    return 0;
}

int Lua_IsGuildMember(lua_State *state) {
    LuaScript script(state);
    script.PushBool(data_020ddb30->GetUnit(script.GetInt(1))->mFlags & 1);
    return 1;
}

int Lua_HideParty(lua_State *state) {
    LuaScript script(state);
    s32 count = script.GetCount();
    s32 slot  = script.GetInt(1);
    bool hide = script.GetBool(2);
    if (!hide) {
        data_020ddb08->func_02054b28(data_020ddb30->mPartyIds[(u8) slot], (u8) slot, true);
    } else {
        data_020ddb08->func_020559a4(slot);
    }
    if (count == 2) {
        MenuManager::GetInstance()->func_02061738();
    } else if (count == 3) {
        if (script.GetBool(3)) {
            MenuManager::GetInstance()->func_02061738();
        } else {
            MenuManager::GetInstance()->GetSubMenu()->mRedraw = true;
        }
    }
    return 0;
}

int Lua_RegistFieldStartScript(lua_State *state) {
    LuaScript script(state);
    BOOL running = CAdvManager::GetInstance()->mScript->IsRunning();
    if (!running) {
        strcpy(data_020ddb30->mScript, script.GetString(1));
    }
    return 0;
}

int Lua_RegistEnemyAnnihilationScript(lua_State *state) {
    LuaScript script(state);
    strcpy(data_020ddb30->mEnemyAnnihilationScript, script.GetString(1));
    return 0;
}

int Lua_GetGuildFame(lua_State *state) {
    LuaScript script(state);
    script.PushInt(cGuildManager::GetInstance()->mFame);
    return 1;
}

int Lua_AddGuildFame(lua_State *state) {
    LuaScript script(state);
    s32 amount = script.GetInt(1);
    if (amount > 0) {
        cGuildManager::GetInstance()->AddFame(amount);
    } else {
        cGuildManager::GetInstance()->SubtractFame(-amount);
    }
    return 0;
}

int Lua_SetGuildFame(lua_State *state) {
    LuaScript script(state);
    bool list = script.GetBool(2);
    u32 id    = cGuildManager::GetInstance()->mQuestId;
    cQuestInfo::GetInstance()->Load(id / 6, list);
    cQuestInfo::Quest *quest = &cQuestInfo::GetInstance()->mQuests[id % 6];
    s32 amount               = (u32) script.GetInt(1) <= 1 ? quest->mFameValues[0] : quest->mFameValues[1];
    cGuildManager::GetInstance()->AddFame(amount);
    return 0;
}

int Lua_GetQuestID(lua_State *state) {
    LuaScript script(state);
    script.PushInt(cGuildManager::GetInstance()->mQuestId);
    return 1;
}

int Lua_SetQuestID(lua_State *state) {
    LuaScript script(state);
    s32 id                                 = script.GetInt(1);
    cGuildManager::GetInstance()->mQuestId = id;
    return 0;
}

int Lua_SearchPartyMember(lua_State *state) {
    LuaScript script(state);
    for (s32 i = 0; i < 3; i++) {
        if (data_020ddb30->mPartyIds[(u8) i] == script.GetInt(1)) {
            script.PushBool(true);
            return 1;
        }
    }
    script.PushBool(false);
    return 1;
}

int Lua_GetBaseLevel(lua_State *state) {
    LuaScript script(state);
    cCharacter *character = data_020ddb08->GetCharacter(script.GetInt(1));
    script.PushInt(character->mStats.GetBaseLevel());
    return 1;
}

int Lua_GetGuildBaseLevel(lua_State *state) {
    LuaScript script(state);
    cUnit *unit = data_020ddb30->GetUnit(script.GetInt(1));
    script.PushInt((u8) unit->GetStats().mBaseLevel);
    return 1;
}

int Lua_GetJobLevel(lua_State *state) {
    LuaScript script(state);
    cCharacter *character = data_020ddb08->GetCharacter(script.GetInt(1));
    script.PushInt(character->mStats.GetJobLevel());
    return 1;
}

int Lua_GetGuildJobLevel(lua_State *state) {
    LuaScript script(state);
    cUnit *unit = data_020ddb30->GetUnit(script.GetInt(1));
    script.PushInt((u8) unit->GetStats().mJobLevel);
    return 1;
}

int Lua_GetJob(lua_State *state) {
    LuaScript script(state);
    s32 job               = 17;
    cCharacter *character = data_020ddb08->GetCharacter(script.GetInt(1));
    if (character) {
        job = character->mJob;
    }
    script.PushInt(job);
    return 1;
}

int Lua_GetGuildJob(lua_State *state) {
    LuaScript script(state);
    cUnit *unit = data_020ddb30->GetUnit(script.GetInt(1));
    script.PushInt(unit->GetAppearance().mJob % 17);
    return 1;
}

int Lua_GetTrust(lua_State *state) {
    LuaScript script(state);
    cCharacter *character = data_020ddb08->GetCharacter(script.GetInt(1));
    script.PushInt(character->mStats.mSettings.mTrust);
    return 1;
}

int Lua_GetGuildTrustLv(lua_State *state) {
    LuaScript script(state);
    cUnit *unit           = data_020ddb30->GetUnit(script.GetInt(1));
    UnitSettings settings = unit->GetSettings();
    script.PushInt(cChrParam::GetInstance()->GetTrustLevel(settings.mTrust));
    return 1;
}

int Lua_SetGuildTrustLv(lua_State *state) {
    LuaScript script(state);
    cUnit *unit           = data_020ddb30->GetUnit(script.GetInt(1));
    UnitSettings settings = unit->GetSettings();
    s32 level             = script.GetInt(2);
    settings.mTrust       = cChrParam::GetInstance()->mTrustThresholds[(u16) level];
    unit->mSettings       = settings;
    return 0;
}

int Lua_GetTrustLv(lua_State *state) {
    LuaScript script(state);
    cCharacter *character = data_020ddb08->GetCharacter(script.GetInt(1));
    u16 trust             = character->mStats.mSettings.mTrust;
    cChrParam *params     = cChrParam::GetInstance();
    script.PushInt(params->GetTrustLevel(trust));
    return 1;
}

int Lua_GetInviteLimitNum(lua_State *state) {
    LuaScript script(state);
    s8 slots = cGuildManager::GetInstance()->GetMemberLimit(NULL);
    for (s32 i = 5; i <= 15; i++) {
        cUnit *unit = data_020ddb30->GetUnit(i);
        if ((unit->mFlags & 1) || (unit->mFlags & 2)) {
            --slots;
        }
    }
    script.PushInt(slots);
    return 1;
}

int Lua_GetPerson(lua_State *state) {
    LuaScript script(state);
    cCharacter *character = data_020ddb08->GetCharacter(script.GetInt(1));
    script.PushInt((u8) character->mPerson);
    return 1;
}

int Lua_GetChrType(lua_State *state) {
    LuaScript script(state);
    cCharacter *character = data_020ddb08->GetCharacter(script.GetInt(1));
    s16 type              = -1;
    if (character) {
        type = character->GetAppearance().mUnk_00;
    }
    script.PushInt(type);
    return 1;
}

int Lua_GetChrSex(lua_State *state) {
    LuaScript script(state);
    cCharacter *character = data_020ddb08->GetCharacter(script.GetInt(1));
    s32 sex               = 0;
    if (character && character->GetAppearance().mJob >= 17) {
        sex = 1;
    }
    script.PushInt(sex);
    return 1;
}

int Lua_IsBestOfFreind(lua_State *state) {
    LuaScript script(state);
    cCharacter *character = data_020ddb08->GetCharacter(script.GetInt(1));
    u8 index              = script.GetInt(2);
    bool result           = false;
    if (character) {
        cUnit *unit = data_020ddb30->GetUnit(character->GetAppearance().mUnk_00);
        if (index == 0) {
            result = unit->mFlags & 8;
        } else if (index == 1) {
            result = unit->mFlags & 16;
        }
    }
    script.PushBool(result);
    return 1;
}

int Lua_SetBestOfFreind(lua_State *state) {
    LuaScript script(state);
    cCharacter *character = data_020ddb08->GetCharacter(script.GetInt(1));
    // The original reads the second argument again after looking up the unit.
    script.GetInt(2);
    if (character) {
        cUnit *unit = data_020ddb30->GetUnit(character->GetAppearance().mUnk_00);
        u8 index    = script.GetInt(2);
        bool enable = script.GetBool(3);
        if (index == 0) {
            if (enable) {
                unit->mFlags |= 8;
            } else {
                unit->mFlags &= ~8;
            }
        } else if (index == 1) {
            if (enable) {
                unit->mFlags |= 16;
            } else {
                unit->mFlags &= ~16;
            }
        }
    }
    return 0;
}

int Lua_IsNoClassChange(lua_State *state) {
    LuaScript script(state);
    cCharacter *character = data_020ddb08->GetCharacter(script.GetInt(1));
    bool result           = false;
    if (character) {
        cUnit *unit = data_020ddb30->GetUnit(character->GetAppearance().mUnk_00);
        result      = unit->mFlags & 32;
    }
    script.PushBool(result);
    return 1;
}

int Lua_SetNoClassChange(lua_State *state) {
    LuaScript script(state);
    cCharacter *character = data_020ddb08->GetCharacter(script.GetInt(1));
    bool enable           = script.GetBool(2);
    if (character) {
        cUnit *unit = data_020ddb30->GetUnit(character->GetAppearance().mUnk_00);
        if (enable) {
            unit->mFlags |= 32;
        } else {
            unit->mFlags &= ~32;
        }
    }
    return 0;
}

int Lua_IsAllNoClassChangeCheck(lua_State *state) {
    LuaScript script(state);
    for (s32 i = 0; i <= 15; i++) {
        cUnit *unit = data_020ddb30->GetUnit(i);
        if ((unit->mFlags & 1) && (unit->mFlags & 32)) {
            script.PushBool(true);
            return 1;
        }
    }
    script.PushBool(false);
    return 1;
}

int Lua_AllClearNoClassChange(lua_State *state) {
    for (s32 i = 5; i <= 15; i++) {
        cUnit *unit = data_020ddb30->GetUnit(i);
        if (unit->mFlags & 1) {
            unit->mFlags &= ~32;
        }
    }
    return 0;
}

int Lua_ResetMultiDungeonParam(lua_State *state) {
    LuaScript script(state);
    data_020ddb30->ResetMultiDungeon();
    return 0;
}

int Lua_CreateMultiDungeon(lua_State *state) {
    LuaScript script(state);
    cMap::CreateMultiDungeon();
    return 0;
}

int Lua_SetMultiDungeonFloor(lua_State *state) {
    LuaScript script(state);
    data_020ddb30->mFloor = script.GetInt(1);
    return 0;
}

int Lua_GetMultiDungeonFloor(lua_State *state) {
    LuaScript script(state);
    script.PushInt(data_020ddb30->mFloor);
    return 1;
}

int Lua_GetMultiDungeonType(lua_State *state) {
    LuaScript script(state);
    script.PushInt(data_020ddb30->mDungeonType);
    return 1;
}

int Lua_GetMultiDungeonNo(lua_State *state) {
    LuaScript script(state);
    script.PushInt(data_020ddb30->mDungeonNo);
    return 1;
}

int Lua_GetMultiDungeonStart(lua_State *state) {
    LuaScript script(state);
    script.PushInt(data_020ddb30->mStart);
    return 1;
}

int Lua_GetMultiDungeonGoal(lua_State *state) {
    LuaScript script(state);
    script.PushInt(data_020ddb30->mGoal);
    return 1;
}

int Lua_GetMultiDungeonArea(lua_State *state) {
    LuaScript script(state);
    script.PushInt(data_020ddb30->mAreas[script.GetInt(1)]);
    return 1;
}

int Lua_GetMultiDungeonRoute(lua_State *state) {
    LuaScript script(state);
    u8 route = data_020ddb30->mRoutes[script.GetInt(1)];
    script.PushBool(route & 1);
    script.PushBool(route & 2);
    script.PushBool(route & 4);
    script.PushBool(route & 8);
    return 4;
}

int Lua_GetMultiDungeonEnemy(lua_State *state) {
    LuaScript script(state);
    s32 index = script.GetInt(2);
    s32 area  = script.GetInt(1);
    script.PushInt(data_020ddb30->mEnemies[area][index]);
    return 1;
}

int Lua_GetMultiDungeonGimmick(lua_State *state) {
    LuaScript script(state);
    script.PushInt(data_020ddb30->mGimmick);
    return 1;
}

int Lua_SetWorkValue(lua_State *state) {
    LuaScript script(state);
    float value                 = script.GetFloat(2);
    s32 index                   = script.GetInt(1);
    data_020ddb30->mWork[index] = value;
    return 0;
}

int Lua_GetWorkValue(lua_State *state) {
    LuaScript script(state);
    script.PushFloat(data_020ddb30->mWork[script.GetInt(1)]);
    return 1;
}

int Lua_UnitStatusRefresh(lua_State *state) {
    LuaScript script(state);
    s32 slot              = script.GetInt(1);
    cCharacter *character = data_020ddb08->GetCharacter(slot);
    if (character) {
        character->mStats.Refresh(0xffff, 0xffff);
        MenuManager::GetInstance()->GetSubMenu()->mRedraw = true;
    }
    return 0;
}

int Lua_AllStatusRefresh(lua_State *state) {
    for (s32 i = 0; i <= 15; i++) {
        cUnit *unit = data_020ddb30->GetUnit(i);
        if (unit->mFlags & 1) {
            UnitStats stats = unit->GetStats();
            if (!stats.mHp) {
                unit->SetHpSp(stats.mMaxHp, stats.mMaxSp);
            }
        }
    }
    return 0;
}

int Lua_UnitStatusDying(lua_State *state) {
    LuaScript script(state);
    s32 slot              = script.GetInt(1);
    cCharacter *character = data_020ddb08->GetCharacter(slot);
    if (character && character->mStats.mSettings.mBits.mUnk_02) {
        character->mStats.Refresh(1, character->mStats.mBase.mSp);
        MenuManager::GetInstance()->GetSubMenu()->mRedraw = true;
    }
    return 0;
}
