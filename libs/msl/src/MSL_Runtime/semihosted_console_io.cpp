#include <console_io.h>

extern "C" {

asm void sys_writec(char *c)
{
    nofralloc
    str lr, [sp, #-4]!
    mov r1, r0
    mov r0, #3
    swi 0x123456
    ldr pc, [sp], #4
}

asm int sys_readc(void)
{
    nofralloc
    str lr, [sp, #-4]!
    mov r1, #0
    mov r0, #7
    swi 0x123456
    ldr pc, [sp], #4
}

asm void sys_exit(void)
{
    nofralloc
    mov r1, #0
    mov r0, #0x18
    swi 0x123456
    mov pc, lr
}

int __read_console(std::__file_handle handle, unsigned char *buffer, std::size_t *count, std::__ref_con ref_con)
{
    std::size_t i;
    std::size_t limit = *count;

    for (i = 0; i < limit; i++) {
        buffer[i] = sys_readc();
        if (buffer[i] == '\r' || buffer[i] == '\n') {
            *count = i + 1;
            break;
        }
    }
    return std::__no_io_error;
}

int __write_console(std::__file_handle handle, unsigned char *buffer, std::size_t *count, std::__ref_con ref_con)
{
    std::size_t i;
    std::size_t limit = *count;

    for (i = 0; i < limit; i++) {
        sys_writec((char *)&buffer[i]);
    }
    return std::__no_io_error;
}

int __close_console(std::__file_handle handle)
{
    return std::__no_io_error;
}

}
