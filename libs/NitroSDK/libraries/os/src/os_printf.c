#include <nitro/os.h>
#include <nitro/std.h>
#include <nitro/code32.h>

int OS_SPrintf (char * dst, const char * fmt, ...) {
    int ret;
    va_list va;

    va_start(va, fmt);
    ret = OS_VSPrintf(dst, fmt, va);
    va_end(va);
    return ret;
}

int OS_VSPrintf (char * dst, const char * fmt, va_list vlist) {
    return OS_VSNPrintf(dst, 0x7fffffff, fmt, vlist);
}

int OS_SNPrintf (char * dst, size_t len, const char * fmt, ...) {
    int ret;
    va_list va;

    va_start(va, fmt);
    ret = OS_VSNPrintf(dst, len, fmt, va);
    va_end(va);
    return ret;
}

int OS_VSNPrintf (char * dst, size_t len, const char * fmt, va_list vlist) {
    return STD_TVSNPrintf(dst, len, fmt, vlist);
}
