#include <ansi_params.h>
#include <float.h>
#include <math.h>

double _MSL_MATH_CDECL nan (const char * tagp)
{
#pragma unused(tagp)
    return (NAN);
}
