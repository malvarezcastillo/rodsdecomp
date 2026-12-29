#include <nitro.h>
#include <base/dwc_common.h>
#include <string.h>


int DWC_SetCommonKeyValueString(const char *key, const char *value, char *string, char separator) {
    OS_SNPrintf(string, DWC_COMMONSTR_MAX_KEY_VALUE_LEN, "%c%s%c%s", separator, key, separator, value);

    return (int)strlen(string);
}

int DWC_AddCommonKeyValueString(const char *key, const char *value, char *string, char separator) {
    char *end;

    end = strchr(string, '\0');
    DWC_SetCommonKeyValueString(key, value, end, separator);

    return (int)strlen(string);
}

int DWC_GetCommonValueString(const char *key, char *value, const char *string, char separator) {
    const char *begin;
    const char *end;
    int len;

    if (value == NULL) {
        return -1;
    }

    begin = strchr(string, separator);

    if (begin == NULL) {
        return -1;
    }

    while (TRUE) {
        if ((strncmp(begin + 1, key, strlen(key)) == 0) && (*(begin + strlen(key) + 1) == separator)) {
            break;
        }

        end = strchr(begin + 1, separator);

        if (end == NULL) {
            return -1;
        }

        begin = strchr(end + 1, separator);

        if (begin == NULL) {
            return -1;
        }
    }

    begin = strchr(begin + 1, separator);

    if (begin == NULL) {
        return -1;
    }

    end = strchr(begin + 1, separator);

    if (end != NULL) {
        len = end - (begin + 1);
    }
    else {
        len = (int)strlen(begin + 1);
    }

    strncpy(value, begin + 1, (u32)len);
    value[len] = '\0';

    return len;
}

u32 DWCi_GetMathRand32(u32 max) {
    static MATHRandContext32 randContext = { 0, 0, 0 };

    if ((randContext.x == 0) && (randContext.mul == 0) && (randContext.add == 0)) {
        u64 seed;

        OS_GetMacAddress((u8 *)&seed);
        seed = ((seed >> 24) & 0xffffff) | (OS_GetTick() << 24);
        MATH_InitRand32(&randContext, seed);
    }

    return MATH_Rand32(&randContext, max);
}

u32 DWCi_WStrLen(const u16 *str) {
    u32 len = 0;

    while (str[len] != L'\0') {
        len++;
    }

    return len;
}
