#include "System/GameData.hpp"
#include "Character/SharedTables.hpp"
#include "Character/cCharacter.hpp"
#include "Character/cChrParam.hpp"
#include "Character/cFnpcParamDatabase.hpp"
#include "Effect/EffectManager.hpp"
#include "Effect/cPartikun.hpp"
#include "Graphics/Renderer.hpp"
#include "Guild/cGuildManager.hpp"
#include "Item/Inventory.hpp"
#include "Item/cItemDatabase.hpp"
#include "Map/FieldController.hpp"
#include "Map/FieldCursor.hpp"
#include "Map/cMap.hpp"
#include "Menu/MenuManager.hpp"
#include "Menu/ShortcutManager.hpp"
#include "Network/Network.hpp"
#include "Script/CAdvManager.hpp"
#include "Script/CFlag.hpp"
#include "Script/CommonScript.hpp"
#include "Skill/AttackManager.hpp"
#include "Skill/SkillManager.hpp"
#include "Skill/cSkillDatabase.hpp"
#include "System/HeapManager.hpp"
#include "System/Memory.hpp"
#include "System/SaveData.hpp"
#include "System/SaveManager.hpp"
#include "System/cOverlayManager.hpp"
#include "System/cTaskManager.hpp"
#include "Text/CFontManager.hpp"

#include <base/dwc_init.h>
#include <stdio.h>
#include <string.h>

#pragma thumb on

static s16 sNameCount    = 26;
static s16 sMessageCount = 12;

static char sMessageJp00[] = "\xE3\x82\x88\xE3\x82\x8D\xE3\x81\x97\xE3\x81\x8F\xE3\x81\x8A\xE9\xA1\x98\xE3\x81\x84\xE3\x81\x97"
                             "\xE3\x81\xBE\xE3\x81\x99\xEF\xBC\x81";
static char sNameJp23[]    = "\xE3\x82\xB8\xE3\x83\xA5\xE3\x83\xAA\xE3\x82\xA8\xE3\x83\x83\xE3\x82\xBF";
static char sMessageJp02[] = "\xE5\x8A\xA9\xE3\x81\x91\xE3\x81\xA6\xEF\xBC\x81";
static char sMessageJp03[] =
    "\xE3\x81\x8A\xE7\x96\xB2\xE3\x82\x8C\xE6\xA7\x98\xE3\x81\xA7\xE3\x81\x97\xE3\x81\x9F\xEF\xBC\x81";
static char sMessageJp04[] = "\xE4\xB8\x8A\xE3\x82\xA8\xE3\x83\xAA\xE3\x82\xA2\xE3\x81\xAB\xE7\xA7\xBB\xE5\x8B\x95\xE3\x81\x97"
                             "\xE3\x81\xBE\xE3\x81\x99\xEF\xBC\x81";
static char sMessageJp05[] = "\xE4\xB8\x8B\xE3\x82\xA8\xE3\x83\xAA\xE3\x82\xA2\xE3\x81\xAB\xE7\xA7\xBB\xE5\x8B\x95\xE3\x81\x97"
                             "\xE3\x81\xBE\xE3\x81\x99\xEF\xBC\x81";
static char sMessageJp06[] = "\xE5\xB7\xA6\xE3\x82\xA8\xE3\x83\xAA\xE3\x82\xA2\xE3\x81\xAB\xE7\xA7\xBB\xE5\x8B\x95\xE3\x81\x97"
                             "\xE3\x81\xBE\xE3\x81\x99\xEF\xBC\x81";
static char sMessageJp07[] = "\xE5\x8F\xB3\xE3\x82\xA8\xE3\x83\xAA\xE3\x82\xA2\xE3\x81\xAB\xE7\xA7\xBB\xE5\x8B\x95\xE3\x81\x97"
                             "\xE3\x81\xBE\xE3\x81\x99\xEF\xBC\x81";
static char sMessageJp08[] = "\xE5\x9B\x9E\xE5\xBE\xA9\xE3\x82\x88\xE3\x82\x8D\xE3\x81\x97\xE3\x81\x8F\xEF\xBC\x81";
static char sMessageJp09[] =
    "\xE5\x85\x89\xE3\x82\x8B\xE7\x8E\x89\xE8\xA6\x8B\xE3\x81\xA4\xE3\x81\x91\xE3\x81\x9F\xEF\xBC\x81";
static char sMessageJp10[] =
    "\xE3\x82\xB9\xE3\x82\xA4\xE3\x83\x83\xE3\x83\x81\xE8\xA6\x8B\xE3\x81\xA4\xE3\x81\x91\xE3\x81\x9F\xEF\xBC\x81";
static char sMessageJp11[] = "\xE3\x83\xAF\xE3\x83\xBC\xE3\x83\x97\xE3\x81\x97\xE3\x81\xBE\xE3\x81\x99\xEF\xBC\x81";
static char sMessageJp01[] = "\xE3\x81\x82\xE3\x82\x8A\xE3\x81\x8C\xE3\x81\xA8\xE3\x81\x86\xEF\xBC\x81";
static char sNameKr16[]    = "MULTI00";
static char sNameUs14[]    = "FPC12";
static char sNameJp01[]    = "\xE3\x82\xB7\xE3\x82\xA7\xE3\x83\xA9";
static char sMessageUs04[] = "Moving up!";
static char sNameJp02[]    = "\xE3\x83\xAB\xE3\x82\xB7\xE3\x83\x95\xE3\x82\xA3";
static char sNameJp04[]    = "\xE3\x83\xAA\xE3\x83\xBC\xE3\x82\xB7\xE3\x83\xAB";
static char sMessageUs07[] = "Moving right!";
static char sMessageUs08[] = "Heal, please!";
static char sMessageUs09[] = "Found a Bright Sphere!";
static char sNameJp03[]    = "\xE3\x83\xB4\xE3\x82\xA3\xE3\x82\xBB\xE3\x83\xAB\xE3\x82\xAF";
static char sMessageUs11[] = "Warping!";
static char sMessageKr00[] = "\xEC\x9E\x98\x20\xEB\xB6\x80\xED\x83\x81\xEB\x93\x9C\xEB\xA6\xBD\xEB\x8B\x88\xEB\x8B\xA4\x21";
static char sMessageKr05[] = "";
static char sMessageKr07[] = "";
static char sMessageKr03[] = "";
static char sMessageKr04[] = "";
static char sMessageKr09[] = "";
static char sMessageKr10[] = "";
static char sMessageKr11[] = "";
static char sMessageKr02[] = "";
static char sMessageKr01[] = "";
static char sMessageKr08[] = "";
static char sMessageKr06[] = "";

