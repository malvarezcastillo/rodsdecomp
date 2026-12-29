#include <nitro.h>

enum {
    STDi_FLAG_BLANK = 0x0001,
    STDi_FLAG_PLUS = 0x0002,
    STDi_FLAG_SHARP = 0x0004,
    STDi_FLAG_MINUS = 0x0008,
    STDi_FLAG_ZERO = 0x0010,
    STDi_FLAG_L1 = 0x0020,
    STDi_FLAG_H1 = 0x0040,
    STDi_FLAG_L2 = 0x0080,
    STDi_FLAG_H2 = 0x0100,
    STDi_FLAG_UNSIGNED = 0x1000,
    STDi_FLAG_NO_ASSIGN = 0x2000
};

typedef struct dst_string {
    size_t len;
    char * cur;
    char * base;
} dst_string;

static BOOL STDi_IsSpace (int c) {
    return (c == '\t') || (c == '\n') || (c == '\v') || (c == '\f') || (c == '\r') || (c == ' ');
}

static void STDi_FillBitset (u32 * bitset, u32 start, u32 end) {
    while (start < end) {
        u32 index = start / 32;
        u32 mask = (u32)(~0 << (start & 31));

        start = (index + 1) * 32;
        if (start > end) {
            mask &= (1 << (end & 31)) - 1;
        }
        bitset[index] |= mask;
    }
}

static inline void STDi_SetBitset (u32 * bitset, u8 c) {
    bitset[c / 32] |= 1 << (c & 31);
}

static inline BOOL STDi_GetBitset (const u32 * bitset, u8 c) {
    return (bitset[c / 32] >> (c & 31)) & 1;
}

