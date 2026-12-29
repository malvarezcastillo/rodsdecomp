#include <util_private.h>

#define INPUT_BUTTON_MAX 14
#define INPUT_REPEAT_START 40
#define INPUT_REPEAT_NEXT 47
#define INPUT_SAMPLE_MAX 5

typedef struct InputWork {
    TPData samples[INPUT_SAMPLE_MAX];
    UtilPoint touch;
    UtilPoint lastTouch;
    u16 held;
    u16 pressed;
    u16 repeated;
    u16 released;
    u8 touchHeld : 1;
    u8 touchPressed : 1;
    u8 touchRepeated : 1;
    u8 touchReleased : 1;
} InputWork; // size: 0x3a

static u8 sInputButtonFrames[INPUT_BUTTON_MAX];
static InputWork *sInputWork;
static u8 sInputTouchFrames;
static u8 sInputLcdOff;

static void UtilInput_UpdateButtons(void);
static void UtilInput_UpdateTouch(void);

void UtilInput_Init(void) {
    TPCalibrateParam calibration;

    sInputWork = UtilHeap_AllocClear(sizeof(InputWork), 4);
    if (!TP_GetUserInfo(&calibration)) {
        OS_Terminate();
    }
    TP_SetCalibrateParam(&calibration);
    TP_RequestAutoSamplingStartAsync(0, 4, sInputWork->samples, INPUT_SAMPLE_MAX);
    TP_WaitBusy(TP_REQUEST_COMMAND_FLAG_AUTO_ON);
    if (TP_CheckError(TP_REQUEST_COMMAND_FLAG_AUTO_ON)) {
        OS_Terminate();
    }
    UtilInput_Update();
}

void UtilInput_Destroy(void) {
    do {
        TP_RequestAutoSamplingStopAsync();
        TP_WaitBusy(TP_REQUEST_COMMAND_FLAG_AUTO_OFF);
    } while (TP_CheckError(TP_REQUEST_COMMAND_FLAG_AUTO_OFF));
    UtilHeap_FreeAndClear(&sInputWork);
}

void UtilInput_Update(void) {
    UtilInput_UpdateButtons();
    UtilInput_UpdateTouch();
}

static void UtilInput_UpdateButtons(void) {
    int i;
    u16 held;
    InputWork *work = sInputWork;

    held = PAD_Read();

    work->pressed = held & (work->held ^ held);
    sInputWork->released = work->held & (work->held ^ held);
    sInputWork->held = held;
    sInputWork->repeated = sInputWork->pressed;

    for (i = 0; i < INPUT_BUTTON_MAX; i++) {
        u16 button = 1 << i;

        if (!(held & button)) {
            sInputButtonFrames[i] = 0;
            continue;
        }
        sInputButtonFrames[i]++;
        if (sInputButtonFrames[i] == INPUT_REPEAT_START) {
            sInputWork->repeated |= button;
        } else if (sInputButtonFrames[i] == INPUT_REPEAT_NEXT) {
            sInputWork->repeated |= button;
            sInputButtonFrames[i] = INPUT_REPEAT_START;
        }
    }
}

static void UtilInput_UpdateTouch(void) {
    int i;
    BOOL lastHeld = sInputWork->touchHeld ? TRUE : FALSE;
    u8 held = FALSE;
    int index = TP_GetLatestIndexInAuto();
    TPData point;

    sInputWork->lastTouch = sInputWork->touch;
    for (i = 0; i < 4; i++, index = FX_ModS32(index + 4, INPUT_SAMPLE_MAX)) {
        if (sInputWork->samples[index].touch == TP_TOUCH_ON &&
            sInputWork->samples[index].validity == TP_VALIDITY_VALID) {
            held = TRUE;
            TP_GetCalibratedPoint(&point, &sInputWork->samples[index]);
            UtilFoundation_SetPoint(point.x, point.y, &sInputWork->touch);
            break;
        }
    }

    sInputWork->touchPressed = held & (held ^ lastHeld);
    sInputWork->touchReleased = lastHeld & (held ^ lastHeld);
    sInputWork->touchHeld = held;
    sInputWork->touchRepeated = sInputWork->touchPressed;

    if (!held) {
        sInputTouchFrames = 0;
        return;
    }
    sInputTouchFrames++;
    if (sInputTouchFrames == INPUT_REPEAT_START) {
        sInputWork->touchRepeated = TRUE;
    } else if (sInputTouchFrames == INPUT_REPEAT_NEXT) {
        sInputWork->touchRepeated = TRUE;
        sInputTouchFrames = INPUT_REPEAT_START;
    }
}

