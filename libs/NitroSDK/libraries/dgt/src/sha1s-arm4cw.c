#include <nitro/types.h>
#include <nitro/dgt/dgt.h>
#include <nitro/code32.h>

// DGTi_hash2_arm4_small loads these with fixed offsets from the program counter. ARM9_LD_FLAGS in tools/configure.py
// prevents the linker from dropping them.
asm void Hash2Constants (void) {
    dcd 0x00ff00ff
    dcd 0x5a827999
    dcd 0x6ed9eba1
    dcd 0x8f1bbcdc
    dcd 0xca62c1d6
}

asm void DGTi_hash2_arm4_small (register DGTHash2Context * context, register const void * input, register int length) {
#define a r3
#define b r9
#define c r10
#define d r11
#define e r12
#define w r6
#define mask r7
#define k r8
    stmfd sp !, {r4 - r12, lr}
    ldmia context, {a, b, c, d, e}
    sub sp, sp, #0x84
    str r2, [sp, #0x80]
 @block:
    ldr k, [pc, #-0x28] // 0x5a827999
    ldr mask, [pc, #-0x30] // 0x00ff00ff
    mov w, sp
    mov r5, #0
 @round1:
    ldr r4, [input], #4
    add r2, k, e
    add r2, r2, a, ROR #27
    and lr, r4, mask
    and r4, mask, r4, ROR #24
    orr r4, r4, lr, ROR #8
    str r4, [w, #0x40]
    str r4, [w], #4
    add r2, r2, r4
    eor r4, c, d
    and r4, r4, b
    eor r4, r4, d
    add r2, r2, r4
    mov b, b, ROR #2
    mov e, d
    mov d, c
    mov c, b
    mov b, a
    mov a, r2
    add r5, r5, #4
    cmp r5, #0x40
    blt @round1
    mov r7, #0
    mov w, sp
 @round1_rest:
    ldr r2, [w]
    ldr r5, [w, #8]
    ldr r4, [w, #0x20]
    ldr lr, [w, #0x34]
    eor r2, r2, r5
    eor r4, r4, lr
    eor r2, r2, r4
    mov r2, r2, ROR #0x1f
    str r2, [w, #0x40]
    str r2, [w], #4
    add r2, r2, e
    add r2, r2, k
    add r2, r2, a, ROR #27
    eor r4, c, d
    and r4, r4, b
    eor r4, r4, d
    add r2, r2, r4
    mov b, b, ROR #2
    mov e, d
    mov d, c
    mov c, b
    mov b, a
    mov a, r2
    add r7, r7, #4
    cmp r7, #0x10
    blt @round1_rest
    ldr k, [pc, #-0xfc] // 0x6ed9eba1
    mov r7, #0
 @round2:
    ldr r2, [w]
    ldr r4, [w, #8]
    ldr lr, [w, #0x20]
    ldr r5, [w, #0x34]
    eor r2, r2, r4
    eor lr, lr, r5
    eor r2, r2, lr
    mov r2, r2, ROR #0x1f
    str r2, [w, #0x40]
    str r2, [w], #4
    add r2, r2, e
    add r2, r2, k
    add r2, r2, a, ROR #27
    eor lr, b, c
    eor lr, lr, d
    add r2, r2, lr
    mov b, b, ROR #2
    mov e, d
    mov d, c
    mov c, b
    mov b, a
    mov a, r2
    add r7, r7, #1
    cmp r7, #0xc
    moveq w, sp
    cmp r7, #0x14
    blt @round2
    ldr k, [pc, #-0x16c] // 0x8f1bbcdc
    mov r7, #0
 @round3:
    ldr r2, [w]
    ldr lr, [w, #8]
    ldr r5, [w, #0x20]
    ldr r4, [w, #0x34]
    eor r2, r2, lr
    eor r5, r5, r4
    eor r2, r2, r5
    mov r2, r2, ROR #0x1f
    str r2, [w, #0x40]
    str r2, [w], #4
    add r2, r2, e
    add r2, r2, k
    add r2, r2, a, ROR #27
    orr r5, b, c
    and r5, r5, d
    and r4, b, c
    orr r5, r5, r4
    add r2, r2, r5
    mov b, b, ROR #2
    mov e, d
    mov d, c
    mov c, b
    mov b, a
    mov a, r2
    add r7, r7, #1
    cmp r7, #8
    moveq w, sp
    cmp r7, #0x14
    blt @round3
    ldr k, [pc, #-0x1e4] // 0xca62c1d6
    mov r7, #0
 @round4:
    ldr r2, [w]
    ldr r5, [w, #8]
    ldr r4, [w, #0x20]
    ldr lr, [w, #0x34]
    eor r2, r2, r5
    eor r4, r4, lr
    eor r2, r2, r4
    mov r2, r2, ROR #0x1f
    str r2, [w, #0x40]
    str r2, [w], #4
    add r2, r2, e
    add r2, r2, k
    add r2, r2, a, ROR #27
    eor r4, b, c
    eor r4, r4, d
    add r2, r2, r4
    mov b, b, ROR #2
    mov e, d
    mov d, c
    mov c, b
    mov b, a
    mov a, r2
    add r7, r7, #1
    cmp r7, #4
    moveq w, sp
    cmp r7, #0x14
    blt @round4
    ldmia context, {r2, r4, r6, r7, lr}
    add a, a, r2
    add b, b, r4
    add c, c, r6
    add d, d, r7
    add e, e, lr
    stmia context, {a, b, c, d, e}
    ldr lr, [sp, #0x80]
    subs lr, lr, #0x40
    str lr, [sp, #0x80]
    bgt @block
    add sp, sp, #0x84
    ldmia sp !, {r4 - r12, pc}
}