int STD_TVSScanf (const char * src, const char * fmt, va_list vlist) {
    const char * base = src;
    BOOL converted = FALSE;
    BOOL match;
    int count = 0;

    while (*fmt) {
        char c = *fmt;

        if (STDi_IsSpace(c)) {
            while (STDi_IsSpace(*fmt)) {
                ++fmt;
            }
            while (STDi_IsSpace(*src)) {
                ++src;
            }
        } else if (c != '%') {
            if (c != *src) {
                break;
            }
            if (STD_IsSjisLeadByte(c)) {
                if (c != *++src) {
                    break;
                }
            }
            ++src;
            ++fmt;
        } else if (fmt[1] == '%') {
            if (c != *src) {
                break;
            }
            fmt += 2;
        } else {
            s64 value = 0;
            int flag = 0;
            int width = 0;
            int radix;
            int type = *++fmt;

            if (type == '*') {
                flag |= STDi_FLAG_NO_ASSIGN;
                type = *++fmt;
            }
            while (type >= '0' && type <= '9') {
                width = width * 10 + type - '0';
                type = *++fmt;
            }
            switch (type) {
            case 'h':
                type = *++fmt;
                if (type != 'h') {
                    flag |= STDi_FLAG_H1;
                } else {
                    flag |= STDi_FLAG_H2;
                    type = *++fmt;
                }
                break;
            case 'l':
                type = *++fmt;
                if (type != 'l') {
                    flag |= STDi_FLAG_L1;
                } else {
                    type = *++fmt;
                    flag |= STDi_FLAG_L2;
                }
                break;
            }

            switch (type) {
            case 'd':
                radix = 10;
                goto get_int;
            case 'i':
                radix = -1;
                goto get_int;
            case 'o':
                radix = 8;
                goto get_int;
            case 'u':
                flag |= STDi_FLAG_UNSIGNED;
                radix = 10;
                goto get_int;
            case 'p':
            case 'x':
            case 'X':
                flag |= STDi_FLAG_UNSIGNED;
                radix = 16;
                goto get_int;
            case 'n':
                if (!(flag & STDi_FLAG_NO_ASSIGN)) {
                    --count;
                }
                ++fmt;
                value = src - base;
                goto put_int;
            case 'c':
            case 's':
                goto get_string;
            case '[':
                goto get_set;
            default:
                goto end;
            }

get_int:
            {
                int i;

                ++fmt;
                c = *src;
                while (STDi_IsSpace(c)) {
                    c = *++src;
                }
                for (;;) {
                    if (c == '+') {
                        flag |= STDi_FLAG_PLUS;
                    } else if (c == '-') {
                        flag |= STDi_FLAG_MINUS;
                    } else {
                        break;
                    }
                    c = *++src;
                }
                if (radix == -1) {
                    if (c != '0') {
                        radix = 10;
                    } else if (src[1] == 'x' || src[1] == 'X') {
                        radix = 16;
                    } else {
                        radix = 8;
                    }
                }
                if (radix == 16 && c == '0' && (src[1] == 'x' || src[1] == 'X')) {
                    src += 2;
                    c = *src;
                }
                if (width == 0) {
                    width = 0x7fffffff;
                }
                for (i = 0; i < width; ++i) {
                    u32 digit = (u32)(c - '0');

                    if (digit >= 10) {
                        if (digit - ('a' - '0') < 6) {
                            digit -= 'a' - '0' - 10;
                        } else {
                            digit -= 'A' - '0';
                            if (digit < 6) {
                                digit += 10;
                            }
                        }
                    }
                    if (digit >= radix) {
                        break;
                    }
                    c = *++src;
                    value = value * radix + digit;
                }
                if (i == 0) {
                    goto end;
                }
                if (flag & STDi_FLAG_MINUS) {
                    value = -value;
                }
                converted = TRUE;
            }

put_int:
            if (!(flag & STDi_FLAG_NO_ASSIGN)) {
                ++count;
                if (flag & STDi_FLAG_H2) {
                    *va_arg(vlist, u8 *) = (u8)value;
                } else if (flag & STDi_FLAG_H1) {
                    *va_arg(vlist, u16 *) = (u16)value;
                } else if (flag & STDi_FLAG_L2) {
                    *va_arg(vlist, u64 *) = (u64)value;
                } else {
                    *va_arg(vlist, u32 *) = (u32)value;
                }
            }
            continue;

get_string:
            {
                char * dst = NULL;

                ++fmt;
                converted = TRUE;
                if (!(flag & STDi_FLAG_NO_ASSIGN)) {
                    dst = va_arg(vlist, char *);
                    ++count;
                }
                if (type == 's') {
                    char ch = *src;

                    if (width == 0) {
                        width = 0x7fffffff;
                    }
                    while (STDi_IsSpace(ch)) {
                        ch = *++src;
                    }
                    while (ch && !STDi_IsSpace(ch) && width > 0) {
                        if (dst) {
                            *dst++ = ch;
                        }
                        ch = *++src;
                        --width;
                    }
                    if (dst) {
                        *dst = '\0';
                    }
                } else {
                    char ch;

                    if (width == 0) {
                        width = 1;
                    }
                    for (ch = *src; ch && width > 0; ch = *++src, --width) {
                        if (dst) {
                            *dst++ = ch;
                        }
                    }
                    if (dst && width > 0) {
                        *dst = '\0';
                    }
                }
            }
            continue;

get_set:
            {
                char * dst = NULL;
                u8 first = 0;
                BOOL range = FALSE;
                u32 bitset[8];
                char ch;

                match = TRUE;
                MI_CpuClear32(bitset, sizeof(bitset));
                ++fmt;
                if (*fmt == '^') {
                    ++fmt;
                    match = FALSE;
                }
                if (*fmt == ']') {
                    STDi_SetBitset(bitset, (u8)*fmt);
                    ++fmt;
                }
                for (;;) {
                    if (*fmt == '\0' || *fmt == ']') {
                        if (range) {
                            STDi_SetBitset(bitset, first);
                            STDi_SetBitset(bitset, '-');
                        }
                        if (*fmt == ']') {
                            ++fmt;
                        }
                        break;
                    }
                    if (!range) {
                        if (first != 0 && *fmt == '-') {
                            range = TRUE;
                        } else {
                            STDi_SetBitset(bitset, (u8)*fmt);
                            first = (u8)*fmt;
                        }
                    } else {
                        u8 last = (u8)*fmt;

                        if (first > last) {
                            STDi_SetBitset(bitset, first);
                            STDi_SetBitset(bitset, '-');
                            STDi_SetBitset(bitset, last);
                        } else {
                            STDi_FillBitset(bitset, first, (u32)(last + 1));
                        }
                        range = FALSE;
                        first = 0;
                    }
                    ++fmt;
                }
                converted = TRUE;
                if (!(flag & STDi_FLAG_NO_ASSIGN)) {
                    dst = va_arg(vlist, char *);
                    ++count;
                }
                if (width == 0) {
                    width = 0x7fffffff;
                }
                for (ch = *src; ch && width > 0; ch = *++src, --width) {
                    if (match != STDi_GetBitset(bitset, (u8)ch)) {
                        break;
                    }
                    if (dst) {
                        *dst++ = ch;
                    }
                }
                if (dst) {
                    *dst = '\0';
                }
            }
        }
    }

end:
    if (*src == '\0' && !converted) {
        count = -1;
    }
    return count;
}

static void string_put_char (dst_string * p, char c) {
    if (p->len > 0) {
        *p->cur = c;
        --p->len;
    }
    ++p->cur;
}

static void string_fill_char (dst_string * p, char c, int n) {
    if (n > 0) {
        size_t i;
        size_t rest = p->len;

        if (rest > n) {
            rest = (size_t)n;
        }
        for (i = 0; i < rest; ++i) {
            p->cur[i] = c;
        }
        p->len -= rest;
        p->cur += n;
    }
}

