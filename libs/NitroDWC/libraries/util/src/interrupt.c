#include <util_private.h>

static OSIrqMask data_ov062_021d2688;
static OSIrqFunction data_ov062_021d2684;

static void func_ov062_0219a1f8(void);

void func_ov062_0219a148(void) {
    data_ov062_021d2688 = OS_GetIrqMask();
    OS_SetIrqMask(OS_IE_FIFO_RECV | OS_IE_TIMER1 | OS_IE_TIMER0);
    OS_EnableIrqMask(OS_IE_V_BLANK);
    data_ov062_021d2684 = OS_GetIrqFunction(OS_IE_V_BLANK);
    OS_SetIrqFunction(OS_IE_V_BLANK, func_ov062_0219a1f8);
    OS_ResetRequestIrqMask(OS_IE_V_BLANK);
    OS_EnableIrq();
    OS_EnableInterrupts();
}

void func_ov062_0219a1bc(void) {
    OS_DisableIrq();
    OS_SetIrqMask(data_ov062_021d2688);
    OS_SetIrqFunction(OS_IE_V_BLANK, data_ov062_021d2684);
}

static void func_ov062_0219a1f8(void) {
    func_ov062_0219ab30(1);
    OS_SetIrqCheckFlag(OS_IE_V_BLANK);
}
