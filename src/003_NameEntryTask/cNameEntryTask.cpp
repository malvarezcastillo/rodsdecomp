#include "003_NameEntryTask/NameEntry.hpp"
#include "Graphics/FadeManager.hpp"
#include "Guild/cGuildManager.hpp"
#include "Map/FieldController.hpp"
#include "Menu/MenuManager.hpp"
#include "Menu/cFieldMenuMode.hpp"
#include "Scene/cBase3DScene.hpp"
#include "Script/CFlag.hpp"
#include "System/GameData.hpp"
#include "System/Memory.hpp"
#include "System/cTaskID.hpp"
#include "System/cTaskManager.hpp"
#include <string.h>

#pragma thumb on

class cNameEntryTask : public cBase3DScene {
public:
    /* 1D8 */ NameEntry *mEntry;
    /* 1DC */ char mName[48];
    /* 20C */

    cNameEntryTask();
    virtual ~cNameEntryTask();
    virtual void WaitVBlank(s32 count);
    virtual int Init();
    virtual void Update();
    virtual void Draw();
    virtual int Exit();
    virtual void InitScene();
};

static char sNameJp00[] = "\xE3\x82\xA2\xE3\x83\xAC\xE3\x82\xB9";
static char sNameJp01[] = "\xE3\x82\xB7\xE3\x82\xA7\xE3\x83\xA9";
static char sNameJp02[] = "\xE3\x83\xAB\xE3\x82\xB7\xE3\x83\x95\xE3\x82\xA3";
static char sNameJp03[] = "\xE3\x83\xB4\xE3\x82\xA3\xE3\x82\xBB\xE3\x83\xAB\xE3\x82\xAF";
static char sNameJp04[] = "\xE3\x83\xAA\xE3\x83\xBC\xE3\x82\xB7\xE3\x83\xAB";
static char sNameJp05[] = "FPC03";
static char sNameJp06[] = "FPC04";
static char sNameJp07[] = "FPC05";
static char sNameJp08[] = "FPC06";
static char sNameJp09[] = "FPC07";
static char sNameJp10[] = "FPC08";
static char sNameJp11[] = "FPC09";
static char sNameJp12[] = "FPC10";
static char sNameJp13[] = "FPC11";
static char sNameJp14[] = "FPC12";
static char sNameJp15[] = "FPC13";
static char sNameJp16[] = "MULTI00";
static char sNameJp17[] = "MULTI01";
static char sNameJp18[] = "MULTI02";
static char sNameJp19[] = "ENEMY";
static char sNameJp20[] = "NPC";
static char sNameJp21[] = "FPC";
static char sNameJp22[] = "\xE3\x83\xAD\xE3\x83\xBC\xE3\x83\xAC\xE3\x83\x83\xE3\x82\xAF";
static char sNameJp23[] = "\xE3\x82\xB8\xE3\x83\xA5\xE3\x83\xAA\xE3\x82\xA8\xE3\x83\x83\xE3\x82\xBF";
static char sNameJp24[] = "\xE3\x83\x80\xE3\x83\xB3";
static char sNameJp25[] = "\xE3\x83\x8B\xE3\x83\xBC\xE3\x83\x8A";
static char sNameUs00[] = "Ales";
static char sNameUs01[] = "Sierra";
static char sNameUs02[] = "Lucifi";
static char sNameUs03[] = "Viselc";
static char sNameUs04[] = "Lisir";
static char sNameUs05[] = "FPC03";
static char sNameUs06[] = "FPC04";
static char sNameUs07[] = "FPC05";
static char sNameUs08[] = "FPC06";
static char sNameUs09[] = "FPC07";
static char sNameUs10[] = "FPC08";
static char sNameUs11[] = "FPC09";
static char sNameUs12[] = "FPC10";
static char sNameUs13[] = "FPC11";
static char sNameUs14[] = "FPC12";
static char sNameUs15[] = "FPC13";
static char sNameUs16[] = "MULTI00";
static char sNameUs17[] = "MULTI01";
static char sNameUs18[] = "MULTI02";
static char sNameUs19[] = "ENEMY";
static char sNameUs20[] = "NPC";
static char sNameUs21[] = "FPC";
static char sNameUs22[] = "Rolek";
static char sNameUs23[] = "Julietta";
static char sNameUs24[] = "Dan";
static char sNameUs25[] = "Nina";
static char sNameKr00[] = "\xEC\x95\x84\xEB\xA0\x88\xEC\x8A\xA4";
static char sNameKr01[] = "\xEC\x8B\x9C\xEB\x9D\xBC";
static char sNameKr02[] = "\xEB\xA5\xB4\xEC\x8B\x9C\xED\x94\xBC";
static char sNameKr03[] = "\xEB\xB9\x84\xEC\x84\xB8\xEB\xA5\xB4\xED\x81\xAC";
static char sNameKr04[] = "\xEB\xA6\xAC\xEC\x8B\xA4";
static char sNameKr05[] = "FPC03";
static char sNameKr06[] = "FPC04";
static char sNameKr07[] = "FPC05";
static char sNameKr08[] = "FPC06";
static char sNameKr09[] = "FPC07";
static char sNameKr10[] = "FPC08";
static char sNameKr11[] = "FPC09";
static char sNameKr12[] = "FPC10";
static char sNameKr13[] = "FPC11";
static char sNameKr14[] = "FPC12";
static char sNameKr15[] = "FPC13";
static char sNameKr16[] = "MULTI00";
static char sNameKr17[] = "MULTI01";
static char sNameKr18[] = "MULTI02";
static char sNameKr19[] = "ENEMY";
static char sNameKr20[] = "NPC";
static char sNameKr21[] = "FPC";
static char sNameKr22[] = "\xE3\x83\xAD\xE3\x83\xBC\xE3\x83\xAC\xE3\x83\x83\xE3\x82\xAF";
static char sNameKr23[] = "\xE3\x82\xB8\xE3\x83\xA5\xE3\x83\xAA\xE3\x82\xA8\xE3\x83\x83\xE3\x82\xBF";
static char sNameKr24[] = "\xE3\x83\x80\xE3\x83\xB3";
static char sNameKr25[] = "\xE3\x83\x8B\xE3\x83\xBC\xE3\x83\x8A";

