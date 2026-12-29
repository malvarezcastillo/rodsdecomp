#include <ansi_params.h>
#include <locale_api.h>
#include <null.h>
#include <stdlib.h>
#include <string.h>

#define K1 0x80808080
#define K2 0xFEFEFEFF

typedef unsigned char char_map[32];

#define set_char_map(map, ch) map[((unsigned char)ch) >> 3] |= (unsigned char)(1 << (ch & 7))
#define tst_char_map(map, ch) (map[((unsigned char)ch) >> 3] & (unsigned char)(1 << (ch & 7)))

size_t _MSL_CDECL strlen (const char * str)
{
    size_t len = -1;
    const char * p = str;

    do {
        len++;
    } while (*p++);

    return (len);
}

char * _MSL_CDECL strcpy (char * _MSL_RESTRICT dst, const char * _MSL_RESTRICT src)
{
    register unsigned char * destb, * fromb;
    register unsigned long w, t, align;

    fromb = (unsigned char *)src;
    destb = (unsigned char *)dst;

    if ((align = ((int)fromb & 3)) != ((int)destb & 3)) {
        goto bytecopy;
    }

    if (align) {
        if ((*destb = *fromb) == 0) {
            return (dst);
        }

        for (align = 3 - align; align; align--) {
            if ((*(++destb) = *(++fromb)) == 0) {
                return (dst);
            }
        }
        ++destb;
        ++fromb;
    }

    w = *((int *)(fromb));

    t = w + K2;
    t &= ~w;
    t &= K1;
    if (t) {
        goto bytecopy;
    }
    --((int *)(destb));

    do {
        *(++((int *)(destb))) = w;
        w = *(++((int *)(fromb)));

        t = w + K2;
        t &= ~w;
        t &= K1;
        if (t) {
            goto adjust;
        }
    } while (1);

adjust:
    ++((int *)(destb));

bytecopy:
    if ((*destb = *fromb) == 0) {
        return (dst);
    }

    do {
        if ((*(++destb) = *(++fromb)) == 0) {
            return (dst);
        }
    } while (1);

    return (dst);
}

char * _MSL_CDECL strncpy (char * _MSL_RESTRICT dst, const char * _MSL_RESTRICT src, size_t n)
{
    const char * p = src;
    char * q = dst;

    n++;

    while (--n) {
        if (!(*q++ = *p++)) {
            while (--n) {
                *q++ = 0;
            }
            break;
        }
    }

    return (dst);
}

char * _MSL_CDECL strcat (char * _MSL_RESTRICT dst, const char * _MSL_RESTRICT src)
{
    const char * p = src;
    char * q = dst;

    while (*q++) {
    }

    q--;

    while ((*q++ = *p++)) {
    }

    return (dst);
}

char * _MSL_CDECL strncat (char * _MSL_RESTRICT dst, const char * _MSL_RESTRICT src, size_t n)
{
    const char * p = src;
    char * q = dst;

    while (*q++) {
    }

    q--;
    n++;

    while (--n) {
        if (!(*q++ = *p++)) {
            q--;
            break;
        }
    }

    *q = 0;

    return (dst);
}

int _MSL_CDECL strcmp (const char * str1, const char * str2)
{
    register unsigned char * left = (unsigned char *)str1;
    register unsigned char * right = (unsigned char *)str2;
    unsigned long align, l1, r1, x;

    l1 = *left;
    r1 = *right;
    if (l1 - r1) {
        return (l1 - r1);
    }

    if ((align = ((int)left & 3)) != ((int)right & 3)) {
        goto bytecopy;
    }

    if (align) {
        if (l1 == 0) {
            return (0);
        }
        for (align = 3 - align; align; align--) {
            l1 = *(++left);
            r1 = *(++right);
            if (l1 - r1) {
                return (l1 - r1);
            }
            if (l1 == 0) {
                return (0);
            }
        }
        left++;
        right++;
    }

    l1 = *(int *)left;
    r1 = *(int *)right;
    x = l1 + K2;
    x &= ~l1;
    if (x & K1) {
        goto adjust;
    }

    while (l1 == r1) {
        l1 = *(++((int *)(left)));
        r1 = *(++((int *)(right)));
        x = l1 + K2;
        if (x & K1) {
            goto adjust;
        }
    }

    --left;
    --right;
    goto bytecopy;

adjust:
    l1 = *left;
    r1 = *right;
    if (l1 - r1) {
        return (l1 - r1);
    }

bytecopy:
    if (l1 == 0) {
        return (0);
    }

    do {
        l1 = *(++left);
        r1 = *(++right);
        if (l1 - r1) {
            return (l1 - r1);
        }
        if (l1 == 0) {
            return (0);
        }
    } while (1);
}

