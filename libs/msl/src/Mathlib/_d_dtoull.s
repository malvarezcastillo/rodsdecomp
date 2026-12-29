// double to unsigned long long

    .include "function.inc"

    .text

    arm_func _ll_ufrom_d
    arm_func _d_dtoull
    tst r1, #-0x80000000
    bne .L3
    ldr r2, .L5
    subs r2, r2, r1, lsr #20
    blt .L4
    cmp r2, #0x40
    bge .L2
    mov ip, r1, lsl #0xb
    orr ip, ip, #0x80000000
    orr ip, ip, r0, lsr #21
    cmp r2, #0x20
    ble .L1
    sub r2, r2, #0x20
    mov r1, #0
    mov r0, ip, lsr r2
    bx lr
.L1:
    mov r3, r0, lsl #0xb
    mov r1, ip, lsr r2
    mov r0, r3, lsr r2
    rsb r2, r2, #0x20
    orr r0, r0, ip, lsl r2
    bx lr
.L2:
    mov r1, #0
    mov r0, #0
    bx lr
.L3:
    cmn r1, #0x100000
    cmpeq r0, #0
    bhi .L4
    mov r1, #0
    mov r0, #0
    bx lr
.L4:
    mvn r1, #0
    mvn r0, #0
    bx lr
.L5:
    .word 0x0000043E
