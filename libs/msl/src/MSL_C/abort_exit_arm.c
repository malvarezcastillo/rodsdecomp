#include <ansi_params.h>
#include <abort_exit.h>
#include <critical_regions.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>

#define max_funcs 64

int __aborting = 0;

static void (* __atexit_funcs[max_funcs])(void);
static long __atexit_curr_func = 0;

void (* __stdio_exit)(void) = 0;
void (* __console_exit)(void) = 0;

void _MSL_CDECL abort (void)
{
    raise(SIGABRT);

    __aborting = 1;

    exit(EXIT_FAILURE);
}

void _MSL_CDECL exit (int status)
{
    if (!__aborting) {
        __destroy_global_chain();

        if (__stdio_exit) {
            (*__stdio_exit)();
            __stdio_exit = 0;
        }
    }

    __exit(status);
}

void _MSL_CDECL __exit (int status)
{
#pragma unused(status)
    __begin_critical_region(atexit_funcs_access);

    while (__atexit_curr_func > 0) {
        (*__atexit_funcs[--__atexit_curr_func])();
    }

    __end_critical_region(atexit_funcs_access);

    if (__console_exit) {
        (*__console_exit)();
        __console_exit = 0;
    }

    fflush(NULL);

    _ExitProcess();
}
