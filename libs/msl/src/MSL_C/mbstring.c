#include <ansi_params.h>
#include <locale_api.h>
#include <mbstring.h>
#include <stdlib.h>
#include <string.h>

int _MSL_CDECL __mbtowc_noconv (wchar_t * _MSL_RESTRICT pwc, const char * _MSL_RESTRICT s, size_t n)
{
    if (!s) {
        return (0);
    }

    if (!n) {
        return (-1);
    }

    if (pwc) {
        *pwc = (unsigned char)*s;
    }

    if (!*s) {
        return (0);
    } else {
        return (1);
    }
}

int _MSL_CDECL __wctomb_noconv (char * s, wchar_t wchar)
{
    if (!s) {
        return (0);
    }

    *s = wchar;

    return (1);
}

int _MSL_CDECL wctomb (char * s, wchar_t wchar)
{
    return (_current_locale.ctype_cmpt_ptr->encode_wc(s, wchar));
}

size_t _MSL_CDECL wcstombs (char * _MSL_RESTRICT s, const wchar_t * _MSL_RESTRICT pwcs, size_t n)
{
    int chars_written = 0;
    int result;
    char temp[MB_CUR_MAX];
    wchar_t * source;

    if (!s || !pwcs) {
        return (0);
    }

    source = (wchar_t *)pwcs;
    while (chars_written <= n) {
        if (!*source) {
            *(s + chars_written) = '\0';
            break;
        } else {
            result = wctomb(temp, *source++);
            if ((chars_written + result) <= n) {
                strncpy(s + chars_written, temp, result);
                chars_written += result;
            } else {
                break;
            }
        }
    }

    return (chars_written);
}