static char sNameKr25[]    = "\xE3\x83\x8B\xE3\x83\xBC\xE3\x83\x8A";
static char sNameJp00[]    = "\xE3\x82\xA2\xE3\x83\xAC\xE3\x82\xB9";
static char sMessageUs05[] = "Moving down!";
static char sNameKr22[]    = "\xE3\x83\xAD\xE3\x83\xBC\xE3\x83\xAC\xE3\x83\x83\xE3\x82\xAF";
static char sMessageUs06[] = "Moving left!";
static char sNameJp09[]    = "FPC07";
static char sNameUs07[]    = "FPC05";
static char sNameUs22[]    = "Rolek";
static char sNameUs11[]    = "FPC09";
static char sNameUs19[]    = "ENEMY";
static char sNameKr12[]    = "FPC10";
static char sNameJp07[]    = "FPC05";
static char sNameJp10[]    = "FPC08";
static char sNameJp06[]    = "FPC04";
static char sNameUs09[]    = "FPC07";
static char sNameKr15[]    = "FPC13";
static char sNameUs18[]    = "MULTI02";
static char sNameJp16[]    = "MULTI00";
static char sMessageUs01[] = "Thanks!";
static char sNameKr07[]    = "FPC05";
static char sNameJp21[]    = "FPC";
static char sNameKr20[]    = "NPC";
static char sNameJp22[]    = "\xE3\x83\xAD\xE3\x83\xBC\xE3\x83\xAC\xE3\x83\x83\xE3\x82\xAF";
static char sMessageUs00[] = "Let's get started!";
static char sNameUs02[]    = "Lucifi";
static char sMessageUs03[] = "Good job!";
static char sNameUs00[]    = "Ales";
static char sNameJp24[]    = "\xE3\x83\x80\xE3\x83\xB3";
static char sNameKr04[]    = "\xEB\xA6\xAC\xEC\x8B\xA4";
static char sNameKr24[]    = "\xE3\x83\x80\xE3\x83\xB3";
static char sNameJp05[]    = "FPC03";
static char sNameKr06[]    = "FPC04";
static char sNameKr05[]    = "FPC03";
static char sNameUs06[]    = "FPC04";
static char sNameKr19[]    = "ENEMY";
static char sMessageUs02[] = "Help!";
static char sNameJp19[]    = "ENEMY";
static char sNameKr09[]    = "FPC07";
static char sNameJp12[]    = "FPC10";
static char sNameUs08[]    = "FPC06";
static char sNameUs05[]    = "FPC03";
static char sNameKr08[]    = "FPC06";
static char sNameKr17[]    = "MULTI01";
static char sNameKr18[]    = "MULTI02";
static char sNameJp17[]    = "MULTI01";
static char sNameUs12[]    = "FPC10";
static char sNameKr21[]    = "FPC";
static char sNameUs20[]    = "NPC";
static char sNameKr14[]    = "FPC12";
static char sNameUs23[]    = "Julietta";
static char sNameJp20[]    = "NPC";
static char sNameUs25[]    = "Nina";
static char sNameKr00[]    = "\xEC\x95\x84\xEB\xA0\x88\xEC\x8A\xA4";
static char sNameUs03[]    = "Viselc";
static char sNameKr02[]    = "\xEB\xA5\xB4\xEC\x8B\x9C\xED\x94\xBC";
static char sNameKr03[]    = "\xEB\xB9\x84\xEC\x84\xB8\xEB\xA5\xB4\xED\x81\xAC";
static char sNameKr01[]    = "\xEC\x8B\x9C\xEB\x9D\xBC";
static char sNameKr10[]    = "FPC08";
static char sNameKr13[]    = "FPC11";
static char sNameUs13[]    = "FPC11";
static char sNameUs04[]    = "Lisir";
static char sNameJp13[]    = "FPC11";
static char sNameJp14[]    = "FPC12";
static char sNameKr11[]    = "FPC09";
static char sNameJp15[]    = "FPC13";
static char sNameUs15[]    = "FPC13";
static char sNameJp11[]    = "FPC09";
static char sNameJp08[]    = "FPC06";
static char sNameJp18[]    = "MULTI02";
static char sNameUs16[]    = "MULTI00";
static char sNameUs17[]    = "MULTI01";
static char sNameUs10[]    = "FPC08";
static char sNameUs21[]    = "FPC";
static char sNameUs24[]    = "Dan";
static char sMessageUs10[] = "Found a Switch!";
static char sNameKr23[]    = "\xE3\x82\xB8\xE3\x83\xA5\xE3\x83\xAA\xE3\x82\xA8\xE3\x83\x83\xE3\x82\xBF";
static char sNameUs01[]    = "Sierra";
static char sNameJp25[]    = "\xE3\x83\x8B\xE3\x83\xBC\xE3\x83\x8A";

static const char *sMessages[] = {
    sMessageJp00, sMessageJp01, sMessageJp02, sMessageJp03, sMessageJp04, sMessageJp05, sMessageJp06, sMessageJp07,
    sMessageJp08, sMessageJp09, sMessageJp10, sMessageJp11, sMessageUs00, sMessageUs01, sMessageUs02, sMessageUs03,
    sMessageUs04, sMessageUs05, sMessageUs06, sMessageUs07, sMessageUs08, sMessageUs09, sMessageUs10, sMessageUs11,
    sMessageKr00, sMessageKr01, sMessageKr02, sMessageKr03, sMessageKr04, sMessageKr05, sMessageKr06, sMessageKr07,
    sMessageKr08, sMessageKr09, sMessageKr10, sMessageKr11, NULL,
};

const char *gCharacterNames[] = {
    sNameJp00, sNameJp01, sNameJp02, sNameJp03, sNameJp04, sNameJp05, sNameJp06, sNameJp07, sNameJp08, sNameJp09,
    sNameJp10, sNameJp11, sNameJp12, sNameJp13, sNameJp14, sNameJp15, sNameJp16, sNameJp17, sNameJp18, sNameJp19,
    sNameJp20, sNameJp21, sNameJp22, sNameJp23, sNameJp24, sNameJp25, sNameUs00, sNameUs01, sNameUs02, sNameUs03,
    sNameUs04, sNameUs05, sNameUs06, sNameUs07, sNameUs08, sNameUs09, sNameUs10, sNameUs11, sNameUs12, sNameUs13,
    sNameUs14, sNameUs15, sNameUs16, sNameUs17, sNameUs18, sNameUs19, sNameUs20, sNameUs21, sNameUs22, sNameUs23,
    sNameUs24, sNameUs25, sNameKr00, sNameKr01, sNameKr02, sNameKr03, sNameKr04, sNameKr05, sNameKr06, sNameKr07,
    sNameKr08, sNameKr09, sNameKr10, sNameKr11, sNameKr12, sNameKr13, sNameKr14, sNameKr15, sNameKr16, sNameKr17,
    sNameKr18, sNameKr19, sNameKr20, sNameKr21, sNameKr22, sNameKr23, sNameKr24, sNameKr25, NULL,
};

static char sKorean[]          = "_h";
static char sEnglish[]         = "_u";
static const char *sSuffixes[] = {"", sEnglish, sKorean};

static SaveManager::Request sRequests[] = {
    {SaveManager::WRITE, 0},        {SaveManager::READ, 0},         {SaveManager::WRITE, 1},
    {SaveManager::READ, 1},         {SaveManager::WRITE, 2},        {SaveManager::READ, 2},
    {SaveManager::WRITE, 3},        {SaveManager::READ, 3},         {SaveManager::CHECK, 1},
    {SaveManager::CHECK, 2},        {SaveManager::CHECK, 3},        {SaveManager::CLEAR_HEADER, 1},
    {SaveManager::CLEAR_HEADER, 2}, {SaveManager::CLEAR_HEADER, 3}, {SaveManager::CLEAR_REGION, 1},
    {SaveManager::CLEAR_REGION, 2}, {SaveManager::CLEAR_REGION, 3}, {SaveManager::CLEAR_HEADERS, 0},
    {SaveManager::ERASE, 0},
};

static const s32 sShopThresholds[5][3] = {
    {5, 10, 15}, {20000, 55000, 70000}, {8000, 25000, 40000}, {6, 12, 18}, {34000, 76000, 110000},
};

static const s32 sShopThresholds2[5][3] = {
    {3000, 7000, 20000}, {4000, 8000, 22000}, {3000, 7000, 20000}, {4000, 8000, 22000}, {4000, 9000, 23000},
};

GameData *gGameData;
static char s2DPath[64];
static char sLocalizedPath[64];

GameData *GameData::GetInstance() {
    if (!gGameData) {
        gGameData = new(0, NULL, 0) GameData();
    }
    return gGameData;
}

GameData::GameData() :
    mCellFiles(256),
    mCellPacks(128) {
    mMode            = 7;
    mMultiplayerMode = Multiplayer::MODE_NONE;
    mFieldLoaded     = 0;
    mChangingTask    = true;
    mExitRequest     = 0;
    mFlags           = NULL;
    mProgress        = 0;
    mMapFlags        = NULL;
    mLanguage        = 1;
    mSaveVersion     = 0;
    mDay             = 0;
    mDayKind         = UnitSettings::CELESTIAL_SUN;
    mMapType         = 0;
    mMapNo           = 0;
    mPosNo           = 0;
    mMapPoint        = 21;
    for (s32 i = 0; i < 3; ++i) {
        mPartyPositions[i].x = 0;
        mPartyPositions[i].y = 0;
        mPartyPositions[i].z = 0;
        mSavedPositions[i].x = 0;
        mSavedPositions[i].y = 0;
        mSavedPositions[i].z = 0;
    }
    mFieldBgm = 2;
    mUnits    = NULL;
    for (s32 i = 0; i < 3; ++i) {
        mPartyIds[i]      = -1;
        mSavedPartyIds[i] = mPartyIds[i];
    }
    for (u8 i = 0; i < 3; ++i) {
        mSavedConditions[i].mUnitId = -1;
        mSavedConditions[i].mCount  = 0;
    }
    memset(mUnk_168C, 0, sizeof(mUnk_168C));
    memset(mScript, 0, sizeof(mScript));
    memset(mEnemyAnnihilationScript, 0, sizeof(mEnemyAnnihilationScript));
    mBackupFailed = 0;
    mSaveSlot     = 0;
    mSaveData     = NULL;
    mOptions      = 24;
    mTextSpeed    = 1;
    memset(mMemo, 0, sizeof(mMemo));
    memset(mQuickMessages, 0, sizeof(mQuickMessages));
    for (s32 i = 0; i < 12; ++i) {
        strcpy(mQuickMessages[i], sMessages[i + mLanguage * sMessageCount]);
    }
    mWifiSavePending = false;
    MI_CpuFill8(mFriends, 0, sizeof(mFriends));
    MI_CpuFill8(mFriendNames, 0, 481);
    mFriendCount = 0;
    memset(mShopPoints, 0, sizeof(mShopPoints));
    memset(mShopSpending, 0, sizeof(mShopSpending));
    strcpy(mLoginName, gCharacterNames[mLanguage * sNameCount]);
    mGender           = 0;
    mFace             = 1;
    mColor            = 1;
    mConnectedPlayers = 0;
    memset(mWork, 0, sizeof(mWork));
    this->ResetMultiDungeon();
    mDungeonSyncPhase  = DUNGEON_SYNC_NONE;
    mMessageButtons[0] = 0;
    mMessageButtons[1] = 1;
    mMessageButtons[2] = 2;
    mMessageButtons[3] = 3;
    mUnk_1D0C          = 0;
    mLoadUnitExtra     = false;
}

