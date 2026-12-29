#include <ansi_params.h>
#include <math.h>

double _MSL_MATH_CDECL scalbn (double x, int n)
{
    double value;
    int exp;

    value = frexp(x, &exp);
    exp += n;

    return (ldexp(value, exp));
}
