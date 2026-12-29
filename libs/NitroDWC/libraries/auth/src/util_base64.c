#include <auth/util_base64.h>


static const char *data_ov062_021ca584 = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789.-";


int DWC_Auth_Base64Encode(const char *src, const unsigned long srclen, char *dst, const unsigned long dstlen) {
    unsigned long len;
    int num;
    const char *end;
    char *out;
    int rest;
    int bits;
    u8 buf[3];

    len = (srclen / 3) * 4 + ((srclen % 3) ? 4 : 0);

    if (dst == NULL) {
        return (int)len;
    }

    if (dstlen < len) {
        return -1;
    }

    end = src + srclen;
    out = dst;

    while (src != end) {
        rest = end - src;
        bits = rest * 8;
        num = bits / 6 + ((bits % 6) ? 1 : 0);

        if (rest >= 3) {
            rest = 3;
        }

        MI_CpuClear8(buf, sizeof(buf));
        MI_CpuCopy8(src, buf, (u32)rest);

        out[0] = data_ov062_021ca584[buf[0] >> 2];
        if (num < 2) {
            out[1] = '*';
        }
        else {
            out[1] = data_ov062_021ca584[((buf[0] << 4) & 0x3f) | (buf[1] >> 4)];
        }

        if (num < 3) {
            out[2] = '*';
        }
        else {
            out[2] = data_ov062_021ca584[((buf[1] << 2) & 0x3f) | (buf[2] >> 6)];
        }

        if (num < 4) {
            out[3] = '*';
        }
        else {
            out[3] = data_ov062_021ca584[buf[2] & 0x3f];
        }


        src += rest;
        out += 4;
    }

    return out - dst;
}

int DWC_Auth_Base64Decode(const char *src, const unsigned long srclen, char *dst, const unsigned long dstlen) {
    int len;
    int bits;
    int i;
    int num;
    char *out;
    char buf[4];

    if (srclen % 4) {
        return -1;
    }

    bits = 0;

    for (i = 0; i < srclen; i++) {
        if (src[i] != '*') {
            bits += 6;
        }
    }

    len = bits / 8;

    if (dst == NULL) {
        return len;
    }

    if (dstlen < len) {
        return -1;
    }

    if (srclen == 0) {
        return 0;
    }

    out = dst;

    do {
        for (i = 0; i < 4; i++) {
            if ((src[i] >= 'A') && (src[i] <= 'Z')) {
                buf[i] = (char)(src[i] - 'A');
            }
            else if ((src[i] >= 'a') && (src[i] <= 'z')) {
                buf[i] = (char)(src[i] - 'a' + 26);
            }
            else if ((src[i] >= '0') && (src[i] <= '9')) {
                buf[i] = (char)(src[i] - '0' + 52);
            }
            else if (src[i] == '.') {
                buf[i] = 62;
            }
            else if (src[i] == '-') {
                buf[i] = 63;
            }
            else {
                buf[i] = 0;
            }
        }

        src += 4;

        out[0] = (char)((buf[0] << 2) | (buf[1] >> 4));

        num = out + 1 - dst;

        if (num >= len) {
            break;
        }

        out[1] = (char)((buf[1] << 4) | (buf[2] >> 2));

        num = out + 2 - dst;

        if (num >= len) {
            break;
        }

        out[2] = (char)((buf[2] << 6) | buf[3]);
        out += 3;
        num = out - dst;
    } while (num < len);

    return num;
}
