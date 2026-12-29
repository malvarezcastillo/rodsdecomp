#include <util_private.h>

static OSIrqMask sInterruptOldMask;
static OSIrqFunction sInterruptOldVBlank;

static void UtilInterrupt_VBlank(void);

void UtilInterrupt_Init(void) {
    sInterruptOldMask = OS_GetIrqMask();
    OS_SetIrqMask(OS_IE_FIFO_RECV | OS_IE_TIMER1 | OS_IE_TIMER0);
    OS_EnableIrqMask(OS_IE_V_BLANK);
    sInterruptOldVBlank = OS_GetIrqFunction(OS_IE_V_BLANK);
    OS_SetIrqFunction(OS_IE_V_BLANK, UtilInterrupt_VBlank);
    OS_ResetRequestIrqMask(OS_IE_V_BLANK);
    OS_EnableIrq();
    OS_EnableInterrupts();
}

void UtilInterrupt_Destroy(void) {
    OS_DisableIrq();
    OS_SetIrqMask(sInterruptOldMask);
    OS_SetIrqFunction(OS_IE_V_BLANK, sInterruptOldVBlank);
}

static void UtilInterrupt_VBlank(void) {
    UtilTask_RunList(1);
    OS_SetIrqCheckFlag(OS_IE_V_BLANK);
}
