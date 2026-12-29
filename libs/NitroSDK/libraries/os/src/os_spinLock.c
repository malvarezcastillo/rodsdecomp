#include <nitro/os.h>
#include <nitro/mi.h>
#include <nitro/code32.h>

static void OSi_AllocateCartridgeBus(void);
static void OSi_FreeCartridgeBus(void);
static void OSi_AllocateCardBus(void);
static void OSi_FreeCardBus(void);

static s32 OSi_DoLockByWord(u16 lockID, OSLockWord * lockp, void (* ctrlFuncp)(void), BOOL disableFIQ);
static s32 OSi_DoUnlockByWord(u16 lockID, OSLockWord * lockp, void (* ctrlFuncp)(void), BOOL disableFIQ);
static s32 OSi_DoTryLockByWord(u16 lockID, OSLockWord * lockp, void (* ctrlFuncp)(void), BOOL disableFIQ);

static inline void OSi_WaitByLoop (void) {
    SVC_WaitByLoop(0x1000 / 4);
}

void OS_InitLock (void) {
    static BOOL isInitialized = FALSE;
    OSLockWord * lockp = (OSLockWord *)HW_INIT_LOCK_BUF;

    if (isInitialized) {
        return;
    }
    isInitialized = TRUE;

    lockp->lockFlag = 0;

    (void)OS_LockByWord(OS_MAINP_SYSTEM_LOCK_ID - 1, lockp, NULL);

    while (lockp->extension != 0) {
        OSi_WaitByLoop();
    }

    ((u32 *)HW_LOCK_ID_FLAG_MAIN)[0] = 0xffffffff;
    ((u32 *)HW_LOCK_ID_FLAG_MAIN)[1] = 0xffff0000;

    MI_CpuClear32((void *)HW_SHARED_LOCK_BUF, HW_CTRDG_LOCK_BUF - HW_SHARED_LOCK_BUF);

    MIi_SetCardProcessor(MI_PROCESSOR_ARM7);
    MIi_SetCartridgeProcessor(MI_PROCESSOR_ARM7);

    (void)OS_UnlockByWord(OS_MAINP_SYSTEM_LOCK_ID - 1, lockp, NULL);
    (void)OS_LockByWord(OS_MAINP_SYSTEM_LOCK_ID, lockp, NULL);
}

static s32 OSi_DoLockByWord (u16 lockID, OSLockWord * lockp, void (* ctrlFuncp)(void), BOOL disableFIQ) {
    s32 lastLockFlag;

    while ((lastLockFlag = OSi_DoTryLockByWord(lockID, lockp, ctrlFuncp, disableFIQ)) > OS_LOCK_SUCCESS) {
        OSi_WaitByLoop();
    }
    return lastLockFlag;
}

s32 OS_LockByWord (u16 lockID, OSLockWord * lockp, void (* ctrlFuncp)(void)) {
    return OSi_DoLockByWord(lockID, lockp, ctrlFuncp, FALSE);
}

static s32 OSi_DoUnlockByWord (u16 lockID, OSLockWord * lockp, void (* ctrlFuncp)(void), BOOL disableFIQ) {
    OSIntrMode lastInterrupts;

    if (lockID != lockp->ownerID) {
        return OS_UNLOCK_ERROR;
    }

    lastInterrupts = disableFIQ ? OS_DisableInterrupts_IrqAndFiq() : OS_DisableInterrupts();

    lockp->ownerID = 0;
    if (ctrlFuncp) {
        ctrlFuncp();
    }
    lockp->lockFlag = 0;

    if (disableFIQ) {
        (void)OS_RestoreInterrupts_IrqAndFiq(lastInterrupts);
    } else {
        (void)OS_RestoreInterrupts(lastInterrupts);
    }

    return OS_UNLOCK_SUCCESS;
}

s32 OS_UnlockByWord (u16 lockID, OSLockWord * lockp, void (* ctrlFuncp)(void)) {
    return OSi_DoUnlockByWord(lockID, lockp, ctrlFuncp, FALSE);
}

asm s32 OS_UnLockByWord (u16 lockID, OSLockWord * lockp, void (* ctrlFuncp)(void)) {
    ldr r3, = OS_UnlockByWord
    bx r3
}

