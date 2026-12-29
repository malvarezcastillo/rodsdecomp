#include "System/cTaskManager.hpp"
#include "Graphics/FadeManager.hpp"
#include "Network/Network.hpp"
#include "Sound/SoundManager.hpp"
#include "System/GameData.hpp"
#include "System/Memory.hpp"
#include "System/Pad.hpp"
#include "System/cTaskBase.hpp"
#include "System/cTaskID.hpp"

#include <string.h>

#pragma thumb on

static cTaskManager *sInstance;

static void VBlankIrq();
static BOOL OnCardPulledOut();

cTaskManager::cTaskManager() {
    mCurrentTask   = NULL;
    mNextTask      = NULL;
    mUnk_D4        = 0;
    mUnk_D8        = 0;
    mWaiting       = false;
    mResetTicks    = false;
    mUnk_FA        = false;
    mUpdateCount   = 0;
    mUnk_E8        = 0;
    mUnk_DC        = 0;
    mUnk_E0        = 0;
    mLcdOff        = false;
    mInputDisabled = false;
    mFrameCount    = 0;
    CARD_SetPulledOutCallback(OnCardPulledOut);
}

cTaskManager::~cTaskManager() {}

cTaskManager *cTaskManager::GetInstance() {
    if (!sInstance) {
        sInstance = new(0, NULL, 0) cTaskManager();
    }
    return sInstance;
}

void cTaskManager::Start() {
    cTaskID::GetInstance()->func_0207b1dc();
    cTaskID::GetInstance()->LoadNext();
    this->StartThread(17, 1, 0x4000);
    mUnk_D4 = 1;
    memset(mSamples, 0, sizeof(mSamples));
    memset(mTicks, 0, sizeof(mTicks));
    mSampleCount = 0;
    mTickCount   = 0;
}

static inline void DisconnectLocal(Multiplayer *multiplayer) {
    multiplayer->func_02080c60(1);
    while (!LocalWireless::GetInstance()->func_020a47c0()) {
        if (LocalWireless::GetInstance()->func_020a47d0()) {
            multiplayer->func_02080c60(1);
        }
        multiplayer->func_02080688();
    }
}

static inline void TurnOnLcd() {
    while (!PM_SetLCDPower(PM_LCD_POWER_ON)) {
        OS_WaitVBlankIntr();
    }
}

void cTaskManager::EndFrame() {
    mFrameCount += mUnk_FA ? 2 : 1;
    if (mFrameCount > 0xcdfe5ff) {
        mFrameCount = 0xcdfe5ff;
    }
    mTicks[mTickCount] = OS_GetTick();
    mTickCount++;
    mSampleCount   = 0;
    int frameTicks = mUnk_FA ? 0x442e : 0x2217;
    for (int i = 0; i < mTickCount - 1; i++) {
        mSamples[i] = ((mTicks[i + 1] - mTicks[i]) << FX32_SHIFT) / frameTicks;
        mSampleCount++;
    }
    if (mUnk_FA) {
        while (OS_GetTick() - mTicks[0] <= 0x2d74) {
            OS_Sleep(2);
        }
        if ((OS_GetTick() - mTicks[0]) % 0x2217 < 0x885) {
            OS_Sleep(4);
        }
    }
    mResetTicks = true;
    mWaiting    = true;
    ++mUpdateCount;
    if (!mUnk_E0) {
        if (PAD_DetectFold()) {
            BOOL sleep;
            BOOL disableLcd;
            LocalWireless *local = LocalWireless::GetInstance();
            WifiConnection *wifi = WifiConnection::GetInstance();
            sleep                = TRUE;
            disableLcd           = FALSE;
            if (local) {
                if (!FadeManager::GetInstance()->IsFaded() && !local->func_020a464c()) {
                    DisconnectLocal(Multiplayer::GetInstance());
                    local->func_020a462c(2);
                } else {
                    sleep      = FALSE;
                    disableLcd = FALSE;
                }
            } else if (wifi) {
                PMLEDPattern pattern;
                PM_GetLEDPattern(&pattern);
                if (pattern == PM_LED_PATTERN_WIRELESS || wifi->mUnk_EF3) {
                    sleep      = FALSE;
                    disableLcd = TRUE;
                }
            }
            if (sleep == TRUE) {
                mInputDisabled = true;
                PM_GoSleepMode(PM_TRIGGER_COVER_OPEN | PM_TRIGGER_CARD, PM_PAD_LOGIC_OR, 0);
                mInputDisabled = false;
            } else if (disableLcd == TRUE && !mLcdOff) {
                mLcdOff        = true;
                mInputDisabled = true;
                PM_SetLCDPower(PM_LCD_POWER_OFF);
            }
        } else if (mLcdOff) {
            TurnOnLcd();
            FadeManager::GetInstance()->ApplyTargets();
            mLcdOff        = false;
            mInputDisabled = false;
        } else if (!PM_GetLCDPower()) {
            TurnOnLcd();
        }
    }
    if (mCurrentTask) {
        mCurrentTask->WaitVBlank(1);
    } else {
        OS_WaitVBlankIntr();
    }
    data_020ddbd8->Update();
}

