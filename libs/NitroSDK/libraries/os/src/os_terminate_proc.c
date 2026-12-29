#include <nitro/os.h>
#include <nitro/code32.h>

void OS_Terminate (void) {
    while (TRUE) {
        (void)OS_DisableInterrupts();
        OS_Halt();
    }
}

asm void OS_Halt (void) {
    mov r0, #0
    mcr p15, 0, r0, c7, c0, 4
    bx lr
}