static void string_put_string (dst_string * p, const char * s, int n) {
    if (n > 0) {
        size_t i;
        size_t rest = p->len;

        if (rest > n) {
            rest = (size_t)n;
        }
        for (i = 0; i < rest; ++i) {
            p->cur[i] = s[i];
        }
        p->len -= rest;
        p->cur += n;
    }
}

int STD_TVSNPrintf (char * dst, size_t len, const char * fmt, va_list vlist) {
    char buf[24];
    int n_buf;
    char prefix[2];
    int n_prefix;
    const char * s = fmt;
    dst_string str;

    str.len = len;
    str.base = dst;
    str.cur = dst;

    while (*s) {
        if (STD_IsSjisLeadByte(*s)) {
            string_put_char(&str, *s++);
            if (*s) {
                string_put_char(&str, *s++);
            }
        } else if (*s != '%') {
            string_put_char(&str, *s++);
        } else {
            int flag = 0;
            int width = 0;
            int precision = -1;
            int radix = 10;
            char hex = 'a' - 10;
            const char * p_start = s;

            for (;;) {
                switch (*++s) {
                case '+':
                    if (s[-1] != ' ') {
                        break;
                    }
                    flag |= STDi_FLAG_PLUS;
                    continue;
                case ' ':
                    flag |= STDi_FLAG_BLANK;
                    continue;
                case '-':
                    flag |= STDi_FLAG_MINUS;
                    continue;
                case '0':
                    flag |= STDi_FLAG_ZERO;
                    continue;
                }
                break;
            }

            if (*s == '*') {
                ++s;
                width = va_arg(vlist, int);
                if (width < 0) {
                    width = -width;
                    flag |= STDi_FLAG_MINUS;
                }
            } else {
                while (*s >= '0' && *s <= '9') {
                    width = (width * 10) + *s++ - '0';
                }
            }

            if (*s == '.') {
                ++s;
                precision = 0;
                if (*s == '*') {
                    ++s;
                    precision = va_arg(vlist, int);
                    if (precision < 0) {
                        precision = -1;
                    }
                } else {
                    while (*s >= '0' && *s <= '9') {
                        precision = (precision * 10) + *s++ - '0';
                    }
                }
            }

            switch (*s) {
            case 'h':
                if (*++s != 'h') {
                    flag |= STDi_FLAG_H1;
                } else {
                    ++s;
                    flag |= STDi_FLAG_H2;
                }
                break;
            case 'l':
                if (*++s != 'l') {
                    flag |= STDi_FLAG_L1;
                } else {
                    ++s;
                    flag |= STDi_FLAG_L2;
                }
                break;
            }

            switch (*s) {
            case 'd':
            case 'i':
                goto put_int;
            case 'o':
                radix = 8;
                flag |= STDi_FLAG_UNSIGNED;
                goto put_int;
            case 'u':
                flag |= STDi_FLAG_UNSIGNED;
                goto put_int;
            case 'X':
                hex = 'A' - 10;
                goto put_hex;
            case 'x':
                goto put_hex;
            case 'p':
                flag |= STDi_FLAG_SHARP;
                precision = 8;
                goto put_hex;
            case 'c':
                if (precision >= 0) {
                    goto put_invalid;
                }
                {
                    int c = va_arg(vlist, int);

                    width -= 1;
                    if (flag & STDi_FLAG_MINUS) {
                        string_put_char(&str, (char)c);
                        string_fill_char(&str, ' ', width);
                    } else {
                        char pad = (char)((flag & STDi_FLAG_ZERO) ? '0' : ' ');

                        string_fill_char(&str, pad, width);
                        string_put_char(&str, (char)c);
                    }
                    ++s;
                }
                break;
            case 's': {
                int n = 0;
                const char * p = va_arg(vlist, const char *);

                if (precision < 0) {
                    while (p[n]) {
                        ++n;
                    }
                } else {
                    while (n < precision && p[n]) {
                        ++n;
                    }
                }
                width -= n;
                if (flag & STDi_FLAG_MINUS) {
                    string_put_string(&str, p, n);
                    string_fill_char(&str, ' ', width);
                } else {
                    char pad = (char)((flag & STDi_FLAG_ZERO) ? '0' : ' ');

                    string_fill_char(&str, pad, width);
                    string_put_string(&str, p, n);
                }
                ++s;
                break;
            }
            case 'n': {
                int count = str.cur - str.base;

                if (flag & STDi_FLAG_H2) {
                    // %hhn stores nothing
                } else if (flag & STDi_FLAG_H1) {
                    *va_arg(vlist, s16 *) = (s16)count;
                } else if (flag & STDi_FLAG_L2) {
                    *va_arg(vlist, u64 *) = (u64)count;
                } else {
                    *va_arg(vlist, int *) = count;
                }
                ++s;
                break;
            }
            case '%':
                if (p_start + 1 != s) {
                    goto put_invalid;
                }
                string_put_char(&str, *s++);
                break;
            default:
                goto put_invalid;

put_invalid:
                string_put_string(&str, p_start, s - p_start);
                break;

put_hex:
                radix = 16;
                flag |= STDi_FLAG_UNSIGNED;

put_int:
                {
                    int n_pad;
                    u64 value = 0;

                    n_prefix = 0;
                    if (flag & STDi_FLAG_MINUS) {
                        flag &= ~STDi_FLAG_ZERO;
                    }
                    if (precision < 0) {
                        precision = 1;
                    } else {
                        flag &= ~STDi_FLAG_ZERO;
                    }

                    if (flag & STDi_FLAG_UNSIGNED) {
                        if (flag & STDi_FLAG_H2) {
                            value = va_arg(vlist, u8);
                        } else if (flag & STDi_FLAG_H1) {
                            value = va_arg(vlist, u16);
                        } else if (flag & STDi_FLAG_L2) {
                            value = va_arg(vlist, u64);
                        } else {
                            value = va_arg(vlist, u32);
                        }
                        flag &= ~(STDi_FLAG_PLUS | STDi_FLAG_BLANK);
                        if (flag & STDi_FLAG_SHARP) {
                            if (radix == 16) {
                                if (value != 0) {
                                    prefix[0] = (char)(hex + (10 + 'x' - 'a'));
                                    prefix[1] = '0';
                                    n_prefix = 2;
                                }
                            } else if (radix == 8) {
                                prefix[0] = '0';
                                n_prefix = 1;
                            }
                        }
                    } else {
                        if (flag & STDi_FLAG_H2) {
                            value = (u64)va_arg(vlist, s8);
                        } else if (flag & STDi_FLAG_H1) {
                            value = (u64)va_arg(vlist, s16);
                        } else if (flag & STDi_FLAG_L2) {
                            value = va_arg(vlist, u64);
                        } else {
                            value = (u64)va_arg(vlist, s32);
                        }
                        if ((value >> 32) & 0x80000000) {
                            value = ~value + 1;
                            prefix[0] = '-';
                            n_prefix = 1;
                        } else if (value || precision) {
                            if (flag & STDi_FLAG_PLUS) {
                                prefix[0] = '+';
                                n_prefix = 1;
                            } else if (flag & STDi_FLAG_BLANK) {
                                prefix[0] = ' ';
                                n_prefix = 1;
                            }
                        }
                    }

                    n_buf = 0;
                    switch (radix) {
                    case 8:
                        while (value != 0) {
                            int digit = (int)(value & 7);

                            value >>= 3;
                            buf[n_buf++] = (char)(digit + '0');
                        }
                        break;
                    case 10:
                        if ((value >> 32) == 0) {
                            u32 v = (u32)value;

                            while (v) {
                                u32 r = v / 10;
                                int digit = (int)(v - r * 10);

                                v = r;
                                buf[n_buf++] = (char)(digit + '0');
                            }
                        } else {
                            while (value) {
                                u64 r = value / 10;
                                int digit = (int)(value - r * 10);

                                value = r;
                                buf[n_buf++] = (char)(digit + '0');
                            }
                        }
                        break;
                    case 16:
                        while (value != 0) {
                            int digit = (int)(value & 0xf);

                            value >>= 4;
                            buf[n_buf++] = (char)((digit < 10) ? (digit + '0') : (digit + hex));
                        }
                        break;
                    }
                    if (n_prefix > 0 && prefix[0] == '0') {
                        n_prefix = 0;
                        buf[n_buf++] = '0';
                    }

                    n_pad = precision - n_buf;
                    if (flag & STDi_FLAG_ZERO) {
                        if (n_pad < width - n_buf - n_prefix) {
                            n_pad = width - n_buf - n_prefix;
                        }
                    }
                    if (n_pad > 0) {
                        width -= n_pad;
                    }
                    width -= n_prefix + n_buf;

                    if (!(flag & STDi_FLAG_MINUS)) {
                        string_fill_char(&str, ' ', width);
                    }
                    while (n_prefix > 0) {
                        string_put_char(&str, prefix[--n_prefix]);
                    }
                    string_fill_char(&str, '0', n_pad);
                    while (n_buf > 0) {
                        string_put_char(&str, buf[--n_buf]);
                    }
                    if (flag & STDi_FLAG_MINUS) {
                        string_fill_char(&str, ' ', width);
                    }
                    ++s;
                }
                break;
            }
        }
    }

    if (str.len > 0) {
        *str.cur = '\0';
    } else if (len > 0) {
        str.base[len - 1] = '\0';
    }
    return str.cur - str.base;
}
