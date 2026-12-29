#include <util_private.h>

// Length of a string that may fill its buffer
int func_ov062_0219a6fc(const u8 *str, int max) {
    int i;

    for (i = 0; i < max; i++) {
        if (str[i] == 0) {
            break;
        }
    }
    return i;
}

// Copies ASCII text to UTF-16
int func_ov062_0219a728(u16 *dest, const u8 *src, int size) {
    int i;

    for (i = 0; i < size - 1; i++) {
        if (src[i] == 0) {
            break;
        }
        dest[i] = src[i];
    }
    dest[i] = 0;
    return i;
}
