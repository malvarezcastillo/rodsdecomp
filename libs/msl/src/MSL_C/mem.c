#include <ansi_params.h>
#include <mem_funcs.h>
#include <null.h>
#include <string.h>

void * _MSL_CDECL memcpy (void * _MSL_RESTRICT dst, const void * _MSL_RESTRICT src, size_t n)
{
    const char * p;
    char * q;

    for (p = src, q = dst, n++; --n;) {
        *q++ = *p++;
    }

    return (dst);
}

void * _MSL_CDECL memmove (void * dst, const void * src, size_t n)
{
    const char * p;
    char * q;
    int rev = ((unsigned long)src < (unsigned long)dst);

    if (!rev) {
        for (p = (const char *)src, q = (char *)dst, n++; --n;) {
            *q++ = *p++;
        }
    } else {
        for (p = (const char *)src + n, q = (char *)dst + n, n++; --n;) {
            *--q = *--p;
        }
    }

    return (dst);
}

void * _MSL_CDECL memset (void * dst, int val, size_t n)
{
    __fill_mem(dst, val, n);

    return (dst);
}

void * _MSL_CDECL memchr (const void * src, int val, size_t n)
{
    const unsigned char * p;
    unsigned long v = (val & 0xff);

    for (p = (unsigned char *)src, n++; --n;) {
        if (*p++ == v) {
            return ((void *)(p - 1));
        }
    }

    return (NULL);
}

int _MSL_CDECL memcmp (const void * src1, const void * src2, size_t n)
{
    const unsigned char * p1;
    const unsigned char * p2;

    for (p1 = (const unsigned char *)src1, p2 = (const unsigned char *)src2, n++; --n;) {
        if (*p1++ != *p2++) {
            return ((*(p1 - 1) < *(p2 - 1)) ? -1 : +1);
        }
    }

    return (0);
}
