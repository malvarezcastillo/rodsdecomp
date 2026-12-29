#include "System/Pad.hpp"
#include "System/Nitro.hpp"
#include "System/cTaskManager.hpp"

struct PadState {
    /* 00 */ u16 mPressed;
    /* 02 */ u16 mHeld;
    /* 04 */ u16 mRepeat;
    /* 06 */ u16 mRepeatKeys;
    /* 08 */ u16 mDelay;
    /* 0A */ u16 mInterval;
    /* 0C */

    void Clear();
    void Update(u16 buttons);
};

volatile u16 gPadHeld;
volatile u16 gPadRepeat;
volatile u16 gPadPressed;
static PadState sPad;

void InitPad() {
    gPadPressed = 0;
    gPadHeld    = 0;
    gPadRepeat  = 0;
    sPad.Clear();
}

void UpdatePad() {
    sPad.Update(PAD_Read());
    gPadPressed = sPad.mPressed;
    gPadHeld    = sPad.mHeld;
    gPadRepeat  = sPad.mRepeat;
}

void PadState::Clear() {
    MI_CpuFill8(this, 0, sizeof(*this));
}

void PadState::Update(u16 buttons) {
    u16 held    = buttons & PAD_ALL_MASK;
    u16 pressed = (mHeld ^ held) & held;
    if (cTaskManager::IsInputDisabled()) {
        mPressed = 0;
        mHeld    = 0;
        mRepeat  = 0;
        return;
    }
    mPressed = pressed;
    mHeld    = held;
    if (!mRepeatKeys) {
        if (pressed) {
            mRepeat     = pressed;
            mRepeatKeys = pressed;
            mDelay      = 0;
            mInterval   = 0;
        }
    } else if (mRepeatKeys == held) {
        if (mDelay < 30) {
            ++mDelay;
            mRepeat = 0;
        } else if (mInterval < 5) {
            ++mInterval;
            mRepeat = 0;
        } else {
            mInterval = 0;
            mRepeat   = held;
        }
    } else {
        mRepeat     = held;
        mRepeatKeys = held;
        mDelay      = 0;
        mInterval   = 0;
    }
}
