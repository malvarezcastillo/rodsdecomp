// float - float, and with the operands reversed. Operands with different signs are added in _f_add.s.

    .include "function.inc"

    .extern __fadd_start

    .text

    arm_func _frsb
    eor r0, r0, r1
    eor r1, r0, r1
    eor r0, r0, r1

    arm_func _fsub
    arm_func _f_sub
    eors r2, r0, r1
    eormi r1, r1, #0x80000000
    bmi __fadd_start

    arm_func __fsub_start
    subs ip, r0, r1
    eorlo ip, ip, #0x80000000
    sublo r0, r0, ip
    addlo r1, r1, ip
    mov r2, #-0x80000000
    mov r3, r0, lsr #0x17
    orr r0, r2, r0, lsl #8
    ands ip, r3, #0xff
    cmpne ip, #0xff
    beq .L6
    mov ip, r1, lsr #0x17
    orr r1, r2, r1, lsl #8
    ands r2, ip, #0xff
    beq .L7
.L1:
    subs ip, r3, ip
    beq .L2
    rsb r2, ip, #0x20
    movs r2, r1, lsl r2
    mov r1, r1, lsr ip
    orrne r1, r1, #1
    subs r0, r0, r1
    bpl .L4
    ands r1, r0, #0xff
    add r0, r0, r0
    mov r0, r0, lsr #9
    orr r0, r0, r3, lsl #23
    tst r1, #0x80
    bxeq lr
    ands r1, r1, #0x7f
    andeqs r1, r0, #1
    addne r0, r0, #1
    bx lr
.L2:
    subs r0, r0, r1
    beq .L15
    mov r2, r3, lsl #0x17
    and r2, r2, #0x80000000
    bic r3, r3, #0x100
    clz ip, r0
    movs r0, r0, lsl ip
    sub r3, r3, ip
    cmp r3, #0
    bgt .L3
    rsb r3, r3, #9
    orr r0, r2, r0, lsr r3
    bx lr
.L3:
    add r0, r0, r0
    orr r0, r2, r0, lsr #9
    orr r0, r0, r3, lsl #23
    bx lr
.L4:
    mov r2, r3, lsl #0x17
    and r2, r2, #0x80000000
    bic r3, r3, #0x100
    clz ip, r0
    movs r0, r0, lsl ip
    sub r3, r3, ip
    cmp r3, #0
    bgt .L5
    rsb r3, r3, #9
    orr r0, r2, r0, lsr r3
    bx lr
.L5:
    ands r1, r0, #0xff
    add r0, r0, r0
    orr r0, r2, r0, lsr #9
    orr r0, r0, r3, lsl #23
    bxeq lr
    tst r1, #0x80
    bxeq lr
    ands r1, r1, #0x7f
    andeqs r1, r0, #1
    addne r0, r0, #1
    bx lr
.L6:
    cmp r3, #0x100
    movge r2, #-0x80000000
    movlt r2, #0
    ands r3, r3, #0xff
    beq .L9
    movs r0, r0, lsl #1
    bne .L18
    mov ip, r1, lsr #0x17
    mov r1, r1, lsl #9
    ands ip, ip, #0xff
    beq .L17
    cmp ip, #0xff
    blt .L17
    cmp r1, #0
    beq .L19
    b .L18
.L7:
    cmp ip, #0x100
    movge r2, #-0x80000000
    movlt r2, #0
    and r3, r3, #0xff
    ands ip, ip, #0xff
    beq .L12
.L8:
    eor r2, r2, #0x80000000
    movs r1, r1, lsl #1
    bne .L18
    b .L17
.L9:
    movs r0, r0, lsl #1
    beq .L10
    mov r0, r0, lsr #1
    mov r3, #1
    mov ip, r1, lsr #0x17
    mov r1, r1, lsl #8
    ands ip, ip, #0xff
    beq .L12
    cmp ip, #0xff
    beq .L8
    orr r1, r1, #0x80000000
    orr r3, r3, r2, lsr #23
    orr ip, ip, r2, lsr #23
    b .L1
.L10:
    mov r3, r1, lsr #0x17
    mov r0, r1, lsl #9
    ands r2, r3, #0xff
    beq .L11
    cmp r2, #0xff
    blt .L13
    cmp r0, #0
    bne .L16
    b .L17
.L11:
    cmp r0, #0
    beq .L15
    b .L13
.L12:
    movs r1, r1, lsl #1
    beq .L14
    mov r1, r1, lsr #1
    mov ip, #1
    orr ip, ip, r2, lsr #23
    orr r3, r3, r2, lsr #23
    b .L1
.L13:
    mov r0, r1
    bx lr
.L14:
    cmp r0, #0
    subges r3, r3, #1
    add r0, r0, r0
    orr r0, r2, r0, lsr #9
    orr r0, r0, r3, lsl #23
    bx lr
.L15:
    mov r0, #0
    bx lr
    cmp r0, #0
    subges r3, r3, #1
    add r0, r0, r0
    mov r0, r0, lsr #9
    orr r0, r0, r3, lsl #23
    bx lr
.L16:
    mvn r0, #0x80000000
    bx lr
.L17:
    mov r0, #-0x1000000
    orr r0, r2, r0, lsr #1
    bx lr
.L18:
    mvn r0, #0x80000000
    bx lr
.L19:
    mvn r0, #0x80000000
    bx lr
