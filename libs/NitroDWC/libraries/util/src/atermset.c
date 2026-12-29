#include <util_private.h>

#include <nitroWiFi.h>
#include <string.h>

#pragma thumb on

#define ATERM_PORT 58881
#define ATERM_AP_WORK_SIZE(n) (0x2490 + WCM_APLIST_BLOCK_SIZE * (n))
#define ATERM_EVENT_COUNT 4

enum { AP_OFF, AP_INITIALIZED, AP_CLEANUP, AP_IDLE, AP_WAIT_IDLE, AP_SEARCHING, AP_SEARCH, AP_CONNECTED, AP_CONNECT };

enum {
    ATERM_SCAN = 1,
    ATERM_CONNECT,
    ATERM_BIND,
    ATERM_WAIT_FOR_OFFER,
    ATERM_SEND_REPLY,
    ATERM_WAIT_FOR_CHALLENGE,
    ATERM_SEND_CHALLENGE,
    ATERM_WAIT_FOR_PROFILE,
    ATERM_SEND_ACK,
    ATERM_FINISH
};

typedef struct AtermKey {
    int format;
    int unk_04;
    char data[32];
} AtermKey;

typedef struct AtermProfile {
    u8 unk_00[0x100];
    char ssid[32];
    u8 unk_120[12];
    int security;
    int keyIndex;
    u8 unk_134[40];
    AtermKey keys[4];
    char passphrase[72];
    u8 unk_244[16];
} AtermProfile; // size: 0x254

typedef struct AccessPoint {
    u32 length;
    char ssid[36];
    u8 bssid[6];
    u16 privacy;
} AccessPoint; // size: 0x30

typedef struct Scan {
    u32 count;
    AccessPoint aps[1];
} Scan;

typedef struct AtermOptions {
    BOOL formatMac;
    u32 stackSize;
    u32 deadline;
    int capacity;
} AtermOptions;

typedef struct Md5Context {
    u32 state[4];
    u32 count[2];
    u8 buffer[64];
} Md5Context;

static void *func_ov062_0217c388(u32 name, s32 size);
static void func_ov062_0217c3b8(u32 name, void *memory, s32 size);

static u8 sAccepted;
static WMBssDesc *sTarget;
static u32 sConnectOptions;
static void *sWork;
static BOOL sSendMac;
static u8 *sStack;
static BOOL sThreadStarted;
static void (*sReport)(const UtilRakuStatus *);
static UtilAllocFunc sAlloc;
static int sStarted;
static void *sWep;
static BOOL sConnected;
static int sSelected;
static int sState;
static WMBssDesc *sList;
static WCMConfig *sConfig;
static UtilApCallback sCallback;
static UtilFreeFunc sFree;
static int sStep;
static BOOL sCancel;
static void *sBssidPtr;
static int sPayloadSize;
static int sStatus;
static int sPacketSize;
static BOOL sSocketActive;
static void *sSsidPtr;
static void *sApWork;
static int sRead;
static int sWrite;
static u32 sSearchOptions;
static int sCapacity;
static void *sApBuffer;
static int sThreadResult;
static int sEvents[ATERM_EVENT_COUNT];
static OSMutex sMutex;

static OSThread sThread;
static UtilRakuConfig sResult;
static AtermProfile sProfile;
static u8 sBssid[WCM_BSSID_SIZE];
static u8 sTargetMac[6];
static u8 sMac[6];
static u8 sKey[16];
static u8 sSsid[WCM_ESSID_SIZE];
static u8 sSessionKey[32];
static char sTargetSsid[36];
static u8 sPacket[2048];
static u8 sPayload[2048];

// Each payload starts with an eight-byte header followed by aligned fields.
static u8 *sFields = sPayload + 8;
static AtermOptions sOptions = {TRUE, 2048, -1, 64};
static SOCConfig sSoc = {SOC_VENDOR_NINTENDO,
                         SOC_VERSION,
                         func_ov062_0217c388,
                         func_ov062_0217c3b8,
                         0,
                         {0xb000a8c0},
                         {0x00ffffff},
                         {0xc800a8c0},
                         {0x2000a8c0},
                         {0},
                         4096,
                         4096,
                         0,
                         0,
                         0,
                         NULL,
                         NULL,
                         NULL,
                         "NINTENDO-DS",
                         4};
static char sDefaultSsid[] = "******";
static u8 sPadding[64] = {0x80};

static inline void Notify(int event) {
    if (sCallback) {
        sCallback(event, NULL);
    }
}

// AES uses the same byte substitutions for all four rotations of each column.
#define AES_SBOX(X)                                                                                                    \
    X(0x63U), X(0x7cU), X(0x77U), X(0x7bU), X(0xf2U), X(0x6bU), X(0x6fU), X(0xc5U), X(0x30U), X(0x01U), X(0x67U),      \
        X(0x2bU), X(0xfeU), X(0xd7U), X(0xabU), X(0x76U), X(0xcaU), X(0x82U), X(0xc9U), X(0x7dU), X(0xfaU), X(0x59U),  \
        X(0x47U), X(0xf0U), X(0xadU), X(0xd4U), X(0xa2U), X(0xafU), X(0x9cU), X(0xa4U), X(0x72U), X(0xc0U), X(0xb7U),  \
        X(0xfdU), X(0x93U), X(0x26U), X(0x36U), X(0x3fU), X(0xf7U), X(0xccU), X(0x34U), X(0xa5U), X(0xe5U), X(0xf1U),  \
        X(0x71U), X(0xd8U), X(0x31U), X(0x15U), X(0x04U), X(0xc7U), X(0x23U), X(0xc3U), X(0x18U), X(0x96U), X(0x05U),  \
        X(0x9aU), X(0x07U), X(0x12U), X(0x80U), X(0xe2U), X(0xebU), X(0x27U), X(0xb2U), X(0x75U), X(0x09U), X(0x83U),  \
        X(0x2cU), X(0x1aU), X(0x1bU), X(0x6eU), X(0x5aU), X(0xa0U), X(0x52U), X(0x3bU), X(0xd6U), X(0xb3U), X(0x29U),  \
        X(0xe3U), X(0x2fU), X(0x84U), X(0x53U), X(0xd1U), X(0x00U), X(0xedU), X(0x20U), X(0xfcU), X(0xb1U), X(0x5bU),  \
        X(0x6aU), X(0xcbU), X(0xbeU), X(0x39U), X(0x4aU), X(0x4cU), X(0x58U), X(0xcfU), X(0xd0U), X(0xefU), X(0xaaU),  \
        X(0xfbU), X(0x43U), X(0x4dU), X(0x33U), X(0x85U), X(0x45U), X(0xf9U), X(0x02U), X(0x7fU), X(0x50U), X(0x3cU),  \
        X(0x9fU), X(0xa8U), X(0x51U), X(0xa3U), X(0x40U), X(0x8fU), X(0x92U), X(0x9dU), X(0x38U), X(0xf5U), X(0xbcU),  \
        X(0xb6U), X(0xdaU), X(0x21U), X(0x10U), X(0xffU), X(0xf3U), X(0xd2U), X(0xcdU), X(0x0cU), X(0x13U), X(0xecU),  \
        X(0x5fU), X(0x97U), X(0x44U), X(0x17U), X(0xc4U), X(0xa7U), X(0x7eU), X(0x3dU), X(0x64U), X(0x5dU), X(0x19U),  \
        X(0x73U), X(0x60U), X(0x81U), X(0x4fU), X(0xdcU), X(0x22U), X(0x2aU), X(0x90U), X(0x88U), X(0x46U), X(0xeeU),  \
        X(0xb8U), X(0x14U), X(0xdeU), X(0x5eU), X(0x0bU), X(0xdbU), X(0xe0U), X(0x32U), X(0x3aU), X(0x0aU), X(0x49U),  \
        X(0x06U), X(0x24U), X(0x5cU), X(0xc2U), X(0xd3U), X(0xacU), X(0x62U), X(0x91U), X(0x95U), X(0xe4U), X(0x79U),  \
        X(0xe7U), X(0xc8U), X(0x37U), X(0x6dU), X(0x8dU), X(0xd5U), X(0x4eU), X(0xa9U), X(0x6cU), X(0x56U), X(0xf4U),  \
        X(0xeaU), X(0x65U), X(0x7aU), X(0xaeU), X(0x08U), X(0xbaU), X(0x78U), X(0x25U), X(0x2eU), X(0x1cU), X(0xa6U),  \
        X(0xb4U), X(0xc6U), X(0xe8U), X(0xddU), X(0x74U), X(0x1fU), X(0x4bU), X(0xbdU), X(0x8bU), X(0x8aU), X(0x70U),  \
        X(0x3eU), X(0xb5U), X(0x66U), X(0x48U), X(0x03U), X(0xf6U), X(0x0eU), X(0x61U), X(0x35U), X(0x57U), X(0xb9U),  \
        X(0x86U), X(0xc1U), X(0x1dU), X(0x9eU), X(0xe1U), X(0xf8U), X(0x98U), X(0x11U), X(0x69U), X(0xd9U), X(0x8eU),  \
        X(0x94U), X(0x9bU), X(0x1eU), X(0x87U), X(0xe9U), X(0xceU), X(0x55U), X(0x28U), X(0xdfU), X(0x8cU), X(0xa1U),  \
        X(0x89U), X(0x0dU), X(0xbfU), X(0xe6U), X(0x42U), X(0x68U), X(0x41U), X(0x99U), X(0x2dU), X(0x0fU), X(0xb0U),  \
        X(0x54U), X(0xbbU), X(0x16U)
