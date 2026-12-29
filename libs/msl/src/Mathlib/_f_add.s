// float + float. Operands with different signs are subtracted in _f_sub.s.

    .include "function.inc"

    .extern __fsub_start

    .text

    arm_func _fadd
    arm_func _f_add
    eors r2, r0, r1
    eormi r1, r1, #0x80000000
    bmi __fsub_start

    arm_func __fadd_start
    subs ip, r0, r1
    sublo r0, r0, ip
    addlo r1, r1, ip
    mov r2, #-0x80000000
    mov r3, r0, lsr #0x17
    orr r0, r2, r0, lsl #8
    ands ip, r3, #0xff
    cmpne ip, #0xff
    beq .L4
    mov ip, r1, lsr #0x17
    orr r1, r2, r1, lsl #8
    ands r2, ip, #0xff
    beq .L5
.L1:
    subs ip, r3, ip
    beq .L2
    rsb r2, ip, #0x20
    movs r2, r1, lsl r2
    mov r1, r1, lsr ip
    orrne r1, r1, #1
.L2:
    adds r0, r0, r1
    blo .L3
    and r1, r0, #1
    orr r0, r1, r0, rrx
    add r3, r3, #1
    and r2, r3, #0xff
    cmp r2, #0xff
    beq .L13
.L3:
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
.L4:
    cmp r3, #0x100
    movge r2, #-0x80000000
    movlt r2, #0
    ands r3, r3, #0xff
    beq .L7
    movs r0, r0, lsl #1
    bne .L16
    mov ip, r1, lsr #0x17
    mov r1, r1, lsl #9
    ands ip, ip, #0xff
    beq .L15
    cmp ip, #0xff
    blt .L15
    cmp r1, #0
    beq .L15
    b .L16
.L5:
    cmp r3, #0x100
    movge r2, #-0x80000000
    movlt r2, #0
    and r3, r3, #0xff
    ands ip, ip, #0xff
    beq .L9
.L6:
    movs r1, r1, lsl #1
    bne .L16
    b .L15
.L7:
    movs r0, r0, lsl #1
    beq .L8
    mov r3, #1
    mov r0, r0, lsr #1
    mov ip, r1, lsr #0x17
    mov r1, r1, lsl #8
    ands ip, ip, #0xff
    beq .L9
    cmp ip, #0xff
    beq .L6
    orr r1, r1, #0x80000000
    orr r3, r3, r2, lsr #23
    orr ip, ip, r2, lsr #23
    b .L1
.L8:
    mov r3, r1, lsr #0x17
    mov r0, r1, lsl #9
    ands r3, r3, #0xff
    beq .L11
    cmp r3, #0xff
    blt .L11
    cmp r0, #0
    beq .L15
    b .L14
.L9:
    movs r1, r1, lsl #1
    beq .L12
    mov r1, r1, lsr #1
    mov ip, #1
    orr r3, r3, r2, lsr #23
    orr ip, ip, r2, lsr #23
    cmp r0, #0
    bmi .L1
    adds r0, r0, r1
    blo .L10
    and r1, r0, #1
    orr r0, r1, r0, rrx
    add ip, ip, #1
.L10:
    cmp r0, #0
    subge ip, ip, #1
    ands r1, r0, #0xff
    add r0, r0, r0
    mov r0, r0, lsr #9
    orr r0, r0, ip, lsl #23
    bxeq lr
    tst r1, #0x80
    bxeq lr
    ands r1, r1, #0x7f
    andeqs r1, r0, #1
    addne r0, r0, #1
    bx lr
.L11:
    mov r0, r1
    bx lr
.L12:
    cmp r0, #0
    subges r3, r3, #1
    add r0, r0, r0
    orr r0, r2, r0, lsr #9
    orr r0, r0, r3, lsl #23
    bx lr
.L13:
    cmp r3, #0x100
    movge r2, #-0x80000000
    movlt r2, #0
    mov r0, #-0x1000000
    orr r0, r2, r0, lsr #1
    bx lr
.L14:
    mvn r0, #0x80000000
    bx lr
.L15:
    mov r0, #-0x1000000
    orr r0, r2, r0, lsr #1
    bx lr
.L16:
    mvn r0, #0x80000000
    bx lr
    mvn r0, #0x80000000
    bx lr
