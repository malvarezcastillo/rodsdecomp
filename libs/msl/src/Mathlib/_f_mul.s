// float * float

    .include "function.inc"

    .text

    arm_func _fmul
    arm_func _f_mul
    eor r2, r0, r1
    and r2, r2, #0x80000000
    mov ip, #0xff
    ands r3, ip, r0, lsr #23
    mov r0, r0, lsl #8
    cmpne r3, #0xff
    beq .L2
    orr r0, r0, #0x80000000
    ands ip, ip, r1, lsr #23
    mov r1, r1, lsl #8
    cmpne ip, #0xff
    beq .L4
    orr r1, r1, #0x80000000
.L1:
    add ip, r3, ip
    umull r1, r3, r0, r1
    movs r0, r3
    addpl r0, r0, r0
    subpl ip, ip, #1
    subs ip, ip, #0x7f
    bmi .L9
    cmp ip, #0xfe
    bge .L11
    ands r3, r0, #0xff
    orr r0, r2, r0, lsr #8
    add r0, r0, ip, lsl #23
    tst r3, #0x80
    bxeq lr
    orrs r1, r1, r3, lsl #25
    andeqs r3, r0, #1
    addne r0, r0, #1
    bx lr
.L2:
    cmp r3, #0
    beq .L6
    movs r0, r0, lsl #1
    bne __f_result_x_NaN
    mov ip, r1, lsr #0x17
    mov r1, r1, lsl #9
    ands ip, ip, #0xff
    beq .L3
    cmp ip, #0xff
    blt __f_result_INF
    cmp r1, #0
    beq __f_result_INF
    b __f_result_x_NaN
.L3:
    cmp r1, #0
    beq __f_result_invalid
    b __f_result_INF
.L4:
    cmp ip, #0
    beq .L8
.L5:
    movs r1, r1, lsl #1
    bne __f_result_x_NaN
    b __f_result_INF
.L6:
    movs r0, r0, lsl #1
    beq .L7
    mov r0, r0, lsr #1
    clz r3, r0
    movs r0, r0, lsl r3
    rsb r3, r3, #1
    mov ip, r1, lsr #0x17
    mov r1, r1, lsl #8
    ands ip, ip, #0xff
    beq .L8
    cmp ip, #0xff
    beq .L5
    orr r1, r1, #0x80000000
    b .L1
.L7:
    mov ip, r1, lsr #0x17
    mov r1, r1, lsl #9
    ands ip, ip, #0xff
    beq .L14
    cmp ip, #0xff
    blt .L14
    cmp r1, #0
    beq __f_result_invalid
    b __f_result_x_NaN
.L8:
    movs r1, r1, lsl #1
    beq .L14
    mov r1, r1, lsr #1
    clz ip, r1
    movs r1, r1, lsl ip
    rsb ip, ip, #1
    b .L1
.L9:
    cmn ip, #0x18
    beq .L10
    bmi .L13
    cmp r1, #0
    orrne r0, r0, #1
    mov r3, r0
    mov r0, r0, lsr #8
    rsb ip, ip, #0
    orr r0, r2, r0, lsr ip
    rsb ip, ip, #0x18
    movs r1, r3, lsl ip
    bxeq lr
    tst r1, #-0x80000000
    bxeq lr
    movs r1, r1, lsl #1
    andeqs r1, r0, #1
    addne r0, r0, #1
    bx lr
.L10:
    mov r0, r0, lsl #1
    b .L12

    arm_func __f_result_INF
    mov r0, #-0x1000000
    orr r0, r2, r0, lsr #1
    bx lr

    arm_func __f_result_x_NaN
    mvn r0, #0x80000000
    bx lr

    arm_func __f_result_invalid
    mvn r0, #0x80000000
    bx lr
.L11:
    mov r0, #-0x1000000
    orr r0, r2, r0, lsr #1
    bx lr
.L12:
    movs r1, r0
    mov r0, r2
    addne r0, r0, #1
    bx lr
.L13:
    mov r0, r2
    bx lr
.L14:
    mov r0, r2
    bx lr