#define AES_INV_SBOX(X)                                                                                                \
    X(0x52U), X(0x09U), X(0x6aU), X(0xd5U), X(0x30U), X(0x36U), X(0xa5U), X(0x38U), X(0xbfU), X(0x40U), X(0xa3U),      \
        X(0x9eU), X(0x81U), X(0xf3U), X(0xd7U), X(0xfbU), X(0x7cU), X(0xe3U), X(0x39U), X(0x82U), X(0x9bU), X(0x2fU),  \
        X(0xffU), X(0x87U), X(0x34U), X(0x8eU), X(0x43U), X(0x44U), X(0xc4U), X(0xdeU), X(0xe9U), X(0xcbU), X(0x54U),  \
        X(0x7bU), X(0x94U), X(0x32U), X(0xa6U), X(0xc2U), X(0x23U), X(0x3dU), X(0xeeU), X(0x4cU), X(0x95U), X(0x0bU),  \
        X(0x42U), X(0xfaU), X(0xc3U), X(0x4eU), X(0x08U), X(0x2eU), X(0xa1U), X(0x66U), X(0x28U), X(0xd9U), X(0x24U),  \
        X(0xb2U), X(0x76U), X(0x5bU), X(0xa2U), X(0x49U), X(0x6dU), X(0x8bU), X(0xd1U), X(0x25U), X(0x72U), X(0xf8U),  \
        X(0xf6U), X(0x64U), X(0x86U), X(0x68U), X(0x98U), X(0x16U), X(0xd4U), X(0xa4U), X(0x5cU), X(0xccU), X(0x5dU),  \
        X(0x65U), X(0xb6U), X(0x92U), X(0x6cU), X(0x70U), X(0x48U), X(0x50U), X(0xfdU), X(0xedU), X(0xb9U), X(0xdaU),  \
        X(0x5eU), X(0x15U), X(0x46U), X(0x57U), X(0xa7U), X(0x8dU), X(0x9dU), X(0x84U), X(0x90U), X(0xd8U), X(0xabU),  \
        X(0x00U), X(0x8cU), X(0xbcU), X(0xd3U), X(0x0aU), X(0xf7U), X(0xe4U), X(0x58U), X(0x05U), X(0xb8U), X(0xb3U),  \
        X(0x45U), X(0x06U), X(0xd0U), X(0x2cU), X(0x1eU), X(0x8fU), X(0xcaU), X(0x3fU), X(0x0fU), X(0x02U), X(0xc1U),  \
        X(0xafU), X(0xbdU), X(0x03U), X(0x01U), X(0x13U), X(0x8aU), X(0x6bU), X(0x3aU), X(0x91U), X(0x11U), X(0x41U),  \
        X(0x4fU), X(0x67U), X(0xdcU), X(0xeaU), X(0x97U), X(0xf2U), X(0xcfU), X(0xceU), X(0xf0U), X(0xb4U), X(0xe6U),  \
        X(0x73U), X(0x96U), X(0xacU), X(0x74U), X(0x22U), X(0xe7U), X(0xadU), X(0x35U), X(0x85U), X(0xe2U), X(0xf9U),  \
        X(0x37U), X(0xe8U), X(0x1cU), X(0x75U), X(0xdfU), X(0x6eU), X(0x47U), X(0xf1U), X(0x1aU), X(0x71U), X(0x1dU),  \
        X(0x29U), X(0xc5U), X(0x89U), X(0x6fU), X(0xb7U), X(0x62U), X(0x0eU), X(0xaaU), X(0x18U), X(0xbeU), X(0x1bU),  \
        X(0xfcU), X(0x56U), X(0x3eU), X(0x4bU), X(0xc6U), X(0xd2U), X(0x79U), X(0x20U), X(0x9aU), X(0xdbU), X(0xc0U),  \
        X(0xfeU), X(0x78U), X(0xcdU), X(0x5aU), X(0xf4U), X(0x1fU), X(0xddU), X(0xa8U), X(0x33U), X(0x88U), X(0x07U),  \
        X(0xc7U), X(0x31U), X(0xb1U), X(0x12U), X(0x10U), X(0x59U), X(0x27U), X(0x80U), X(0xecU), X(0x5fU), X(0x60U),  \
        X(0x51U), X(0x7fU), X(0xa9U), X(0x19U), X(0xb5U), X(0x4aU), X(0x0dU), X(0x2dU), X(0xe5U), X(0x7aU), X(0x9fU),  \
        X(0x93U), X(0xc9U), X(0x9cU), X(0xefU), X(0xa0U), X(0xe0U), X(0x3bU), X(0x4dU), X(0xaeU), X(0x2aU), X(0xf5U),  \
        X(0xb0U), X(0xc8U), X(0xebU), X(0xbbU), X(0x3cU), X(0x83U), X(0x53U), X(0x99U), X(0x61U), X(0x17U), X(0x2bU),  \
        X(0x04U), X(0x7eU), X(0xbaU), X(0x77U), X(0xd6U), X(0x26U), X(0xe1U), X(0x69U), X(0x14U), X(0x63U), X(0x55U),  \
        X(0x21U), X(0x0cU), X(0x7dU)

#define AES_DOUBLE(x) (((x) << 1) ^ (((x) & 0x80) ? 0x11b : 0))
#define AES_X4(x) AES_DOUBLE(AES_DOUBLE(x))
#define AES_X8(x) AES_DOUBLE(AES_X4(x))
#define AES_WORD(a, b, c, d) (((a) << 24) | ((b) << 16) | ((c) << 8) | (d))
#define TE0(x) AES_WORD(AES_DOUBLE(x), x, x, AES_DOUBLE(x) ^ x)
#define TE1(x) AES_WORD(AES_DOUBLE(x) ^ x, AES_DOUBLE(x), x, x)
#define TE2(x) AES_WORD(x, AES_DOUBLE(x) ^ x, AES_DOUBLE(x), x)
#define TE3(x) AES_WORD(x, x, AES_DOUBLE(x) ^ x, AES_DOUBLE(x))
#define TD0(x)                                                                                                         \
    AES_WORD(AES_X8(x) ^ AES_X4(x) ^ AES_DOUBLE(x), AES_X8(x) ^ x, AES_X8(x) ^ AES_X4(x) ^ x,                          \
             AES_X8(x) ^ AES_DOUBLE(x) ^ x)
#define TD1(x)                                                                                                         \
    AES_WORD(AES_X8(x) ^ AES_DOUBLE(x) ^ x, AES_X8(x) ^ AES_X4(x) ^ AES_DOUBLE(x), AES_X8(x) ^ x,                      \
             AES_X8(x) ^ AES_X4(x) ^ x)
#define TD2(x)                                                                                                         \
    AES_WORD(AES_X8(x) ^ AES_X4(x) ^ x, AES_X8(x) ^ AES_DOUBLE(x) ^ x, AES_X8(x) ^ AES_X4(x) ^ AES_DOUBLE(x),          \
             AES_X8(x) ^ x)
#define TD3(x)                                                                                                         \
    AES_WORD(AES_X8(x) ^ x, AES_X8(x) ^ AES_X4(x) ^ x, AES_X8(x) ^ AES_DOUBLE(x) ^ x,                                  \
             AES_X8(x) ^ AES_X4(x) ^ AES_DOUBLE(x))

#define T4(x) ((x) * 0x01010101U)
static const u32 sRoundConstants[10] = {0x01000000, 0x02000000, 0x04000000, 0x08000000, 0x10000000,
                                        0x20000000, 0x40000000, 0x80000000, 0x1b000000, 0x36000000};
static const u32 sTd2[256] = {AES_INV_SBOX(TD2)};
static const u32 sTd3[256] = {AES_INV_SBOX(TD3)};
static const u32 sTd4[256] = {AES_INV_SBOX(T4)};
static const u32 sTe0[256] = {AES_SBOX(TE0)};
static const u32 sTe1[256] = {AES_SBOX(TE1)};
static const u32 sTe2[256] = {AES_SBOX(TE2)};
static const u32 sTe3[256] = {AES_SBOX(TE3)};
static const u32 sTe4[256] = {AES_SBOX(T4)};
static const u32 sTd0[256] = {AES_INV_SBOX(TD0)};
static const u32 sTd1[256] = {AES_INV_SBOX(TD1)};

#define READ_WORD(p) (((u32)(p)[0] << 24) ^ ((u32)(p)[1] << 16) ^ ((u32)(p)[2] << 8) ^ (p)[3])
#define WRITE_WORD(p, v)                                                                                               \
    do {                                                                                                               \
        (p)[0] = (u8)((v) >> 24);                                                                                      \
        (p)[1] = (u8)((v) >> 16);                                                                                      \
        (p)[2] = (u8)((v) >> 8);                                                                                       \
        (p)[3] = (u8)(v);                                                                                              \
    } while (0)

static inline u64 SwapCounter(u64 value) {
    return ((value & 0x00000000000000ffULL) << 56) | ((value & 0x000000000000ff00ULL) << 40) |
           ((value & 0x0000000000ff0000ULL) << 24) | ((value & 0x00000000ff000000ULL) << 8) |
           ((value & 0x000000ff00000000ULL) >> 8) | ((value & 0x0000ff0000000000ULL) >> 24) |
           ((value & 0x00ff000000000000ULL) >> 40) | ((value & 0xff00000000000000ULL) >> 56);
}

#define MD5_F(x, y, z) (((x) & (y)) | (~(x) & (z)))
#define MD5_G(x, y, z) (((x) & (z)) | ((y) & ~(z)))
#define MD5_H(x, y, z) ((x) ^ (y) ^ (z))
#define MD5_I(x, y, z) ((y) ^ ((x) | ~(z)))
#define MD5_STEP(f, a, b, c, d, x, s, k)                                                                               \
    {                                                                                                                  \
        (a) += f(b, c, d) + (x) + (k);                                                                                 \
        (a) = ((a) << (s)) | ((a) >> (32 - (s)));                                                                      \
        (a) += (b);                                                                                                    \
    }

static void func_ov062_0217bd0c(WCMNotice *notice);
static BOOL func_ov062_0217c018(void);
static int func_ov062_0217c080(WMBssDesc *list, int capacity);
static BOOL func_ov062_0217c0c4(const u8 *bssid, const u8 *ssid, int length, u32 options);
static BOOL func_ov062_0217c1ac(void);
static BOOL func_ov062_0217c1e4(void);
static BOOL func_ov062_0217c23c(const WMBssDesc *target, const void *wep, u32 options);
static BOOL func_ov062_0217c2c0(UtilApCallback callback, void *buffer, u32 size);
static int func_ov062_0217c37c(void);
static void func_ov062_0217c3e0(void);
static int func_ov062_0217c408(void);
static void func_ov062_0217c440(int event, void *arg);
static void func_ov062_0217c470(void *arg);
static int func_ov062_0217c47c(int capacity);
static int func_ov062_0217c520(void);
static int func_ov062_0217c578(void);
static void func_ov062_0217c69c(void);
static BOOL func_ov062_0217c700(const Scan *current, const Scan *previous, int *index);
static int func_ov062_0217c8cc(void);
static int func_ov062_0217cb60(int socket, const SOCSockAddrIn *to, const u8 *local, const void *packet, int length);
static int func_ov062_0217cb78(int socket, const void *packet, int length);
static int func_ov062_0217cbb4(int socket, const SOCSockAddrIn *from, const void *packet, int length);
static u8 *func_ov062_0217cbc0(u8 *packet, int *command, int *length);
static u8 *func_ov062_0217cc30(u8 **pos, const u8 *end, int *type, int *length);
static u8 *func_ov062_0217cc80(u8 *payload, int *type, int *length);
static int func_ov062_0217ccb4(u8 *packet, int command, u8 *payload, int length, const u8 *key);
static u8 *func_ov062_0217cd78(u8 *out, int type, const void *data, int length);
static int func_ov062_0217cdd8(u8 *payload, int type, const void *data, int length);
static BOOL func_ov062_0217ce00(u8 *packet, BOOL *sendMac);
static int func_ov062_0217ced4(u8 *packet, int expected, u8 *payload, const u8 *key);
static int func_ov062_0217cf24(u8 *packet);
static BOOL func_ov062_0217cfc0(u8 *mac);
static BOOL func_ov062_0217cfcc(u8 *key, const SOCSockAddrIn *from);
static BOOL func_ov062_0217d0c8(u8 *payload);
static BOOL func_ov062_0217d29c(u8 *out, const char *hex, int length);
static int func_ov062_0217d350(void);
static int func_ov062_0217d4d8(void);
static void func_ov062_0217d8bc(void *arg);
static BOOL func_ov062_0217d8f4(u8 *out, const u8 *in, u32 size, const u8 *key, u32 keySize);
static BOOL func_ov062_0217daac(u8 *out, const u8 *in, u32 size, const u8 *key, u32 keySize);
static void func_ov062_0217dc64(const u8 *a, const u8 *b, u8 *out);
static int func_ov062_0217dcac(u32 *rk, const u8 *key, int bits);
static int func_ov062_0217df64(u32 *rk, const u8 *key, int bits);
static void func_ov062_0217e0f4(const u32 *rk, int rounds, const u8 *in, u8 *out);
static void func_ov062_0217e4b0(const u32 *rk, int rounds, const u8 *in, u8 *out);
static void func_ov062_0217e86c(Md5Context *ctx);
static void func_ov062_0217e894(Md5Context *ctx, const u8 *data, u32 size);
static void func_ov062_0217e90c(u8 *out, Md5Context *ctx);
static void func_ov062_0217e960(u32 *state, const u8 *block);
static void func_ov062_0217f1a8(u8 *out, const u32 *in, u32 size);
static void func_ov062_0217f1d4(u32 *out, const u8 *in, u32 size);
static void func_ov062_0217f200(u8 *out, const u8 *in, u32 size);
static void func_ov062_0217f218(void *out, int value, u32 size);
static void func_ov062_0217f230(u8 *out, const void *data, u32 size);
static u32 func_ov062_0217f258(void);
static void *func_ov062_0217f274(u32 count, u32 size);
static void func_ov062_0217f298(void *ptr);
static int func_ov062_0217f2a8(char *text, int byte);
static int func_ov062_0217f2dc(char *out, const s8 *mac);
static int func_ov062_0217f48c(UtilRakuStatus *status);
static void func_ov062_0217f4d8(void);

