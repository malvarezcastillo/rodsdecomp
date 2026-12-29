// float to double

    .include "function.inc"

    .text

    arm_func _f2d
    arm_func _f_ftod
    and r2, r0, #0x80000000
    mov ip, r0, lsr #0x17
    mov r3, r0, lsl #9
    ands ip, ip, #0xff
    beq .L2
    cmp ip, #0xff
    beq .L4
.L1:
    add ip, ip, #0x380
    mov r0, r3, lsl #0x14
    orr r1, r2, r3, lsr #12
    orr r1, r1, ip, lsl #20
    bx lr
.L2:
    cmp r3, #0
    bne .L3
    mov r1, r2
    mov r0, #0
    bx lr
.L3:
    mov r3, r3, lsr #1
    clz ip, r3
    movs r3, r3, lsl ip
    rsb ip, ip, #1
    add r3, r3, r3
    b .L1
.L4:
    cmp r3, #0
    bhi .L5
    ldr r1, .L6
    orr r1, r1, r2
    mov r0, #0
    bx lr
.L5:
    mvn r0, #0
    bic r1, r0, #0x80000000
    bx lr
.L6:
    .word 0x7FF00000
