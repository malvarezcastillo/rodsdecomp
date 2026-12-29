#include <nitro/os.h>
#include <nitro/code32.h>

#define OSi_TICK_TIMERCONTROL (REG_OS_TM0CNT_H_E_MASK | REG_OS_TM0CNT_H_I_MASK | OS_TIMER_PRESCALER_64)

void OSi_SetTimerReserved(int timerNum);

static u16 OSi_UseTick = FALSE;
vu64 OSi_TickCounter;
BOOL OSi_NeedResetTimer = FALSE;

static void OSi_CountUpTick(void);

void OS_InitTick (void) {
    if (OSi_UseTick) {
        return;
    }
    OSi_UseTick = TRUE;
    OSi_SetTimerReserved(OS_TIMER_0);
    OSi_TickCounter = 0;
    reg_OS_TM0CNT_H = 0;
    reg_OS_TM0CNT_L = 0;
    reg_OS_TM0CNT_H = OSi_TICK_TIMERCONTROL;
    OS_SetIrqFunction(OS_IE_TIMER0, OSi_CountUpTick);
    (void)OS_EnableIrqMask(OS_IE_TIMER0);
    OSi_NeedResetTimer = FALSE;
}

BOOL OS_IsTickAvailable (void) {
    return OSi_UseTick;
}

static void OSi_CountUpTick (void) {
    OSi_TickCounter++;

    if (OSi_NeedResetTimer) {
        OS_SetTimerControl(OS_TIMER_0, 0);
        OS_SetTimerCount(OS_TIMER_0, 0);
        OS_SetTimerControl(OS_TIMER_0, OSi_TICK_TIMERCONTROL);

        OSi_NeedResetTimer = FALSE;
    }

    OSi_EnterTimerCallback(OS_TIMER_0, (void (*)(void *))OSi_CountUpTick, 0);
}

OSTick OS_GetTick (void) {
    OSIntrMode prev = OS_DisableInterrupts();
    vu16 countL = *(REGType16 *)((u32)&reg_OS_TM0CNT_L + OS_TIMER_0 * 4);
    vu64 countH = OSi_TickCounter & 0xffffffffffffULL;

    if (reg_OS_IF & OS_IE_TIMER0 && !(countL & 0x8000)) {
        countH++;
    }

    (void)OS_RestoreInterrupts(prev);

    return (countH << 16) | countL;
}

u16 OS_GetTickLo (void) {
    return reg_OS_TM0CNT_L;
}