static void func_ov062_0217bd0c(WCMNotice *notice) {
    if (notice == NULL) {
        return;
    }
    switch (notice->notify) {
        case WCM_NOTIFY_STARTUP:
            if (notice->result == WCM_RESULT_SUCCESS) {
                if (sState == AP_WAIT_IDLE) {
                    sState = AP_IDLE;
                    Notify(6);
                } else if (sState == AP_SEARCH) {
                    if (WCM_SearchAsync(sBssidPtr, sSsidPtr, sSearchOptions) != WCM_RESULT_ACCEPT) {
                        sState = AP_IDLE;
                        Notify(2);
                    }
                }

                else if (sState == AP_CONNECT) {
                    if (WCM_ConnectAsync(sTarget, sWep, sConnectOptions) != WCM_RESULT_ACCEPT) {
                        sState = AP_IDLE;
                        Notify(2);
                    }
                }

            } else {
                sState = AP_INITIALIZED;
                Notify(2);
            }
            break;
        case WCM_NOTIFY_BEGIN_SEARCH:
            if (notice->result == WCM_RESULT_SUCCESS) {
                if (sState == AP_SEARCH) {
                    sState = AP_SEARCHING;
                    Notify(8);
                }
            } else {
                sState = AP_IDLE;
                Notify(9);
            }
            break;
        case WCM_NOTIFY_CONNECT:
            if (notice->result == WCM_RESULT_SUCCESS) {
                if (sState == AP_CONNECT) {
                    sState = AP_CONNECTED;
                    Notify(12);
                }
            } else {
                sState = AP_IDLE;
                Notify(13);
            }
            break;
        case WCM_NOTIFY_END_SEARCH:
            if (notice->result == WCM_RESULT_SUCCESS) {
                if (sState == AP_WAIT_IDLE) {
                    sState = AP_IDLE;
                    Notify(10);
                } else if (sState == AP_SEARCH) {
                    if (WCM_SearchAsync(sBssidPtr, sSsidPtr, sSearchOptions) != WCM_RESULT_ACCEPT) {
                        sState = AP_IDLE;
                        Notify(2);
                    }
                } else if (sState == AP_CLEANUP) {
                    if (WCM_CleanupAsync() != WCM_RESULT_ACCEPT) {
                        sState = AP_IDLE;
                        Notify(2);
                    }
                } else if (sState == AP_CONNECT) {
                    if (WCM_ConnectAsync(sTarget, sWep, sConnectOptions) != WCM_RESULT_ACCEPT) {
                        sState = AP_IDLE;
                        Notify(2);
                    }
                }

            } else {
                sState = AP_IDLE;
                Notify(11);
            }
            break;
        case WCM_NOTIFY_DISCONNECT:
            if (notice->result == WCM_RESULT_SUCCESS) {
                if (sState == AP_WAIT_IDLE) {
                    sState = AP_IDLE;
                    Notify(14);
                } else if (sState == AP_SEARCH) {
                    if (WCM_SearchAsync(sBssidPtr, sSsidPtr, sSearchOptions) != WCM_RESULT_ACCEPT) {
                        sState = AP_IDLE;
                        Notify(2);
                    }
                } else if (sState == AP_CLEANUP) {
                    if (WCM_CleanupAsync() != WCM_RESULT_ACCEPT) {
                        sState = AP_IDLE;
                        Notify(2);
                    }
                } else if (sState == AP_CONNECT) {
                    if (WCM_ConnectAsync(sTarget, sWep, sConnectOptions) != WCM_RESULT_ACCEPT) {
                        sState = AP_IDLE;
                        Notify(2);
                    }
                } else if (sState == AP_CONNECTED) {
                    sState = AP_IDLE;
                }
            } else {
                sState = AP_IDLE;
                Notify(15);
            }
            break;
        case WCM_NOTIFY_CLEANUP:
            if (notice->result == WCM_RESULT_SUCCESS) {
                if (sState == AP_CLEANUP) {
                    WCM_Finish();
                    sState = AP_OFF;
                    Notify(20);
                }
            } else {
                sState = AP_IDLE;
                Notify(2);
            }
            break;
        case WCM_NOTIFY_FOUND_AP:
            if (sState == AP_SEARCHING) {
                Notify(5);
            }
            break;
        case WCM_NOTIFY_SEARCH_AROUND:
            Notify(4);
            break;
        case WCM_NOTIFY_TERMINATE:
            sState = AP_OFF;
            Notify(3);
            break;
        case WCM_NOTIFY_COMMON:
        default:
            Notify(1);
            break;
    }
}

static BOOL func_ov062_0217c018(void) {
    switch (sState) {
        case AP_SEARCHING:
            if (WCM_SearchAsync(NULL, NULL, 0) != WCM_RESULT_ACCEPT) {
                return FALSE;
            }
            break;
        case AP_CONNECTED:
            if (WCM_DisconnectAsync() != WCM_RESULT_ACCEPT) {
                return FALSE;
            }
            break;
        case AP_INITIALIZED:
            if (WCM_StartupAsync(sConfig, func_ov062_0217bd0c) != WCM_RESULT_ACCEPT) {
                return FALSE;
            }
            break;
        case AP_OFF:
        case AP_CLEANUP:
        case AP_IDLE:
        case AP_WAIT_IDLE:
        case AP_SEARCH:
        case AP_CONNECT:
        default:
            return FALSE;
    }
    return TRUE;
}

static int func_ov062_0217c080(WMBssDesc *list, int capacity) {
    int i, count;
    WCM_LockApList(WCM_APLIST_LOCK);
    count = WCM_CountApList();
    if (count > 0) {
        for (i = 0; i < count; i++) {
            if (i >= capacity) {
                break;
            }
            MI_CpuCopy32(WCM_PointApList((u16)i), &list[i], sizeof(WMBssDesc));
        }
    }
    WCM_LockApList(WCM_APLIST_UNLOCK);
    return count;
}

static BOOL func_ov062_0217c0c4(const u8 *bssid, const u8 *ssid, int length, u32 options) {
    int i;
    OSIntrMode interrupts = OS_DisableInterrupts();
    sSearchOptions = options;
    sBssidPtr = sBssid;
    if (bssid) {
        for (i = 0; i < WCM_BSSID_SIZE; i++) {
            sBssid[i] = *bssid++;
        }

    } else {
        MI_CpuFill8(sBssid, 0xff, sizeof(sBssid));
        sBssidPtr = WCM_BSSID_ANY;
    }
    sSsidPtr = sSsid;
    if (ssid && length > 0 && length < WCM_ESSID_SIZE) {
        for (i = 0; i < length; i++) {
            sSsid[i] = *ssid++;
        }
        for (; i < WCM_ESSID_SIZE; i++) {
            sSsid[i] = 0;
        }

    } else {
        MI_CpuFill8(sSsid, 0xff, sizeof(sSsid));
        sSsidPtr = WCM_ESSID_ANY;
    }
    if (sState == AP_IDLE) {
        if (WCM_SearchAsync(sBssid, sSsidPtr, sSearchOptions) == WCM_RESULT_ACCEPT) {
            sState = AP_SEARCH;
            OS_RestoreInterrupts(interrupts);
            return TRUE;
        }
    } else if (func_ov062_0217c018() == TRUE) {
        sState = AP_SEARCH;
        OS_RestoreInterrupts(interrupts);
        return TRUE;
    }
    OS_RestoreInterrupts(interrupts);
    return FALSE;
}

static BOOL func_ov062_0217c1ac(void) {
    OSIntrMode interrupts = OS_DisableInterrupts();
    if (sState == AP_CONNECTED && WCM_DisconnectAsync() == WCM_RESULT_ACCEPT) {
        sState = AP_WAIT_IDLE;
        OS_RestoreInterrupts(interrupts);
        return TRUE;
    }
    OS_RestoreInterrupts(interrupts);
    return FALSE;
}

static BOOL func_ov062_0217c1e4(void) {
    OSIntrMode interrupts = OS_DisableInterrupts();
    if (sState == AP_IDLE) {
        if (WCM_CleanupAsync() != WCM_RESULT_ACCEPT) {
            OS_RestoreInterrupts(interrupts);
            return FALSE;
        }
        sState = AP_CLEANUP;
        OS_RestoreInterrupts(interrupts);
        return TRUE;
    }
    if (func_ov062_0217c018() == TRUE) {
        sState = AP_CLEANUP;
        OS_RestoreInterrupts(interrupts);
        return TRUE;
    }
    OS_RestoreInterrupts(interrupts);
    return FALSE;
}

static BOOL func_ov062_0217c23c(const WMBssDesc *target, const void *wep, u32 options) {
    OSIntrMode interrupts = OS_DisableInterrupts();
    sConnectOptions = options;
    if (wep) {
        MI_CpuCopy8(wep, sWep, 0x60);
    } else {
        MI_CpuClear8(sWep, 0x60);
    }
    MI_CpuCopy32(target, sTarget, sizeof(WMBssDesc));
    if (func_ov062_0217c018() == TRUE) {
        sState = AP_CONNECT;
        OS_RestoreInterrupts(interrupts);
        return TRUE;
    }
    if (sState == AP_IDLE && WCM_ConnectAsync(sTarget, sWep, sConnectOptions) == WCM_RESULT_ACCEPT) {
        sState = AP_CONNECT;
        OS_RestoreInterrupts(interrupts);
        return TRUE;
    }
    OS_RestoreInterrupts(interrupts);
    return FALSE;
}

static BOOL func_ov062_0217c2c0(UtilApCallback callback, void *buffer, u32 size) {
    OSIntrMode interrupts = OS_DisableInterrupts();
    u32 ptr;
    sWep = buffer;
    ptr = ((u32)buffer + 0x60 + 3) & ~3;
    sConfig = (WCMConfig *)ptr;
    ptr = (ptr + sizeof(WCMConfig) + 31) & ~31;
    sWork = (void *)ptr;
    ptr = (ptr + WCM_WORK_SIZE + 31) & ~31;
    sTarget = (WMBssDesc *)ptr;
    ptr = (ptr + sizeof(WMBssDesc) + 31) & ~31;
    sConfig->pbdbuffer = (void *)ptr;
    sConfig->nbdbuffer = (u32)buffer + size - (u32)sConfig->pbdbuffer;
    sConfig->nbdmode = WCM_APLIST_MODE_IGNORE;
    sConfig->dmano = 3;
    sCallback = callback;
    if (sState == AP_OFF) {
        if (WCM_Init(sWork, WCM_WORK_SIZE) != WCM_RESULT_SUCCESS) {
            OS_RestoreInterrupts(interrupts);
            return FALSE;
        }
        sState = AP_INITIALIZED;
    }
    if (sState == AP_INITIALIZED) {
        if (WCM_StartupAsync(sConfig, func_ov062_0217bd0c) != WCM_RESULT_ACCEPT) {
            OS_RestoreInterrupts(interrupts);
            return FALSE;
        }
        sState = AP_WAIT_IDLE;
        OS_RestoreInterrupts(interrupts);
        return TRUE;
    }
    OS_RestoreInterrupts(interrupts);
    return FALSE;
}

static int func_ov062_0217c37c(void) {
    return sState;
}

static void *func_ov062_0217c388(u32 name, s32 size) {
    void *memory;
    if (size > 0) {
        OS_LockMutex(&sMutex);
        memory = sAlloc(size);
        OS_UnlockMutex(&sMutex);
        return memory;
    }
    return NULL;
}

