#include <nitro/os.h>
#include <nitro/code32.h>

static u32 OSi_ConsoleTypeCache = (u32)OSi_CONSOLE_NOT_DETECT;

BOOL OS_IsRunOnEmulator (void) {
    return FALSE;
}

u32 OS_GetConsoleType (void) {
    OSi_ConsoleTypeCache = OS_CONSOLE_NITRO | OS_CONSOLE_DEV_CARD | OS_CONSOLE_SIZE_4MB;
    return OSi_ConsoleTypeCache;
}