BOOL UtilInput_IsButtonPressed(int buttons) {
    if (PAD_DetectFold()) {
        return FALSE;
    }
    return (buttons & sInputWork->pressed) == buttons ? TRUE : FALSE;
}

BOOL UtilInput_IsButtonRepeated(int buttons) {
    if (PAD_DetectFold()) {
        return FALSE;
    }
    return (buttons & sInputWork->repeated) == buttons ? TRUE : FALSE;
}

BOOL UtilInput_IsButtonReleased(int buttons) {
    if (PAD_DetectFold()) {
        return FALSE;
    }
    return (buttons & sInputWork->released) == buttons ? TRUE : FALSE;
}

BOOL UtilInput_IsTouchHeld(const UtilRect *rect) {
    if (PAD_DetectFold()) {
        return FALSE;
    }
    if (!sInputWork->touchHeld) {
        return FALSE;
    }
    if (rect->left > sInputWork->touch.x) {
        return FALSE;
    }
    if (rect->right < sInputWork->touch.x) {
        return FALSE;
    }
    if (rect->top > sInputWork->touch.y) {
        return FALSE;
    }
    if (rect->bottom < sInputWork->touch.y) {
        return FALSE;
    }
    return TRUE;
}

BOOL UtilInput_IsTouchPressed(const UtilRect *rect) {
    if (PAD_DetectFold()) {
        return FALSE;
    }
    if (!sInputWork->touchPressed) {
        return FALSE;
    }
    if (rect->left > sInputWork->touch.x) {
        return FALSE;
    }
    if (rect->right < sInputWork->touch.x) {
        return FALSE;
    }
    if (rect->top > sInputWork->touch.y) {
        return FALSE;
    }
    if (rect->bottom < sInputWork->touch.y) {
        return FALSE;
    }
    return TRUE;
}

BOOL UtilInput_IsTouchRepeated(const UtilRect *rect) {
    if (PAD_DetectFold()) {
        return FALSE;
    }
    if (!sInputWork->touchRepeated) {
        return FALSE;
    }
    if (rect->left > sInputWork->touch.x) {
        return FALSE;
    }
    if (rect->right < sInputWork->touch.x) {
        return FALSE;
    }
    if (rect->top > sInputWork->touch.y) {
        return FALSE;
    }
    if (rect->bottom < sInputWork->touch.y) {
        return FALSE;
    }
    return TRUE;
}

BOOL UtilInput_IsTouchReleased(const UtilRect *rect) {
    if (PAD_DetectFold()) {
        return FALSE;
    }
    if (!sInputWork->touchReleased) {
        return FALSE;
    }
    if (rect->left > sInputWork->touch.x) {
        return FALSE;
    }
    if (rect->right < sInputWork->touch.x) {
        return FALSE;
    }
    if (rect->top > sInputWork->touch.y) {
        return FALSE;
    }
    if (rect->bottom < sInputWork->touch.y) {
        return FALSE;
    }
    return TRUE;
}

// Takes a position and a size
BOOL UtilInput_IsTouchPressedInBox(const UtilPoint *box) {
    UtilRect rect;

    if (PAD_DetectFold()) {
        return FALSE;
    }
    rect.left = box[0].x;
    rect.top = box[0].y;
    rect.right = box[0].x + box[1].x;
    rect.bottom = box[0].y + box[1].y;
    return UtilInput_IsTouchPressed(&rect);
}

BOOL UtilInput_GetTouch(UtilPoint *point) {
    if (PAD_DetectFold()) {
        return FALSE;
    }
    if (!sInputWork->touchHeld) {
        *point = sInputWork->lastTouch;
        return FALSE;
    }
    *point = sInputWork->touch;
    return TRUE;
}

// Turns the screens off while the console is closed
void UtilInput_UpdateLcdPower(void) {
    if (sInputLcdOff) {
        if (!PAD_DetectFold()) {
            if (PM_SetLCDPower(PM_LCD_POWER_ON)) {
                sInputLcdOff = FALSE;
            }
        }
    } else {
        if (PAD_DetectFold()) {
            if (PM_SetLCDPower(PM_LCD_POWER_OFF)) {
                sInputLcdOff = TRUE;
            }
        }
    }
}