static void func_ov062_0217c3b8(u32 name, void *memory, s32 size) {
    if (memory && size > 0) {
        OS_LockMutex(&sMutex);
        sFree(memory);
        OS_UnlockMutex(&sMutex);
    }
}

static void func_ov062_0217c3e0(void) {
    int i;
    OSIntrMode interrupts = OS_DisableInterrupts();
    sWrite = 0;
    sRead = 0;
    for (i = 0; i < ATERM_EVENT_COUNT; i++) {
        sEvents[i] = 0;
    }
    OS_RestoreInterrupts(interrupts);
}

static int func_ov062_0217c408(void) {
    int event;
    OSIntrMode interrupts = OS_DisableInterrupts();
    if (sWrite == sRead) {
        event = 0;
    } else {
        event = sEvents[sRead];
        if (++sRead >= ATERM_EVENT_COUNT) {
            sRead = 0;
        }
    }
    OS_RestoreInterrupts(interrupts);
    return event;
}

static void func_ov062_0217c440(int event, void *arg) {
    if (sWrite + 1 == sRead || sWrite == sRead + ATERM_EVENT_COUNT - 1) {
        return;
    }
    sEvents[sWrite] = event;
    if (++sWrite >= ATERM_EVENT_COUNT) {
        sWrite = 0;
    }
}

static void func_ov062_0217c470(void *arg) {
    func_ov062_0217c440((int)arg, NULL);
}

static int func_ov062_0217c47c(int capacity) {
    BOOL waiting = TRUE;
    int event, result;
    sCapacity = capacity;
    func_ov062_0217c3e0();
    sApBuffer = sAlloc(ATERM_AP_WORK_SIZE(capacity) + 64 + capacity * sizeof(WMBssDesc));
    if (!sApBuffer) {
        return -1;
    }
    // The aligned addresses are computed with 64-bit arithmetic.
    sApWork = (void *)MATH_ROUNDUP32((u64)(u32)sApBuffer);
    sList = (WMBssDesc *)MATH_ROUNDUP32((u64)(u32)sApWork + ATERM_AP_WORK_SIZE(capacity));
    if (!func_ov062_0217c2c0(func_ov062_0217c440, sApWork, ATERM_AP_WORK_SIZE(capacity))) {
        return -2;
    }
    while (waiting) {
        OS_Sleep(10);
        while ((event = func_ov062_0217c408()) != 0) {
            switch (event) {
                case 4:
                case 5:
                    break;
                case 6:
                    waiting = FALSE;
                    result = 1;
                    break;
                default:
                    waiting = FALSE;
                    result = -2;
                    break;
            }
        }
    }
    return result;
}

static int func_ov062_0217c520(void) {
    int event;
    BOOL waiting = TRUE;
    if (func_ov062_0217c1e4()) {
        while (waiting) {
            OS_Sleep(10);
            while ((event = func_ov062_0217c408()) != 0) {
                switch (event) {
                    case 4:
                    case 5:
                        break;
                    case 20:
                        waiting = FALSE;
                        break;
                    default:
                        waiting = FALSE;
                        break;
                }
            }
        }
    }
    if (sApBuffer) {
        sFree(sApBuffer);
        sApBuffer = NULL;
    }
    return 1;
}

static int func_ov062_0217c578(void) {
    OSAlarm alarm;
    int event;
    BOOL waiting = TRUE;
    int result = -2;
    WMBssDesc *target = &sList[sSelected];
    if (!target) {
        return 0;
    }
    if (!func_ov062_0217c23c(target, NULL, WCM_OPTION_POWER_ACTIVE)) {
        return -2;
    }
    OS_CreateAlarm(&alarm);
    OS_SetAlarm(&alarm, OS_SecondsToTicks(8), func_ov062_0217c470, (void *)18);
    while (waiting) {
        if (func_ov062_0217f258() >= sOptions.deadline) {
            result = -3;
            break;
        }
        if (sCancel) {
            result = -8;
            break;
        }
        OS_Sleep(10);
        while ((event = func_ov062_0217c408()) != 0) {
            switch (event) {
                case 4:
                case 5:
                case 18:
                case 19:
                    break;
                case 12:
                    waiting = FALSE;
                    result = 1;
                    break;
                case 13:
                    if (sCancel) {
                        waiting = FALSE;
                        result = -8;
                        break;
                    }
                    if (!func_ov062_0217c23c(target, NULL, WCM_OPTION_POWER_ACTIVE)) {
                        return result;
                    }
                    break;
                default:
                    waiting = FALSE;
                    break;
            }
        }
    }
    OS_CancelAlarm(&alarm);
    while (func_ov062_0217c408()) {
    }
    if (result > 0) {
        sConnected = TRUE;
        if (SOC_Startup(&sSoc) < 0) {
            result = -2;
        } else {
            sSocketActive = TRUE;
        }
    }
    return result;
}

static void func_ov062_0217c69c(void) {
    int event;
    BOOL waiting = TRUE;
    if (sConnected) {
        if (func_ov062_0217c1ac()) {
            while (waiting) {
                OS_Sleep(10);
                while ((event = func_ov062_0217c408()) != 0) {
                    switch (event) {
                        case 4:
                        case 5:
                            break;
                        case 14:
                            waiting = FALSE;
                            break;
                        default:
                            waiting = FALSE;
                            break;
                    }
                }
            }
        }
        sConnected = FALSE;
    }
    if (sSocketActive) {
        sSocketActive = FALSE;
        SOC_Cleanup();
    }
}

// Select an AP that just stopped advertising privacy, or a new open setup SSID.
static BOOL func_ov062_0217c700(const Scan *current, const Scan *previous, int *index) {
    BOOL found = FALSE, success = FALSE, open, wasOpen;
    u32 count, i, j;
    const AccessPoint *ap = current->aps, *old = previous->aps;

    for (i = 0; i < current->count; i++, ap++) {
        char ssid[34] = {0};
        memcpy(ssid, ap->ssid, 32);
        ssid[ap->length] = 0;
        count = previous->count;
        for (j = 0; j < count; j++, old++) {
            if (ap->length == 0 || ap->length > 32 ||
                (ap->length == 1 && ((u8)ap->ssid[0] == 0 || (u8)ap->ssid[0] == ' '))) {
                break;
            }
            if (!memcmp(ssid, old->ssid, strlen(ssid)) && !memcmp(ap->bssid, old->bssid, 6) &&
                ap->privacy != old->privacy && !ap->privacy) {
                found = TRUE;
                break;
            }
        }
        if (found) {
            break;
        }
        old = previous->aps;
    }
    if (!found) {
        char ssid[34] = {0};

        open = FALSE;
        wasOpen = FALSE;
        ap = current->aps;
        old = previous->aps;
        for (j = 0; j < previous->count; j++, old++) {
            memcpy(ssid, old->ssid, 32);
            ssid[old->length] = 0;
            if (!memcmp(ssid, sDefaultSsid, strlen(sDefaultSsid)) && !old->privacy) {
                wasOpen = TRUE;
                break;
            }
        }
        for (i = 0; i < current->count; i++, ap++) {
            memcpy(ssid, ap->ssid, 32);
            ssid[ap->length] = 0;
            if (strlen(ssid) == strlen(sDefaultSsid) && !memcmp(ssid, sDefaultSsid, strlen(sDefaultSsid)) &&
                !ap->privacy) {
                open = TRUE;
                break;
            }
        }
        if (open && !wasOpen) {
            found = TRUE;
        }
    }
    if (found) {
        *index = i;
        success = TRUE;
    }
    return success;
}

// Fake match: the original keeps separate counters for wireless descriptors and copied entries.
#pragma push
#pragma opt_dead_assignments off

static int func_ov062_0217c8cc(void) {
    int result = -1;
    int index = 0, tries, i, j, event, count, total;
    u32 size;
    Scan *current, *previous = NULL;
    BOOL waiting;
    WMBssDesc *station;
    AccessPoint *ap;
    char mac[32];
    OSAlarm alarm;
    size = sCapacity * sizeof(AccessPoint) + sizeof(Scan);
    current = func_ov062_0217f274(1, size);
    if (!current) {
        goto done;
    }
    previous = func_ov062_0217f274(1, size);
    if (!previous) {
        goto done;
    }
    for (tries = 0; tries < 30 && !sCancel; tries++) {
        if (func_ov062_0217f258() >= sOptions.deadline) {
            break;
        }
        if (!func_ov062_0217c0c4(NULL, NULL, 0, WCM_OPTION_CHANNEL_ALL | WCM_OPTION_SCANTYPE_ACTIVE)) {
            result = -2;
            goto done;
        }
        OS_CreateAlarm(&alarm);
        OS_SetAlarm(&alarm, OS_SecondsToTicks(2), func_ov062_0217c470, (void *)19);
        waiting = TRUE;
        count = 0;
        while (waiting) {
            OS_Sleep(10);
            if (func_ov062_0217f258() >= sOptions.deadline || sCancel) {
                break;
            }
            while ((event = func_ov062_0217c408()) != 0) {
                switch (event) {
                    case 4:
                    case 8:
                    case 18:
                        break;
                    case 19:
                        waiting = FALSE;
                        break;
                    case 5:
                        total = func_ov062_0217c080(sList, sCapacity);
                        if (total > count) {
                            count = total;
                            OS_CancelAlarm(&alarm);
                            OS_SetAlarm(&alarm, OS_SecondsToTicks(2), func_ov062_0217c470, (void *)19);
                        }
                        break;
                    case 10:
                        waiting = FALSE;
                        break;
                    case 0:
                    case 1:
                    case 2:
                    case 3:
                    case 6:
                    case 7:
                    case 9:
                    case 11:
                    case 12:
                    case 13:
                    case 14:
                    case 15:
                    case 16:
                    case 17:
                    default:
                        waiting = FALSE;
                        break;
                }
            }
        }
        OS_CancelAlarm(&alarm);
        while (func_ov062_0217c408()) {
        }
        if (sCancel) {
            break;
        }
        j = 0;
        if (count >= sCapacity) {
            result = -6;
            goto done;
        }
        i = 0;
        station = sList;
        if (count > 0) {
            for (; i < count; i++, station++) {
                memcpy(current->aps[j].ssid, station->ssid, 32);
                current->aps[j].length = station->ssidLength;
                current->aps[j].ssid[station->ssidLength] = 0;
                current->aps[j].privacy = (station->capaInfo & 0x10) ? 1 : 0;
                memcpy(current->aps[j].bssid, station->bssid, 6);
                j++;
            }
        }
        current->count = count;
        if (sStatus != 1 && func_ov062_0217c700(current, previous, &index)) {
            ap = &current->aps[index];
            sSelected = index;
            strcpy(sTargetSsid, ap->ssid);
            memcpy(sTargetMac, ap->bssid, 6);
            func_ov062_0217f2dc(mac, (s8 *)sTargetMac);
            break;
        }
        memcpy(previous, current, size);
        sStatus = 2;
        func_ov062_0217f4d8();
    }
    if (tries >= 30 || func_ov062_0217f258() > sOptions.deadline) {
        result = -3;
        goto done;
    }
    if (sCancel) {
        result = -8;
        goto done;
    }
    result = 1;
done:
    if (current) {
        func_ov062_0217f298(current);
    }
    if (previous) {
        func_ov062_0217f298(previous);
    }
    return result;
}

#pragma pop

static int func_ov062_0217cb60(int socket, const SOCSockAddrIn *to, const u8 *local, const void *packet, int length) {
    int result = SOC_SendTo(socket, packet, length, 0, to);
    if (result < 0) {
        return -4;
    }
    return result;
}

static int func_ov062_0217cb78(int socket, const void *packet, int length) {
    SOCSockAddrIn to;
    u8 local[4];
    to.len = sizeof(to);
    to.family = SOC_AF_INET;
    to.addr.addr = SOC_INADDR_BROADCAST;
    to.port = SOC_HtoNs(ATERM_PORT);
    SOC_GetAddr(NULL, local);
    return func_ov062_0217cb60(socket, &to, local, packet, length);
}

