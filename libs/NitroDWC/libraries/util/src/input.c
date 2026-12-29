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

static u8 data_ov062_021d2674[INPUT_BUTTON_MAX];
static InputWork *data_ov062_021d2670;
static u8 data_ov062_021d266d;
static u8 data_ov062_021d266c;

static void func_ov062_02199a7c(void);
static void func_ov062_02199b80(void);

void func_ov062_021999b8(void) {
    TPCalibrateParam calibration;

    data_ov062_021d2670 = func_ov062_02199914(sizeof(InputWork), 4);
    if (!TP_GetUserInfo(&calibration)) {
        OS_Terminate();
    }
    TP_SetCalibrateParam(&calibration);
    TP_RequestAutoSamplingStartAsync(0, 4, data_ov062_021d2670->samples, INPUT_SAMPLE_MAX);
    TP_WaitBusy(TP_REQUEST_COMMAND_FLAG_AUTO_ON);
    if (TP_CheckError(TP_REQUEST_COMMAND_FLAG_AUTO_ON)) {
        OS_Terminate();
    }
    func_ov062_02199a6c();
}

void func_ov062_02199a34(void) {
    do {
        TP_RequestAutoSamplingStopAsync();
        TP_WaitBusy(TP_REQUEST_COMMAND_FLAG_AUTO_OFF);
    } while (TP_CheckError(TP_REQUEST_COMMAND_FLAG_AUTO_OFF));
    func_ov062_02199938(&data_ov062_021d2670);
}

void func_ov062_02199a6c(void) {
    func_ov062_02199a7c();
    func_ov062_02199b80();
}

static void func_ov062_02199a7c(void) {
    int i;
    u16 held;
    InputWork *work = data_ov062_021d2670;

    held = PAD_Read();

    work->pressed = held & (work->held ^ held);
    data_ov062_021d2670->released = work->held & (work->held ^ held);
    data_ov062_021d2670->held = held;
    data_ov062_021d2670->repeated = data_ov062_021d2670->pressed;

    for (i = 0; i < INPUT_BUTTON_MAX; i++) {
        u16 button = 1 << i;

        if (!(held & button)) {
            data_ov062_021d2674[i] = 0;
            continue;
        }
        data_ov062_021d2674[i]++;
        if (data_ov062_021d2674[i] == INPUT_REPEAT_START) {
            data_ov062_021d2670->repeated |= button;
        } else if (data_ov062_021d2674[i] == INPUT_REPEAT_NEXT) {
            data_ov062_021d2670->repeated |= button;
            data_ov062_021d2674[i] = INPUT_REPEAT_START;
        }
    }
}

static void func_ov062_02199b80(void) {
    int i;
    BOOL lastHeld = data_ov062_021d2670->touchHeld ? TRUE : FALSE;
    u8 held = FALSE;
    int index = TP_GetLatestIndexInAuto();
    TPData point;

    data_ov062_021d2670->lastTouch = data_ov062_021d2670->touch;
    for (i = 0; i < 4; i++, index = FX_ModS32(index + 4, INPUT_SAMPLE_MAX)) {
        if (data_ov062_021d2670->samples[index].touch == TP_TOUCH_ON &&
            data_ov062_021d2670->samples[index].validity == TP_VALIDITY_VALID) {
            held = TRUE;
            TP_GetCalibratedPoint(&point, &data_ov062_021d2670->samples[index]);
            func_ov062_021994d8(point.x, point.y, &data_ov062_021d2670->touch);
            break;
        }
    }

    data_ov062_021d2670->touchPressed = held & (held ^ lastHeld);
    data_ov062_021d2670->touchReleased = lastHeld & (held ^ lastHeld);
    data_ov062_021d2670->touchHeld = held;
    data_ov062_021d2670->touchRepeated = data_ov062_021d2670->touchPressed;

    if (!held) {
        data_ov062_021d266d = 0;
        return;
    }
    data_ov062_021d266d++;
    if (data_ov062_021d266d == INPUT_REPEAT_START) {
        data_ov062_021d2670->touchRepeated = TRUE;
    } else if (data_ov062_021d266d == INPUT_REPEAT_NEXT) {
        data_ov062_021d2670->touchRepeated = TRUE;
        data_ov062_021d266d = INPUT_REPEAT_START;
    }
}