static s32 OSi_DoTryLockByWord (u16 lockID, OSLockWord * lockp, void (* ctrlFuncp)(void), BOOL disableFIQ) {
    s32 lastLockFlag;
    OSIntrMode lastInterrupts;

    lastInterrupts = disableFIQ ? OS_DisableInterrupts_IrqAndFiq() : OS_DisableInterrupts();

    lastLockFlag = (s32)MI_SwapWord(lockID, &lockp->lockFlag);

    if (lastLockFlag == OS_LOCK_FREE) {
        if (ctrlFuncp) {
            ctrlFuncp();
        }
        lockp->ownerID = lockID;
    }

    if (disableFIQ) {
        (void)OS_RestoreInterrupts_IrqAndFiq(lastInterrupts);
    } else {
        (void)OS_RestoreInterrupts(lastInterrupts);
    }

    return lastLockFlag;
}

s32 OS_TryLockByWord (u16 lockID, OSLockWord * lockp, void (* ctrlFuncp)(void)) {
    return OSi_DoTryLockByWord(lockID, lockp, ctrlFuncp, FALSE);
}

s32 OS_LockCartridge (u16 lockID) {
    return OSi_DoLockByWord(lockID, (OSLockWord *)HW_CTRDG_LOCK_BUF, OSi_AllocateCartridgeBus, TRUE);
}

s32 OS_UnlockCartridge (u16 lockID) {
    return OSi_DoUnlockByWord(lockID, (OSLockWord *)HW_CTRDG_LOCK_BUF, OSi_FreeCartridgeBus, TRUE);
}

asm s32 OS_UnLockCartridge (u16 lockID) {
    ldr r1, = OS_UnlockCartridge
    bx r1
}

s32 OS_TryLockCartridge (u16 lockID) {
    return OSi_DoTryLockByWord(lockID, (OSLockWord *)HW_CTRDG_LOCK_BUF, OSi_AllocateCartridgeBus, TRUE);
}

static void OSi_AllocateCartridgeBus (void) {
    MIi_SetCartridgeProcessor(MI_PROCESSOR_ARM9);
}

static void OSi_FreeCartridgeBus (void) {
    MIi_SetCartridgeProcessor(MI_PROCESSOR_ARM7);
}

s32 OS_LockCard (u16 lockID) {
    return OS_LockByWord(lockID, (OSLockWord *)HW_CARD_LOCK_BUF, OSi_AllocateCardBus);
}

s32 OS_UnlockCard (u16 lockID) {
    return OS_UnlockByWord(lockID, (OSLockWord *)HW_CARD_LOCK_BUF, OSi_FreeCardBus);
}

asm s32 OS_UnLockCard (u16 lockID) {
    ldr r1, = OS_UnlockCard
    bx r1
}

s32 OS_TryLockCard (u16 lockID) {
    return OS_TryLockByWord(lockID, (OSLockWord *)HW_CARD_LOCK_BUF, OSi_AllocateCardBus);
}

static void OSi_AllocateCardBus (void) {
    MIi_SetCardProcessor(MI_PROCESSOR_ARM9);
}

static void OSi_FreeCardBus (void) {
    MIi_SetCardProcessor(MI_PROCESSOR_ARM7);
}

u16 OS_ReadOwnerOfLockWord (OSLockWord * lockp) {
    return lockp->ownerID;
}

asm s32 OS_GetLockID (void) {
    ldr r3, = HW_LOCK_ID_FLAG_MAIN
    ldr r1, [r3, #0]
    clz r2, r1
    cmp r2, #32
    bne @first
    b @not_first
 @first:
    mov r0, #OS_MAINP_LOCK_ID_START
 @not_first:
    bne @found
    add r3, r3, #4
    ldr r1, [r3, #0]
    clz r2, r1
    cmp r2, #32
    ldr r0, = OS_LOCK_ID_ERROR
    beq @error
    b @second
 @error:
    bx lr
 @second:
    mov r0, #OS_MAINP_LOCK_ID_START + 32
 @found:
    add r0, r0, r2
    mov r1, #0x80000000
    mov r1, r1, LSR r2
    ldr r2, [r3, #0]
    bic r2, r2, r1
    str r2, [r3, #0]
    bx lr
}

asm void OS_ReleaseLockID (register u16 lockID) {
    ldr r3, = HW_LOCK_ID_FLAG_MAIN
    cmp r0, #OS_MAINP_LOCK_ID_START + 32
    bpl @1
    b @2
 @1:
    add r3, r3, #4
 @2:
    bpl @3
    b @4
 @3:
    sub r0, r0, #OS_MAINP_LOCK_ID_START + 32
 @4:
    bmi @5
    b @6
 @5:
    sub r0, r0, #OS_MAINP_LOCK_ID_START
 @6:
    mov r1, #0x80000000
    mov r1, r1, LSR r0
    ldr r2, [r3, #0]
    orr r2, r2, r1
    str r2, [r3, #0]
    bx lr
}