static int func_ov062_0217cbb4(int socket, const SOCSockAddrIn *from, const void *packet, int length) {
    return func_ov062_0217cb78(socket, packet, length);
}

static u8 *func_ov062_0217cbc0(u8 *packet, int *command, int *length) {
    u8 *end, *p;
    int sum = 0;
    *command = SOC_NtoHs(*(u16 *)packet);
    *length = SOC_NtoHs(*(u16 *)(packet + 2));
    end = packet + 6 + *length;
    for (p = packet; p < end; p++) {
        sum += *p;
    }
    if ((u16)sum != SOC_NtoHs(*(u16 *)end)) {
        return NULL;
    }
    return packet + 6;
}

static u8 *func_ov062_0217cc30(u8 **pos, const u8 *end, int *type, int *length) {
    u8 *p = *pos;
    if (p >= end) {
        return NULL;
    }
    *type = SOC_NtoHs(*(u16 *)p);
    *length = SOC_NtoHs(*(u16 *)(p + 2));
    p += 4;
    *pos = p + (((*length + 11) & ~7) - 4);
    return p;
}

static u8 *func_ov062_0217cc80(u8 *payload, int *type, int *length) {
    u8 *pos = payload + 8;
    return func_ov062_0217cc30(&pos, pos + SOC_NtoHs(*(u16 *)payload), type, length);
}

// Fake match: the original keeps the packet start and the cursor for the final checksum separate.
#pragma push
#pragma opt_propagation off

static int func_ov062_0217ccb4(u8 *packet, int command, u8 *payload, int length, const u8 *key) {
    u8 *end = packet, *p;
    int sum = 0;
    memset(payload, 0, 8);
    *(u16 *)payload = SOC_HtoNs(length - 8);
    if (key) {
        func_ov062_0217d8f4(packet + 6, payload, length, key, 16);
        length += 8;
    } else {
        memcpy(packet + 6, payload, length);
    }
    memset(packet, 0, 6);
    *(u16 *)packet = SOC_HtoNs(command);
    *(u16 *)(packet + 2) = SOC_HtoNs(length);
    end += 6;
    end += length;
    for (p = packet; p < end; p++) {
        sum += *p;
    }
    *(u16 *)end = SOC_HtoNs(sum);
    return end + 2 - packet;
}

#pragma pop

static u8 *func_ov062_0217cd78(u8 *out, int type, const void *data, int length) {
    int padded;
    memset(out, 0, 4);
    *(u16 *)out = SOC_HtoNs(type);
    padded = ((length + 11) & ~7) - 4;
    *(u16 *)(out + 2) = SOC_HtoNs(length);
    out += sizeof(u16) * 2;
    memset(out, 0, padded);
    memcpy(out, data, length);
    out += padded;
    return out;
}

static int func_ov062_0217cdd8(u8 *payload, int type, const void *data, int length) {
    int size;
    memset(payload, 0, 8);
    size = func_ov062_0217cd78(payload + 8, type, data, length) - payload;
    *(u16 *)payload = size - 8;
    return size;
}

// Fake match: the original reads the packet size before it advances to the first field.
#pragma push
#pragma opt_dead_assignments off

static BOOL func_ov062_0217ce00(u8 *packet, BOOL *sendMac) {
    int command, size, type, length;
    u8 *pos = func_ov062_0217cbc0(packet, &command, &size), *data = pos, *field;
    int dataSize;
    int first = 0, second = 0, extra = 0;
    if (!data) {
        return FALSE;
    }
    if (command != 1) {
        return FALSE;
    }
    dataSize = size;
    pos += 8;
    while ((field = func_ov062_0217cc30(&pos, data + dataSize, &type, &length)) != NULL) {
        switch (type) {
            case 1:
                first = SOC_NtoHs(*(u16 *)field);
                break;
            case 2:
                second = SOC_NtoHs(*(u16 *)field);
                break;
            case 5:
                extra = SOC_NtoHs(*(u16 *)field);
                break;
        }
    }
    if (first != 1 || second != 1) {
        return FALSE;
    }
    if (extra >= 1) {
        *sendMac = TRUE;
    } else {
        *sendMac = FALSE;
    }
    return TRUE;
}

#pragma pop

static int func_ov062_0217ced4(u8 *packet, int expected, u8 *payload, const u8 *key) {
    int command, length;
    u8 *data = func_ov062_0217cbc0(packet, &command, &length);
    if (!data) {
        return 0;
    }
    if (command != expected) {
        return 0;
    }
    if (key) {
        func_ov062_0217daac(payload, data, length, key, 16);
        length -= 8;
    } else {
        memcpy(payload, data, length);
    }
    return length;
}

static int func_ov062_0217cf24(u8 *packet) {
    u16 version = SOC_HtoNs(1);
    u8 capabilities[7] = {6, 0, 1, 2, 3, 4, 5};

    u8 *out;
    out = func_ov062_0217cd78(sFields, 1, &version, 2);
    out = func_ov062_0217cd78(out, 2, &version, 2);
    if (sSendMac) {
        out = func_ov062_0217cd78(out, 5, &version, 2);
    }
    out = func_ov062_0217cd78(out, 3, capabilities, 7);
    if (sSendMac) {
        out = func_ov062_0217cd78(out, 4, sMac, 6);
    }
    return func_ov062_0217ccb4(packet, 2, sPayload, out - sFields + 8, NULL);
}

static BOOL func_ov062_0217cfc0(u8 *mac) {
    OS_GetMacAddress(mac);
    return TRUE;
}

static BOOL func_ov062_0217cfcc(u8 *key, const SOCSockAddrIn *from) {
    u8 target[6], local[6];
    char localStr[32], targetStr[32];
    memcpy(key + 12, "WARP", 4);
    memcpy(target, sTargetMac, 6);
    target[0] &= 0xfd;
    func_ov062_0217cfc0(local);
    memcpy(sMac, local, 6);
    if (memcmp(target, local, 6) <= 0) {
        memcpy(key, local, 6);
        memcpy(key + 6, target, 6);
    } else {
        memcpy(key, target, 6);
        memcpy(key + 6, local, 6);
    }
    if (sOptions.formatMac) {
        func_ov062_0217f2dc(localStr, (s8 *)local);
        func_ov062_0217f2dc(targetStr, (s8 *)target);
    }
    return TRUE;
}

static BOOL func_ov062_0217d0c8(u8 *payload) {
    u8 *start = payload + 8, *pos = start;
    BOOL found = FALSE;
    int size = SOC_NtoHs(*(u16 *)payload);
    int type, length, i;
    char *p;
    s8 *field;
    while ((field = (s8 *)func_ov062_0217cc30(&pos, start + size, &type, &length)) != NULL) {
        switch (type) {
            case 0x201:
                memset(sProfile.ssid, 0, 32);
                memcpy(sProfile.ssid, field, length);
                found = TRUE;
                break;
            case 0x202:
                sProfile.security = SOC_NtoHs(*(u16 *)field);
                break;
            case 0x203: {
                u16 value = SOC_NtoHs(*(u16 *)field);
                for (i = 0; i < 4; i++) {
                    sProfile.keys[i].format = value;
                }
                break;
            }
            case 0x204: {
                u16 value = SOC_NtoHs(*(u16 *)field);
                for (i = 0; i < 4; i++) {
                    sProfile.keys[i].unk_04 = value;
                }
                break;
            }
            case 0x205:
                sProfile.keyIndex = SOC_NtoHs(*(u16 *)field);
                break;
            case 0x206:
            case 0x207:
            case 0x208:
            case 0x209:
                memset(sProfile.keys[type - 0x206].data, 0, 32);
                if (sProfile.keys[0].format == 1) {
                    p = sProfile.keys[type - 0x206].data;
                    for (i = 0; i < length; i++) {
                        p += func_ov062_0217f2a8(p, *field++);
                    }
                } else {
                    memcpy(sProfile.keys[type - 0x206].data, field, length);
                }
                break;
            case 0x20a:
                memset(sProfile.passphrase, 0, sizeof(sProfile.passphrase));
                memcpy(sProfile.passphrase, field, length);
                break;
        }
    }
    return found;
}

static BOOL func_ov062_0217d29c(u8 *out, const char *hex, int length) {
    int c, n = 0, i;
    for (i = 0; i < length; i++) {
        c = hex[i];
        switch (c) {
            case '0':
            case '1':
            case '2':
            case '3':
            case '4':
            case '5':
            case '6':
            case '7':
            case '8':
            case '9':
                n += c - '0';
                break;
            case 'a':
            case 'b':
            case 'c':
            case 'd':
            case 'e':
            case 'f':
                n += c - 'a' + 10;
                break;
            case 'A':
            case 'B':
            case 'C':
            case 'D':
            case 'E':
            case 'F':
                n += c - 'A' + 10;
                break;
            default:
                return FALSE;
        }
        if (i % 2 == 0) {
            n <<= 4;
        } else {
            out[i / 2] = n;
            n = 0;
        }
    }
    return TRUE;
}

static int func_ov062_0217d350(void) {
    int result = 1, i;
    u32 len;
    char key[33];
    const char *text;
    strcpy((char *)sResult.ssid, sProfile.ssid);
    switch (sProfile.security) {
        case 0:
            sResult.wepMode = 0;
            break;
        case 1:
            if (!sProfile.keyIndex) {
                result = -7;
                break;
            }
            sResult.keyIndex = sProfile.keyIndex;
            i = 0;
            text = key;
            for (; i < 4; i++) {
                memcpy(key, sProfile.keys[i].data, 32);
                key[32] = 0;
                len = strlen(key);
                switch (len) {
                    case 5:
                        sResult.wepMode = 1;
                        memcpy(sResult.keys[i], text, 5);
                        break;
                    case 10:
                        sResult.wepMode = 1;
                        func_ov062_0217d29c(sResult.keys[i], text, 10);
                        break;
                    case 13:
                        sResult.wepMode = 2;
                        memcpy(sResult.keys[i], text, 13);
                        break;
                    case 26:
                        sResult.wepMode = 2;
                        func_ov062_0217d29c(sResult.keys[i], text, 26);
                        break;
                    case 16:
                        sResult.wepMode = 3;
                        memcpy(sResult.keys[i], text, 16);
                        break;
                    case 32:
                        sResult.wepMode = 3;
                        func_ov062_0217d29c(sResult.keys[i], text, 32);
                        break;

                    case 0:
                        break;
                    default:
                        result = -7;
                        break;
                }
            }
            break;
        case 2:
            sResult.wepMode = 4;
            memcpy(sResult.passphrase, sProfile.passphrase, 64);
            break;
        case 3:
            sResult.wepMode = 5;
            memcpy(sResult.passphrase, sProfile.passphrase, 64);
            break;
        default:
            result = -7;
            break;
    }
    return result;
}

// Fake match: the original keeps an assignment without effect, which gives steps 4 and 6 the same exit.
#pragma push
#pragma opt_dead_assignments off

