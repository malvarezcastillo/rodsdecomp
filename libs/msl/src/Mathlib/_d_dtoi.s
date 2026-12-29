// double to int

    .include "function.inc"

    .text

    arm_func _dfix
    arm_func _d_dtoi
    bic r3, r1, #0x80000000
    ldr r2, .L3
    subs r2, r2, r3, lsr #20
    ble .L2
    cmp r2, #0x20
    bge .L1
    mov r3, r1, lsl #0xb
    orr r3, r3, #0x80000000
    orr r3, r3, r0, lsr #21
    cmp r1, #0
    mov r0, r3, lsr r2
    rsbmi r0, r0, #0
    bx lr
.L1:
    mov r0, #0
    bx lr
.L2:
    mvn r0, r1, asr #31
    add r0, r0, #-0x80000000
    bx lr
.L3:
    .word 0x0000041E
