#include <ansi_params.h>
#include <wchar.h>

size_t _MSL_CDECL wcslen (const wchar_t * str)
{
    size_t len = -1;
    wchar_t * p = (wchar_t *)str;

    do {
        len++;
    } while (*p++);

    return (len);
}
