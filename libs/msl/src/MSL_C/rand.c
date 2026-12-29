#include <ansi_params.h>
#include <stdlib.h>

static unsigned long int random_next = 1;

int _MSL_CDECL rand (void)
{
    random_next = random_next * 1103515245 + 12345;

    return ((random_next >> 16) & 0x7fff);
}

void _MSL_CDECL srand (unsigned int seed)
{
    random_next = seed;
}
