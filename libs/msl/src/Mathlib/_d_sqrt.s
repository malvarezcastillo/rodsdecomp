// Square root of a double

    .include "function.inc"

    .extern errno

    .text

    arm_func _dsqrt
    stmfd sp!, {r4, r5, r6, lr}
    ldr r2, .L12
    cmp r1, r2
    bhs .L9
    movs ip, r1, lsr #0x14
    beq .L7
    bic r1, r1, r2
    orr r1, r1, #0x100000
.L1:
    movs ip, ip, asr #1
    bhs .L2
    sub ip, ip, #1
    movs r0, r0, lsl #1
    adc r1, r1, r1
.L2:
    movs r3, r0, lsl #1
    adc r1, r1, r1
    mov r2, #0
    mov r4, #0
    mov lr, #0x200000
.L3:
    add r6, r4, lr
    cmp r6, r1
    addle r4, r6, lr
    suble r1, r1, r6
    addle r2, r2, lr
    movs r3, r3, lsl #1
    adc r1, r1, r1
    movs lr, lr, lsr #1
    bne .L3
    mov r0, #0
    mov r5, #0
    cmp r1, r4
    cmpeq r3, #-0x80000000
    blo .L4
    subs r3, r3, #-0x80000000
    sbc r1, r1, r4
    add r4, r4, #1
    mov r0, #-0x80000000
.L4:
    movs r3, r3, lsl #1
    adc r1, r1, r1
    mov lr, #0x40000000
.L5:
    add r6, r5, lr
    cmp r4, r1
    cmpeq r6, r3
    bhi .L6
    add r5, r6, lr
    subs r3, r3, r6
    sbc r1, r1, r4
    add r0, r0, lr
.L6:
    movs r3, r3, lsl #1
    adc r1, r1, r1
    movs lr, lr, lsr #1
    bne .L5
    orrs r1, r1, r3
    biceq r0, r0, #1
    movs r1, r2, lsr #1
    movs r0, r0, rrx
    adcs r0, r0, #0
    adc r1, r1, #0
    add r1, r1, #0x20000000
    sub r1, r1, #0x100000
    add r1, r1, ip, lsl #20
    ldmia sp!, {r4, r5, r6, lr}
    bx lr
.L7:
    cmp r1, #0
    bne .L8
    cmp r0, #0
    ldmeqia sp!, {r4, r5, r6, lr}
    bxeq lr
    mvn ip, #0x13
    clz r5, r0
    movs r0, r0, lsl r5
    sub ip, ip, r5
    mov r1, r0, lsr #0xb
    mov r0, r0, lsl #0x15
    b .L1
.L8:
    clz r2, r1
    movs r1, r1, lsl r2
    rsb r2, r2, #0x2b
    mov r1, r1, lsr #0xb
    orr r1, r1, r0, lsr r2
    rsb r2, r2, #0x20
    mov r0, r0, lsl r2
    rsb ip, r2, #1
    b .L1
.L9:
    tst r1, #-0x80000000
    beq .L10
    bics r3, r1, #0x80000000
    cmpeq r0, #0
    ldmeqia sp!, {r4, r5, r6, lr}
    bxeq lr
    b .L11
.L10:
    orrs r2, r0, r1, lsl #12
    ldmeqia sp!, {r4, r5, r6, lr}
    bxeq lr
.L11:
    ldr r2, .L13
    orr r1, r1, r2
    ldr r3, .L14
    mov r4, #0x21
    str r4, [r3, #0]
    ldmia sp!, {r4, r5, r6, lr}
    bx lr
.L12:
    .word 0x7FF00000
.L13:
    .word 0x7FF80000
.L14:
    .word errno
    .size _dsqrt, . - _dsqrt
