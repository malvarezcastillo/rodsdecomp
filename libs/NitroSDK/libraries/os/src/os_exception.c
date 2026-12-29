#include <nitro/os.h>
#include <nitro/code32.h>

#define HW_EXCP_VECTOR_BUF_FOR_DEBUGGER HW_EXCP_VECTOR_MAIN

typedef struct {
    OSContext context;
    u32 cp15;
    u32 spsr;
    u32 exinfo;
    u32 debug[4];
} OSiExContext;

static OSiExContext OSi_ExContext;
static OSExceptionHandler OSi_UserExceptionHandler;
static void * OSi_UserExceptionHandlerArg;
static u32 data_020c9e74[8]; // Nothing left in the game uses this
static void * OSi_DebuggerHandler = NULL;

static void OSi_ExceptionHandler(void);
static void OSi_GetAndDisplayContext(void);
static void OSi_SetExContext(void);
static void OSi_DisplayExContext(void);

void OS_InitException (void) {
    if (HW_MAIN_MEM + 0x600000 <= *(u32 *)HW_EXCP_VECTOR_BUF_FOR_DEBUGGER
        && *(u32 *)HW_EXCP_VECTOR_BUF_FOR_DEBUGGER < HW_MAIN_MEM_EX_END) {
        OSi_DebuggerHandler = *(void **)HW_EXCP_VECTOR_BUF_FOR_DEBUGGER;
    } else {
        OSi_DebuggerHandler = NULL;
    }

    if (!OSi_DebuggerHandler) {
        *(u32 *)HW_EXCP_VECTOR_BUF_FOR_DEBUGGER = (u32)OSi_ExceptionHandler;
        *(u32 *)HW_EXCP_VECTOR_BUF = (u32)OSi_ExceptionHandler;
    }

    OSi_UserExceptionHandler = NULL;
}

static asm void OSi_ExceptionHandler (void) {
    ldr r12, = OSi_DebuggerHandler
    ldr r12, [r12]
    cmp r12, #0
    bne @set_lr
    b @skip_lr
 @set_lr:
    mov lr, pc
 @skip_lr:
    bne @call_debugger
    b @no_debugger
 @call_debugger:
    bx r12
 @no_debugger:
    ldr r12, = HW_ITCM_END
    stmfd r12!, {r0 - r3, sp, lr}
    and r0, sp, #1
    mov sp, r12
    mrs r1, CPSR
    and r1, r1, #HW_PSR_CPU_MODE_MASK
    teq r1, #HW_PSR_ABORT_MODE
    bne @not_abort
    bl OSi_GetAndDisplayContext
    b @displayed
 @not_abort:
    teq r1, #HW_PSR_UNDEF_MODE
    bne @displayed
    bl OSi_GetAndDisplayContext
 @displayed:
    ldr r12, = OSi_DebuggerHandler
    ldr r12, [r12]
    cmp r12, #0
 @1:
    beq @1
 @2:
    nop
    b @2
    ldmfd sp!, {r0 - r3, r12, lr}
    mov sp, r12
    bx lr
}

static asm void OSi_GetAndDisplayContext (void) {
    stmfd sp!, {r0, lr}
    bl OSi_SetExContext
    bl OSi_DisplayExContext
    ldmfd sp!, {r0, lr}
    bx lr
}

static asm void OSi_SetExContext (void) {
    ldr r1, = OSi_ExContext
    mrs r2, CPSR
    str r2, [r1, #OSiExContext.debug[1]]
    str r0, [r1, #OSiExContext.exinfo]
    ldr r0, [r12, #0]
    str r0, [r1, #OSiExContext.context.r[0]]
    ldr r0, [r12, #4]
    str r0, [r1, #OSiExContext.context.r[1]]
    ldr r0, [r12, #8]
    str r0, [r1, #OSiExContext.context.r[2]]
    ldr r0, [r12, #12]
    str r0, [r1, #OSiExContext.context.r[3]]
    ldr r2, [r12, #16]
    bic r2, r2, #1
    add r0, r1, #OSiExContext.context.r[4]
    stmia r0, {r4 - r11}
    str r12, [r1, #OSiExContext.debug[0]]
    ldr r0, [r2, #0]
    str r0, [r1, #OSiExContext.cp15]
    ldr r3, [r2, #4]
    str r3, [r1, #OSiExContext.context.cpsr]
    ldr r0, [r2, #8]
    str r0, [r1, #OSiExContext.context.r[12]]
    ldr r0, [r2, #12]
    str r0, [r1, #OSiExContext.context.pc_plus4]
    mrs r0, CPSR
    orr r3, r3, #HW_PSR_IRQ_DISABLE
    bic r3, r3, #HW_PSR_THUMB_STATE
    msr cpsr_fsxc, r3
    str sp, [r1, #OSiExContext.context.sp]
    str lr, [r1, #OSiExContext.context.lr]
    mrs r2, SPSR
    str r2, [r1, #OSiExContext.debug[3]]
    msr cpsr_fsxc, r0
    bx lr
}

static void OSi_DisplayExContext (void) {
    if (OSi_UserExceptionHandler) {
        asm {
            mrs r2, CPSR
            mov r0, sp
            ldr r1, = HW_PSR_SYS_MODE | HW_PSR_IRQ_DISABLE
            msr cpsr_fsxc, r1
            mov r1, sp
            mov sp, r0
            stmfd sp!, {r1, r2}
            bl OS_EnableProtectionUnit
            ldr r0, = OSi_ExContext
            ldr r1, = OSi_UserExceptionHandlerArg
            ldr r1, [r1]
            ldr r12, = OSi_UserExceptionHandler
            ldr r12, [r12]
            ldr lr, = @return
            bx r12
         @return:
            bl OS_DisableProtectionUnit
            ldmfd sp!, {r1, r2}
            mov sp, r1
            msr cpsr_fsxc, r2
        }
    }
}

// Fake match: makes the compiler keep the unused variable. The linker drops this function.
u32 * KeepUnusedExceptionData(void);
u32 * KeepUnusedExceptionData (void) {
    return data_020c9e74;
}
