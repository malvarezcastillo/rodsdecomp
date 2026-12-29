#include "Character/cChrParam.hpp"
#include "Character/cEnemyData.hpp"
#include "Character/cThinkData.hpp"
#include "Network/Network.hpp"
#include "Sound/SoundManager.hpp"
#include "System/GameData.hpp"
#include "System/HeapManager.hpp"
#include "System/Memory.hpp"
#include "System/Pad.hpp"
#include "System/Random.hpp"
#include "System/Touch.hpp"
#include "System/cOverlayManager.hpp"
#include "System/cTaskManager.hpp"

#include <nitro.h>

#pragma thumb on

void RunGameLoop();
extern char gThinkFiles[][12];

extern "C" void NitroMain() {
    OS_DisableMainExArena();
    OS_Init();
    OS_InitTick();
    OS_InitAlarm();
    RTC_Init();
    FX_Init();
    OS_InitThread();
    GX_InitEx(3);
    GX_SetMasterBrightness(16);
    GXS_SetMasterBrightness(16);
    GX_DispOn();
    GXS_DispOn();

    InitPad();
    InitTouch();
    gHeapManager.Init();
    cTaskManager::GetInstance()->InitIrq();
    FS_Init(2);

    do {
        OS_WaitVBlankIntr();
        UpdatePad();
    } while (gPadHeld == (PAD_BUTTON_L | PAD_BUTTON_R | PAD_BUTTON_START | PAD_BUTTON_SELECT));

    cOverlayManager::GetInstance()->func_020a2c10();
    cOverlayManager::GetInstance()->Load(63);
    void *heap = GetOverlayHeap();
    u32 size   = GetOverlayHeapSize();
    gHeapManager.CreateHeap(3, heap, size);

    Network::Create();
    Network::GetInstance()->Init(true, false, 0, NULL, NULL);

    cThinkData::GetInstance()->LoadCharacters(gThinkFiles[0], 0);
    cThinkData::GetInstance()->LoadCharacters(gThinkFiles[0], 1);
    cThinkData::GetInstance()->LoadCharacters(gThinkFiles[1], 2);
    cThinkData::GetInstance()->LoadCharacters(gThinkFiles[2], 3);
    cThinkData::GetInstance()->LoadCharacters(gThinkFiles[3], 4);
    cThinkData::GetInstance()->LoadCharacters(gThinkFiles[4], 5);
    cThinkData::GetInstance()->LoadCharacters(gThinkFiles[5], 6);
    cThinkData::GetInstance()->LoadCharacters(gThinkFiles[6], 7);
    cThinkData::GetInstance()->LoadCharacters(gThinkFiles[0], 8);
    cThinkData::GetInstance()->LoadCharacters(gThinkFiles[1], 9);
    cThinkData::GetInstance()->LoadCharacters(gThinkFiles[2], 10);
    cThinkData::GetInstance()->LoadCharacters(gThinkFiles[3], 11);
    cThinkData::GetInstance()->LoadCharacters(gThinkFiles[4], 12);
    cThinkData::GetInstance()->LoadCharacters(gThinkFiles[5], 13);
    cThinkData::GetInstance()->LoadCharacters(gThinkFiles[6], 14);
    cThinkData::GetInstance()->LoadCharacters(gThinkFiles[7], 15);
    cThinkData::GetInstance()->LoadCharacters(gThinkFiles[8], 16);
    cThinkData::GetInstance()->LoadEnemies(gThinkFiles[9]);
    cChrParam::GetInstance()->Load();
    GameData::GetInstance()->Init();
    cEnemyData::GetInstance()->Load();

    data_020ddbd8 = new(0, NULL, 0) SoundManager();
    data_020ddbd8->Init();
    SetRandomSeed(GetRandomSeed());
    RunGameLoop();
}