static int func_ov062_0217d4d8(void) {
    SOCSockAddrIn local, from;
    int type, length;
    u32 now;
    int socket = 0, result = -5;
    u32 sent = 0;
    int tries = 0;
    BOOL done = FALSE;
    u8 *field;

    sStep = ATERM_SCAN;
    while (!done && !sCancel) {
        OS_Sleep(500);
        switch (sStep) {
            case ATERM_SCAN:
                result = func_ov062_0217c8cc();
                if (result != 1) {
                    done = TRUE;
                    break;
                }
                sStatus = 3;
                func_ov062_0217f4d8();
                sStep = ATERM_CONNECT;
                break;
            case ATERM_CONNECT:
                result = func_ov062_0217c578();
                if (result != 1) {
                    done = TRUE;
                    break;
                }
                sStep = ATERM_BIND;
                break;
            case ATERM_BIND:
                socket = SOC_Socket(SOC_AF_INET, SOC_SOCK_DGRAM, 0);
                if (socket < 0) {
                    result = -2;
                    done = TRUE;
                    break;
                }
                memset(&local, 0, sizeof(local));
                local.len = sizeof(local);
                local.family = SOC_AF_INET;
                local.port = SOC_HtoNs(ATERM_PORT);
                local.addr.addr = SOC_INADDR_ANY;
                result = SOC_Bind(socket, &local);
                if (result < 0) {
                    result = -2;
                    done = TRUE;
                    break;
                }
                sStep = ATERM_WAIT_FOR_OFFER;
                break;
            case ATERM_WAIT_FOR_OFFER:
                if (func_ov062_0217f258() >= sOptions.deadline) {
                    SOC_Close(socket);
                    result = -3;
                    done = TRUE;
                    break;
                }
                from.len = sizeof(from);
                func_ov062_0217cfcc(sKey, &from);
                if (SOC_RecvFrom(socket, sPacket, sizeof(sPacket), SOC_MSG_DONTWAIT, &from) > 0 &&
                    func_ov062_0217ce00(sPacket, &sSendMac)) {
                    sOptions.deadline = func_ov062_0217f258() + 30000;
                    sStep = ATERM_SEND_REPLY;
                    sStatus = 4;
                    func_ov062_0217f4d8();
                }
                break;
            case ATERM_SEND_REPLY:
                sPacketSize = func_ov062_0217cf24(sPacket);
                func_ov062_0217cbb4(socket, &from, sPacket, sPacketSize);
                sent = func_ov062_0217f258();
                sStep = ATERM_WAIT_FOR_CHALLENGE;
                break;
            case ATERM_WAIT_FOR_CHALLENGE:
                if (func_ov062_0217f258() >= sOptions.deadline) {
                    SOC_Close(socket);
                    result = -4;
                    done = TRUE;
                    break;
                }
                if (SOC_RecvFrom(socket, sPacket, sizeof(sPacket), SOC_MSG_DONTWAIT, &from) > 0 &&
                    func_ov062_0217ced4(sPacket, 3, sPayload, sKey)) {
                    field = func_ov062_0217cc80(sPayload, &type, &length);
                    if (type == 0x101) {
                        now = func_ov062_0217f258();
                        memcpy(sSessionKey, field, 8);
                        func_ov062_0217f230(sSessionKey + 8, &now, 4);
                        tries = 0;
                        sStep = ATERM_SEND_CHALLENGE;
                        sStatus = 5;
                        sOptions.deadline = -1;
                        func_ov062_0217f4d8();
                    }
                    // Clearing the cursor keeps the original shared exit branch for steps 4 and 6.
                    field = NULL;
                } else if (func_ov062_0217f258() >= sent + 1000) {
                    sStep = ATERM_SEND_REPLY;
                }
                break;
            case ATERM_SEND_CHALLENGE:
                sPayloadSize = func_ov062_0217cdd8(sPayload, 0x102, sSessionKey + 8, 8);
                sPacketSize = func_ov062_0217ccb4(sPacket, 4, sPayload, sPayloadSize, sKey);
                func_ov062_0217cbb4(socket, &from, sPacket, sPacketSize);
                sent = func_ov062_0217f258();
                memset(&sProfile, 0, sizeof(sProfile));
                sStep = ATERM_WAIT_FOR_PROFILE;
                break;
            case ATERM_WAIT_FOR_PROFILE:
                if (SOC_RecvFrom(socket, sPacket, sizeof(sPacket), SOC_MSG_DONTWAIT, &from) > 0 &&
                    (sPayloadSize = func_ov062_0217ced4(sPacket, 5, sPayload, sSessionKey)) &&
                    func_ov062_0217d0c8(sPayload)) {
                    if (sProfile.ssid[0]) {
                        sAccepted = 1;
                    } else {
                        sAccepted = 0;
                    }
                    tries = 0;
                    sStep = ATERM_SEND_ACK;
                } else if (func_ov062_0217f258() >= sent + 1000) {
                    if (++tries >= 10) {
                        SOC_Close(socket);
                        result = -2;
                        done = TRUE;
                        break;
                    }
                    sStep = ATERM_SEND_CHALLENGE;
                }
                break;
            case ATERM_SEND_ACK:
                sPayloadSize = func_ov062_0217cdd8(sPayload, 0x301, &sAccepted, 1);
                sPacketSize = func_ov062_0217ccb4(sPacket, 6, sPayload, sPayloadSize, sSessionKey);
                if (func_ov062_0217c37c() != AP_CONNECTED) {
                    sent = func_ov062_0217f258() + 1000;
                    tries = 10;
                    sStep = ATERM_FINISH;
                    break;
                }
                func_ov062_0217cbb4(socket, &from, sPacket, sPacketSize);
                sent = func_ov062_0217f258();
                sStep = ATERM_FINISH;
                break;
            case ATERM_FINISH:
                if (func_ov062_0217f258() >= sent + 1000) {
                    if (++tries >= 10) {
                        done = TRUE;
                        result = func_ov062_0217d350();
                        break;
                    }
                    sStep = ATERM_SEND_ACK;
                }
                break;
        }
    }
    if (socket) {
        SOC_Close(socket);
    }
    if (sCancel) {
        result = -8;
    }
    return result;
}

#pragma pop

static void func_ov062_0217d8bc(void *arg) {
    int result = func_ov062_0217d4d8();
    sThreadResult = result;
    func_ov062_0217c69c();
    if (result == 1) {
        sStatus = 6;
    } else {
        sStatus = 7;
    }
    sOptions.deadline = -1;
    func_ov062_0217f4d8();
}

// Fake match: the original computes the 64-bit block counter by multiplication in both loops.
#pragma push
#pragma opt_strength_reduction off

static BOOL func_ov062_0217d8f4(u8 *out, const u8 *in, u32 size, const u8 *key, u32 keySize) {
    u32 rk[80];
    u8 block[16];
    u64 counter, iv = 0xa6a6a6a6a6a6a6a6ULL;
    int i, j, n, rounds;
    if ((size & 7) || (keySize & 7)) {
        return FALSE;
    }
    n = size / 8;
    if (n < 2) {
        return FALSE;
    }
    rounds = func_ov062_0217dcac(rk, key, keySize * 8);
    memcpy(out + 8, in, size);
    memcpy(block, &iv, 8);
    for (j = 0; j < 6; j++) {
        for (i = 1; i <= n; i++) {
            memcpy(block + 8, out + (i << 3), 8);
            func_ov062_0217e0f4(rk, rounds, block, block);
            counter = SwapCounter((s64)n * (s64)j + i);
            func_ov062_0217dc64(block, (u8 *)&counter, block);
            memcpy(out + (i << 3), block + 8, 8);
        }
    }
    memcpy(out, block, 8);
    return TRUE;
}

static BOOL func_ov062_0217daac(u8 *out, const u8 *in, u32 size, const u8 *key, u32 keySize) {
    u32 rk[80];
    u8 block[16];
    u64 counter, iv;
    int i, j, n, rounds;
    BOOL ok = TRUE;
    iv = 0xa6a6a6a6a6a6a6a6ULL;
    if ((size & 7) || (keySize & 7)) {
        return FALSE;
    }
    // This routine subtracts one byte before dividing the wrapped length into blocks.
    n = (size - 1) / 8;
    if (n < 2) {
        return FALSE;
    }
    rounds = func_ov062_0217df64(rk, key, keySize * 8);
    memcpy(block, in, 8);
    memcpy(out, in + 8, size - 1);
    for (j = 5; j >= 0; j--) {
        for (i = n; i > 0; i--) {
            counter = SwapCounter((s64)n * (s64)j + i);
            func_ov062_0217dc64(block, (u8 *)&counter, block);
            memcpy(block + 8, out + (i - 1) * 8, 8);
            func_ov062_0217e4b0(rk, rounds, block, block);
            memcpy(out + (i - 1) * 8, block + 8, 8);
        }
    }
    if (memcmp(&iv, block, 8)) {
        ok = FALSE;
    }
    return ok;
}

#pragma pop

static void func_ov062_0217dc64(const u8 *a, const u8 *b, u8 *out) {
    out[0] = a[0] ^ b[0];
    out[1] = a[1] ^ b[1];
    out[2] = a[2] ^ b[2];
    out[3] = a[3] ^ b[3];
    out[4] = a[4] ^ b[4];
    out[5] = a[5] ^ b[5];
    out[6] = a[6] ^ b[6];
    out[7] = a[7] ^ b[7];
}

static int func_ov062_0217dcac(u32 *rk, const u8 *key, int bits) {
    int i = 0;
    u32 temp;
    rk[0] = READ_WORD(key + 0);
    rk[1] = READ_WORD(key + 4);
    rk[2] = READ_WORD(key + 8);
    rk[3] = READ_WORD(key + 12);
    if (bits == 128) {
        for (;;) {
            temp = rk[3];
            rk[4] = rk[0] ^ (sTe4[(temp >> 16) & 0xff] & 0xff000000) ^ (sTe4[(temp >> 8) & 0xff] & 0x00ff0000) ^
                    (sTe4[temp & 0xff] & 0x0000ff00) ^ (sTe4[temp >> 24] & 0x000000ff) ^ sRoundConstants[i];
            rk[5] = rk[1] ^ rk[4];
            rk[6] = rk[2] ^ rk[5];
            rk[7] = rk[3] ^ rk[6];
            if (++i >= 10) {
                return 10;
            }
            rk += 4;
        }
    }
    rk[4] = READ_WORD(key + 16);
    rk[5] = READ_WORD(key + 20);
    if (bits == 192) {
        for (;;) {
            temp = rk[5];
            rk[6] = rk[0] ^ (sTe4[(temp >> 16) & 0xff] & 0xff000000) ^ (sTe4[(temp >> 8) & 0xff] & 0x00ff0000) ^
                    (sTe4[temp & 0xff] & 0x0000ff00) ^ (sTe4[temp >> 24] & 0x000000ff) ^ sRoundConstants[i];
            rk[7] = rk[1] ^ rk[6];
            rk[8] = rk[2] ^ rk[7];
            rk[9] = rk[3] ^ rk[8];
            if (++i >= 8) {
                return 12;
            }
            rk[10] = rk[4] ^ rk[9];
            rk[11] = rk[5] ^ rk[10];
            rk += 6;
        }
    }
    rk[6] = READ_WORD(key + 24);
    rk[7] = READ_WORD(key + 28);
    if (bits == 256) {
        for (;;) {
            temp = rk[7];
            rk[8] = rk[0] ^ (sTe4[(temp >> 16) & 0xff] & 0xff000000) ^ (sTe4[(temp >> 8) & 0xff] & 0x00ff0000) ^
                    (sTe4[temp & 0xff] & 0x0000ff00) ^ (sTe4[temp >> 24] & 0x000000ff) ^ sRoundConstants[i];
            rk[9] = rk[1] ^ rk[8];
            rk[10] = rk[2] ^ rk[9];
            rk[11] = rk[3] ^ rk[10];
            if (++i >= 7) {
                return 14;
            }
            temp = rk[11];
            rk[12] = rk[4] ^ (sTe4[temp >> 24] & 0xff000000) ^ (sTe4[(temp >> 16) & 0xff] & 0x00ff0000) ^
                     (sTe4[(temp >> 8) & 0xff] & 0x0000ff00) ^ (sTe4[temp & 0xff] & 0x000000ff);
            rk[13] = rk[5] ^ rk[12];
            rk[14] = rk[6] ^ rk[13];
            rk[15] = rk[7] ^ rk[14];
            rk += 8;
        }
    }
    return 0;
}

