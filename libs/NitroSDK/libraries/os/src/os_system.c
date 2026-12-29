#include <nitro/os.h>
#include <nitro/code32.h>

asm OSIntrMode OS_EnableInterrupts (void) {
    mrs r0, CPSR
    bic r1, r0, #HW_PSR_IRQ_DISABLE
    msr cpsr_c, r1
    and r0, r0, #HW_PSR_IRQ_DISABLE
    bx lr
}

asm OSIntrMode OS_DisableInterrupts (void) {
    mrs r0, CPSR
    orr r1, r0, #HW_PSR_IRQ_DISABLE
    msr cpsr_c, r1
    and r0, r0, #HW_PSR_IRQ_DISABLE
    bx lr
}

asm OSIntrMode OS_RestoreInterrupts (OSIntrMode state) {
    mrs r1, CPSR
    bic r2, r1, #HW_PSR_IRQ_DISABLE
    orr r2, r2, r0
    msr cpsr_c, r2
    and r0, r1, #HW_PSR_IRQ_DISABLE
    bx lr
}

asm OSIntrMode OS_DisableInterrupts_IrqAndFiq (void) {
    mrs r0, CPSR
    orr r1, r0, #HW_PSR_IRQ_FIQ_DISABLE
    msr cpsr_c, r1
    and r0, r0, #HW_PSR_IRQ_FIQ_DISABLE
    bx lr
}

asm OSIntrMode OS_RestoreInterrupts_IrqAndFiq (OSIntrMode state) {
    mrs r1, CPSR
    bic r2, r1, #HW_PSR_IRQ_FIQ_DISABLE
    orr r2, r2, r0
    msr cpsr_c, r2
    and r0, r1, #HW_PSR_IRQ_FIQ_DISABLE
    bx lr
}

asm OSIntrMode_Irq OS_GetCpsrIrq (void) {
    mrs r0, CPSR
    and r0, r0, #HW_PSR_IRQ_DISABLE
    bx lr
}

asm OSProcMode OS_GetProcMode (void) {
    mrs r0, CPSR
    and r0, r0, #HW_PSR_CPU_MODE_MASK
    bx lr
}

asm void OS_SpinWait (u32 cycle) {
 @1:
    subs r0, r0, #4
    bcs @1
    bx lr
}

void OS_WaitVBlankIntr (void) {
    SVC_WaitByLoop(1);
    OS_WaitIrq(TRUE, OS_IE_V_BLANK);
}
