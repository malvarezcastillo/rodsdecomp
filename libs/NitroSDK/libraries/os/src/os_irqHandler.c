#include <nitro/os.h>
#include <nitro/code32.h>

#include <nitro/dtcm_begin.h>
OSThreadQueue OSi_IrqThreadQueue = { NULL, NULL };
#include <nitro/dtcm_end.h>

#include <nitro/itcm_begin.h>

asm void OS_IrqHandler (void) {
    stmfd sp!, {lr}
    mov r12, #HW_REG_BASE
    add r12, r12, #REG_IE_OFFSET
    ldr r1, [r12, #REG_IME_OFFSET - REG_IE_OFFSET]
    cmp r1, #0
    beq @return1
    b @enabled
 @return1:
    ldmfd sp!, {pc}
 @enabled:
    ldmia r12, {r1 - r2}
    ands r1, r1, r2
    beq @return2
    b @requested
 @return2:
    ldmfd sp!, {pc}
 @requested:
    mov r3, #0x80000000
 @1:
    clz r0, r1
    bics r1, r1, r3, LSR r0
    bne @1
    mov r1, r3, LSR r0
    str r1, [r12, #REG_IF_OFFSET - REG_IE_OFFSET]
    rsbs r0, r0, #31
    ldr r1, = OS_IRQTable
    ldr r0, [r1, r0, LSL #2]
    ldr lr, = OS_IrqHandler_ThreadSwitch
    bx r0
}

asm void OS_IrqHandler_ThreadSwitch (void) {
    ldr r12, = OSi_IrqThreadQueue
    mov r3, #0
    ldr r12, [r12, #OSThreadQueue.head]
    mov r2, #OS_THREAD_STATE_READY
    cmp r12, #0
    beq @thread_switch
 @wakeup:
    str r2, [r12, #OSThread.state]
    str r3, [r12, #OSThread.queue]
    str r3, [r12, #OSThread.link.prev]
    ldr r0, [r12, #OSThread.link.next]
    str r3, [r12, #OSThread.link.next]
    mov r12, r0
    cmp r12, #0
    bne @wakeup
    ldr r12, = OSi_IrqThreadQueue
    str r3, [r12, #OSThreadQueue.head]
    str r3, [r12, #OSThreadQueue.tail]
    ldr r12, = OSi_ThreadInfo
    mov r1, #1
    strh r1, [r12, #OSThreadInfo.isNeedRescheduling]

 @thread_switch:
    ldr r12, = OSi_ThreadInfo
    ldrh r1, [r12, #OSThreadInfo.isNeedRescheduling]
    cmp r1, #0
    beq @return
    b @reschedule
 @return:
    ldr pc, [sp], #4
 @reschedule:
    mov r1, #0
    strh r1, [r12, #OSThreadInfo.isNeedRescheduling]
    mov r3, #HW_PSR_IRQ_MODE | HW_PSR_FIQ_DISABLE | HW_PSR_IRQ_DISABLE
    msr cpsr_c, r3
    add r2, r12, #OSThreadInfo.list
    ldr r1, [r2]
 @next:
    cmp r1, #0
    bne @load_state
    b @skip_state
 @load_state:
    ldrh r0, [r1, #OSThread.state]
 @skip_state:
    bne @check_state
    b @skip_check
 @check_state:
    cmp r0, #OS_THREAD_STATE_READY
 @skip_check:
    bne @load_next
    b @skip_next
 @load_next:
    ldr r1, [r1, #OSThread.next]
 @skip_next:
    bne @next
    cmp r1, #0
    bne @selected
 @no_switch:
    mov r3, #HW_PSR_IRQ_MODE | HW_PSR_IRQ_DISABLE
    msr cpsr_c, r3
    ldr pc, [sp], #4
 @selected:
    ldr r0, [r12, #OSThreadInfo.current]
    cmp r1, r0
    beq @no_switch
    ldr r3, [r12, #OSThreadInfo.switchCallback]
    cmp r3, #0
    beq @no_callback
    stmfd sp!, {r0, r1, r12}
    mov lr, pc
    bx r3
    ldmfd sp!, {r0, r1, r12}
 @no_callback:
    str r1, [r12, #OSThreadInfo.current]
    mrs r2, SPSR
    str r2, [r0, #OS_CONTEXT_CPSR]!
    stmfd sp!, {r0, r1}
    add r0, r0, #OS_THREAD_OFFSET_CONTEXT
    add r0, r0, #OS_CONTEXT_CP_CONTEXT
    ldr r1, = CP_SaveContext
    blx r1
    ldmfd sp!, {r0, r1}
    ldmib sp!, {r2, r3}
    stmib r0!, {r2, r3}
    ldmib sp!, {r2, r3, r12, lr}
    stmib r0!, {r2 - r14}^
    stmib r0!, {lr}
    mov r3, #HW_PSR_SVC_MODE | HW_PSR_FIQ_DISABLE | HW_PSR_IRQ_DISABLE
    msr cpsr_c, r3
    stmib r0!, {sp}
    stmfd sp!, {r1}
    add r0, r1, #OS_THREAD_OFFSET_CONTEXT
    add r0, r0, #OS_CONTEXT_CP_CONTEXT
    ldr r1, = CPi_RestoreContext
    blx r1
    ldmfd sp!, {r1}
    ldr sp, [r1, #OS_CONTEXT_SP_SVC]
    mov r3, #HW_PSR_IRQ_MODE | HW_PSR_FIQ_DISABLE | HW_PSR_IRQ_DISABLE
    msr cpsr_c, r3
    ldr r2, [r1, #OS_CONTEXT_CPSR]!
    msr SPSR_fc, r2
    ldr lr, [r1, #OS_CONTEXT_PC_PLUS4]
    ldmib r1, {r0 - r14}^
    nop
    stmda sp!, {r0 - r3, r12, lr}
    ldmfd sp!, {pc}
}

#include <nitro/itcm_end.h>

void OS_WaitIrq (BOOL clear, OSIrqMask irqFlags) {
    OSIntrMode enabled = OS_DisableInterrupts();

    if (clear) {
        OS_ClearIrqCheckFlag(irqFlags);
    }
    (void)OS_RestoreInterrupts(enabled);

    while (!(OS_GetIrqCheckFlag() & irqFlags)) {
        OS_SleepThread(&OSi_IrqThreadQueue);
    }
}

void OS_WaitAnyIrq (void) {
    OS_SleepThread(&OSi_IrqThreadQueue);
}