void GameData::Init() {
    mMode     = 7;
    mFlags    = new(0, NULL, 0) CFlag(4096, 0);
    mMapFlags = new(0, NULL, 0) CFlag(128, 0);
    this->InitFlags();
    CommonScript::GetInstance()->Init();
    CFontManager::GetInstance()->Load();
    FieldController::GetInstance();
    cCharacterManager::GetInstance();
    cMap::GetInstance();
    EffectManager::GetInstance();
    AttackManager::GetInstance();
    MenuManager::GetInstance();
    ShortcutManager::GetInstance();
    FieldCursor::GetInstance();
    CAdvManager::GetInstance()->Init();
    this->InitSaveRegions();
    FieldCursor::GetInstance()->Init();
    ShortcutManager::GetInstance()->Reset();
    void *oldTable = FS_UnloadTable();
    u32 size       = FS_GetTableSize();
    u8 *table      = new(0, NULL, 0) u8[size];
    FS_LoadTable(table, size);
    cPartikun::ParticleManager::Create(48);
    FS_UnloadTable();
    if (table) {
        delete[] table;
    }
    if (oldTable) {
        FS_LoadTable(oldTable, size);
    }
    SkillManager::GetInstance();
    ShortcutManager::GetInstance()->Set(0, 0, 0, 183, 4, 0, 1);
    ShortcutManager::GetInstance()->Set(0, 1, 0, 169, 3, 0, 1);
    ShortcutManager::GetInstance()->Set(0, 2, 0, 69, 3, 0, 1);
    ShortcutManager::GetInstance()->Set(0, 3, 0, 81, 1, 0, 1);
    ShortcutManager::GetInstance()->Set(1, 0, 0, 88, 7, 0, 1);
    ShortcutManager::GetInstance()->Set(1, 1, 0, 34, 4, 0, 1);
    ShortcutManager::GetInstance()->Set(1, 2, 0, 181, 3, 0, 1);
    ShortcutManager::GetInstance()->Set(1, 3, 0, 129, 3, 0, 1);
    ShortcutManager::GetInstance()->Set(2, 0, 0, 123, 4, 0, 1);
    ShortcutManager::GetInstance()->Set(2, 1, 0, 93, 4, 0, 1);
    ShortcutManager::GetInstance()->Set(2, 2, 0, 51, 3, 0, 1);
    ShortcutManager::GetInstance()->Set(2, 3, 0, 72, 0, 0, 1);
    cItemDatabase::GetInstance()->Load();
    cSkillDatabase::GetInstance()->Load();
    cFnpcParamDatabase::GetInstance()->Load();
    Inventory::Create();
    cGuildManager::GetInstance()->Init();
    this->InitCamera(100, true);
    this->UpdateDay();
    mUnits = new(0, NULL, 0) cUnit[19];
    this->InitUnits();
    mContinueTown = 2;
}

void GameData::InitUnits() {
    cChrParam::GetInstance();
    Inventory::GetInstance()->Init(false);
    cUnit *unit;
    for (u32 i = 0; (s32) i < 5; ++i) {
        u8 index                       = i;
        unit                           = this->GetUnit(index);
        CharacterAppearance appearance = cChrParam::GetInstance()->mAppearances[index];
        UnitStats stats                = cChrParam::GetInstance()->mStats[index];
        const AbilityData *abilities   = cChrParam::GetInstance()->mAbilities;
        AbilityData skills             = abilities[index];
        const u8 *args                 = cChrParam::GetInstance()->mPersons;
        s32 arg                        = args[index];
        const s32 *growthIndices       = cChrParam::GetInstance()->mGrowthIndices;
        s32 growth                     = growthIndices[index];
        Inventory::GetInstance()->UpdateBonuses(i, NULL);
        StatModifiers mods;
        ItemType left, right;
        memset(&mods, 0, sizeof(mods));
        cChrParam *params = cChrParam::GetInstance();
        s32 job           = appearance.mJob;
        job %= 17;
        s32 jobLevel = stats.mJobLevel;
        params->SetJobBonuses(&mods, job, jobLevel);
        cChrParam::GetInstance()->AddEquipmentBonuses(&mods, i, 0);
        Inventory::GetInstance()->GetEquippedItem(i, SLOT_LEFT_HAND, &left, NULL);
        Inventory::GetInstance()->GetEquippedItem(i, SLOT_RIGHT_HAND, &right, NULL);
        cChrParam::GetInstance()->CalcStats(&stats, &mods, NULL, job, left, right, appearance.mWeaponType == 4, true);
        unit->mAppearance = appearance;
        unit->mPerson     = arg;
        unit->mTactics    = 6;
        unit->InitSettings(growth);
        unit->mStats   = stats;
        unit->mBonuses = mods;
        unit->SetAbilities(skills);
        strcpy(unit->mName, gCharacterNames[i + mLanguage * sNameCount]);
        Inventory::GetInstance()->RemoveBonuses(i);
    }
}

void GameData::InitFlags() {
    mMapFlags->ClearAll();
    mMapFlags->Set(MAP_TOWER_LOBBY);
    mMapFlags->Set(MAP_TOWER_LOW);
    mMapFlags->Set(MAP_TOWER_MIDDLE);
    mMapFlags->Set(MAP_TOWER_HIGH);
    mMapFlags->Set(MAP_TOWER_CHAT);
    mMapFlags->Set(0x57);
    mMapFlags->Set(MAP_PRONTERA);
    mMapFlags->Set(MAP_PRONTERA_WEAPON_SHOP);
    mMapFlags->Set(MAP_PRONTERA_ITEM_SHOP);
    mMapFlags->Set(MAP_PRONTERA_HOTEL);
    mMapFlags->Set(MAP_PRONTERA_BAR);
    mMapFlags->Set(MAP_PRONTERA_SMITHY);
    mMapFlags->Set(0x40);
    mMapFlags->Set(MAP_PRONTERA_MENU);
    mMapFlags->Set(MAP_SWORDSMAN_GUILD);
    mMapFlags->Set(MAP_MAGICIAN_GUILD);
    mMapFlags->Set(MAP_THIEF_GUILD);
    mMapFlags->Set(MAP_ARCHER_GUILD);
    mMapFlags->Set(MAP_ACOLYTE_GUILD);
    mMapFlags->Set(MAP_MERCHANT_GUILD);
    mMapFlags->Set(MAP_TAEKWON_GUILD);
    mMapFlags->Set(MAP_GEFFEN);
    mMapFlags->Set(MAP_GEFFEN_WEAPON_SHOP);
    mMapFlags->Set(MAP_GEFFEN_ITEM_SHOP);
    mMapFlags->Set(MAP_GEFFEN_HOTEL);
    mMapFlags->Set(MAP_GEFFEN_BAR);
    mMapFlags->Set(0x58);
    mMapFlags->Set(MAP_GEFFEN_MENU);
    mMapFlags->Set(MAP_MOROCC);
    mMapFlags->Set(MAP_MOROCC_WEAPON_SHOP);
    mMapFlags->Set(MAP_MOROCC_ITEM_SHOP);
    mMapFlags->Set(MAP_MOROCC_HOTEL);
    mMapFlags->Set(MAP_MOROCC_BAR);
    mMapFlags->Set(MAP_MOROCC_SMITHY);
    mMapFlags->Set(MAP_MOROCC_MENU);
    mMapFlags->Set(MAP_JUNO);
    mMapFlags->Set(MAP_JUNO_WEAPON_SHOP);
    mMapFlags->Set(MAP_JUNO_ITEM_SHOP);
    mMapFlags->Set(MAP_JUNO_HOTEL);
    mMapFlags->Set(MAP_JUNO_BAR);
    mMapFlags->Set(MAP_JUNO_SMITHY);
    mMapFlags->Set(MAP_JUNO_MENU);
    mMapFlags->Set(MAP_LIGHTHALZEN);
    mMapFlags->Set(MAP_LIGHTHALZEN_WEAPON_SHOP);
    mMapFlags->Set(MAP_LIGHTHALZEN_ITEM_SHOP);
    mMapFlags->Set(MAP_LIGHTHALZEN_HOTEL);
    mMapFlags->Set(MAP_LIGHTHALZEN_BAR);
    mMapFlags->Set(0x59);
    mMapFlags->Set(MAP_LIGHTHALZEN_MENU);
    mMapFlags->Set(0x49);
}

