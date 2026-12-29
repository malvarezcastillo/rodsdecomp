#include <nitro/os.h>
#include <nitro/code32.h>
#include "include/linker.h"

extern OSThreadQueue OSi_IrqThreadQueue;

void OS_InitIrqTable (void) {
    OS_InitThreadQueue(&OSi_IrqThreadQueue);
}

void OS_SetIrqFunction (OSIrqMask intrBit, OSIrqFunction function) {
    int i;
    OSIrqCallbackInfo * info;

    for (i = 0; i < OS_IRQ_TABLE_MAX; i++) {
        if (intrBit & 1) {
            info = NULL;

            if (REG_OS_IE_D0_SHIFT <= i && i <= REG_OS_IE_D3_SHIFT) {
                info = &OSi_IrqCallbackInfo[i - REG_OS_IE_D0_SHIFT];
            } else if (REG_OS_IE_T0_SHIFT <= i && i <= REG_OS_IE_T3_SHIFT) {
                info = &OSi_IrqCallbackInfo[i - REG_OS_IE_T0_SHIFT + OSi_IRQCALLBACK_NO_TIMER0];
            } else {
                OS_IRQTable[i] = function;
            }

            if (info) {
                info->func = (void (*)(void *))function;
                info->arg = 0;
                info->enable = TRUE;
            }
        }
        intrBit >>= 1;
    }
}

OSIrqFunction OS_GetIrqFunction (OSIrqMask intrBit) {
    int i;
    OSIrqFunction * funcPtr = &OS_IRQTable[0];

    for (i = 0; i < OS_IRQ_TABLE_MAX; i++) {
        if (intrBit & 1) {
            if (REG_OS_IE_D0_SHIFT <= i && i <= REG_OS_IE_D3_SHIFT) {
                return (void (*)(void))OSi_IrqCallbackInfo[i - REG_OS_IE_D0_SHIFT].func;
            } else if (REG_OS_IE_T0_SHIFT <= i && i <= REG_OS_IE_T3_SHIFT) {
                return (void (*)(void))OSi_IrqCallbackInfo[i - REG_OS_IE_T0_SHIFT + OSi_IRQCALLBACK_NO_TIMER0].func;
            }

            return *funcPtr;
        }
        intrBit >>= 1;
        funcPtr++;
    }
    return 0;
}

void OSi_EnterDmaCallback (u32 dmaNo, void (* callback)(void *), void * arg) {
    OSIrqMask imask = (1UL << (REG_OS_IE_D0_SHIFT + dmaNo));

    OSi_IrqCallbackInfo[OSi_IRQCALLBACK_NO_DMA0 + dmaNo].func = callback;
    OSi_IrqCallbackInfo[OSi_IRQCALLBACK_NO_DMA0 + dmaNo].arg = arg;
    OSi_IrqCallbackInfo[OSi_IRQCALLBACK_NO_DMA0 + dmaNo].enable = OS_EnableIrqMask(imask) & imask;
}

void OSi_EnterTimerCallback (u32 timerNo, void (* callback)(void *), void * arg) {
    OSIrqMask imask = (1UL << (REG_OS_IE_T0_SHIFT + timerNo));

    OSi_IrqCallbackInfo[OSi_IRQCALLBACK_NO_TIMER0 + timerNo].func = callback;
    OSi_IrqCallbackInfo[OSi_IRQCALLBACK_NO_TIMER0 + timerNo].arg = arg;

    (void)OS_EnableIrqMask(imask);
    OSi_IrqCallbackInfo[OSi_IRQCALLBACK_NO_TIMER0 + timerNo].enable = TRUE;
}

OSIrqMask OS_SetIrqMask (OSIrqMask intr) {
    BOOL ime = OS_DisableIrq();
    OSIrqMask prep = reg_OS_IE;
    reg_OS_IE = intr;
    (void)OS_RestoreIrq(ime);
    return prep;
}

OSIrqMask OS_EnableIrqMask (OSIrqMask intr) {
    BOOL ime = OS_DisableIrq();
    OSIrqMask prep = reg_OS_IE;
    reg_OS_IE = prep | intr;
    (void)OS_RestoreIrq(ime);
    return prep;
}

OSIrqMask OS_DisableIrqMask (OSIrqMask intr) {
    BOOL ime = OS_DisableIrq();
    OSIrqMask prep = reg_OS_IE;
    reg_OS_IE = prep & ~intr;
    (void)OS_RestoreIrq(ime);
    return prep;
}

OSIrqMask OS_ResetRequestIrqMask (OSIrqMask intr) {
    BOOL ime = OS_DisableIrq();
    OSIrqMask prep = reg_OS_IF;
    reg_OS_IF = intr;
    (void)OS_RestoreIrq(ime);
    return prep;
}

#define OSi_IRQ_STACK_TOP (HW_DTCM_SVC_STACK - ((s32)SDK_IRQ_STACKSIZE))
#define OSi_IRQ_STACK_BOTTOM HW_DTCM_SVC_STACK

#define OSi_IRQ_STACK_CHECKNUM_BOTTOM 0xfddb597dUL
#define OSi_IRQ_STACK_CHECKNUM_TOP 0x7bf9dd5bUL

void OS_SetIrqStackChecker (void) {
    *(u32 *)(OSi_IRQ_STACK_BOTTOM - sizeof(u32)) = OSi_IRQ_STACK_CHECKNUM_BOTTOM;
    *(u32 *)(OSi_IRQ_STACK_TOP) = OSi_IRQ_STACK_CHECKNUM_TOP;
}
