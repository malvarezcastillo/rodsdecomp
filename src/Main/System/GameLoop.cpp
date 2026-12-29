#include "Graphics/FadeManager.hpp"
#include "Network/Network.hpp"
#include "Script/CAdvManager.hpp"
#include "System/Memory.hpp"
#include "System/Pad.hpp"
#include "System/Touch.hpp"
#include "System/cTaskManager.hpp"

#pragma thumb on

static LocalWireless *sLocal;
static WifiConnection *sWifi;
static Multiplayer *sMultiplayer;

bool Multiplayer::CreateLocal() {
    bool created = false;
    if (!sLocal && !sMultiplayer) {
        sLocal       = new(0, NULL, 0) LocalWireless();
        sMultiplayer = new(0, NULL, 0) Multiplayer();
        SetInstances(sLocal, NULL, sMultiplayer);
        created = true;
    }
    return created;
}

void Multiplayer::DestroyLocal() {
    if (sLocal) {
        delete sLocal;
        sLocal = NULL;
    }
    if (sMultiplayer) {
        delete sMultiplayer;
        sMultiplayer = NULL;
    }
    ClearInstances();
}

bool Multiplayer::CreateWifi() {
    bool created = false;
    if (!sWifi && !sMultiplayer) {
        sWifi        = new(0, NULL, 0) WifiConnection();
        sMultiplayer = new(0, NULL, 0) Multiplayer();
        SetInstances(NULL, sWifi, sMultiplayer);
        created = true;
    }
    return created;
}

void Multiplayer::DestroyWifi() {
    if (sWifi) {
        delete sWifi;
        sWifi = NULL;
    }
    if (sMultiplayer) {
        delete sMultiplayer;
        sMultiplayer = NULL;
    }
    ClearInstances();
}

void RunGameLoop() {
    cTaskManager::GetInstance()->Start();
    for (;;) {
        cTaskManager::GetInstance()->mUnk_D8 = 0;
        UpdatePad();
        UpdateTouch(NULL);
        if (Multiplayer::GetInstance()) {
            Multiplayer::GetInstance()->Update();
        }
        Network::GetInstance()->Update();
        OS_WakeupThread(&cTaskManager::GetInstance()->mQueue.mQueue);
        CAdvManager::GetInstance()->Update();
        cTaskManager::GetInstance()->Update();
        cTaskManager::GetInstance()->func_0207b760();
        cTaskManager::GetInstance()->CheckReset();
        cTaskManager::GetInstance()->EndFrame();
        FadeManager::GetInstance()->Update();
    }
}