BOOL func_ov062_02199d1c(int buttons) {
    if (PAD_DetectFold()) {
        return FALSE;
    }
    return (buttons & data_ov062_021d2670->pressed) == buttons ? TRUE : FALSE;
}

BOOL func_ov062_02199d5c(int buttons) {
    if (PAD_DetectFold()) {
        return FALSE;
    }
    return (buttons & data_ov062_021d2670->repeated) == buttons ? TRUE : FALSE;
}

BOOL func_ov062_02199d9c(int buttons) {
    if (PAD_DetectFold()) {
        return FALSE;
    }
    return (buttons & data_ov062_021d2670->released) == buttons ? TRUE : FALSE;
}

BOOL func_ov062_02199ddc(const UtilRect *rect) {
    if (PAD_DetectFold()) {
        return FALSE;
    }
    if (!data_ov062_021d2670->touchHeld) {
        return FALSE;
    }
    if (rect->left > data_ov062_021d2670->touch.x) {
        return FALSE;
    }
    if (rect->right < data_ov062_021d2670->touch.x) {
        return FALSE;
    }
    if (rect->top > data_ov062_021d2670->touch.y) {
        return FALSE;
    }
    if (rect->bottom < data_ov062_021d2670->touch.y) {
        return FALSE;
    }
    return TRUE;
}

BOOL func_ov062_02199e64(const UtilRect *rect) {
    if (PAD_DetectFold()) {
        return FALSE;
    }
    if (!data_ov062_021d2670->touchPressed) {
        return FALSE;
    }
    if (rect->left > data_ov062_021d2670->touch.x) {
        return FALSE;
    }
    if (rect->right < data_ov062_021d2670->touch.x) {
        return FALSE;
    }
    if (rect->top > data_ov062_021d2670->touch.y) {
        return FALSE;
    }
    if (rect->bottom < data_ov062_021d2670->touch.y) {
        return FALSE;
    }
    return TRUE;
}

BOOL func_ov062_02199eec(const UtilRect *rect) {
    if (PAD_DetectFold()) {
        return FALSE;
    }
    if (!data_ov062_021d2670->touchRepeated) {
        return FALSE;
    }
    if (rect->left > data_ov062_021d2670->touch.x) {
        return FALSE;
    }
    if (rect->right < data_ov062_021d2670->touch.x) {
        return FALSE;
    }
    if (rect->top > data_ov062_021d2670->touch.y) {
        return FALSE;
    }
    if (rect->bottom < data_ov062_021d2670->touch.y) {
        return FALSE;
    }
    return TRUE;
}

BOOL func_ov062_02199f74(const UtilRect *rect) {
    if (PAD_DetectFold()) {
        return FALSE;
    }
    if (!data_ov062_021d2670->touchReleased) {
        return FALSE;
    }
    if (rect->left > data_ov062_021d2670->touch.x) {
        return FALSE;
    }
    if (rect->right < data_ov062_021d2670->touch.x) {
        return FALSE;
    }
    if (rect->top > data_ov062_021d2670->touch.y) {
        return FALSE;
    }
    if (rect->bottom < data_ov062_021d2670->touch.y) {
        return FALSE;
    }
    return TRUE;
}

// Takes a position and a size
BOOL func_ov062_02199ffc(const UtilPoint *box) {
    UtilRect rect;

    if (PAD_DetectFold()) {
        return FALSE;
    }
    rect.left = box[0].x;
    rect.top = box[0].y;
    rect.right = box[0].x + box[1].x;
    rect.bottom = box[0].y + box[1].y;
    return func_ov062_02199e64(&rect);
}

BOOL func_ov062_0219a064(UtilPoint *point) {
    if (PAD_DetectFold()) {
        return FALSE;
    }
    if (!data_ov062_021d2670->touchHeld) {
        *point = data_ov062_021d2670->lastTouch;
        return FALSE;
    }
    *point = data_ov062_021d2670->touch;
    return TRUE;
}

// Turns the screens off while the console is closed
void func_ov062_0219a0cc(void) {
    if (data_ov062_021d266c) {
        if (!PAD_DetectFold()) {
            if (PM_SetLCDPower(PM_LCD_POWER_ON)) {
                data_ov062_021d266c = FALSE;
            }
        }
    } else {
        if (PAD_DetectFold()) {
            if (PM_SetLCDPower(PM_LCD_POWER_OFF)) {
                data_ov062_021d266c = TRUE;
            }
        }
    }
}