bool GameData::IsInParty(u8 unit) {
    return mPartyIds[0] == unit || mPartyIds[1] == unit || mPartyIds[2] == unit;
}

s32 GameData::GetRecruitCount() {
    s32 count = 0;
    for (u32 i = 5; i <= 15; ++i) {
        if (this->GetUnit(i)->mFlags & 1) {
            ++count;
        }
    }
    return count;
}

s32 GameData::GetMainMemberCount() {
    s32 count = 0;
    for (u32 i = 0; i < 5; ++i) {
        if ((this->GetUnit(i)->mFlags & 1) && !(this->GetUnit(i)->mFlags & 2)) {
            ++count;
        }
    }
    return count;
}

s32 GameData::AddRecruit(s32 index) {
    cUnit *unit;
    u32 id = -1;
    for (s32 i = 5; i <= 15; ++i) {
        if (!(mUnits[i].mFlags & 1)) {
            id = i;
            break;
        }
    }
    unit                           = this->GetUnit(id);
    cGuildManager *guild           = cGuildManager::GetInstance();
    CharacterAppearance appearance = guild->mRecruits[guild->mOrder[index]].mAppearance;
    appearance.mUnitId             = static_cast<CharacterAppearance::UnitId>(id);
    guild                          = cGuildManager::GetInstance();
    UnitStats stats                = guild->mRecruits[guild->mOrder[index]].mStats;
    Inventory::GetInstance()->UpdateBonuses(id, NULL);
    StatModifiers mods;
    ItemType left, right;
    memset(&mods, 0, sizeof(mods));
    cChrParam *params = cChrParam::GetInstance();
    s32 job           = appearance.mJob % 17;
    params->SetJobBonuses(&mods, job, stats.mJobLevel);
    cChrParam::GetInstance()->AddEquipmentBonuses(&mods, id, 0);
    Inventory::GetInstance()->GetEquippedItem(id, SLOT_LEFT_HAND, &left, NULL);
    Inventory::GetInstance()->GetEquippedItem(id, SLOT_RIGHT_HAND, &right, NULL);
    cChrParam::GetInstance()->CalcStats(&stats, &mods, NULL, job, left, right, appearance.mWeaponType == 4, true);
    unit->mAppearance = appearance;
    guild             = cGuildManager::GetInstance();
    unit->mPerson     = guild->mRecruits[guild->mOrder[index]].mPerson;
    unit->mTactics    = 6;
    guild             = cGuildManager::GetInstance();
    unit->mSettings   = guild->mRecruits[guild->mOrder[index]].mSettings;
    unit->mStats      = stats;
    unit->mBonuses    = mods;
    guild             = cGuildManager::GetInstance();
    unit->SetAbilities(&guild->mRecruits[guild->mOrder[index]].mAbilities);
    const char *name = "";
    strcpy(unit->mName, name);
    unit->mFlags |= 1;
    Inventory::GetInstance()->RemoveBonuses(id);
    return id;
}

void GameData::RemoveRecruit(s32 unit) {
    cCharacterManager *characters = gCharacterManager;
    s32 party[3];
    for (s32 i = 1; i < 3; ++i) {
        s32 id = mPartyIds[(u8) i];
        if (id >= 0) {
            party[i] = id;
            characters->RemovePartyMember(i);
        } else {
            party[i] = -1;
        }
    }
    for (s32 i = unit; i <= 15; ++i) {
        if (!(mUnits[i + 1].mFlags & 1)) {
            if (i == unit) {
                cUnit *removed = &mUnits[i];
                removed->mFlags &= ~1;
                mUnits[i].mFlags = 0;
                for (s32 j = 1; j < 3; ++j) {
                    if (party[j] == i) {
                        party[j] = -1;
                        break;
                    }
                }
                Inventory::GetInstance()->ClearEquipment(i);
            }
            break;
        }
        memcpy(&mUnits[i], &mUnits[i + 1], sizeof(cUnit));
        mUnits[i].mAppearance.mUnitId = static_cast<CharacterAppearance::UnitId>(i);
        cUnit *next                   = &mUnits[i + 1];
        next->mFlags &= ~1;
        mUnits[i + 1].mFlags = 0;
        Inventory::GetInstance()->TransferEquipment(i + 1, i);
    }
    for (s32 i = 1; i < 3; ++i) {
        if (party[i] == unit) {
            party[i] = -1;
        } else if (party[i] > unit) {
            --party[i];
        }
    }
    if (party[1] < 0) {
        party[1] = party[2];
        party[2] = -1;
    }
    for (s32 i = 1; i < 3; ++i) {
        if (party[i] >= 0) {
            characters->AddPartyMember(party[i], (u8) i, true);
        }
    }
}

void GameData::SaveConditions(u8 id) {
    cCharacter *character = gCharacterManager->GetCharacter(id);
    if (!character) {
        return;
    }
    cCondition *conditions         = &character->mStats.mConditions;
    CharacterAppearance appearance = character->GetAppearance();
    mSavedConditions[id].mUnitId   = appearance.mUnitId;
    mSavedConditions[id].mCount    = conditions->CopyTo(mSavedConditions[id].mEntries, cCondition::COUNT);
    for (u8 i = 1; i < cCondition::COUNT; ++i) {
        if (!conditions->IsActive(i)) {
            continue;
        }
        conditions->RequestRemoval(i);
        conditions->Remove(i);
        if (i == 31) {
            character->ClearFlag(cCharacter::FLAG_HIDING);
            character->ClearFlag(cCharacter::FLAG_HIDDEN);
            if (!(character->mStats.mSettings.mEnemyFlags & 32)) {
                character->ClearFlag(cCharacter::FLAG_SHADOW_HIDDEN);
            }
            character->ClearFlag(cCharacter::FLAG_NO_CHARACTER_COLLISION);
        } else if (i == 48) {
            character->ClearFlag(cCharacter::FLAG_INPUT_LOCKED);
            if (character->mId == Multiplayer::GetLocalPlayerId()) {
                SkillManager::GetInstance()->HideGauge();
            }
        }
    }
}

void GameData::RestoreConditions(u8 id) {
    cCharacter *character = gCharacterManager->GetCharacter(id);
    if (!character) {
        return;
    }
    cCondition *conditions         = &character->mStats.mConditions;
    CharacterAppearance appearance = character->GetAppearance();
    if (appearance.mUnitId != mSavedConditions[(s32) id].mUnitId) {
        return;
    }
    u8 i = 0;
    if (i >= mSavedConditions[id].mCount) {
        return;
    }
    cCondition::SavedEntry *entries = mSavedConditions[id].mEntries;
    do {
        cCondition::SavedEntry *entry = &entries[i];
        if (entries[(s32) i].mId != 31) {
            conditions->Add(entry->mId, entry->mDuration, entry->mValue, entry->mValue2);
        }
    } while (++i < mSavedConditions[id].mCount);
}

void GameData::UpdateDay() {
    RTCDate date;
    RTC_GetDate(&date);
    mDay = date.day;
    if (mDay % 3 == 0) {
        mDayKind = UnitSettings::CELESTIAL_STAR;
    } else if (mDay % 2 == 0) {
        mDayKind = UnitSettings::CELESTIAL_SUN;
    } else {
        mDayKind = UnitSettings::CELESTIAL_MOON;
    }
}

