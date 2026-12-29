// Starts an ARM function, or adds another entry point or name to the current one
    .macro arm_func name
    .balign 4
    .global \name
    .type \name, @function
    .arm
\name:
    .endm
