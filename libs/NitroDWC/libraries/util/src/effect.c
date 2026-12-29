#include <util_private.h>

#define EFFECT_PLANES                                                                                        \
    (GX_BLEND_PLANEMASK_BG0 | GX_BLEND_PLANEMASK_BG1 | GX_BLEND_PLANEMASK_BG2 | GX_BLEND_PLANEMASK_BG3 |     \
     GX_BLEND_PLANEMASK_OBJ | GX_BLEND_PLANEMASK_BD)

typedef struct EffectScreen {
    UtilTask *task;
    s16 frame;
    u16 duration;
    u8 type;
    u8 active;
} EffectScreen; // size: 0xc

typedef struct EffectWork {
    EffectScreen sub;
    EffectScreen main;
} EffectWork; // size: 0x18

static EffectWork *data_ov062_021d2660;

static void func_ov062_02198b18(UtilTask *task, void *arg);
static void func_ov062_02198c98(UtilTask *task, void *arg);

static inline EffectScreen *GetScreen(int screen) {
    if (screen == 1) {
        return &data_ov062_021d2660->sub;
    }
    return &data_ov062_021d2660->main;
}

void func_ov062_021989c0(void) {
    data_ov062_021d2660 = func_ov062_02199914(sizeof(EffectWork), 4);
    G2_SetBlendBrightness(EFFECT_PLANES, 16);
    G2S_SetBlendBrightness(EFFECT_PLANES, 16);
}

void func_ov062_02198a08(void) {
    func_ov062_02199938(&data_ov062_021d2660);
}

u8 func_ov062_02198a1c(int screen) {
    return GetScreen(screen)->active;
}

// Fades a screen: from black, to black, from white or to white
BOOL func_ov062_02198a40(int type, int screen, int planes, int duration) {
    s8 values[4] = {-16, 0, 16, 0};
    EffectScreen *effect = GetScreen(screen);

    if (effect->active) {
        return FALSE;
    }
    if (screen == 1) {
        G2S_SetBlendBrightness(planes, values[type]);
    } else {
        G2_SetBlendBrightness(planes, values[type]);
    }
    effect->task = func_ov062_0219abe0(1, func_ov062_02198b18, effect, UTIL_TASK_PRIORITY_VRAM);
    effect->frame = 0;
    effect->type = type;
    effect->duration = duration;
    effect->active = TRUE;
    return TRUE;
}

static void func_ov062_02198b18(UtilTask *task, void *arg) {
    EffectScreen *effect = arg;
    // 0x01: value goes from 16 to 0, 0x10: value is negative
    u8 flags[4] = {0x11, 0x10, 0x01, 0x00};
    s8 values[4] = {0, -16, 0, 16};
    int value;

    effect->frame++;
    value = FX_DivS32(effect->frame * 16, effect->duration);
    if (flags[effect->type] & 0x01) {
        value = 16 - value;
    }
    if (flags[effect->type] & 0x10) {
        value = -value;
    }
    if (effect == &data_ov062_021d2660->sub) {
        G2S_ChangeBlendBrightness(value);
    } else {
        G2_ChangeBlendBrightness(value);
    }
    if (effect->frame < effect->duration) {
        return;
    }
    if (effect == &data_ov062_021d2660->sub) {
        G2S_ChangeBlendBrightness(values[effect->type]);
    } else {
        G2_ChangeBlendBrightness(values[effect->type]);
    }
    effect->active = FALSE;
    func_ov062_0219ac88(1, task);
}

// Marks the lower screen as active for some frames
BOOL func_ov062_02198c40(int duration) {
    EffectScreen *effect = GetScreen(1);

    if (effect->active) {
        return FALSE;
    }
    effect->task = func_ov062_0219abe0(1, func_ov062_02198c98, effect, UTIL_TASK_PRIORITY_VRAM);
    effect->frame = 0;
    effect->duration = duration;
    effect->active = TRUE;
    return TRUE;
}

static void func_ov062_02198c98(UtilTask *task, void *arg) {
    EffectScreen *effect = arg;

    effect->frame++;
    if (effect->frame < effect->duration) {
        return;
    }
    effect->active = FALSE;
    func_ov062_0219ac88(1, task);
}