static const char *sDefaultNames[] = {
    sNameJp00, sNameJp01, sNameJp02, sNameJp03, sNameJp04, sNameJp05, sNameJp06, sNameJp07, sNameJp08, sNameJp09,
    sNameJp10, sNameJp11, sNameJp12, sNameJp13, sNameJp14, sNameJp15, sNameJp16, sNameJp17, sNameJp18, sNameJp19,
    sNameJp20, sNameJp21, sNameJp22, sNameJp23, sNameJp24, sNameJp25, sNameUs00, sNameUs01, sNameUs02, sNameUs03,
    sNameUs04, sNameUs05, sNameUs06, sNameUs07, sNameUs08, sNameUs09, sNameUs10, sNameUs11, sNameUs12, sNameUs13,
    sNameUs14, sNameUs15, sNameUs16, sNameUs17, sNameUs18, sNameUs19, sNameUs20, sNameUs21, sNameUs22, sNameUs23,
    sNameUs24, sNameUs25, sNameKr00, sNameKr01, sNameKr02, sNameKr03, sNameKr04, sNameKr05, sNameKr06, sNameKr07,
    sNameKr08, sNameKr09, sNameKr10, sNameKr11, sNameKr12, sNameKr13, sNameKr14, sNameKr15, sNameKr16, sNameKr17,
    sNameKr18, sNameKr19, sNameKr20, sNameKr21, sNameKr22, sNameKr23, sNameKr24, sNameKr25, NULL,
};

void CreateNameEntry() {
    cTaskManager::GetInstance()->mNextTask = new(0, NULL, 0) cNameEntryTask();
}

cNameEntryTask::cNameEntryTask() {}

cNameEntryTask::~cNameEntryTask() {
    delete mEntry;
    if (data_020ddb30->mNameEntryType != 3) {
        data_020ddb30->mNameEntryType = 0;
    }
}

static inline const UnitStats *GetBaseStats(const cUnit *unit) {
    return &unit->mStats;
}

int cNameEntryTask::Init() {
    MakeCurrent();
    InitGraphics();
    InitScene();
    LoadData();
    char initial[48];
    initial[0] = 0;
    int capacity;
    switch (data_020ddb30->mNameEntryType) {
        case 1:
            capacity = 8;
            if (data_020ddb30->mLanguage == 1) {
                capacity = 14;
            }
            strcpy(initial, data_020ddb30->mUnits[0].mName);
            mEntry = new(0, NULL, 0) NameEntry(mName, capacity, initial, 0);
            break;
        case 2:
            capacity = 8;
            if (data_020ddb30->mLanguage == 1) {
                capacity = 14;
            }
            strcpy(initial, data_020ddb30->mUnits[1].mName);
            mEntry = new(0, NULL, 0) NameEntry(mName, capacity, initial, 1);
            break;
        case 3:
            capacity = 14;
            if (data_020ddb30->mLanguage == 1) {
                capacity = 28;
            }
            strcpy(initial, cGuildManager::GetInstance()->mName);
            mEntry = new(0, NULL, 0) NameEntry(mName, capacity, initial, 2);
            break;
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
        case 10:
        case 11:
        case 12:
        case 13:
        case 14: {
            capacity = 8;
            if (data_020ddb30->mLanguage == 1) {
                capacity = 14;
            }
            u8 slot                = MenuManager::GetInstance()->GetCharacterSlot();
            const UnitStats *stats = GetBaseStats(data_020ddb30->GetUnit(0));
            cGuildManager *guild   = cGuildManager::GetInstance();
            guild->ReplaceRecruit(stats->mBaseLevel, slot);
            mEntry = new(0, NULL, 0) NameEntry(mName, capacity, initial, 3);
            break;
        }
        default:
            capacity = 8;
            if (data_020ddb30->mLanguage == 1) {
                capacity = 14;
            }
            mEntry = new(0, NULL, 0) NameEntry(mName, capacity, initial, 0);
            break;
    }
    FadeManager::GetInstance()->FadeIn(true, true, 8);
    cTaskManager::GetInstance()->mHalfFrameRate = false;
    return 0;
}

