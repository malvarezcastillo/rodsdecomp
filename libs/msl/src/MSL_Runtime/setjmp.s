// Saves the registers that a function must preserve, and returns to them

    .include "../Mathlib/function.inc"

    .text

    arm_func __setjmp
    stmia r0, {r4, r5, r6, r7, r8, r9, r10, r11, sp, lr}
    mov r0, #0
    bx lr

    arm_func longjmp
    ldmia r0, {r4, r5, r6, r7, r8, r9, r10, r11, sp, lr}
    movs r0, r1
    moveq r0, #1
    bx lr
