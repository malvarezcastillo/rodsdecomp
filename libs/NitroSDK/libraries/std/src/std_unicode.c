#include <nitro.h>
#include <limits.h>
#include "include/sjis2unicode.h"

STDResult STD_ConvertStringSjisToUnicode (u16 * dst, int * dst_len,
                                         const char * src, int * src_len,
                                         STDConvertUnicodeCallback callback) {
    STDResult result = STD_RESULT_SUCCESS;
    int in, out;
    int max_in, max_out;

    if (!src) {
        return STD_RESULT_INVALID_PARAM;
    }

    in = 0;
    out = 0;
    max_in = src_len && *src_len >= 0 ? *src_len : INT_MAX;
    max_out = dst && dst_len && *dst_len >= 0 ? *dst_len : INT_MAX;

    while (out < max_out && in < max_in) {
        u16 buffer[4];
        int ndst = 0, nsrc;
        u8 c = (u8)src[in];

        if (c == 0) {
            break;
        }
        if (c <= 0x7E) {
            buffer[0] = c;
            nsrc = 1;
            ndst = 1;
        } else if (c >= 0xA1 && c <= 0xDF) {
            buffer[0] = c + 0xFEC0;
            nsrc = 1;
            ndst = 1;
        } else if (STD_IsSjisCharacter(&src[in])) {
            nsrc = 2;
            if (in + nsrc <= max_in) {
                int trail = (u8)src[in + 1];
                int row = c - (0x81 + (c >= 0xE0 ? 0x40 : 0));
                buffer[0] = sjis2unicode_array[row * 0xC0 + trail - 0x40];
                ndst = buffer[0] != 0;
            }
        }

        if (ndst == 0) {
            if (!callback) {
                result = STD_RESULT_CONVERSION_FAILED;
            } else {
                nsrc = max_in - in;
                ndst = 4;
                result = callback(buffer, &ndst, src + in, &nsrc);
            }
            if (result != STD_RESULT_SUCCESS) {
                break;
            }
        }
        if (in + nsrc > max_in || out + ndst > max_out) {
            break;
        }
        if (dst) {
            int i;
            for (i = 0; i < ndst; i++) {
                u8 * p = (u8 *)&dst[out + i];
                u16 ch = buffer[i];
                p[0] = (u8)ch;
                p[1] = (u8)(ch >> 8);
            }
        }
        out += ndst;
        in += nsrc;
    }

    if (src_len) {
        *src_len = in;
    }
    if (dst_len) {
        *dst_len = out;
    }
    return result;
}
