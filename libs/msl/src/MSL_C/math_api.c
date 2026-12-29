#include <ansi_params.h>
#include <math.h>
#include <math_api.h>

unsigned int _MSL_MATH_CDECL __msl_generic_count_bits64 (_UINT64 x)
{
    x = x - ((x >> 1) & 0x5555555555555555ULL);
    x = (x & 0x3333333333333333ULL) + ((x >> 2) & 0x3333333333333333ULL);
    x = (x + (x >> 4)) & 0x0F0F0F0F0F0F0F0FULL;
    x = x + (x >> 8);
    x = x + (x >> 16);
    x = x + (x >> 32);

    return ((unsigned int)x & 0xFF);
}

int _MSL_MATH_CDECL __signbitd (double x)
{
    return (__HI(x) & 0x80000000);
}

int _MSL_MATH_CDECL __fpclassifyd (double x)
{
    switch (__HI(x) & 0x7ff00000) {
        case 0x7ff00000: {
            if ((__HI(x) & 0x000fffff) || (__LO(x) & 0xffffffff)) {
                return (FP_NAN);
            } else {
                return (FP_INFINITE);
            }
            break;
        }
        case 0: {
            if ((__HI(x) & 0x000fffff) || (__LO(x) & 0xffffffff)) {
                return (FP_SUBNORMAL);
            } else {
                return (FP_ZERO);
            }
            break;
        }
    }

    return (FP_NORMAL);
}