int cNameEntryTask::Exit() {
    FadeManager::GetInstance()->FadeOut(true, true, 0, 8);
    return 0;
}

void cNameEntryTask::Update() {
    if (!FadeManager::GetInstance()->mFading) {
        if (mEntry->mState == 3) {
            switch (data_020ddb30->mNameEntryType) {
                case 1:
                    strcpy(data_020ddb30->mUnits[0].mName, mName);
                    strcpy(data_020ddb30->mLoginName, mName);
                    break;
                case 2:
                    strcpy(data_020ddb30->mUnits[1].mName, mName);
                    break;
                case 3:
                    strcpy(cGuildManager::GetInstance()->mName, mName);
                    break;
                case 4:
                case 5:
                case 6:
                case 7:
                case 8:
                case 9:
                case 10:
                case 11:
                case 12:
                case 13:
                case 14: {
                    u8 unit = data_020ddb30->mNameEntryType + 1;
                    strcpy(data_020ddb30->mUnits[unit].mName, mName);
                    break;
                }
            }
            if (data_020ddb30->mNameEntryType == 3) {
                MenuManager::GetInstance()->mFieldTextId           = 38;
                MenuManager::GetInstance()->mSubMenu->mNextMenuId  = 7;
                MenuManager::GetInstance()->mSubMenu->mState       = 7;
                MenuManager::GetInstance()->mMainMenu->mNextMenuId = 29;
                MenuManager::GetInstance()->mMainMenu->mState      = 7;
                MenuManager::GetInstance()->SetMode(40);
                data_020ddb30->mMode = 6;
                data_020ddbbc->SetMode(FieldController::MODE_MENU);
                cTaskID::GetInstance()->mNext = 3;
                mRunning                      = 0;
            } else if (data_020ddb30->mNameEntryType >= 4 && data_020ddb30->mNameEntryType <= 14) {
                MenuManager::GetInstance()->mSubMenu->mNextMenuId  = 5;
                MenuManager::GetInstance()->mSubMenu->mState       = 7;
                MenuManager::GetInstance()->mMainMenu->mNextMenuId = 23;
                MenuManager::GetInstance()->mMainMenu->mState      = 7;
                MenuManager::GetInstance()->SetMode(20);
                data_020ddb30->mMode          = 9;
                cTaskID::GetInstance()->mNext = 3;
                mRunning                      = 0;
            } else if (data_020ddb30->mNameEntryType == 1) {
                MenuManager::GetInstance()->mFieldTextId           = 37;
                MenuManager::GetInstance()->mSubMenu->mNextMenuId  = 7;
                MenuManager::GetInstance()->mSubMenu->mState       = 7;
                MenuManager::GetInstance()->mMainMenu->mNextMenuId = 12;
                MenuManager::GetInstance()->mMainMenu->mState      = 7;
                data_020ddb30->mMode                               = 2;
                data_020ddbbc->SetMode(FieldController::MODE_MENU);
                MenuManager::GetInstance()->SetCharacterSlot(0);
                data_020ddb08->AddPartyMember(0, 0, false);
                cTaskID::GetInstance()->mNext = 3;
                mRunning                      = 0;
            } else {
                data_020ddb30->mMode          = 7;
                cTaskID::GetInstance()->mNext = 2;
                mRunning                      = 0;
            }
        } else if (mEntry->mState == 4) {
            data_020ddb30->mFlags->Set(GameData::FLAG_SKIP_TITLE_INTRO);
            strcpy(data_020ddb30->mUnits[0].mName, sDefaultNames[0]);
            data_020ddb30->mMode          = 0;
            cTaskID::GetInstance()->mNext = 1;
            mRunning                      = 0;
        } else {
            mEntry->Update(FX32_ONE);
        }
    }
    cTaskManager::GetInstance()->mUnk_D8 = 1;
}

void cNameEntryTask::Draw() {
    mEntry->Draw(FX32_ONE);
}

void cNameEntryTask::InitScene() {}

void cNameEntryTask::WaitVBlank(s32 count) {
    OS_WaitVBlankIntr();
    mEntry->VBlank();
}
