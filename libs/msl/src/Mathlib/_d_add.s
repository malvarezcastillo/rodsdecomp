// double + double. Operands with different signs are subtracted in _d_sub.s.

    .include "function.inc"

    .extern __dsub_start

    .text

    arm_func _dadd
    arm_func _d_add
    stmfd sp!, {r4, lr}
    eors ip, r1, r3
    eormi r3, r3, #0x80000000
    bmi __dsub_start

    arm_func __dadd_start
    subs ip, r0, r2
    sbcs lr, r1, r3
    bhs .L1
    adds r2, r2, ip
    adc r3, r3, lr
    subs r0, r0, ip
    sbc r1, r1, lr
.L1:
    mov lr, #-0x80000000
    mov ip, r1, lsr #0x14
    orr r1, lr, r1, lsl #11
    orr r1, r1, r0, lsr #21
    mov r0, r0, lsl #0xb
    movs r4, ip, lsl #0x15
    cmnne r4, #0x200000
    beq .L7
    mov r4, r3, lsr #0x14
    orr r3, lr, r3, lsl #11
    orr r3, r3, r2, lsr #21
    mov r2, r2, lsl #0xb
    movs lr, r4, lsl #0x15
    beq .L8
.L2:
    subs r4, ip, r4
    beq .L4
    cmp r4, #0x20
    ble .L3
    cmp r4, #0x38
    movge r4, #0x3f
    sub r4, r4, #0x20
    rsb lr, r4, #0x20
    orrs lr, r2, r3, lsl lr
    mov r2, r3, lsr r4
    orrne r2, r2, #1
    adds r0, r0, r2
    adcs r1, r1, #0
    blo .L6
    b .L5
.L3:
    rsb lr, r4, #0x20
    movs lr, r2, lsl lr
    rsb lr, r4, #0x20
    mov r2, r2, lsr r4
    orr r2, r2, r3, lsl lr
    mov r3, r3, lsr r4
    orrne r2, r2, #1
.L4:
    adds r0, r0, r2
    adcs r1, r1, r3
    blo .L6
.L5:
    add ip, ip, #1
    and r4, r0, #1
    movs r1, r1, rrx
    orr r0, r4, r0, rrx
    mov lr, ip, lsl #0x15
    cmn lr, #0x200000
    beq .L19
.L6:
    movs r2, r0, lsl #0x15
    mov r0, r0, lsr #0xb
    orr r0, r0, r1, lsl #21
    add r1, r1, r1
    mov r1, r1, lsr #0xc
    orr r1, r1, ip, lsl #20
    tst r2, #-0x80000000
    ldmeqia sp!, {r4, lr}
    bxeq lr
    movs r2, r2, lsl #1
    andeqs r2, r0, #1
    ldmeqia sp!, {r4, lr}
    bxeq lr
    adds r0, r0, #1
    adc r1, r1, #0
    ldmia sp!, {r4, lr}
    bx lr
.L7:
    cmp ip, #0x800
    movge lr, #-0x80000000
    movlt lr, #0
    bics ip, ip, #0x800
    beq .L9
    orrs r4, r0, r1, lsl #1
    bne .L17
    mov r4, r3, lsr #0x14
    mov r3, r3, lsl #0xb
    orr r3, r3, r2, lsr #21
    mov r2, r2, lsl #0xb
    movs r4, r4, lsl #0x15
    beq .L16
    cmn r4, #0x200000
    bne .L16
    orrs r4, r2, r3, lsl #1
    beq .L16
    b .L17
.L8:
    cmp r4, #0x800
    movge lr, #-0x80000000
    movlt lr, #0
    bic ip, ip, #0x800
    bics r4, r4, #0x800
    beq .L11
    orrs r4, r2, r3, lsl #1
    bne .L17
    b .L16
.L9:
    orrs r4, r0, r1, lsl #1
    beq .L10
    mov ip, #1
    bic r1, r1, #0x80000000
    mov r4, r3, lsr #0x14
    mov r3, r3, lsl #0xb
    orr r3, r3, r2, lsr #21
    mov r2, r2, lsl #0xb
    movs r4, r4, lsl #0x15
    cmnne r4, #0x200000
    mov r4, r4, lsr #0x15
    orr r4, r4, lr, lsr #20
    beq .L8
    orr r3, r3, #0x80000000
    orr ip, ip, lr, lsr #20
    b .L2
.L10:
    mov ip, r3, lsr #0x14
    mov r1, r3, lsl #0xb
    orr r1, r1, r2, lsr #21
    mov r0, r2, lsl #0xb
    movs r4, ip, lsl #0x15
    beq .L14
    cmn r4, #0x200000
    bne .L14
    orrs r4, r0, r1, lsl #1
    beq .L16
    b .L18
.L11:
    orrs r4, r2, r3, lsl #1
    beq .L15
    mov r4, #1
    bic r3, r3, #0x80000000
    cmp r1, #0
    bpl .L12
    orr ip, ip, lr, lsr #20
    orr r4, r4, lr, lsr #20
    b .L2
.L12:
    adds r0, r0, r2
    adcs r1, r1, r3
    blo .L13
    add ip, ip, #1
    and r4, r0, #1
    movs r1, r1, rrx
    mov r0, r0, rrx
    orr r0, r0, r4
.L13:
    cmp r1, #0
    subges ip, ip, #1
    movs r2, r0, lsl #0x15
    mov r0, r0, lsr #0xb
    orr r0, r0, r1, lsl #21
    add r1, r1, r1
    orr r1, lr, r1, lsr #12
    orr r1, r1, ip, lsl #20
    ldmeqia sp!, {r4, lr}
    bxeq lr
    tst r2, #-0x80000000
    ldmeqia sp!, {r4, lr}
    bxeq lr
    movs r2, r2, lsl #1
    andeqs r2, r0, #1
    ldmeqia sp!, {r4, lr}
    bxeq lr
.L14:
    mov r1, r3
    mov r0, r2
    ldmia sp!, {r4, lr}
    bx lr
.L15:
    cmp r1, #0
    subges ip, ip, #1
    mov r0, r0, lsr #0xb
    orr r0, r0, r1, lsl #21
    add r1, r1, r1
    orr r1, lr, r1, lsr #12
    orr r1, r1, ip, lsl #20
    ldmia sp!, {r4, lr}
    bx lr
.L16:
    ldr r1, .L20
    orr r1, lr, r1
    mov r0, #0
    ldmia sp!, {r4, lr}
    bx lr
.L17:
    mov r1, r3
.L18:
    mvn r0, #0
    bic r1, r0, #0x80000000
    ldmia sp!, {r4, lr}
    bx lr
    mvn r0, #0
    bic r1, r0, #0x80000000
    ldmia sp!, {r4, lr}
    bx lr
.L19:
    cmp ip, #0x800
    movge lr, #-0x80000000
    movlt lr, #0
    ldr r1, .L20
    orr r1, lr, r1
    mov r0, #0
    ldmia sp!, {r4, lr}
    bx lr
.L20:
    .word 0x7FF00000