bool GameData::IsGimmickCleared() {
    bool cleared = false;
    switch (mGimmick) {
        case 0:
        default:
            cleared = true;
            break;
        case 1:
            mGimmickRemaining = 0;
            for (s32 area = 0; area < 9; ++area) {
                for (s32 i = 0; i < 5; ++i) {
                    if (mEnemies[area][i] != -1) {
                        ++mGimmickRemaining;
                    }
                }
            }
            if (mGimmickRemaining == 0) {
                cleared = true;
            }
            break;
        case 2:
            mGimmickRemaining = 0;
            for (s32 area = 0; area < 9; ++area) {
                for (s32 i = 0; i < 5; ++i) {
                    if (mEnemies[area][i] == mGimmickData[0]) {
                        ++mGimmickRemaining;
                    }
                }
            }
            if (mGimmickRemaining == 0) {
                cleared = true;
            }
            break;
        case 3:
            cleared = false;
            break;
        case 4: {
            s32 flags = 0, members = 0;
            for (s32 i = 0; i < 3; ++i) {
                if (mFlags->Test(FLAG_SWITCHES + i)) {
                    ++flags;
                }
                if (mPartyIds[(u8) i] != -1) {
                    ++members;
                }
            }
            if (flags == members) {
                cleared = true;
            }
            break;
        }
        case 5:
            mGimmickRemaining = 0;
            for (s32 area = 0; area < 9; ++area) {
                for (s32 i = 0; i < 5; ++i) {
                    if (mEnemies[area][i] == 83) {
                        ++mGimmickRemaining;
                    }
                }
            }
            if (mGimmickRemaining == 0) {
                cleared = true;
            }
            break;
        case 6:
            mGimmickRemaining = 0;
            for (u32 i = 0; i < mGimmickData[0]; ++i) {
                if (!mFlags->Test(FLAG_SWITCHES + i)) {
                    ++mGimmickRemaining;
                }
            }
            if (mGimmickRemaining == 0) {
                cleared = true;
            }
            break;
        case 7:
            if (mFlags->Test(FLAG_SWITCHES)) {
                cleared = true;
            }
            mGimmickRemaining = mGimmickData[0] - mGimmickData[1];
            break;
        case 8:
        case 9:
        case 10:
        case 11:
        case 12:
            cleared = true;
            break;
    }
    return cleared;
}

void GameData::ResetMultiDungeon() {
    if (mFlags) {
        mFlags->SetRange(FLAG_SWITCHES, 3, false);
    }
    mFloor       = 0;
    mDungeonType = MAP_TOWER_LOW;
    mDungeonNo   = 0;
    mGimmick     = 0;
    mStart       = 0;
    mGoal        = 8;
    for (s32 i = 0; i < 9; ++i) {
        mAreas[i]  = i;
        mRoutes[i] = 0;
    }
    memset(mEnemies, -1, sizeof(mEnemies));
    memset(mGimmickData, 0, sizeof(mGimmickData));
    mGimmickRemaining = 0;
    mNextDungeonNo    = 0;
    mNextPosition     = 0;
    mMapCount         = 0;
}

void GameData::SetNextDungeonNo(s8 value) {
    mNextDungeonNo = value;
}
s8 GameData::GetNextDungeonNo() {
    return mNextDungeonNo;
}
void GameData::SetNextPosition(s8 value) {
    mNextPosition = value;
}
s8 GameData::GetNextPosition() {
    return mNextPosition;
}
void GameData::SetDungeonSyncPhase(u8 phase) {
    mDungeonSyncPhase = phase;
}
u8 GameData::GetDungeonSyncPhase() {
    return mDungeonSyncPhase;
}
void GameData::IncrementMapCount() {
    ++mMapCount;
}
s32 GameData::GetMapCount() {
    return mMapCount;
}

s32 GameData::GetLastFloorOption() {
    if (mFlags->Test(FLAG_TOWER_30_CLEARED)) {
        return 2;
    }
    return mFlags->Test(FLAG_TOWER_15_CLEARED);
}

void GameData::SavePartyPositions() {
    for (s32 i = 0; i < 3; ++i) {
        cCharacter *character = gCharacterManager->GetCharacter(i);
        if (character) {
            mPartyPositions[i] = character->GetPosition();
        } else {
            mPartyPositions[i].x = 0;
            mPartyPositions[i].y = 0;
            mPartyPositions[i].z = 0;
        }
    }
}

void GameData::SavePosition(s32 slot) {
    cCharacter *character = gCharacterManager->GetCharacter(slot);
    if (character) {
        mSavedPositions[slot] = character->GetPosition();
    } else {
        mSavedPositions[slot].x = 0;
        mSavedPositions[slot].y = 0;
        mSavedPositions[slot].z = 0;
    }
}

const char *GameData::GetDefaultMessage(s32 index) {
    return sMessages[index + mLanguage * sMessageCount];
}

void GameData::InitWifiUser() {
    gHeapManager.DestroyHeap(3);
    cOverlayManager::GetInstance()->Load(62);
    void *work = Memory::AllocAligned(0x700, 0, 32, NULL, 0);
    DWC_Init(work);
    if (work) {
        delete[] (u8 *) work;
    }
    if (!DWC_CheckUserData(this->GetWifiUser())) {
        DWC_CreateUserData(this->GetWifiUser(), 'YRBE');
        DWC_ClearDirtyFlag(this->GetWifiUser());
    }
    cOverlayManager::GetInstance()->Load(63);
    void *heap = GetOverlayHeap();
    u32 size   = GetOverlayHeapSize();
    gHeapManager.CreateHeap(3, heap, size);
}

DWCUserData *GameData::GetWifiUser() {
    return &mWifiUser;
}

void GameData::SetWifiSavePending(bool pending) {
    mWifiSavePending = pending;
}

bool GameData::IsWifiSavePending() {
    return mWifiSavePending;
}

static inline bool ValidFriendSlot(GameData *game, u32 i) {
    Multiplayer *multi = Multiplayer::GetInstance();
    return multi->IsValidFriendData(&game->mFriends[i]);
}

static inline void CopyFriendName(GameData *game, s32 index, const char *name) {
    if (name != NULL) {
        STD_CopyString(game->mFriendNames[index], name);
    }
}

bool GameData::UpdateFriend(const DWCFriendData *data, s32 action, const char *name) {
    bool updated = false;
    if (action == 1 && mFriendCount < 20) {
        if (Multiplayer::GetInstance()->IsValidFriendData(data)) {
            for (u32 i = 0; i < 20; ++i) {
                if (Multiplayer::GetInstance()->IsEqualFriendData(&mFriends[i], data)) {
                    return false;
                }
                int type = DWC_GetFriendDataType(data);
                switch (type) {
                    case DWC_ACC_FRIENDDATA_FRIEND_KEY:
                    case DWC_ACC_FRIENDDATA_GS_PROFILE_ID: {
                        int other = DWC_GetFriendDataType(&mFriends[i]);
                        switch (other) {
                            case DWC_ACC_FRIENDDATA_FRIEND_KEY:
                            case DWC_ACC_FRIENDDATA_GS_PROFILE_ID:
                                if (DWC_GetGsProfileId(this->GetWifiUser(), &mFriends[i]) ==
                                    DWC_GetGsProfileId(this->GetWifiUser(), data)) {
                                    return false;
                                }
                        }
                    }
                }
            }
            for (u32 i = 0; i < 20; ++i) {
                if (Multiplayer::GetInstance()->GetWifi()->GetFriendDataType(&mFriends[i]) == DWC_ACC_FRIENDDATA_NODATA) {
                    MI_CpuCopy8(data, &mFriends[i], sizeof(DWCFriendData));
                    s32 slot = i;
                    MI_CpuFill8(mFriendNames[slot], 0, sizeof(mFriendNames[slot]));
                    if (name) {
                        // The original tests name a second time before copying it.
                        CopyFriendName(this, slot, name);
                    } else {
                        u64 key                = Multiplayer::GetInstance()->GetWifi()->GetFriendKey(data);
                        u32 high               = key / 1000000;
                        u32 low                = key % 1000000;
                        mFriendNames[slot][0]  = 0;
                        mFriendNames[slot][1]  = high / 100000;
                        mFriendNames[slot][2]  = high % 100000 / 10000;
                        mFriendNames[slot][3]  = high % 10000 / 1000;
                        mFriendNames[slot][4]  = high % 1000 / 100;
                        mFriendNames[slot][5]  = high % 100 / 10;
                        mFriendNames[slot][6]  = high % 10;
                        mFriendNames[slot][7]  = low / 100000;
                        mFriendNames[slot][8]  = low % 100000 / 10000;
                        mFriendNames[slot][9]  = low % 10000 / 1000;
                        mFriendNames[slot][10] = low % 1000 / 100;
                        mFriendNames[slot][11] = low % 100 / 10;
                        mFriendNames[slot][12] = low % 10;
                    }
                    ++mFriendCount;
                    updated = true;
                    break;
                }
            }
        }
    } else if (action == 0 && mFriendCount > 0) {
        u32 index = 20;
        for (u32 i = 0; i < 20; ++i) {
            if (Multiplayer::GetInstance()->IsEqualFriendData(&mFriends[i], data)) {
                index = i;
                --mFriendCount;
                updated = true;
                break;
            }
        }
        for (u32 i = index; i < 20; ++i) {
            u32 next = i + 1;
            if (i == 19 || !ValidFriendSlot(this, next)) {
                MI_CpuFill8(&mFriends[i], 0, sizeof(DWCFriendData));
                MI_CpuFill8(mFriendNames[i], 0, sizeof(mFriendNames[i]));
            } else {
                MI_CpuCopy8(&mFriends[next], &mFriends[i], sizeof(DWCFriendData));
                MI_CpuCopy8(mFriendNames[next], mFriendNames[i], sizeof(mFriendNames[i]));
            }
        }
    }
    return updated;
}