void cTaskManager::OnVBlank() {
    if (mResetTicks) {
        mTicks[0]   = OS_GetTick();
        mTickCount  = 1;
        mResetTicks = false;
    }
    if (mCurrentTask) {
        mCurrentTask->UpdateTasks();
        mWaiting = false;
    }
}

void cTaskManager::WaitVBlank() {
    OS_WaitVBlankIntr();
}

void cTaskManager::SwapBuffersAndWaitVBlank() {
    G3_SwapBuffers(GX_SORTMODE_MANUAL, GX_BUFFERMODE_Z);
    OS_WaitVBlankIntr();
}

void cTaskManager::Update() {
    if (mCurrentTask && !mCurrentTask->vfunc_24()) {
        OS_WakeupThreadDirect(&this->GetThread()->mThread);
    }
}

void cTaskManager::func_0207b760() {
    if (mCurrentTask) {
        mCurrentTask->vfunc_18();
    }
}

void cTaskManager::CheckReset() {
    if (mUnk_DC) {
        return;
    }
    WifiConnection *wifi = WifiConnection::GetInstance();
    if (wifi) {
        PMLEDPattern pattern;
        PM_GetLEDPattern(&pattern);
        if (pattern == PM_LED_PATTERN_WIRELESS || wifi->mUnk_EF3) {
            return;
        }
    }
    enum {
        buttons = PAD_BUTTON_L | PAD_BUTTON_R | PAD_BUTTON_START | PAD_BUTTON_SELECT
    };
    if ((gPadHeld & buttons) == buttons && (gPadPressed & buttons)) {
        LocalWireless *local = LocalWireless::GetInstance();
        if (local) {
            if (FadeManager::GetInstance()->IsFaded() || local->func_020a464c()) {
                return;
            }
            DisconnectLocal(Multiplayer::GetInstance());
        }
        mCurrentTask = NULL;
        GX_DispOff();
        GXS_DispOff();
        OS_WaitVBlankIntr();
        OS_WaitVBlankIntr();
        OS_ResetSystem(OS_GetResetParameter() + 1);
    }
}

void cTaskManager::Run() {
    ++mUnk_DC;
    for (;;) {
        for (;;) {
            bool wait = mNextTask->vfunc_10() != 0;
            if (!wait) {
                break;
            }
            this->GetThread()->Sleep();
        }
        --mUnk_DC;
        data_020ddb30->mChangingTask = false;
        OS_SetThreadPriority(&this->GetThread()->mThread, 1);
        mCurrentTask = mNextTask;
        OS_SleepThreadDirect(&this->GetThread()->mThread, NULL);
        mCurrentTask                 = NULL;
        data_020ddb30->mChangingTask = true;
        ++mUnk_DC;
        OS_SetThreadPriority(&this->GetThread()->mThread, 17);
        for (;;) {
            bool wait = mNextTask->vfunc_1C() != 0;
            if (!wait) {
                break;
            }
            this->GetThread()->Sleep();
        }
        while (FadeManager::GetInstance()->mFading) {
            this->GetThread()->Sleep();
        }
        if (mNextTask) {
            delete mNextTask;
            mNextTask = NULL;
        }
        cTaskID::GetInstance()->LoadNext();
    }
}

extern "C" void func_0207b974() {
    data_020ddbd8->StopBgm(0);
    data_020ddbd8->StopSound(0, -1);
    for (int i = 0; i < 20; i++) {
        data_020ddbd8->Update();
        OS_Sleep(16);
    }
    for (;;) {
        OS_Halt();
        if (PAD_DetectFold()) {
            PM_GoSleepMode(PM_TRIGGER_COVER_OPEN | PM_TRIGGER_CARD, PM_PAD_LOGIC_OR, 0);
            if (CARD_IsPulledOut()) {
                PMi_ForceToPowerOff();
            }
        }
    }
}

void cTaskManager::InitIrq() {
    OS_DisableIrq();
    OS_InitIrqTable();
    OS_SetIrqFunction(OS_IE_V_BLANK, VBlankIrq);
    OS_EnableIrqMask(OS_IE_V_BLANK);
    GX_VBlankIntr(TRUE);
    OS_EnableIrq();
    OS_EnableInterrupts();
}

static void VBlankIrq() {
    OS_SetIrqCheckFlag(OS_IE_V_BLANK);
    cTaskManager::GetInstance()->OnVBlank();
}

static BOOL OnCardPulledOut() {
    LocalWireless *local = LocalWireless::GetInstance();
    if (local && !local->func_020a47c0()) {
        local->Reset();
    }
    return TRUE;
}

bool cTaskManager::IsInputDisabled() {
    return GetInstance()->mInputDisabled;
}
