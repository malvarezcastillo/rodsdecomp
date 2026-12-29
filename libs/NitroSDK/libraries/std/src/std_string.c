#include <nitro.h>

char * STD_CopyString (char * destp, const char * srcp) {
    char * retval = destp;

    SDK_ASSERT(destp && srcp);

    while (*srcp) {
        *destp++ = (char)*srcp++;
    }

    *destp = '\0';

    return retval;
}

int STD_CopyLString (char * destp, const char * srcp, int siz) {
    int i;
    const char * s = srcp;

    SDK_ASSERT(destp && srcp && siz >= 0);

    for (i = 0; i < siz - 1; i++) {
        destp[i] = (char)*s;
        if (*s) {
            s++;
        } else {
            break;
        }
    }

    if ((i >= siz - 1) && (siz != 0)) {
        destp[i] = '\0';
    }

    return STD_GetStringLength(srcp);
}

int STD_GetStringLength (const char * str) {
    int n = 0;
    while (str[n]) {
        n++;
    }
    return n;
}

int STD_CompareString (const char * str1, const char * str2) {
    while (*str1 == *str2 && *str1) {
        str1++;
        str2++;
    }

    return (*str1 - *str2);
}

int STD_TSScanf (const char * src, const char * fmt, ...) {
    int ret;
    va_list va;

    va_start(va, fmt);
    ret = STD_TVSScanf(src, fmt, va);
    va_end(va);
    return ret;
}