void GameData::ClearFriend(int index) {
    if (index < mFriendCount) {
        MI_CpuFill8(&mFriends[index], 0, sizeof(DWCFriendData));
        MI_CpuFill8(mFriendNames[index], 0, sizeof(mFriendNames[index]));
    }
}

void GameData::CompactFriends() {
    DWCFriendData *friends = new(0, NULL, 0) DWCFriendData[20];
    char names[20][25];
    memset(friends, 0, sizeof(mFriends));
    memset(names, 0, sizeof(names));
    s32 count = 0;
    for (s32 i = 0; i < 20; ++i) {
        if (DWC_IsValidFriendData(&mFriends[i])) {
            MI_CpuCopy8(&mFriends[i], &friends[count], sizeof(DWCFriendData));
            MI_CpuCopy8(mFriendNames[i], names[count], sizeof(names[count]));
            ++count;
        }
    }
    MI_CpuCopy8(friends, mFriends, sizeof(mFriends));
    MI_CpuCopy8(names, mFriendNames, sizeof(mFriendNames));
    mFriendCount = count;
    if (friends) {
        delete[] friends;
    }
}

bool GameData::UpdateFriendName(const DWCFriendData *data, const char *name) {
    bool updated = false;
    int id;
    Multiplayer *multi = Multiplayer::GetInstance();
    id                 = multi->GetProfileId(this->GetWifiUser(), data);
    for (u32 i = 0; i < 20; ++i) {
        int other = multi->GetProfileId(this->GetWifiUser(), &mFriends[i]);
        if (other == id) {
            char *current = mFriendNames[i];
            if (STD_CompareString(current, name) != 0) {
                MI_CpuFill8(mFriendNames[i], 0, sizeof(mFriendNames[i]));
                STD_CopyString(mFriendNames[i], name);
                updated = true;
            }
            break;
        }
    }
    return updated;
}

DWCFriendData GameData::GetFriend(s32 index) {
    return mFriends[index];
}

DWCFriendData *GameData::GetFriends() {
    return mFriends;
}

char *GameData::GetFriendName(u32 index) {
    return index < 20 ? mFriendNames[index] : NULL;
}

u8 GameData::GetFriendCount() {
    return mFriendCount;
}

u8 GameData::GetShopGoodwill(s8 town) {
    s32 level;
    if (town >= 0 && town <= 4) {
        if (mShopPoints[town] < sShopThresholds[town][0]) {
            level = 0;
        } else if (mShopPoints[town] < sShopThresholds[town][1]) {
            level = 1;
        } else if (mShopPoints[town] < sShopThresholds[town][2]) {
            level = 2;
        } else {
            level = 3;
        }
    } else {
        level = 0;
    }
    return level;
}

u8 GameData::GetShopGoodwill2(s8 town) {
    s32 level;
    if (town >= 0 && town <= 4) {
        if (mShopSpending[town] < sShopThresholds2[town][0]) {
            level = 0;
        } else if (mShopSpending[town] < sShopThresholds2[town][1]) {
            level = 1;
        } else if (mShopSpending[town] < sShopThresholds2[town][2]) {
            level = 2;
        } else {
            level = 3;
        }
    } else {
        level = 0;
    }
    return level;
}

void GameData::SetShopGoodwill(u8 town, u8 level, s32 amount) {
    mShopPoints[town] = sShopThresholds[town][level] + amount;
    mShopPoints[town] = mShopPoints[town] > 1500000000 ? 1500000000 : mShopPoints[town];
}

void GameData::AddShopPoints(s32 town, s32 amount) {
    mShopPoints[town] += amount;
    mShopPoints[town] = mShopPoints[town] > 1500000000 ? 1500000000 : mShopPoints[town];
}

void GameData::SetShopGoodwill2(u8 town, u8 level, s32 amount) {
    mShopSpending[town] = sShopThresholds2[town][level] + amount;
    mShopSpending[town] = mShopSpending[town] > 1500000000 ? 1500000000 : mShopSpending[town];
}

void GameData::AddShopSpending(s32 town, s32 amount) {
    mShopSpending[town] += amount;
    mShopSpending[town] = mShopSpending[town] > 1500000000 ? 1500000000 : mShopSpending[town];
}

bool GameData::CanUseButterfly() {
    if (mFlags->Test(FLAG_NO_WINGS)) {
        return false;
    }
    if (Multiplayer::IsActive()) {
        return false;
    }
    if (gMapCategories[(u8) mMapType] == CATEGORY_FIELD) {
        return true;
    }
    return false;
}

bool GameData::CanUseFly() {
    if (mFlags->Test(FLAG_NO_WINGS)) {
        return false;
    }
    if (Multiplayer::IsActive()) {
        return false;
    }
    if (gMapCategories[(u8) mMapType] != CATEGORY_DUNGEON) {
        return false;
    }
    if (mMapType >= MAP_TOWER_LOW && mMapType <= MAP_TOWER_LOBBY) {
        return false;
    }
    return true;
}

void GameData::UpdateOverlayHeap() {
    if ((mMapType >= MAP_TOWER_LOW && mMapType <= MAP_TOWER_LOBBY) || mMapType == MAP_TOWER_CHAT) {
        if (gHeapManager.mHeaps[3].mSpace) {
            gHeapManager.DestroyHeap(3);
            cOverlayManager::GetInstance()->Load(62);
        }
    } else if (!gHeapManager.mHeaps[3].mSpace) {
        cOverlayManager::GetInstance()->Load(63);
        void *heap = GetOverlayHeap();
        u32 size   = GetOverlayHeapSize();
        gHeapManager.CreateHeap(3, heap, size);
    }
}

static void WriteSaveHeader(u8 *buffer);
static s32 ReadSaveHeader(const u8 *buffer);
static void WriteSaveSlot(u8 *buffer);
static void WriteInterruptSave(u8 *buffer);
static s32 ReadSaveSlot(const u8 *buffer);
static u64 SaveChecksum(const u8 *buffer, u32 size);

void GameData::InitSaveRegions() {
    SaveManager::Create();
    SaveManager::GetInstance()->Identify();
    SaveManager::Region regions[4] = {};
    regions[0].mAddress[0]         = 0;
    regions[0].mAddress[1]         = 0;
    regions[0].mSize               = 16;
    regions[0].mEncode             = WriteSaveHeader;
    regions[0].mDecode             = ReadSaveHeader;
    regions[1].mAddress[0]         = 0x400;
    regions[1].mAddress[1]         = 0x400;
    regions[1].mSize               = sizeof(SaveData);
    regions[1].mEncode             = WriteSaveSlot;
    regions[1].mDecode             = ReadSaveSlot;
    regions[2].mAddress[0]         = 0x5800;
    regions[2].mAddress[1]         = 0x5800;
    regions[2].mSize               = sizeof(SaveData);
    regions[2].mEncode             = WriteSaveSlot;
    regions[2].mDecode             = ReadSaveSlot;
    regions[3].mAddress[0]         = 0xac00;
    regions[3].mAddress[1]         = 0xac00;
    regions[3].mSize               = sizeof(SaveData);
    regions[3].mEncode             = WriteInterruptSave;
    regions[3].mDecode             = ReadSaveSlot;
    SaveManager::GetInstance()->SetRegions(regions, 4);
    SaveManager::GetInstance()->mRequests = sRequests;
    if (SaveManager::GetInstance()->mAvailable) {
        SaveManager::GetInstance()->Start(1);
        while (SaveManager::GetInstance()->mOperation != SaveManager::IDLE) {
            OS_WaitVBlankIntr();
            SaveManager::GetInstance()->Update();
        }
        SaveManager::Result result = SaveManager::GetInstance()->mResult;
        if (result != SaveManager::SUCCESS) {
            if (result == SaveManager::NO_RESPONSE) {
                mBackupFailed = 1;
                return;
            }
            SaveManager::GetInstance()->Start(17);
            while (SaveManager::GetInstance()->mOperation != SaveManager::IDLE) {
                OS_WaitVBlankIntr();
                SaveManager::GetInstance()->Update();
            }
            SaveManager::GetInstance()->Start(0);
            while (SaveManager::GetInstance()->mOperation != SaveManager::IDLE) {
                OS_WaitVBlankIntr();
                SaveManager::GetInstance()->Update();
            }
        }
    }
}