static int func_ov062_0217df64(u32 *rk, const u8 *key, int bits) {
    int i, j, rounds;
    u32 temp;
    rounds = func_ov062_0217dcac(rk, key, bits);
    for (i = 0, j = rounds * 4; i < j; i += 4, j -= 4) {
        temp = rk[i + 0];
        rk[i + 0] = rk[j + 0];
        rk[j + 0] = temp;
        temp = rk[i + 1];
        rk[i + 1] = rk[j + 1];
        rk[j + 1] = temp;
        temp = rk[i + 2];
        rk[i + 2] = rk[j + 2];
        rk[j + 2] = temp;
        temp = rk[i + 3];
        rk[i + 3] = rk[j + 3];
        rk[j + 3] = temp;
    }
    for (i = 1; i < rounds; i++) {
        rk += 4;
        rk[0] = sTd0[sTe4[rk[0] >> 24] & 0xff] ^ sTd1[sTe4[(rk[0] >> 16) & 0xff] & 0xff] ^
                sTd2[sTe4[(rk[0] >> 8) & 0xff] & 0xff] ^ sTd3[sTe4[rk[0] & 0xff] & 0xff];
        rk[1] = sTd0[sTe4[rk[1] >> 24] & 0xff] ^ sTd1[sTe4[(rk[1] >> 16) & 0xff] & 0xff] ^
                sTd2[sTe4[(rk[1] >> 8) & 0xff] & 0xff] ^ sTd3[sTe4[rk[1] & 0xff] & 0xff];
        rk[2] = sTd0[sTe4[rk[2] >> 24] & 0xff] ^ sTd1[sTe4[(rk[2] >> 16) & 0xff] & 0xff] ^
                sTd2[sTe4[(rk[2] >> 8) & 0xff] & 0xff] ^ sTd3[sTe4[rk[2] & 0xff] & 0xff];
        rk[3] = sTd0[sTe4[rk[3] >> 24] & 0xff] ^ sTd1[sTe4[(rk[3] >> 16) & 0xff] & 0xff] ^
                sTd2[sTe4[(rk[3] >> 8) & 0xff] & 0xff] ^ sTd3[sTe4[rk[3] & 0xff] & 0xff];
    }
    return rounds;
}

static void func_ov062_0217e0f4(const u32 *rk, int rounds, const u8 *in, u8 *out) {
    u32 s0, s1, s2, s3, t0, t1, t2, t3;
    int r;
    s0 = READ_WORD(in + 0) ^ rk[0];
    s1 = READ_WORD(in + 4) ^ rk[1];
    s2 = READ_WORD(in + 8) ^ rk[2];
    s3 = READ_WORD(in + 12) ^ rk[3];
    r = rounds >> 1;
    for (;;) {
        t0 = sTe0[s0 >> 24] ^ sTe1[(s1 >> 16) & 0xff] ^ sTe2[(s2 >> 8) & 0xff] ^ sTe3[s3 & 0xff] ^ rk[4];
        t1 = sTe0[s1 >> 24] ^ sTe1[(s2 >> 16) & 0xff] ^ sTe2[(s3 >> 8) & 0xff] ^ sTe3[s0 & 0xff] ^ rk[5];
        t2 = sTe0[s2 >> 24] ^ sTe1[(s3 >> 16) & 0xff] ^ sTe2[(s0 >> 8) & 0xff] ^ sTe3[s1 & 0xff] ^ rk[6];
        t3 = sTe0[s3 >> 24] ^ sTe1[(s0 >> 16) & 0xff] ^ sTe2[(s1 >> 8) & 0xff] ^ sTe3[s2 & 0xff] ^ rk[7];
        rk += 8;
        if (--r == 0) {
            break;
        }
        s0 = sTe0[t0 >> 24] ^ sTe1[(t1 >> 16) & 0xff] ^ sTe2[(t2 >> 8) & 0xff] ^ sTe3[t3 & 0xff] ^ rk[0];
        s1 = sTe0[t1 >> 24] ^ sTe1[(t2 >> 16) & 0xff] ^ sTe2[(t3 >> 8) & 0xff] ^ sTe3[t0 & 0xff] ^ rk[1];
        s2 = sTe0[t2 >> 24] ^ sTe1[(t3 >> 16) & 0xff] ^ sTe2[(t0 >> 8) & 0xff] ^ sTe3[t1 & 0xff] ^ rk[2];
        s3 = sTe0[t3 >> 24] ^ sTe1[(t0 >> 16) & 0xff] ^ sTe2[(t1 >> 8) & 0xff] ^ sTe3[t2 & 0xff] ^ rk[3];
    }
    s0 = (sTe4[t0 >> 24] & 0xff000000) ^ (sTe4[(t1 >> 16) & 0xff] & 0x00ff0000) ^
         (sTe4[(t2 >> 8) & 0xff] & 0x0000ff00) ^ (sTe4[t3 & 0xff] & 0x000000ff) ^ rk[0];
    WRITE_WORD(out + 0, s0);
    s1 = (sTe4[t1 >> 24] & 0xff000000) ^ (sTe4[(t2 >> 16) & 0xff] & 0x00ff0000) ^
         (sTe4[(t3 >> 8) & 0xff] & 0x0000ff00) ^ (sTe4[t0 & 0xff] & 0x000000ff) ^ rk[1];
    WRITE_WORD(out + 4, s1);
    s2 = (sTe4[t2 >> 24] & 0xff000000) ^ (sTe4[(t3 >> 16) & 0xff] & 0x00ff0000) ^
         (sTe4[(t0 >> 8) & 0xff] & 0x0000ff00) ^ (sTe4[t1 & 0xff] & 0x000000ff) ^ rk[2];
    WRITE_WORD(out + 8, s2);
    s3 = (sTe4[t3 >> 24] & 0xff000000) ^ (sTe4[(t0 >> 16) & 0xff] & 0x00ff0000) ^
         (sTe4[(t1 >> 8) & 0xff] & 0x0000ff00) ^ (sTe4[t2 & 0xff] & 0x000000ff) ^ rk[3];
    WRITE_WORD(out + 12, s3);
}

static void func_ov062_0217e4b0(const u32 *rk, int rounds, const u8 *in, u8 *out) {
    u32 s0, s1, s2, s3, t0, t1, t2, t3;
    int r;
    s0 = READ_WORD(in + 0) ^ rk[0];
    s1 = READ_WORD(in + 4) ^ rk[1];
    s2 = READ_WORD(in + 8) ^ rk[2];
    s3 = READ_WORD(in + 12) ^ rk[3];
    r = rounds >> 1;
    for (;;) {
        t0 = sTd0[s0 >> 24] ^ sTd1[(s3 >> 16) & 0xff] ^ sTd2[(s2 >> 8) & 0xff] ^ sTd3[s1 & 0xff] ^ rk[4];
        t1 = sTd0[s1 >> 24] ^ sTd1[(s0 >> 16) & 0xff] ^ sTd2[(s3 >> 8) & 0xff] ^ sTd3[s2 & 0xff] ^ rk[5];
        t2 = sTd0[s2 >> 24] ^ sTd1[(s1 >> 16) & 0xff] ^ sTd2[(s0 >> 8) & 0xff] ^ sTd3[s3 & 0xff] ^ rk[6];
        t3 = sTd0[s3 >> 24] ^ sTd1[(s2 >> 16) & 0xff] ^ sTd2[(s1 >> 8) & 0xff] ^ sTd3[s0 & 0xff] ^ rk[7];
        rk += 8;
        if (--r == 0) {
            break;
        }
        s0 = sTd0[t0 >> 24] ^ sTd1[(t3 >> 16) & 0xff] ^ sTd2[(t2 >> 8) & 0xff] ^ sTd3[t1 & 0xff] ^ rk[0];
        s1 = sTd0[t1 >> 24] ^ sTd1[(t0 >> 16) & 0xff] ^ sTd2[(t3 >> 8) & 0xff] ^ sTd3[t2 & 0xff] ^ rk[1];
        s2 = sTd0[t2 >> 24] ^ sTd1[(t1 >> 16) & 0xff] ^ sTd2[(t0 >> 8) & 0xff] ^ sTd3[t3 & 0xff] ^ rk[2];
        s3 = sTd0[t3 >> 24] ^ sTd1[(t2 >> 16) & 0xff] ^ sTd2[(t1 >> 8) & 0xff] ^ sTd3[t0 & 0xff] ^ rk[3];
    }
    s0 = (sTd4[t0 >> 24] & 0xff000000) ^ (sTd4[(t3 >> 16) & 0xff] & 0x00ff0000) ^
         (sTd4[(t2 >> 8) & 0xff] & 0x0000ff00) ^ (sTd4[t1 & 0xff] & 0x000000ff) ^ rk[0];
    WRITE_WORD(out + 0, s0);
    s1 = (sTd4[t1 >> 24] & 0xff000000) ^ (sTd4[(t0 >> 16) & 0xff] & 0x00ff0000) ^
         (sTd4[(t3 >> 8) & 0xff] & 0x0000ff00) ^ (sTd4[t2 & 0xff] & 0x000000ff) ^ rk[1];
    WRITE_WORD(out + 4, s1);
    s2 = (sTd4[t2 >> 24] & 0xff000000) ^ (sTd4[(t1 >> 16) & 0xff] & 0x00ff0000) ^
         (sTd4[(t0 >> 8) & 0xff] & 0x0000ff00) ^ (sTd4[t3 & 0xff] & 0x000000ff) ^ rk[2];
    WRITE_WORD(out + 8, s2);
    s3 = (sTd4[t3 >> 24] & 0xff000000) ^ (sTd4[(t2 >> 16) & 0xff] & 0x00ff0000) ^
         (sTd4[(t1 >> 8) & 0xff] & 0x0000ff00) ^ (sTd4[t0 & 0xff] & 0x000000ff) ^ rk[3];
    WRITE_WORD(out + 12, s3);
}

static void func_ov062_0217e86c(Md5Context *ctx) {
    ctx->count[0] = ctx->count[1] = 0;
    ctx->state[0] = 0x67452301;
    ctx->state[1] = 0xefcdab89;
    ctx->state[2] = 0x98badcfe;
    ctx->state[3] = 0x10325476;
}

static void func_ov062_0217e894(Md5Context *ctx, const u8 *data, u32 size) {
    u32 i, index, part;
    index = (ctx->count[0] >> 3) & 63;
    if ((ctx->count[0] += size << 3) < (size << 3)) {
        ctx->count[1]++;
    }
    ctx->count[1] += size >> 29;
    part = 64 - index;
    if (size >= part) {
        func_ov062_0217f200(ctx->buffer + index, data, part);
        func_ov062_0217e960(ctx->state, ctx->buffer);
        for (i = part; i + 63 < size; i += 64) {
            func_ov062_0217e960(ctx->state, data + i);
        }
        index = 0;
    } else {
        i = 0;
    }
    func_ov062_0217f200(ctx->buffer + index, data + i, size - i);
}

static void func_ov062_0217e90c(u8 *out, Md5Context *ctx) {
    u8 bits[8];
    u32 index, padding;
    func_ov062_0217f1a8(bits, ctx->count, 8);
    index = (ctx->count[0] >> 3) & 63;
    padding = index < 56 ? 56 - index : 120 - index;
    func_ov062_0217e894(ctx, sPadding, padding);
    func_ov062_0217e894(ctx, bits, 8);
    func_ov062_0217f1a8(out, ctx->state, 16);
    func_ov062_0217f218(ctx, 0, sizeof(*ctx));
}