int _MSL_CDECL strncmp (const char * str1, const char * str2, size_t n)
{
    const unsigned char * p1 = (unsigned char *)str1;
    const unsigned char * p2 = (unsigned char *)str2;
    unsigned long c1, c2;

    n++;

    while (--n) {
        if ((c1 = *p1++) != (c2 = *p2++)) {
            return (c1 - c2);
        } else if (!c1) {
            break;
        }
    }

    return (0);
}

char * _MSL_CDECL strchr (const char * str, int chr)
{
    const char * p = str;
    char c = chr;
    char ch;

    while ((ch = *p++)) {
        if (ch == c) {
            return ((char *)(p - 1));
        }
    }

    return (c ? NULL : (char *)(p - 1));
}

int _MSL_CDECL strcoll (const char * str1, const char * str2)
{
    char * new_str1, * new_str2;
    int result;
    size_t size1 = 3 * (strlen(str1) + 1);
    size_t size2 = 3 * (strlen(str2) + 1);

    new_str1 = (char *)malloc(size1);
    new_str2 = (char *)malloc(size2);
    strxfrm(new_str1, str1, size1);
    strxfrm(new_str2, str2, size2);
    result = strcmp(new_str1, new_str2);
    free(new_str1);
    free(new_str2);

    return (result);
}

size_t _MSL_CDECL strxfrm (char * _MSL_RESTRICT str1, const char * _MSL_RESTRICT str2, size_t n)
{
    unsigned char * p;
    unsigned char * accents;
    int length;
    unsigned char * accentptr;
    unsigned char * source;
    unsigned char * cases;
    int table_size;
    unsigned char * caseptr;
    unsigned char * destptr;
    int char_start;
    unsigned char * deststr;
    unsigned int i;
    int c;
    unsigned short weight;

    length = strlen(str2);
    deststr = (unsigned char *)malloc(3 * (strlen(str2) + 1));
    char_start = _current_locale.coll_cmpt_ptr->char_start_value;
    source = (unsigned char *)str2;
    table_size = _current_locale.coll_cmpt_ptr->char_coll_tab_size;
    destptr = deststr;
    accents = (unsigned char *)malloc(length);
    cases = (unsigned char *)malloc(length);

    for (accentptr = accents; accentptr < accents + length; accentptr++) {
        *accentptr = 0;
    }
    for (caseptr = cases; caseptr < cases + length; caseptr++) {
        *caseptr = 0;
    }

    accentptr = accents;
    caseptr = cases;

    for (i = 0; i < strlen(str2); i++) {
        c = *source++;

        if (c >= char_start && c <= char_start + table_size) {
            weight = _current_locale.coll_cmpt_ptr->char_coll_table_ptr[c - char_start];

            if (weight) {
                *destptr++ = weight & 0x00ff;
                if (weight & 0x0f00) {
                    *accentptr++ = (weight & 0x0f00) >> 8;
                }
                if (weight & 0xf000) {
                    *caseptr++ = (weight & 0xf000) >> 12;
                }
            }
        }
    }

    if (_current_locale.coll_cmpt_ptr->char_spec_accents) {
        for (p = accentptr - 1; p >= accents; p--) {
            *destptr++ = *p;
        }
    } else {
        for (p = accents; p < accentptr; p++) {
            *destptr++ = *p;
        }
    }

    for (p = cases; p < caseptr; p++) {
        *destptr++ = *p;
    }

    *destptr = '\0';
    free(accents);
    free(cases);
    length = strlen((char *)deststr);

    if (str1 != NULL) {
        strncpy(str1, (char *)deststr, n);
    }

    free(deststr);

    return (length);
}

size_t _MSL_CDECL strcspn (const char * str, const char * set)
{
    const unsigned char * p;
    int c;
    char_map map = {0};

    p = (unsigned char *)set;
    while ((c = *p++)) {
        set_char_map(map, c);
    }

    p = (unsigned char *)str;
    while ((c = *p++)) {
        if (tst_char_map(map, c)) {
            break;
        }
    }

    return (p - (unsigned char *)str - 1);
}

char * _MSL_CDECL strstr (const char * str, const char * pat)
{
    unsigned char * s1 = (unsigned char *)str;
    unsigned char * p1 = (unsigned char *)pat;
    unsigned long firstc, c1, c2;

    if ((pat == NULL) || (!(firstc = *p1++))) {
        return ((char *)str);
    }

    while ((c1 = *s1++)) {
        if (c1 == firstc) {
            const unsigned char * s2 = s1;
            const unsigned char * p2 = p1;

            while ((c1 = *s2++) == (c2 = *p2++) && c1) {
            }

            if (!c2) {
                return ((char *)s1 - 1);
            }
        }
    }

    return (NULL);
}
