// Set-up of the floating point library, which has no state

    .include "function.inc"

    .text

    arm_func _fp_init
    bx lr
