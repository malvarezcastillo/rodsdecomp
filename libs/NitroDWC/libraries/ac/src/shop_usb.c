#include <nitro.h>
#include <string.h>
#include <ac/dwc_ac_private.h>

#define WEP_KEY_SIZE 13
#define DECODED_SIZE 24

static const u8 sAcUsbSubstitution[16] = {10, 13, 14, 8, 9, 3, 6, 0, 12, 5, 2, 7, 11, 1, 15, 4};
static const char *sAcShopXorKey1 = "952uybjnpmu903bia@bk5m[-";
static const char *sAcShopXorKey2 = "38g6zxjk20gvmv]6^=j&%vY1";
static const u8 sAcUsbByteOrder[WEP_KEY_SIZE] = {5, 1, 12, 4, 2, 3, 10, 0, 11, 7, 9, 8, 6};
static const char *sAcUsbXorKey1 = "gwi'6&fs=0Nf~";
static const char *sAcUsbXorKey2 = "%(egEr)ag(s&m";

static void DWCi_AC_DecodeShopSsid(const u8 *ssid, u8 *data);
static void DWCi_AC_MakeShopWepKey(const u8 *data, u8 *key);
static void DWCi_AC_MakeUsbWepKey(const u8 *id, u8 *key);
static int DWCi_AC_DecodeBase64Char(u8 c);
static int DWCi_AC_DecodeBase64(const u8 *src, u8 *dest, u32 srcSize, u32 destSize);

BOOL DWCi_AC_IsShopSsid(const u8 *ssid) {
    u8 data[DECODED_SIZE];

    DWCi_AC_DecodeShopSsid(ssid, data);
    return memcmp(data, "NDWCSHAP", 8) == 0 ? TRUE : FALSE;
}

void DWCi_AC_GetShopWepKey(const u8 *ssid, u8 *key) {
    u8 data[DECODED_SIZE];

    DWCi_AC_DecodeShopSsid(ssid, data);
    DWCi_AC_MakeShopWepKey(data, key);
}

void DWCi_AC_GetShopApSpotInfo(const u8 *ssid, char *apSpotInfo) {
    u8 data[DECODED_SIZE];

    DWCi_AC_DecodeShopSsid(ssid, data);
    if (memcmp(data, "NDWCSHAP", 8) != 0) {
        return;
    }
    MI_CpuCopy8(&data[8], apSpotInfo, 10);
}

BOOL DWCi_AC_IsUsbSsid(const u8 *ssid) {
    return memcmp(ssid, "NWCUSBAP", 8) == 0 ? TRUE : FALSE;
}

void DWCi_AC_GetUsbWepKey(const u8 *ssid, u8 *key) {
    DWCi_AC_MakeUsbWepKey(&ssid[12], key);
}

static void DWCi_AC_DecodeShopSsid(const u8 *ssid, u8 *data) {
    u8 order[DECODED_SIZE] = {23, 20, 17, 13, 11, 6, 15, 14, 9, 21, 12, 4, 2, 1, 18, 16, 5, 3, 19, 10, 7, 8, 0, 22};
    u8 unused[3] = {'a', 'a', 'a'}; // Never read, but its value is in the ROM
    int i;

    DWCi_AC_DecodeBase64(ssid, data, WCM_ESSID_SIZE, DECODED_SIZE);

    for (i = 0; i < DECODED_SIZE; i++) {
        data[i] ^= sAcShopXorKey1[i];
    }

    for (i = 0; i < DECODED_SIZE; i++) {
        u8 last = i;
        u8 index = last;
        u8 value = data[i];

        while (order[last] != 0xff) {
            u8 *entry = &order[index];
            u8 tmp;

            index = *entry;
            tmp = data[index];
            data[order[last]] = value;
            *entry = 0xff;
            last = index;
            value = tmp;
        }
    }

    for (i = 0; i < DECODED_SIZE; i++) {
        data[i] ^= sAcShopXorKey2[i];
    }
}

static void DWCi_AC_MakeShopWepKey(const u8 *data, u8 *key) {
    DGTHash1Context context;
    u8 digest[DGT_HASH_DIGEST_SIZE_MAX];

    DGT_Hash1Reset(&context);
    DGT_Hash1SetSource(&context, data, DECODED_SIZE);
    DGT_Hash1GetDigest_R(digest, &context);
    MI_CpuCopy8(&digest[3], key, WEP_KEY_SIZE);
}

static void DWCi_AC_MakeUsbWepKey(const u8 *id, u8 *key) {
    int i;
    u8 tmp[WEP_KEY_SIZE];

    for (i = 0; i < WEP_KEY_SIZE; i++) {
        key[i] = id[i] ^ id[WEP_KEY_SIZE + i % 7];
    }
    for (i = 0; i < 7; i++) {
        key[i + 3] ^= id[WEP_KEY_SIZE + i];
    }
    for (i = 0; i < WEP_KEY_SIZE; i++) {
        key[i] ^= sAcUsbXorKey1[i];
    }

    MI_CpuCopy8(key, tmp, WEP_KEY_SIZE);
    for (i = 0; i < WEP_KEY_SIZE; i++) {
        key[sAcUsbByteOrder[i]] = tmp[i];
    }

    for (i = 0; i < WEP_KEY_SIZE; i++) {
        key[i] ^= sAcUsbXorKey2[i];
    }
    for (i = 0; i < WEP_KEY_SIZE; i++) {
        key[i] = (sAcUsbSubstitution[(key[i] >> 4) & 0xf] << 4) | sAcUsbSubstitution[key[i] & 0xf];
    }
    for (i = 0; i < 3; i++) {
        key[i] ^= key[i + 6];
        key[i + 3] ^= key[i + 9];
        key[i + 6] ^= key[i + 3];
        key[i + 9] ^= key[i];
        key[12] ^= key[i];
    }
}

static int DWCi_AC_DecodeBase64Char(u8 c) {
    if (c >= 'A' && c <= 'Z') {
        return c - 'A';
    }
    if (c >= 'a' && c <= 'z') {
        return (u32)(c - 'a') + 26;
    }
    if (c >= '0' && c <= '9') {
        return (u32)(c - '0') + 52;
    }
    if (c == '+') {
        return 62;
    }
    if (c == '/') {
        return 63;
    }
    if (c == '=') {
        return 0;
    }
    return -1;
}

static int DWCi_AC_DecodeBase64(const u8 *src, u8 *dest, u32 srcSize, u32 destSize) {
    int rest;
    int blocks;
    u32 size;
    u32 bits;
    int i;
    int j;

    size = srcSize * 3 / 4;
    if (destSize >= size) {
        rest = srcSize % 4;
        blocks = srcSize - rest;
    } else {
        return -1;
    }

    for (i = 0; i < blocks; i += 4) {
        u32 value;

        bits = 0;
        for (j = 0; j < 4; j++) {
            bits |= DWCi_AC_DecodeBase64Char(src[i + j]) << ((3 - j) * 6);
        }
        value = bits;
        for (j = 0; j < 3; j++) {
            dest[i / 4 * 3 + j] = ((u8 *)&value)[2 - j];
        }
    }

    if (rest != 0) {
        u32 value = 0;

        bits = 0;
        for (j = 0; j < rest; j++) {
            bits |= DWCi_AC_DecodeBase64Char(src[blocks + j]) << ((3 - j) * 6);
            value |= bits;
        }
        for (j = 0; j < rest; j++) {
            dest[blocks * 3 / 4 + j] = ((u8 *)&value)[2 - j];
        }
    }
    return size;
}