static void func_ov062_0217e960(u32 *state, const u8 *block) {
    u32 a = state[0], b = state[1], c = state[2], d = state[3], x[16];
    func_ov062_0217f1d4(x, block, 64);
    MD5_STEP(MD5_F, a, b, c, d, x[0], 7, 0xd76aa478U);
    MD5_STEP(MD5_F, d, a, b, c, x[1], 12, 0xe8c7b756U);
    MD5_STEP(MD5_F, c, d, a, b, x[2], 17, 0x242070dbU);
    MD5_STEP(MD5_F, b, c, d, a, x[3], 22, 0xc1bdceeeU);
    MD5_STEP(MD5_F, a, b, c, d, x[4], 7, 0xf57c0fafU);
    MD5_STEP(MD5_F, d, a, b, c, x[5], 12, 0x4787c62aU);
    MD5_STEP(MD5_F, c, d, a, b, x[6], 17, 0xa8304613U);
    MD5_STEP(MD5_F, b, c, d, a, x[7], 22, 0xfd469501U);
    MD5_STEP(MD5_F, a, b, c, d, x[8], 7, 0x698098d8U);
    MD5_STEP(MD5_F, d, a, b, c, x[9], 12, 0x8b44f7afU);
    MD5_STEP(MD5_F, c, d, a, b, x[10], 17, 0xffff5bb1U);
    MD5_STEP(MD5_F, b, c, d, a, x[11], 22, 0x895cd7beU);
    MD5_STEP(MD5_F, a, b, c, d, x[12], 7, 0x6b901122U);
    MD5_STEP(MD5_F, d, a, b, c, x[13], 12, 0xfd987193U);
    MD5_STEP(MD5_F, c, d, a, b, x[14], 17, 0xa679438eU);
    MD5_STEP(MD5_F, b, c, d, a, x[15], 22, 0x49b40821U);
    MD5_STEP(MD5_G, a, b, c, d, x[1], 5, 0xf61e2562U);
    MD5_STEP(MD5_G, d, a, b, c, x[6], 9, 0xc040b340U);
    MD5_STEP(MD5_G, c, d, a, b, x[11], 14, 0x265e5a51U);
    MD5_STEP(MD5_G, b, c, d, a, x[0], 20, 0xe9b6c7aaU);
    MD5_STEP(MD5_G, a, b, c, d, x[5], 5, 0xd62f105dU);
    MD5_STEP(MD5_G, d, a, b, c, x[10], 9, 0x02441453U);
    MD5_STEP(MD5_G, c, d, a, b, x[15], 14, 0xd8a1e681U);
    MD5_STEP(MD5_G, b, c, d, a, x[4], 20, 0xe7d3fbc8U);
    MD5_STEP(MD5_G, a, b, c, d, x[9], 5, 0x21e1cde6U);
    MD5_STEP(MD5_G, d, a, b, c, x[14], 9, 0xc33707d6U);
    MD5_STEP(MD5_G, c, d, a, b, x[3], 14, 0xf4d50d87U);
    MD5_STEP(MD5_G, b, c, d, a, x[8], 20, 0x455a14edU);
    MD5_STEP(MD5_G, a, b, c, d, x[13], 5, 0xa9e3e905U);
    MD5_STEP(MD5_G, d, a, b, c, x[2], 9, 0xfcefa3f8U);
    MD5_STEP(MD5_G, c, d, a, b, x[7], 14, 0x676f02d9U);
    MD5_STEP(MD5_G, b, c, d, a, x[12], 20, 0x8d2a4c8aU);
    MD5_STEP(MD5_H, a, b, c, d, x[5], 4, 0xfffa3942U);
    MD5_STEP(MD5_H, d, a, b, c, x[8], 11, 0x8771f681U);
    MD5_STEP(MD5_H, c, d, a, b, x[11], 16, 0x6d9d6122U);
    MD5_STEP(MD5_H, b, c, d, a, x[14], 23, 0xfde5380cU);
    MD5_STEP(MD5_H, a, b, c, d, x[1], 4, 0xa4beea44U);
    MD5_STEP(MD5_H, d, a, b, c, x[4], 11, 0x4bdecfa9U);
    MD5_STEP(MD5_H, c, d, a, b, x[7], 16, 0xf6bb4b60U);
    MD5_STEP(MD5_H, b, c, d, a, x[10], 23, 0xbebfbc70U);
    MD5_STEP(MD5_H, a, b, c, d, x[13], 4, 0x289b7ec6U);
    MD5_STEP(MD5_H, d, a, b, c, x[0], 11, 0xeaa127faU);
    MD5_STEP(MD5_H, c, d, a, b, x[3], 16, 0xd4ef3085U);
    MD5_STEP(MD5_H, b, c, d, a, x[6], 23, 0x04881d05U);
    MD5_STEP(MD5_H, a, b, c, d, x[9], 4, 0xd9d4d039U);
    MD5_STEP(MD5_H, d, a, b, c, x[12], 11, 0xe6db99e5U);
    MD5_STEP(MD5_H, c, d, a, b, x[15], 16, 0x1fa27cf8U);
    MD5_STEP(MD5_H, b, c, d, a, x[2], 23, 0xc4ac5665U);
    MD5_STEP(MD5_I, a, b, c, d, x[0], 6, 0xf4292244U);
    MD5_STEP(MD5_I, d, a, b, c, x[7], 10, 0x432aff97U);
    MD5_STEP(MD5_I, c, d, a, b, x[14], 15, 0xab9423a7U);
    MD5_STEP(MD5_I, b, c, d, a, x[5], 21, 0xfc93a039U);
    MD5_STEP(MD5_I, a, b, c, d, x[12], 6, 0x655b59c3U);
    MD5_STEP(MD5_I, d, a, b, c, x[3], 10, 0x8f0ccc92U);
    MD5_STEP(MD5_I, c, d, a, b, x[10], 15, 0xffeff47dU);
    MD5_STEP(MD5_I, b, c, d, a, x[1], 21, 0x85845dd1U);
    MD5_STEP(MD5_I, a, b, c, d, x[8], 6, 0x6fa87e4fU);
    MD5_STEP(MD5_I, d, a, b, c, x[15], 10, 0xfe2ce6e0U);
    MD5_STEP(MD5_I, c, d, a, b, x[6], 15, 0xa3014314U);
    MD5_STEP(MD5_I, b, c, d, a, x[13], 21, 0x4e0811a1U);
    MD5_STEP(MD5_I, a, b, c, d, x[4], 6, 0xf7537e82U);
    MD5_STEP(MD5_I, d, a, b, c, x[11], 10, 0xbd3af235U);
    MD5_STEP(MD5_I, c, d, a, b, x[2], 15, 0x2ad7d2bbU);
    MD5_STEP(MD5_I, b, c, d, a, x[9], 21, 0xeb86d391U);
    state[0] += a;
    state[1] += b;
    state[2] += c;
    state[3] += d;
    func_ov062_0217f218(x, 0, sizeof(x));
}

static void func_ov062_0217f1a8(u8 *out, const u32 *in, u32 size) {
    u32 i, j;
    for (i = 0, j = 0; j < size; i++, j += 4) {
        out[j] = (u8)in[i];
        out[j + 1] = (u8)(in[i] >> 8);
        out[j + 2] = (u8)(in[i] >> 16);
        out[j + 3] = (u8)(in[i] >> 24);
    }
}

static void func_ov062_0217f1d4(u32 *out, const u8 *in, u32 size) {
    u32 i, j;
    for (i = 0, j = 0; j < size; i++, j += 4) {
        out[i] = in[j] | ((u32)in[j + 1] << 8) | ((u32)in[j + 2] << 16) | ((u32)in[j + 3] << 24);
    }
}

static void func_ov062_0217f200(u8 *out, const u8 *in, u32 size) {
    u32 i;
    for (i = 0; i < size; i++) {
        out[i] = in[i];
    }
}

static void func_ov062_0217f218(void *out, int value, u32 size) {
    u32 i;
    for (i = 0; i < size; i++) {
        ((s8 *)out)[i] = (s8)value;
    }
}

static void func_ov062_0217f230(u8 *out, const void *data, u32 size) {
    Md5Context ctx;
    func_ov062_0217e86c(&ctx);
    func_ov062_0217e894(&ctx, data, size);
    func_ov062_0217e90c(out, &ctx);
}

static u32 func_ov062_0217f258(void) {
    return OS_TicksToMilliSeconds(OS_GetTick());
}

static void *func_ov062_0217f274(u32 count, u32 size) {
    void *ptr = sAlloc(count * size);
    if (ptr) {
        memset(ptr, 0, count * size);
    }
    return ptr;
}

static void func_ov062_0217f298(void *ptr) {
    sFree(ptr);
}

static int func_ov062_0217f2a8(char *text, int byte) {
    char *p = text;
    int i, digit;
    u8 value = (u8)byte;
    digit = (value & 0xf0) >> 4;
    for (i = 0; i < 2; i++) {
        if (digit <= 9) {
            digit += '0';
        } else {
            digit += 'A' - 10;
        }
        *p++ = digit;
        digit = value & 15;
    }
    *p = 0;
    return p - text;
}

static int func_ov062_0217f2dc(char *out, const s8 *mac) {
    char *p = out;
    int i;
    for (i = 0; i < 6; i++) {
        p += func_ov062_0217f2a8(p, *mac++);
        if (i < 5) {
            *p++ = ':';
        }
    }
    *p = 0;
    return p - out;
}

int func_ov062_0217f310(int priority, int capacity, void (*callback)(const UtilRakuStatus *), UtilAllocFunc alloc,
                        UtilFreeFunc free, u32 stackSize) {
    int result;
    if (sStatus >= 1 && sStatus <= 5) {
        return -10;
    }
    sOptions.capacity = capacity;
    sStatus = 7;
    sReport = callback;
    sAlloc = alloc;
    sFree = free;
    sOptions.stackSize = stackSize;
    result = func_ov062_0217c47c(capacity);
    sStarted = 1;
    if (result < 0) {
        sThreadResult = result;
        return result;
    }
    sStack = sAlloc(sOptions.stackSize);
    if (!sStack) {
        sThreadResult = -1;
        return -1;
    }
    if (OS_IsThreadAvailable() != TRUE) {
        sThreadResult = -9;
        return -9;
    }
    OS_CreateThread(&sThread, func_ov062_0217d8bc, NULL, sStack + (sOptions.stackSize & ~7), sOptions.stackSize,
                    priority);
    sStatus = 1;
    sOptions.deadline = func_ov062_0217f258() + 60000;
    sCancel = FALSE;
    memset(&sResult, 0, sizeof(sResult));
    func_ov062_0217f4d8();
    OS_WakeupThreadDirect(&sThread);
    sThreadStarted = TRUE;
    return 1;
}

int func_ov062_0217f3f8(void) {
    int status, result;
    if (sThreadStarted) {
        status = sStatus;
        sCancel = TRUE;
        while (sStatus >= 1 && sStatus <= 5) {
            OS_Sleep(100);
        }
        OS_Sleep(500);
        while (!OS_IsThreadTerminated(&sThread)) {
            OS_WakeupThreadDirect(&sThread);
            OS_JoinThread(&sThread);
        }
        if (sStack) {
            sFree(sStack);
            sStack = NULL;
        }
        sThreadStarted = FALSE;
        if (status != sStatus) {
            func_ov062_0217f4d8();
        }
    }
    if (sStarted > 0) {
        result = func_ov062_0217c520();
        sStarted = 0;
        return result;
    }
    return -10;
}

static int func_ov062_0217f48c(UtilRakuStatus *status) {
    status->state = sStatus;
    if (sOptions.deadline == -1) {
        status->remaining = -1;
    } else {
        status->remaining = sOptions.deadline - func_ov062_0217f258();
    }
    status->result = sThreadResult;
    return 1;
}

int func_ov062_0217f4c4(UtilRakuConfig *config) {
    memcpy(config, &sResult, sizeof(sResult));
    return 1;
}

static void func_ov062_0217f4d8(void) {
    UtilRakuStatus status;
    func_ov062_0217f48c(&status);
    sReport(&status);
}
