// int and unsigned int to double

    .include "function.inc"

    .text

    arm_func _dflt
    arm_func _d_itod
    ands r2, r0, #0x80000000
    rsbmi r0, r0, #0
    cmp r0, #0

    arm_func __d_itod_common
    mov r1, #0
    bxeq lr
    mov r3, #0x400
    add r3, r3, #0x1e
    clz ip, r0
    movs r0, r0, lsl ip
    sub r3, r3, ip
    movs r1, r0
    mov r0, r1, lsl #0x15
    add r1, r1, r1
    orr r1, r2, r1, lsr #12
    orr r1, r1, r3, lsl #20
    bx lr

    arm_func _dfltu
    arm_func _d_utod
    cmp r0, #0

    arm_func __d_utod_common
    mov r1, #0
    bxeq lr
    mov r3, #0x400
    add r3, r3, #0x1e
    bmi .L1
    clz ip, r0
    movs r0, r0, lsl ip
    sub r3, r3, ip
.L1:
    mov r1, r0
    mov r0, r1, lsl #0x15
    add r1, r1, r1
    mov r1, r1, lsr #0xc
    orr r1, r1, r3, lsl #20
    bx lr
