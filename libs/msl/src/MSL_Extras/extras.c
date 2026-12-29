#include <ansi_params.h>
#include <ctype.h>
#include <extras.h>
#include <file_io.h>
#include <string.h>

int _MSL_CDECL stricmp (const char * s1, const char * s2)
{
    unsigned char c1, c2;

    do {
        c1 = tolower((unsigned char)*s1++);
        c2 = tolower((unsigned char)*s2++);

        if (c1 < c2) {
            return (-1);
        }

        if (c1 > c2) {
            return (1);
        }
    } while (c1);

    return (0);
}

int _MSL_CDECL strncasecmp (const char * s1, const char * s2, size_t n)
{
    return (__msl_strnicmp(s1, s2, n));
}

int _MSL_CDECL strcasecmp (const char * s1, const char * s2)
{
    return (stricmp(s1, s2));
}
