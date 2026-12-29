#include <ansi_params.h>
#include <mem_funcs.h>

#define cpd ((unsigned char *)dst)
#define lpd ((unsigned long *)dst)

void _MSL_CDECL __fill_mem (void * dst, int val, unsigned long n)
{
    unsigned long v = (unsigned char)val;
    unsigned long i;

    if (n >= 32) {
        i = (-(unsigned long)dst) & 3;

        if (i) {
            n -= i;

            do {
                *((unsigned char *)dst)++ = v;
            } while (--i);
        }

        if (v) {
            v |= v << 24 | v << 16 | v << 8;
        }

        i = n >> 5;

        if (i) {
            do {
                *((unsigned long *)dst)++ = v;
                *((unsigned long *)dst)++ = v;
                *((unsigned long *)dst)++ = v;
                *((unsigned long *)dst)++ = v;
                *((unsigned long *)dst)++ = v;
                *((unsigned long *)dst)++ = v;
                *((unsigned long *)dst)++ = v;
                *((unsigned long *)dst)++ = v;
            } while (--i);
        }

        i = (n & 31) >> 2;

        if (i) {
            do {
                *((unsigned long *)dst)++ = v;
            } while (--i);
        }

        n &= 3;
    }

    if (n) {
        do {
            *((unsigned char *)dst)++ = v;
        } while (--n);
    }
}
