#include <ansi_params.h>
#include <critical_regions.h>
#include <signal.h>
#include <stdlib.h>

#define signal_func_count 7

__signal_func_ptr signal_funcs[signal_func_count];

int _MSL_CDECL raise (int signal)
{
    __signal_func_ptr signal_func;

    if (signal < 1 || signal > signal_func_count) {
        return (-1);
    }

    __begin_critical_region(signal_funcs_access);

    signal_func = signal_funcs[signal - 1];

    if (signal_func != SIG_IGN) {
        signal_funcs[signal - 1] = SIG_DFL;
    }

    __end_critical_region(signal_funcs_access);

    if (signal_func == SIG_IGN || (signal_func == SIG_DFL && signal == SIGABRT)) {
        return (0);
    }

    if (signal_func == SIG_DFL) {
        exit(EXIT_SUCCESS);
    }

    (*signal_func)(signal);

    return (0);
}
