#include "System/Touch.hpp"
#include "System/Nitro.hpp"
#include "System/cTaskManager.hpp"

static MenuTouch sTouch;

void InitTouch() {
    TPCalibrateParam param;
    TP_Init();
    if (TP_GetUserInfo(&param)) {
        TP_SetCalibrateParam(&param);
    }
    ResetTouch();
}

static void ClearTouch(MenuTouch *touch) {
    touch->flags = 0;
    touch->x = touch->y = 0;
}

void ResetTouch() {
    ClearTouch(&sTouch);
}

static bool ReadTouch(MenuTouch *touch, const TPData *sample) {
    u32 flags = 0;
    if (sample->touch) {
        if (touch->flags & MenuTouch::Down) {
            flags |= MenuTouch::Down | MenuTouch::Held;
        } else if (sample->validity == TP_VALIDITY_VALID) {
            flags |= MenuTouch::Down;
        }
    }
    touch->previousX = touch->x;
    touch->previousY = touch->y;
    if (flags & MenuTouch::Down) {
        if (!(sample->validity & TP_VALIDITY_INVALID_X)) {
            touch->x = sample->x;
        }
        if (!(sample->validity & TP_VALIDITY_INVALID_Y)) {
            touch->y = sample->y;
        }
    } else {
        if (touch->flags & MenuTouch::Down) {
            flags |= MenuTouch::Released;
        } else {
            flags &= ~MenuTouch::Released;
        }
    }
    touch->flags = flags;
    return (flags & MenuTouch::Down) != 0;
}

bool UpdateTouch(MenuTouch *touch) {
    if (cTaskManager::IsInputDisabled()) {
        if (touch) {
            ClearTouch(touch);
        }
        return false;
    }
    TPData sample;
    if (TP_RequestCalibratedSampling(&sample)) {
        sample.touch = TP_TOUCH_OFF;
    }
    bool down = ReadTouch(&sTouch, &sample);
    if (touch) {
        *touch = sTouch;
    }
    return down;
}

bool GetTouch(MenuTouch *touch) {
    if (touch) {
        *touch = sTouch;
    }
    return (sTouch.flags & MenuTouch::Down) != 0;
}
