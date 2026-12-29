// double to float

    .include "function.inc"

    .text

    arm_func _f_qtof
    arm_func _d2f
    arm_func _d_dtof
    and r2, r1, #0x80000000
    mov ip, r1, lsr #0x14
    bics ip, ip, #0x800
    beq .L3
    mov r3, ip, lsl #0x15
    cmn r3, #0x200000
    bhs .L1
    subs ip, ip, #0x380
    bls .L4
    cmp ip, #0xff
    bge .L6
    mov r1, r1, lsl #0xc
    orr r3, r2, r1, lsr #9
    orr r3, r3, r0, lsr #29
    movs r1, r0, lsl #3
    orr r0, r3, ip, lsl #23
    bxeq lr
    tst r1, #-0x80000000
    bxeq lr
    movs r1, r1, lsl #1
    andeqs r1, r0, #1
    addne r0, r0, #1
    bx lr
.L1:
    orrs r3, r0, r1, lsl #12
    bne .L2
    mov r0, #-0x1000000
    orr r0, r2, r0, lsr #1
    bx lr
.L2:
    mvn r0, #0x80000000
    bx lr
.L3:
    orrs r3, r0, r1, lsl #12
    bne __f_underflow

    arm_func __f_result_zero
    mov r0, r2
    bx lr
.L4:
    cmn ip, #0x17
    beq .L5
    bmi __f_underflow
    mov r1, r1, lsl #0xb
    orr r1, r1, #0x80000000
    mov r3, r1, lsr #8
    orr r3, r3, r0, lsr #29
    rsb ip, ip, #1
    movs r1, r0, lsl #3
    orr r0, r2, r3, lsr ip
    rsb ip, ip, #0x20
    mov r3, r3, lsl ip
    orrne r3, r3, #1
    movs r1, r3
    bxeq lr
    tst r1, #-0x80000000
    bxeq lr
    movs r1, r1, lsl #1
    andeqs r1, r0, #1
    addne r0, r0, #1
    bx lr
.L5:
    orr r0, r0, r1, lsl #12

    arm_func __f_very_tiny_result
    movs r1, r0
    mov r0, r2
    addne r0, r0, #1
    bx lr

    arm_func __f_underflow
    mov r0, r2
    bx lr
.L6:
    mov r0, #-0x1000000
    orr r0, r2, r0, lsr #1
    bx lr
