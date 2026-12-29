#include <nitro/os.h>
#include <nitro/code32.h>

asm u32 OS_GetDTCMAddress (void) {
    mrc p15, 0, r0, c9, c1, 0
    ldr r1, = HW_C9_TCMR_BASE_MASK
    and r0, r0, r1
    bx lr
}
