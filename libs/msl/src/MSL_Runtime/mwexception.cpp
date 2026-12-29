#include <exception>
#include <stdlib.h>
#include <MWException.h>
#include "exception_tables.h"

namespace std {

static void dthandler()
{
    abort();
}

static terminate_handler thandler = dthandler;

static void duhandler()
{
    terminate();
}

static unexpected_handler uhandler = duhandler;

void terminate()
{
    thandler();
}

void unexpected()
{
    uhandler();
}

} // namespace std

void *__register_global_object(void *object, void *destructor, void *regmem)
{
    ((DestructorChain *)regmem)->next = __global_destructor_chain;
    ((DestructorChain *)regmem)->destructor = destructor;
    ((DestructorChain *)regmem)->object = object;
    __global_destructor_chain = (DestructorChain *)regmem;
    return object;
}

char __throw_catch_compare(const char *throwtype, const char *catchtype, long *offset_result)
{
    const char *cptr1, *cptr2;

    *offset_result = 0;

    if ((cptr2 = catchtype) == 0) {
        return true;
    }

    cptr1 = throwtype;

    if (*cptr2 == 'P') {
        cptr2++;
        if (*cptr2 == 'V') {
            cptr2++;
        }
        if (*cptr2 == 'K') {
            cptr2++;
        }
        if (*cptr2 == 'v') {
            if (*cptr1 == 'P' || *cptr1 == '*') {
                return true;
            }
        }
        cptr2 = catchtype;
    }

    switch (*cptr1) {
    case '*':
    case '!':
        if (*cptr1++ != *cptr2++) {
            return false;
        }
        for (;;) {
            if (*cptr1 == *cptr2++) {
                if (*cptr1++ == '!') {
                    long offset;

                    for (offset = 0; *cptr1 != '!';) {
                        offset = offset * 10 + *cptr1++ - '0';
                    }
                    *offset_result = offset;
                    return true;
                }
            } else {
                while (*cptr1++ != '!') {
                }
                while (*cptr1++ != '!') {
                }
                if (*cptr1 == 0) {
                    return false;
                }
                cptr2 = catchtype + 1;
            }
        }
        return false;
    }

    while ((*cptr1 == 'P' || *cptr1 == 'R') && *cptr1 == *cptr2) {
        cptr1++;
        cptr2++;

        if (*cptr2 == 'K') {
            if (*cptr1 == 'K') {
                cptr1++;
            }
            cptr2++;
        }
        if (*cptr1 == 'K') {
            return false;
        }

        if (*cptr2 == 'V') {
            if (*cptr1 == 'V') {
                cptr1++;
            }
            cptr2++;
        }
        if (*cptr1 == 'V') {
            return false;
        }
    }

    for (; *cptr1 == *cptr2; cptr1++, cptr2++) {
        if (*cptr1 == 0) {
            return true;
        }
    }

    return false;
}

char *__PopStackFrame(ThrowContext *context, ExceptionInfo *info)
{
    unsigned long size = context->frame.frame_size;
    long *saved = (long *)(context->FP + size - (context->frame.has_varargs ? 16 : 0));
    int i;

    for (i = 15; i >= 0; i--) {
        if (context->frame.saved_registers & (1 << i)) {
            context->frame.GPR[i] = *--saved;
        }
    }
    context->SP = context->FP + size;
    return (char *)context->frame.GPR[14];
}

void __SetupFrameInfo(ThrowContext *context, ExceptionInfo *info)
{
    char *p = info->exception_record;
    unsigned char flags = p[0];

    context->frame.has_frame_pointer = (flags & EXCEPTION_FRAMEPTR) != 0;
    context->frame.has_varargs = (flags & EXCEPTION_VARARGS) != 0;
    context->frame.is_thumb = (flags & EXCEPTION_THUMB) != 0;
    context->frame.saved_registers = p[1] << 4;
    context->frame.saved_registers |= 1 << 14;
    p = __DecodeUnsignedNumber(p + 2, &context->frame.frame_size);
    if (flags & EXCEPTION_FRAMEPTR) {
        __DecodeUnsignedNumber(p, &context->frame.dynamic_size);
    }
    if (flags & EXCEPTION_FRAMEPTR) {
        if (flags & EXCEPTION_THUMB) {
            context->FP = (char *)context->frame.GPR[7];
        } else {
            context->FP = (char *)context->frame.GPR[11];
        }
    } else {
        context->FP = context->SP;
    }
}

// Defined by the linker
extern "C" ExceptionTableIndex __exception_table_start__[];
extern "C" ExceptionTableIndex __exception_table_end__[];

int __FindExceptionTable(ExceptionInfo *info, char *returnaddr)
{
    info->table_start = __exception_table_start__;
    info->table_end = __exception_table_end__;
    return true;
}

char *__SkipUnwindInfo(char *p)
{
    unsigned char flags = *p;
    unsigned long number;

    p = __DecodeUnsignedNumber(p + 2, &number);
    if (flags & EXCEPTION_FRAMEPTR) {
        p = __DecodeUnsignedNumber(p, &number);
    }
    return p;
}

asm void __TransferControl(ThrowContext *context, ExceptionInfo *info, char *address)
{
    nofralloc
    ldr r4, [r0, #0x2c]
    ldr r5, [r0, #0x30]
    ldr r6, [r0, #0x34]
    ldr r7, [r0, #0x38]
    ldr r8, [r0, #0x3c]
    ldr r9, [r0, #0x40]
    ldr r10, [r0, #0x44]
    ldr r11, [r0, #0x48]
    ldr sp, [r0, #0x5c]
    ldr ip, [r0, #0x64]
    sub sp, sp, ip
    bx r2
}

asm void __throw(const char *throwtype, void *location, void *dtor)
{
    nofralloc
    mov ip, sp
    sub sp, sp, #0x70
    str r4, [sp, #0x2c]
    str r5, [sp, #0x30]
    str r6, [sp, #0x34]
    str r7, [sp, #0x38]
    str r8, [sp, #0x3c]
    str r9, [sp, #0x40]
    str r10, [sp, #0x44]
    str r11, [sp, #0x48]
    str ip, [sp, #0x14]
    str ip, [sp, #0x5c]
    str lr, [sp, #0x10]
    str r0, [sp, #0]
    str r1, [sp, #4]
    str r2, [sp, #8]
    mov r0, sp
    b __ThrowHandler
}

asm void __rethrow(void)
{
    nofralloc
    mov ip, sp
    sub sp, sp, #0x70
    str r4, [sp, #0x2c]
    str r5, [sp, #0x30]
    str r6, [sp, #0x34]
    str r7, [sp, #0x38]
    str r8, [sp, #0x3c]
    str r9, [sp, #0x40]
    str r10, [sp, #0x44]
    str r11, [sp, #0x48]
    str ip, [sp, #0x14]
    str ip, [sp, #0x5c]
    str lr, [sp, #0x10]
    mov ip, #0
    str ip, [sp, #0]
    str ip, [sp, #4]
    str ip, [sp, #8]
    mov r0, sp
    b __ThrowHandler
}
