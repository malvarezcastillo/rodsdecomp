// Division and remainder of 64-bit integers

    .include "function.inc"

    .extern _s32_div_f
    .extern _u32_div_not_0_f

    .text

    arm_func _ll_mod
    stmfd sp!, {r4, r5, r6, r7, fp, ip, lr}
    mov r4, r1
    orr r4, r4, #1
    b .L1

    arm_func _ll_sdiv
    stmfd sp!, {r4, r5, r6, r7, fp, ip, lr}
    eor r4, r1, r3
    mov r4, r4, asr #1
    mov r4, r4, lsl #1
.L1:
    orrs r5, r3, r2
    bne .L2
    ldmia sp!, {r4, r5, r6, r7, fp, ip, lr}
    bx lr
.L2:
    mov r5, r0, lsr #0x1f
    add r5, r5, r1
    mov r6, r2, lsr #0x1f
    add r6, r6, r3
    orrs r6, r5, r6
    bne .L3
    mov r1, r2
    bl _s32_div_f
    ands r4, r4, #1
    movne r0, r1
    mov r1, r0, asr #0x1f
    ldmia sp!, {r4, r5, r6, r7, fp, ip, lr}
    bx lr
.L3:
    cmp r1, #0
    bge .L4
    rsbs r0, r0, #0
    rsc r1, r1, #0
.L4:
    cmp r3, #0
    bge .L5
    rsbs r2, r2, #0
    rsc r3, r3, #0
.L5:
    orrs r5, r1, r0
    beq .L17
    mov r5, #0
    mov r6, #1
    cmp r3, #0
    bmi .L7
.L6:
    add r5, r5, #1
    adds r2, r2, r2
    adcs r3, r3, r3
    bpl .L6
    add r6, r6, r5
.L7:
    cmp r1, #0
    blt .L9
.L8:
    cmp r6, #1
    beq .L9
    sub r6, r6, #1
    adds r0, r0, r0
    adcs r1, r1, r1
    bpl .L8
.L9:
    mov r7, #0
    mov ip, #0
    mov fp, #0
    b .L11
.L10:
    orr ip, ip, #1
    subs r6, r6, #1
    beq .L14
    adds r0, r0, r0
    adcs r1, r1, r1
    adcs r7, r7, r7
.L11:
    subs r0, r0, r2
    sbcs r1, r1, r3
    sbcs r7, r7, #0
    adds ip, ip, ip
    adc fp, fp, fp
    cmp r7, #0
    bge .L10
.L12:
    subs r6, r6, #1
    beq .L13
    adds r0, r0, r0
    adcs r1, r1, r1
    adc r7, r7, r7
    adds r0, r0, r2
    adcs r1, r1, r3
    adc r7, r7, #0
    adds ip, ip, ip
    adc fp, fp, fp
    cmp r7, #0
    bge .L10
    b .L12
.L13:
    adds r0, r0, r2
    adc r1, r1, r3
.L14:
    ands r7, r4, #1
    moveq r0, ip
    moveq r1, fp
    beq .L15
    subs r7, r5, #0x20
    movge r0, r1, lsr r7
    bge .L18
    rsb r7, r5, #0x20
    mov r0, r0, lsr r5
    orr r0, r0, r1, lsl r7
    mov r1, r1, lsr r5
    b .L15
    mov r0, r1, lsr r7
    mov r1, #0
.L15:
    cmp r4, #0
    blt .L16
    ldmia sp!, {r4, r5, r6, r7, fp, ip, lr}
    bx lr
.L16:
    rsbs r0, r0, #0
    rsc r1, r1, #0
    ldmia sp!, {r4, r5, r6, r7, fp, ip, lr}
    bx lr
.L17:
    mov r0, #0
.L18:
    mov r1, #0
    cmp r4, #0
    blt .L16
    ldmia sp!, {r4, r5, r6, r7, fp, ip, lr}
    bx lr
    .size _ll_mod, . - _ll_mod

    arm_func _ll_udiv
    arm_func _ull_div
    stmfd sp!, {r4, r5, r6, r7, fp, ip, lr}
    mov r4, #0
    b .L19

    arm_func _ull_mod
    stmfd sp!, {r4, r5, r6, r7, fp, ip, lr}
    mov r4, #1
.L19:
    orrs r5, r3, r2
    bne .L20
    ldmia sp!, {r4, r5, r6, r7, fp, ip, lr}
    bx lr
.L20:
    orrs r5, r1, r3
    bne .L5
    mov r1, r2
    bl _u32_div_not_0_f
    cmp r4, #0
    movne r0, r1
    mov r1, #0
    ldmia sp!, {r4, r5, r6, r7, fp, ip, lr}
    bx lr