void GameData::WriteSaveData(SaveData *save) {
    this->SaveContinueTown();
    save->mVersion    = mSaveVersion;
    save->mSize       = offsetof(SaveData, mPadding);
    save->mSaveSlot   = mSaveSlot;
    save->mLanguage   = mLanguage;
    save->mFrameCount = cTaskManager::GetInstance()->mFrameCount;
    save->mOptions    = mOptions;
    save->mTextSpeed  = mTextSpeed;
    save->mProgress   = mProgress;
    mFlags->CopyTo(save->mFlags);
    mMapFlags->CopyTo(save->mMapFlags);
    for (s32 i = 0; i < 16; ++i) {
        memcpy((u8 *) save->mUnits + i * sizeof(cUnit), &mUnits[i], sizeof(cUnit));
    }
    memcpy(save->mInventory, Inventory::GetInstance(), sizeof(save->mInventory));
    memcpy(save->mShortcuts, ShortcutManager::GetInstance()->mSlots, sizeof(save->mShortcuts));
    save->mPartyIds[0] = mPartyIds[0];
    save->mPartyIds[1] = mPartyIds[1];
    save->mPartyIds[2] = mPartyIds[2];
    if ((mMapType >= MAP_TOWER_LOW && mMapType <= MAP_TOWER_HIGH) || mMapType == MAP_TOWER_CHAT) {
        save->mMapType             = MAP_TOWER_LOBBY;
        save->mMapNo               = 0;
        save->mPartyPositions[0].x = 0;
        save->mPartyPositions[0].y = 32;
        save->mPartyPositions[0].z = -550;
        save->mPartyPositions[1].x = 100;
        save->mPartyPositions[1].y = 32;
        save->mPartyPositions[1].z = -400;
        save->mPartyPositions[2].x = -100;
        save->mPartyPositions[2].y = 32;
        save->mPartyPositions[2].z = -400;
    } else {
        save->mMapType           = mMapType;
        save->mMapNo             = mMapNo;
        save->mPartyPositions[0] = mPartyPositions[0];
        save->mPartyPositions[1] = mPartyPositions[1];
        save->mPartyPositions[2] = mPartyPositions[2];
    }
    save->mKafra           = cGuildManager::GetInstance()->mKafra;
    save->mGuildRank       = cGuildManager::GetInstance()->mRank;
    save->mGuildFame       = cGuildManager::GetInstance()->mFame;
    save->mMainQuestId     = cGuildManager::GetInstance()->mMainQuestId;
    save->mQuestId         = cGuildManager::GetInstance()->mQuestId;
    save->mQuestTown       = cGuildManager::GetInstance()->mQuestTown;
    save->mClearQuestCount = cGuildManager::GetInstance()->mClearQuestCount;
    memcpy(save->mGuildName, cGuildManager::GetInstance()->mName, sizeof(save->mGuildName));
    for (s32 i = 0; i < 8; ++i) {
        save->mOrderAble[i] = cGuildManager::GetInstance()->mOrderAble[(s16) i];
    }
    for (s32 i = 0; i < 100; ++i) {
        save->mQuestStates[i] = cQuestInfo::GetInstance()->GetState(i, false);
    }
    memcpy(save->mMemo, mMemo, sizeof(mMemo));
    memcpy(save->mQuickMessages, mQuickMessages, sizeof(mQuickMessages));
    u8 name[28], appearance[4];
    for (u8 i = 0; i < 27; ++i) {
        name[i] = mLoginName[i];
    }
    appearance[0] = mFace;
    appearance[1] = mColor;
    appearance[2] = mGender;
    appearance[3] = 0xff;
    memcpy(save->mLoginName, name, sizeof(name));
    memcpy(save->mAppearance, appearance, sizeof(appearance));
    memcpy(&save->mWifiUser, &mWifiUser, sizeof(mWifiUser));
    memcpy(save->mFriends, mFriends, sizeof(mFriends));
    memcpy(save->mFriendNames, mFriendNames, sizeof(mFriendNames));
    save->mFriendCount = mFriendCount;
    memcpy(save->mShopPoints, mShopPoints, sizeof(mShopPoints));
    memcpy(save->mShopSpending, mShopSpending, sizeof(mShopSpending));
    save->mCameraDistance = mCamera.mDistance;
    memcpy(save->mMessageButtons, mMessageButtons, sizeof(mMessageButtons));
    save->mChecksum = SaveChecksum((const u8 *) save, offsetof(SaveData, mPadding));
}

s32 GameData::LoadSaveData(const SaveData *save) {
    if (!save->mSize) {
        return 1;
    }
    if (save->mSize != offsetof(SaveData, mPadding)) {
        return 2;
    }
    if (SaveChecksum((const u8 *) save, offsetof(SaveData, mPadding)) != save->mChecksum) {
        return 3;
    }
    mSaveVersion        = save->mVersion;
    mSaveSlot           = save->mSaveSlot;
    mLanguage           = save->mLanguage;
    u32 frames          = save->mFrameCount;
    cTaskManager *tasks = cTaskManager::GetInstance();
    tasks->mFrameCount  = frames;
    mOptions            = save->mOptions;
    mTextSpeed          = save->mTextSpeed;
    mProgress           = save->mProgress;
    mFlags->CopyFrom(save->mFlags);
    mMapFlags->CopyFrom(save->mMapFlags);
    for (s32 i = 0; i < 16; ++i) {
        memcpy(&mUnits[i], (const u8 *) save->mUnits + i * sizeof(cUnit), sizeof(cUnit));
    }
    memcpy(Inventory::GetInstance(), save->mInventory, sizeof(save->mInventory));
    memcpy(ShortcutManager::GetInstance()->mSlots, save->mShortcuts, sizeof(save->mShortcuts));
    mPartyIds[0]            = save->mPartyIds[0];
    mPartyIds[1]            = save->mPartyIds[1];
    mPartyIds[2]            = save->mPartyIds[2];
    mMapType                = save->mMapType;
    mMapNo                  = save->mMapNo;
    mPartyPositions[0]      = save->mPartyPositions[0];
    mPartyPositions[1]      = save->mPartyPositions[1];
    mPartyPositions[2]      = save->mPartyPositions[2];
    s32 kafra               = save->mKafra;
    cGuildManager *guild    = cGuildManager::GetInstance();
    guild->mKafra           = kafra;
    u32 rank                = save->mGuildRank;
    guild                   = cGuildManager::GetInstance();
    guild->mRank            = rank;
    u32 fame                = save->mGuildFame;
    guild                   = cGuildManager::GetInstance();
    guild->mFame            = fame;
    s16 mainQuestId         = save->mMainQuestId;
    guild                   = cGuildManager::GetInstance();
    guild->mMainQuestId     = mainQuestId;
    s16 questId             = save->mQuestId;
    guild                   = cGuildManager::GetInstance();
    guild->mQuestId         = questId;
    s16 questTown           = save->mQuestTown;
    guild                   = cGuildManager::GetInstance();
    guild->mQuestTown       = questTown;
    s16 clearQuestCount     = save->mClearQuestCount;
    guild                   = cGuildManager::GetInstance();
    guild->mClearQuestCount = clearQuestCount;
    strcpy(cGuildManager::GetInstance()->mName, save->mGuildName);
    for (s32 i = 0; i < 8; ++i) {
        s8 orderAble               = save->mOrderAble[i];
        guild                      = cGuildManager::GetInstance();
        guild->mOrderAble[(s16) i] = orderAble;
    }
    for (s32 i = 0; i < 100; ++i) {
        cQuestInfo::GetInstance()->SetState(i, save->mQuestStates[i], false);
    }
    Inventory::GetInstance()->UpdateStackLimit();
    memcpy(mMemo, save->mMemo, sizeof(mMemo));
    memcpy(mQuickMessages, save->mQuickMessages, sizeof(mQuickMessages));
    u8 name[28], appearance[4];
    memcpy(name, save->mLoginName, sizeof(name));
    memcpy(appearance, save->mAppearance, sizeof(appearance));
    for (u8 i = 0; i < 27; ++i) {
        mLoginName[i] = name[i];
    }
    mFace   = appearance[0];
    mColor  = appearance[1];
    mGender = appearance[2];
    memcpy(&mWifiUser, &save->mWifiUser, sizeof(mWifiUser));
    memcpy(mFriends, save->mFriends, sizeof(mFriends));
    memcpy(mFriendNames, save->mFriendNames, sizeof(mFriendNames));
    mFriendCount = save->mFriendCount;
    memcpy(mShopPoints, save->mShopPoints, sizeof(mShopPoints));
    memcpy(mShopSpending, save->mShopSpending, sizeof(mShopSpending));
    mCamera.mDistance = save->mCameraDistance;
    memcpy(mMessageButtons, save->mMessageButtons, sizeof(mMessageButtons));
    this->InitCamera(mCamera.mDistance, true);
    this->UpdateContinueTown();
    return 0;
}

