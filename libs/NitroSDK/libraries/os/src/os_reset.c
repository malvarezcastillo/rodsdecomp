#include <nitro.h>
#include <nitro/code32.h>
#include "include/linker.h"

#define OSi_PXI_COMMAND_MASK 0x7f00
#define OSi_PXI_COMMAND_SHIFT 8
#define OSi_PXI_COMMAND_RESET 0x10

#define reg_CARD_MASTERCNT (*(vu8 *)(REG_MCCNT0_ADDR + 1))
#define reg_CARD_CMD (*(vu8 *)REG_MCCMD0_ADDR)

#define ROM_HEADER_SIZE 0x160
#define SECURE_AREA_END 0x8000
#define ROM_PAGE_SIZE 512

enum {
    CARD_MASTER_SELECT_ROM = 0x00,
    CARD_MASTER_ENABLE = 0x80,
    CARD_CMD_READ_PAGE = 0xb7,
    CARD_CTRL_CMD_MASK = 0x07000000,
    CARD_CTRL_CMD_PAGE = 0x01000000,
    CARD_CTRL_READ = 0x00000000,
    CARD_CTRL_RESET_HI = 0x20000000,
    CARD_CTRL_START = 0x80000000,
    CARD_CTRL_READY = 0x00800000
};

static u16 OSi_IsInitReset = FALSE;
vu16 OSi_IsResetOccurred = FALSE;

static void OSi_CommonCallback(PXIFifoTag tag, u32 data, BOOL err);
static void OSi_SendToPxi(u16 data);
static void OSi_DoResetSystem(void);
static void OSi_DoBoot(void);
static void OSi_CpuClear32(register u32 data, register void * destp, register u32 size);
static void OSi_ReloadRomData(void);
static void OSi_ReadCardRom32(u32 src, void * dst, s32 len);

void OS_InitReset (void) {
    if (OSi_IsInitReset) {
        return;
    }
    OSi_IsInitReset = TRUE;

    PXI_Init();
    while (!PXI_IsCallbackReady(PXI_FIFO_TAG_OS, PXI_PROC_ARM7)) {
    }

    PXI_SetFifoRecvCallback(PXI_FIFO_TAG_OS, OSi_CommonCallback);
}

static void OSi_CommonCallback (PXIFifoTag tag, u32 data, BOOL err) {
#pragma unused(tag, err)
    u16 command = (u16)((data & OSi_PXI_COMMAND_MASK) >> OSi_PXI_COMMAND_SHIFT);

    if (command == OSi_PXI_COMMAND_RESET) {
        OSi_IsResetOccurred = TRUE;
        return;
    }
    OS_Terminate();
}

static void OSi_SendToPxi (u16 data) {
    while (PXI_SendWordByFifo(PXI_FIFO_TAG_OS, (u32)data << OSi_PXI_COMMAND_SHIFT, FALSE)) {
    }
}

void OS_ResetSystem (u32 parameter) {
    if (MB_IsMultiBootChild()) {
        OS_Terminate();
    }

    CARD_LockRom((u16)OS_GetLockID());

    asm {
        ldr r0, = OS_IE_FIFO_RECV
        bl OS_SetIrqMask
        ldr r0, = ~OS_IE_FIFO_RECV
        bl OS_ResetRequestIrqMask
        ldr r0, = 0
        bl MI_StopDma
        ldr r0, = 1
        bl MI_StopDma
        ldr r0, = 2
        bl MI_StopDma
        ldr r0, = 3
        bl MI_StopDma
        ldr r1, = HW_RESET_PARAMETER_BUF
        ldr r0, = OSi_PXI_COMMAND_RESET
        str parameter, [r1]
        bl OSi_SendToPxi
        ldr r0, = SDK_AUTOLOAD_DTCM_START + 0x3f80
        ldr r1, = SDK_IRQ_STACKSIZE
        sub r0, r0, r1
        mov sp, r0
        bl OSi_DoResetSystem
    }
}

#include <nitro/itcm_begin.h>

static void OSi_DoResetSystem (void) {
    while (!OSi_IsResetOccurred) {
    }

    reg_OS_IME = OS_IME_DISABLE;
    OSi_ReloadRomData();
    OSi_DoBoot();
}

