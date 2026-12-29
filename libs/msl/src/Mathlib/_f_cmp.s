// Comparisons of doubles and floats. They return the result in r0 and in the flags.

    .include "function.inc"

    .text

    arm_func _dgr
    arm_func _d_fgt
    mov ip, #0x200000
    cmn ip, r1, lsl #1
    bhs .L4
    cmn ip, r3, lsl #1
    bhs .L5
.L1:
    orrs ip, r3, r1
    bmi .L3
    cmp r1, r3
    cmpeq r0, r2
    movhi r0, #1
    movls r0, #0
    bx lr
.L2:
    mov r0, #0
    mrs ip, cpsr
    bic ip, ip, #0x20000000
    msr cpsr_f, ip
    bx lr
.L3:
    orr ip, r0, ip, lsl #1
    orrs ip, ip, r2
    moveq r0, #0
    mrs ip, cpsr
    bic ip, ip, #0x20000000
    msr cpsr_f, ip
    bxeq lr
    cmp r3, r1
    cmpeq r2, r0
    movhi r0, #1
    movls r0, #0
    bx lr
.L4:
    bne .L2
    cmp r0, #0
    bhi .L2
    cmn ip, r3, lsl #1
    blo .L1
.L5:
    bne .L2
    cmp r2, #0
    bhi .L2
    b .L1

    arm_func _dleq
    arm_func _d_fle
    mov ip, #0x200000
    cmn ip, r1, lsl #1
    bhs .L10
    cmn ip, r3, lsl #1
    bhs .L11
.L6:
    orrs ip, r3, r1
    bmi .L8
    cmp r1, r3
    cmpeq r0, r2
    movls r0, #1
    movhi r0, #0
    bx lr
.L7:
    mov r0, #0
    mrs ip, cpsr
    bic ip, ip, #0x40000000
    orr ip, ip, #0x20000000
    msr cpsr_f, ip
    bx lr
.L8:
    orr ip, r0, ip, lsl #1
    orrs ip, ip, r2
    moveq r0, #1
    bne .L9
    mrs ip, cpsr
    bic ip, ip, #0x20000000
    orr ip, ip, #0x40000000
    msr cpsr_f, ip
    bxeq lr
.L9:
    cmp r3, r1
    cmpeq r2, r0
    movls r0, #1
    movhi r0, #0
    bx lr
.L10:
    bne .L7
    cmp r0, #0
    bhi .L7
    cmn ip, r3, lsl #1
    blo .L6
.L11:
    bne .L7
    cmp r2, #0
    bhi .L7
    b .L6

    arm_func _dls
    arm_func _d_flt
    mov ip, #0x200000
    cmn ip, r1, lsl #1
    bhs .L16
    cmn ip, r3, lsl #1
    bhs .L17
.L12:
    orrs ip, r3, r1
    bmi .L14
    cmp r1, r3
    cmpeq r0, r2
    movlo r0, #1
    movhs r0, #0
    bx lr
.L13:
    mov r0, #0
    mrs ip, cpsr
    orr ip, ip, #0x20000000
    msr cpsr_f, ip
    bx lr
.L14:
    orr ip, r0, ip, lsl #1
    orrs ip, ip, r2
    moveq r0, #0
    bne .L15
    mrs ip, cpsr
    orr ip, ip, #0x20000000
    msr cpsr_f, ip
    bxeq lr
.L15:
    cmp r3, r1
    cmpeq r2, r0
    movlo r0, #1
    movhs r0, #0
    bx lr
.L16:
    bne .L13
    cmp r0, #0
    bhi .L13
    cmn ip, r3, lsl #1
    blo .L12
.L17:
    bne .L13
    cmp r2, #0
    bhi .L13
    b .L12

    arm_func _deq
    arm_func _d_feq
    mov ip, #0x200000
    cmn ip, r1, lsl #1
    bhs .L21
    cmn ip, r3, lsl #1
    bhs .L22
.L18:
    orrs ip, r3, r1
    bmi .L20
    cmp r1, r3
    cmpeq r0, r2
    moveq r0, #1
    movne r0, #0
    bx lr
.L19:
    mov r0, #0
    mrs ip, cpsr
    bic ip, ip, #0x40000000
    msr cpsr_f, ip
    bx lr
.L20:
    orr ip, r0, ip, lsl #1
    orrs ip, ip, r2
    moveq r0, #1
    bxeq lr
    cmp r3, r1
    cmpeq r2, r0
    moveq r0, #1
    movne r0, #0
    bx lr