s32 GameData::ValidateSaveData(const SaveData *save) {
    if (!save->mSize) {
        return 1;
    }
    if (save->mSize != offsetof(SaveData, mPadding)) {
        return 2;
    }
    if (SaveChecksum((const u8 *) save, offsetof(SaveData, mPadding)) != save->mChecksum) {
        return 3;
    }
    memcpy(mSaveData, save, sizeof(SaveData));
    return 0;
}

cCharacter *GameData::GetCameraCharacter() {
    if (gFieldController->GetUnit()->mId != 0xff) {
        return gCharacterManager->GetCharacter(mCamera.mUnit);
    }
    return NULL;
}

void GameData::InitCamera(u16 distance, bool reset) {
    Renderer *renderer = Renderer::GetInstance();
    if (reset) {
        mCamera.mBaseDistance = (s64) FX_CosIdx(0x38e / 2) * 0x600 / FX_SinIdx(0x38e / 2);
    }
    mCamera.mChangingDistance = 0;
    mCamera.mDirection        = 0;
    mCamera.mDistance         = distance;
    mCamera.mTarget.Set(0, 0, 0);
    mCamera.mPosition.Set(0, 0, 0);
    mCamera.mShake.Set(0, 0, 0);
    mCamera.mMode      = 0;
    mCamera.mUnit      = Multiplayer::GetLocalPlayerId();
    mCamera.mStep      = 0;
    fx32 distanceScale = FX_Div(mCamera.mDistance, 100);
    fx32 target        = FX_MulInline(mCamera.mBaseDistance, distanceScale);
    renderer->SetDistance(target);
}

void GameData::UpdateCameraDistance() {
    if (!mCamera.mChangingDistance) {
        return;
    }
    Renderer *renderer = Renderer::GetInstance();
    fx32 step          = mCamera.mStep;
    fx32 target        = FX_MUL(mCamera.mBaseDistance, FX_Div(mCamera.mDistance, 100));
    switch (mCamera.mDirection) {
        case 2:
            if (renderer->mDistance <= target + step) {
                mCamera.mChangingDistance = 0;
                renderer->SetDistance(target);
            } else {
                renderer->SetDistance(renderer->mDistance - step);
            }
            break;
        case 1:
            if (renderer->mDistance >= target - step) {
                mCamera.mChangingDistance = 0;
                renderer->SetDistance(target);
            } else {
                renderer->SetDistance(renderer->mDistance + step);
            }
            break;
    }
}

void GameData::ChangeCameraDistance(s32 distance, s32 duration) {
    if (mCamera.mChangingDistance) {
        return;
    }
    if (!distance) {
        mCamera.mStep = FX32_ONE / 2;
        if (mCamera.mDistance <= 100) {
            mCamera.mDirection = 1;
            mCamera.mDistance  = 136;
        } else if (mCamera.mDistance <= 136) {
            mCamera.mDirection = 1;
            mCamera.mDistance  = 197;
        } else {
            mCamera.mDirection = 2;
            mCamera.mDistance  = 100;
        }
    } else {
        Renderer *renderer = Renderer::GetInstance();
        if ((u32) distance < mCamera.mDistance) {
            mCamera.mDirection = 2;
            mCamera.mDistance  = distance;
            fx32 target        = FX_MUL(mCamera.mBaseDistance, FX_Div(mCamera.mDistance, 100));
            fx32 current       = renderer->mDistance;
            if (duration == 0) {
                mCamera.mStep = FX32_ONE / 2;
            } else {
                mCamera.mStep = FX_Div(current - target, FX32_CONST((u32) duration));
            }
        } else if ((u32) distance > mCamera.mDistance) {
            mCamera.mDirection = 1;
            mCamera.mDistance  = distance;
            fx32 target        = FX_MUL(mCamera.mBaseDistance, FX_Div(mCamera.mDistance, 100));
            fx32 current       = renderer->mDistance;
            if (duration == 0) {
                mCamera.mStep = FX32_ONE / 2;
            } else {
                mCamera.mStep = FX_Div(target - current, FX32_CONST((u32) duration));
            }
        } else {
            return;
        }
    }
    mCamera.mChangingDistance = 1;
}

const char *GameData::GetLanguageSuffix(s32 language) {
    return sSuffixes[language];
}

const char *GameData::GetLocalizedPath(const char *name, s32 directory) {
    switch (directory) {
        case 0:
            sprintf(sLocalizedPath, "/msg%s/%s", this->GetLanguageSuffix(mLanguage), name);
            break;
        case 1:
            sprintf(sLocalizedPath, "/2d%s/Font/%s", this->GetLanguageSuffix(mLanguage), name);
            break;
    }
    return sLocalizedPath;
}

const char *GameData::Get2DPath(const char *file) {
    sprintf(s2DPath, "/2d%s%s", this->GetLanguageSuffix(mLanguage), file);
    return s2DPath;
}

s16 GameData::GetTextCapacityMultiplier() {
    s16 result = 1;
    switch (mLanguage) {
        case 0:
            break;
        case 1:
        case 2:
            result = 2;
            break;
    }
    return result;
}

static void WriteSaveHeader(u8 *buffer) {
    memcpy(buffer, "RAGNAROK ONLINE", 16);
}

static s32 ReadSaveHeader(const u8 *buffer) {
    return strcmp((const char *) buffer, "RAGNAROK ONLINE");
}

static void WriteSaveSlot(u8 *buffer) {
    GetGameData()->WriteSaveData((SaveData *) buffer);
}

static void WriteInterruptSave(u8 *buffer) {
    GetGameData()->WriteSaveData((SaveData *) buffer);
}

static s32 ReadSaveSlot(const u8 *buffer) {
    return GetGameData()->ValidateSaveData((const SaveData *) buffer);
}

static u64 SaveChecksum(const u8 *buffer, u32 size) {
    u32 sum     = 0;
    u32 product = 1;
    for (u32 i = 0; i < size; ++i) {
        u32 value = buffer[i];
        sum += value * (i + 1);
        product = (value + sum + 7) * product + 17;
    }
    return ((u64) sum << 32) | product;
}

void GameData::SaveContinueTown() {
    s8 town = MenuManager::GetInstance()->mShopTown;
    if (town != -1) {
        mContinueTown = town;
        for (u8 i = 0; i < 5; ++i) {
            GetGameData()->mFlags->Clear(FLAG_CONTINUE_GEFFEN + i);
        }
        switch (mContinueTown) {
            case MAP_GEFFEN:
                GetGameData()->mFlags->Set(FLAG_CONTINUE_GEFFEN);
                break;
            case MAP_MOROCC:
                GetGameData()->mFlags->Set(FLAG_CONTINUE_MOROCC);
                break;
            case MAP_PRONTERA:
                GetGameData()->mFlags->Set(FLAG_CONTINUE_PRONTERA);
                break;
            case MAP_JUNO:
                GetGameData()->mFlags->Set(FLAG_CONTINUE_JUNO);
                break;
            case MAP_LIGHTHALZEN:
                GetGameData()->mFlags->Set(FLAG_CONTINUE_LIGHTHALZEN);
                break;
        }
    }
}

u16 GameData::GetContinueMap() {
    s32 type = MAP_PRONTERA_HOTEL;
    switch (mContinueTown) {
        case MAP_GEFFEN:
            type = MAP_GEFFEN_HOTEL;
            break;
        case MAP_MOROCC:
            type = MAP_MOROCC_HOTEL;
            break;
        case MAP_PRONTERA:
            type = MAP_PRONTERA_HOTEL;
            break;
        case MAP_JUNO:
            type = MAP_JUNO_HOTEL;
            break;
        case MAP_LIGHTHALZEN:
            type = MAP_LIGHTHALZEN_HOTEL;
            break;
    }
    return type;
}

void GameData::UpdateContinueTown() {
    if (GetGameData()->mFlags->Test(FLAG_CONTINUE_GEFFEN)) {
        mContinueTown = MAP_GEFFEN;
    } else if (GetGameData()->mFlags->Test(FLAG_CONTINUE_MOROCC)) {
        mContinueTown = MAP_MOROCC;
    } else if (GetGameData()->mFlags->Test(FLAG_CONTINUE_PRONTERA)) {
        mContinueTown = MAP_PRONTERA;
    } else if (GetGameData()->mFlags->Test(FLAG_CONTINUE_JUNO)) {
        mContinueTown = MAP_JUNO;
    } else if (GetGameData()->mFlags->Test(FLAG_CONTINUE_LIGHTHALZEN)) {
        mContinueTown = MAP_LIGHTHALZEN;
    } else {
        mContinueTown = -1;
    }
}