static asm void OSi_DoBoot (void) {
    mov r12, #HW_REG_BASE
    str r12, [r12, #REG_IME_OFFSET]
    ldr r1, = SDK_AUTOLOAD_DTCM_START
    add r1, r1, #0x3fc0
    add r1, r1, #HW_DTCM_SYSRV_OFS_INTR_VECTOR
    mov r0, #0
    str r0, [r1]
    ldr r1, = REG_SUBPINTF_ADDR
 @1:
    ldrh r0, [r1]
    and r0, r0, #0xf
    cmp r0, #1
    bne @1
    mov r0, #1 << 8
    strh r0, [r1]
    mov r0, #0
    ldr r3, = HW_EXCP_VECTOR_MAIN
    ldr r4, [r3]
    ldr r1, = HW_BIOS_EXCP_STACK_MAIN
    mov r2, #0x80
    bl OSi_CpuClear32
    str r4, [r3]
    ldr r1, = HW_PXI_SIGNAL_PARAM_ARM9
    mov r2, #HW_WM_RSSI_POOL - HW_PXI_SIGNAL_PARAM_ARM9
    bl OSi_CpuClear32
    ldr r1, = HW_WM_RSSI_POOL
    strh r0, [r1]
    ldr r1, = HW_COMPONENT_PARAM
    mov r2, #HW_MAIN_MEM_SYSTEM_END - HW_COMPONENT_PARAM
    bl OSi_CpuClear32
    ldr r1, = REG_SUBPINTF_ADDR
 @2:
    ldrh r0, [r1]
    and r0, r0, #0xf
    cmp r0, #1
    beq @2
    mov r0, #0
    strh r0, [r1]
    ldr r3, = HW_ROM_HEADER_BUF
    ldr r12, [r3, #0x24]
    mov lr, r12
    ldr r11, = HW_PXI_SIGNAL_PARAM_ARM9
    ldmia r11, {r0 - r10}
    mov r11, #0
    bx r12
}

static asm void OSi_CpuClear32 (register u32 data, register void * destp, register u32 size) {
    add r12, r1, r2
 @1:
    cmp r1, r12
    blt @store
    b @skip
 @store:
    stmia r1!, {r0}
 @skip:
    blt @1
    bx lr
}

static void OSi_ReloadRomData (void) {
    u32 header = (u32)HW_ROM_HEADER_BUF;
    const u32 rom_base = *(u32 *)HW_ROM_BASE_OFFSET_BUF;

    if (rom_base >= SECURE_AREA_END) {
        OSi_ReadCardRom32(rom_base, (void *)header, ROM_HEADER_SIZE);
    }

    u32 src_arm9 = *(u32 *)(header + 0x20);
    u32 dst_arm9 = *(u32 *)(header + 0x28);
    u32 len_arm9 = *(u32 *)(header + 0x2c);
    u32 src_arm7 = *(u32 *)(header + 0x30);
    u32 dst_arm7 = *(u32 *)(header + 0x38);
    u32 len_arm7 = *(u32 *)(header + 0x3c);

    OSIntrMode prevIntrMode = OS_DisableInterrupts();
    DC_StoreAll();
    DC_InvalidateAll();
    (void)OS_RestoreInterrupts(prevIntrMode);

    IC_InvalidateAll();
    DC_WaitWriteBufferEmpty();

    src_arm9 += rom_base;
    src_arm7 += rom_base;

    if (src_arm9 < SECURE_AREA_END) {
        u32 diff = SECURE_AREA_END - src_arm9;
        src_arm9 = SECURE_AREA_END;
        dst_arm9 += diff;
        len_arm9 -= diff;
    }
    OSi_ReadCardRom32(src_arm9, (void *)dst_arm9, (s32)len_arm9);
    OSi_ReadCardRom32(src_arm7, (void *)dst_arm7, (s32)len_arm7);
}

static void OSi_ReadCardRom32 (u32 src, void * dst, s32 len) {
    vu32 * const hdr_GAME_BUF = (vu32 *)(HW_ROM_HEADER_BUF + 0x60);

    const u32 ctrl_start = (u32)((*hdr_GAME_BUF & ~CARD_CTRL_CMD_MASK)
                                 | (CARD_CTRL_CMD_PAGE | CARD_CTRL_READ | CARD_CTRL_START | CARD_CTRL_RESET_HI));

    s32 pos = -(s32)(src & (ROM_PAGE_SIZE - 1));

    while (reg_MI_MCCNT1 & CARD_CTRL_START) {
    }
    reg_CARD_MASTERCNT = (u32)(CARD_MASTER_SELECT_ROM | CARD_MASTER_ENABLE);

    for (src = (u32)(src + pos); pos < len; src += ROM_PAGE_SIZE) {
        (&reg_CARD_CMD)[0] = (u8)(CARD_CMD_READ_PAGE);
        (&reg_CARD_CMD)[1] = (u8)(src >> 24);
        (&reg_CARD_CMD)[2] = (u8)(src >> 16);
        (&reg_CARD_CMD)[3] = (u8)(src >> 8);
        (&reg_CARD_CMD)[4] = (u8)(src >> 0);
        (&reg_CARD_CMD)[5] = 0;
        (&reg_CARD_CMD)[6] = 0;
        (&reg_CARD_CMD)[7] = 0;

        reg_MI_MCCNT1 = ctrl_start;

        for (;;) {
            u32 ctrl = reg_MI_MCCNT1;

            if (ctrl & CARD_CTRL_READY) {
                const u32 data = reg_MI_MCD1;

                if (pos >= 0 && pos < len) {
                    *(u32 *)((u32)dst + pos) = data;
                }

                pos += sizeof(u32);
            }

            if (!(ctrl & CARD_CTRL_START)) {
                break;
            }
        }
    }
}

#include <nitro/itcm_end.h>