.L21:
    bne .L19
    cmp r0, #0
    bhi .L19
    cmn ip, r3, lsl #1
    blo .L18
.L22:
    bne .L19
    cmp r2, #0
    bhi .L19
    b .L18

    arm_func _dneq
    arm_func _d_fne
    mov ip, #0x200000
    cmn ip, r1, lsl #1
    bhs .L26
    cmn ip, r3, lsl #1
    bhs .L27
.L23:
    orrs ip, r3, r1
    bmi .L25
    cmp r1, r3
    cmpeq r0, r2
    movne r0, #1
    moveq r0, #0
    bx lr
.L24:
    mov r0, #1
    mrs ip, cpsr
    bic ip, ip, #0x40000000
    msr cpsr_f, ip
    bx lr
.L25:
    orr ip, r0, ip, lsl #1
    orrs ip, ip, r2
    moveq r0, #0
    bxeq lr
    cmp r3, r1
    cmpeq r2, r0
    movne r0, #1
    moveq r0, #0
    bx lr
.L26:
    bne .L24
    cmp r0, #0
    bhi .L24
    cmn ip, r3, lsl #1
    blo .L23
.L27:
    bne .L24
    cmp r2, #0
    bhi .L24
    b .L23

    arm_func _fgeq
    arm_func _f_fge
    mov r3, #-0x1000000
    cmp r3, r0, lsl #1
    cmphs r3, r1, lsl #1
    blo .L28
    cmp r0, #0
    bicmi r0, r0, #0x80000000
    rsbmi r0, r0, #0
    cmp r1, #0
    bicmi r1, r1, #0x80000000
    rsbmi r1, r1, #0
    cmp r0, r1
    movge r0, #1
    movlt r0, #0
    mrs ip, cpsr
    biclt ip, ip, #0x20000000
    orrge ip, ip, #0x20000000
    msr cpsr_f, ip
    bx lr
.L28:
    mov r0, #0
    mrs ip, cpsr
    bic ip, ip, #0x20000000
    msr cpsr_f, ip
    bx lr

    arm_func _fgr
    arm_func _f_fgt
    mov r3, #-0x1000000
    cmp r3, r0, lsl #1
    cmphs r3, r1, lsl #1
    blo .L29
    cmp r0, #0
    bicmi r0, r0, #0x80000000
    rsbmi r0, r0, #0
    cmp r1, #0
    bicmi r1, r1, #0x80000000
    rsbmi r1, r1, #0
    cmp r0, r1
    movgt r0, #1
    movle r0, #0
    mrs ip, cpsr
    bicle ip, ip, #0x20000000
    orrgt ip, ip, #0x20000000
    msr cpsr_f, ip
    bx lr
.L29:
    mov r0, #0
    mrs ip, cpsr
    bic ip, ip, #0x20000000
    msr cpsr_f, ip
    bx lr

    arm_func _fleq
    arm_func _f_fle
    mov r3, #-0x1000000
    cmp r3, r0, lsl #1
    cmphs r3, r1, lsl #1
    blo .L30
    cmp r0, #0
    bicmi r0, r0, #0x80000000
    rsbmi r0, r0, #0
    cmp r1, #0
    bicmi r1, r1, #0x80000000
    rsbmi r1, r1, #0
    cmp r0, r1
    movle r0, #1
    movgt r0, #0
    mrs ip, cpsr
    orrgt ip, ip, #0x20000000
    bicgt ip, ip, #0x40000000
    bicle ip, ip, #0x20000000
    orrle ip, ip, #0x40000000
    msr cpsr_f, ip
    bx lr
.L30:
    mov r0, #0
    mrs ip, cpsr
    bic ip, ip, #0x40000000
    orr ip, ip, #0x20000000
    msr cpsr_f, ip
    bx lr

    arm_func _fls
    arm_func _f_flt
    mov r3, #-0x1000000
    cmp r3, r0, lsl #1
    cmphs r3, r1, lsl #1
    blo .L31
    cmp r0, #0
    bicmi r0, r0, #0x80000000
    rsbmi r0, r0, #0
    cmp r1, #0
    bicmi r1, r1, #0x80000000
    rsbmi r1, r1, #0
    cmp r0, r1
    movlt r0, #1
    movge r0, #0
    mrs ip, cpsr
    orrge ip, ip, #0x20000000
    biclt ip, ip, #0x20000000
    msr cpsr_f, ip
    bx lr
.L31:
    mov r0, #0
    mrs ip, cpsr
    orr ip, ip, #0x20000000
    msr cpsr_f, ip
    bx lr
