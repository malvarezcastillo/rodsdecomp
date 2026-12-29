#include <util_private.h>
#include <stddef.h>

#include <nitroWiFi.h>
#include <nitroWiFi/cps.h>

#pragma thumb on

#define AOSS_PORT 22416
#define AOSS_LOCAL_ADDRESS 0xc0a80b65
#define AOSS_ROUTER_ADDRESS 0xc0a80b01
#define AOSS_MTU 1500

typedef struct Retry {
    s16 count;
    s16 delay;
} Retry;

typedef struct TimeLimit {
    int seconds;
    int usec;
} TimeLimit;

typedef struct StationId {
    u8 mac[6];
    u16 sequence;
} StationId;

typedef struct AossHeader {
    u16 version;
    u16 reserved[2];
    u16 command;
    u16 reserved_08;
    u16 length;
    u16 flags;
    u8 checksum;
    u8 protocol;
    StationId id;
} AossHeader;

typedef struct Datagram {
    int socket;
    int length;
    u32 unk_08;
    AossHeader header;
    u8 data[AOSS_MTU - sizeof(AossHeader)];
    u8 unk_5e8[16];
} Datagram; // size: 0x5f8

typedef struct Block {
    u8 type;
    u8 flags;
    u16 length;
    u8 data[1];
} Block;

typedef struct Field {
    u8 type;
    u8 flags;
    u16 length;
    u16 next;
    u8 data[1];
} Field;

typedef struct AossAddress {
    u32 router;
    u32 unk_04[3];
    u32 local;
} AossAddress;

typedef struct AossClient {
    const u8 *name;
    int length;
    u32 requested;
    u32 available;
    u32 router;
    u32 netmask;
    s8 configured;
    s8 type;
} AossClient;

typedef struct AossContext {
    u8 field0[128];
    u8 field1[128];
    u32 field2;
    u8 unk_104[0x7c];
    u8 extra[2][128];
} AossContext;

typedef struct WepProfile {
    int unk_00;
    u32 length;
    u8 ssid[40];
    u8 keys[4][64];
} WepProfile;

typedef struct Profile {
    int unk_00;
    u32 length;
    u8 ssid[40];
    u8 key[64];
} Profile;

typedef struct ProfileSet {
    u8 unk_00[8];
    WepProfile wep[2];
    Profile other[2];
    u8 unk_348[8];
} ProfileSet; // size: 0x350

typedef struct StreamState {
    u32 i, j;
    u8 *table;
    u32 size;
} StreamState;

typedef struct RandomState {
    u32 seed;
    u32 multiplier;
    u32 increment;
} RandomState;

static void *func_ov062_0217ae40(u32 name, s32 size);
static void func_ov062_0217ae58(u32 name, void *memory, s32 size);

static u8 sProfileTypes[] = {9, 8};
static int sLastStatus = -1;
static int sSocket = -1;
static SOCConfig sSoc = {
    SOC_VENDOR_NINTENDO, SOC_VERSION, func_ov062_0217ae40, func_ov062_0217ae58, 0, {0}, {0}, {0}, {0}, {0}, 4096, 4096};
#define AOSS_SSID "ESSID-AOSS"
#define AOSS_VENDOR "MELCO"

static UtilAossList *sNetworks;
static int sError;
static int sUseCipher;
static UtilAossResult *sResult;
static Datagram *sPacket;
static BOOL sSeeded;
static RandomState sRandom;
static AossClient sClient;
static AossContext sContext;
static u32 sCrcTable[256];
static ProfileSet sProfiles[2];
static u8 sStation[8];
static u8 sStreamKey[120];

static void *func_ov062_02178e84(u32 size);
static void func_ov062_02178e94(void *memory);
static int func_ov062_02178f94(UtilAossWork *work);
static u32 func_ov062_021799ac(u32 address, u32 mask);
static void func_ov062_021799c4(void);
static void func_ov062_021799f0(UtilAossWork *work);
static void func_ov062_02179a48(int error);
static int func_ov062_02179a54(void);
static int func_ov062_02179a60(UtilAossWork *work);
static int func_ov062_02179c58(const u8 *text, int length);
static int func_ov062_02179c7c(const UtilAossList *list);
static int func_ov062_02179cf8(UtilAossTarget *target);
static void func_ov062_02179d3c(int count, StationId *ids, const u8 *mac);
static int func_ov062_02179d6c(int status);
static int func_ov062_02179d98(int state, Datagram *packet, int *retries, StationId *ids, int socket);
static int func_ov062_02179e38(int state, Datagram *packet, int *retries, StationId *ids);
static int func_ov062_02179f14(int state, Datagram *packet, int *retries, StationId *ids);
static int func_ov062_02179fec(int state, Datagram *packet, int *retries, StationId *ids);
static int func_ov062_0217a090(AossHeader *header);
static int func_ov062_0217a184(int command, const u8 *id);
static int func_ov062_0217a1c8(const StationId *expected, StationId *actual);
static int func_ov062_0217a214(const u8 *data, AossContext *context);
static u32 func_ov062_0217a2d0(const u8 *data, int length);
static int func_ov062_0217a2f4(const Block *block, WepProfile *profile);
static int func_ov062_0217a448(const Block *block, Profile *profile);
static int func_ov062_0217a500(const Block *block, u8 *out);
static int func_ov062_0217a530(int index, const Block *block, int length, ProfileSet *profiles, AossContext *context);
static int func_ov062_0217a640(int flags);
static int func_ov062_0217a650(int state, AossAddress *addresses, StationId *ids, int socket);
static int func_ov062_0217a6a4(AossAddress *addresses, StationId *ids, int socket);
static int func_ov062_0217a7e8(AossAddress *addresses, StationId *ids, int socket);
static int func_ov062_0217a8c4(AossAddress *addresses, StationId *ids, int socket);
static s16 func_ov062_0217a930(Field *field);
static void func_ov062_0217a9bc(int useCipher, u8 *out, const void *data, s16 *length, s16 *flags, s8 *checksum);
static void func_ov062_0217aa10(AossHeader *header, int command, int length, int flags, s8 checksum, s8 protocol,
                                const StationId *id);
static int func_ov062_0217aa68(const AossHeader *header, int length, int broadcast, int socket);
static int func_ov062_0217aad0(const u8 *input, u8 *output, int size, s8 *checksum, u8 *salt, const u8 *key,
                               int keySize);
static int func_ov062_0217ab4c(const u8 *input, u8 *output, int size, int checksum, const u8 *salt, const u8 *key,
                               int keySize);
static void func_ov062_0217abd4(StreamState *state, const u8 *key, u32 keySize, u32 size);
static void func_ov062_0217ac38(StreamState *state, u8 *output, const u8 *input, u32 size);
static int func_ov062_0217ac64(StreamState *state);
static u8 func_ov062_0217aca4(const u8 *data, int size);
static u32 func_ov062_0217accc(u32 crc, const u8 *data, int size, int initialized, u32 *table);
static void func_ov062_0217ad04(int type, u32 *table);
static int func_ov062_0217ad3c(void *data, int size, const char *key, int keySize);
static void func_ov062_0217adb8(int round, char *out, int size, const char *key, int keySize);
static void func_ov062_0217adec(const char *mask, u8 *data, int size);
static void func_ov062_0217ae10(u8 *data, int size, u8 *temp);
static void *func_ov062_0217ae40(u32 name, s32 size);
static void func_ov062_0217ae58(u32 name, void *memory, s32 size);
static int func_ov062_0217ae68(u32 address, u32 mask, u32 router);
static int func_ov062_0217aec0(void);
static int func_ov062_0217aee4(const void *a, const void *b, int size);
static void func_ov062_0217af04(void *dest, const void *src, int size);
static void func_ov062_0217af14(void *dest, int value, int size);
static int func_ov062_0217af20(int socket, void *buffer, int size, int flags, SOCSockAddrIn *from, int *fromLength);
static int func_ov062_0217af34(int count, SOCPollFD *read, SOCPollFD *write, SOCPollFD *except, TimeLimit *limit);
static int func_ov062_0217af88(int socket, const void *buffer, int size, int flags, SOCSockAddrIn *to, int toLength);
static int func_ov062_0217af98(int socket, int level, int option, void *value, int size);
static int func_ov062_0217af9c(int family, int type, int protocol);
static int func_ov062_0217afa4(int socket, SOCSockAddrIn *address, int size);
static int func_ov062_0217afb0(int socket);
static u32 func_ov062_0217afb8(u32 value);
static u16 func_ov062_0217afe0(u16 value);
static u32 func_ov062_0217aff8(u32 value);
static u16 func_ov062_0217b020(u16 value);
static int func_ov062_0217b038(const void *str);
static u16 func_ov062_0217b04c(void);
static void func_ov062_0217b0bc(SOCPollFD *set);
static void func_ov062_0217b0c8(int socket, SOCPollFD *set);

static void *func_ov062_02178e84(u32 size) {
    return gUtilAossAlloc(size);
}

static void func_ov062_02178e94(void *memory) {
    gUtilAossFree(memory);
}

int func_ov062_02178ea4(UtilAossWork *work) {
    int invalid;
    if (work->options[0] == 0 || work->options[0] < -1 || work->options[1] < -1 || work->options[2] == 0 ||
        work->options[2] < -1 || work->options[3] < -1 || work->options[4] < -1 || work->name.length == 0 ||
        work->name.length > 256 || work->name.name[work->name.length - 1] != 0) {
        invalid = -1;
    } else {
        invalid = 0;
    }
    if (!gUtilAossAlloc || !gUtilAossFree) {
        invalid = -1;
    }
    if (invalid == -1) {
        work->status = 15;
        func_ov062_021799c4();
        return -1;
    }
    sPacket = func_ov062_02178e84(sizeof(Datagram));
    if (!sPacket) {
        work->status = 15;
        func_ov062_021799c4();
        return -1;
    }
    func_ov062_02179d6c(-1);
    invalid = func_ov062_02178f94(work);
    func_ov062_02178e94(sPacket);
    func_ov062_021799c4();
    if (sSocket != -1) {
        func_ov062_0217afb0(sSocket);
    }
    return invalid;
}

// Fake match: the original computes both parts of the timeout again when the state changes.
#pragma push
#pragma opt_loop_invariants off

static int func_ov062_02178f94(UtilAossWork *work) {
    StationId ids[3];
    UtilAossTarget target;
    AossAddress addresses;
    Retry scan = {-1, -1};
    Retry exchange = {0};
    int enabled;
    int retries;
    SOCSockAddrIn peer;
    int peerLength;
    SOCPollFD set;
    TimeLimit limit;
    SOCSockAddrIn local;
    s16 i;
    int scanResult;
    int result;
    int state, next;
    u32 address;
    Datagram *packet;
    int seconds, usec, timeout;
    int scanDelay;

    state = 0;
    enabled = 1;
    retries = 0;
    address = 0;
    func_ov062_0217af14(ids, 0, sizeof(ids));
    scan.count = work->options[0];
    if (scan.count == -1) {
        scan.count = 10;
    }
    exchange.count = work->options[2];
    if (exchange.count == -1) {
        exchange.count = 10;
    }
    scan.delay = work->options[1];
    if (scan.delay == -1) {
        scan.delay = 100;
    }
    exchange.delay = work->options[3];
    if (exchange.delay == -1) {
        exchange.delay = 100;
    }
    timeout = work->options[4];
    if (timeout == -1) {
        timeout = 2000;
    }
    func_ov062_021799f0(work);
    if ((sClient.requested & 1) != 1) {
        func_ov062_02179a48(19);
        work->status = 15;
        func_ov062_021799c4();
        return -1;
    }
    i = 0;
    func_ov062_02179d6c(0);
    scanDelay = scan.delay;
    for (;; i++) {
        if (sNetworks) {
            func_ov062_02178e94(sNetworks);
            sNetworks = NULL;
        }
        if (func_ov062_0217b34c(&sNetworks) == -1) {
            work->status = 15;
            func_ov062_021799c4();
            return -1;
        }
        result = func_ov062_02179c7c(sNetworks);
        if (result == 4) {
            work->status = 2;
            func_ov062_021799c4();
            return -1;
        }
        if (result == 0) {
            break;
        }
        if (i >= scan.count) {
            work->status = 1;
            func_ov062_021799c4();
            return -1;
        }
        func_ov062_0217b694(scanDelay);
    }
    func_ov062_02179d6c(1);
    func_ov062_0217af14(&target, 0, sizeof(target));
    if (func_ov062_02179cf8(&target) != 0) {
        work->status = 15;
        func_ov062_021799c4();
        return -1;
    }
    sResult = func_ov062_02178e84(sizeof(UtilAossResult));
    if (!sResult) {
        work->status = 15;
        func_ov062_021799c4();
        return -1;
    }
    func_ov062_0217af14(sResult, 0, sizeof(UtilAossResult));
    for (i = 0; i < scan.count; i++) {
        result = func_ov062_0217b4c4(&target, sResult);
        if (result == -1) {
            work->status = 15;
            func_ov062_021799c4();
            return -1;
        }
        // The original checks the result a second time in each connection loop.
        if (result == 0) {
            if (result != 0 || sResult->connected == TRUE) {
                break;
            }
        }
        func_ov062_0217b694(scanDelay);
    }
    if (i == scan.count) {
        work->status = 15;
        func_ov062_021799c4();
        return -1;
    }
    if (func_ov062_0217ae68(AOSS_LOCAL_ADDRESS, 0xffffff00, AOSS_LOCAL_ADDRESS) != 0) {
        func_ov062_02179a48(12);
        work->status = 15;
        func_ov062_021799c4();
        return -1;
    }
    func_ov062_021799c4();
    func_ov062_02179d3c(3, ids, work->mac);

    sSocket = func_ov062_0217af9c(SOC_AF_INET, SOC_SOCK_DGRAM, 0);
    if (sSocket < 0) {
        work->status = 15;
        func_ov062_021799c4();
        return -1;
    }
    if (func_ov062_0217af98(sSocket, SOC_SOL_SOCKET, 1, &enabled, sizeof(enabled)) < 0) {
        func_ov062_02179a48(11);
        work->status = 15;
        func_ov062_021799c4();
        return -1;
    }
    func_ov062_0217af14(&local, 0, sizeof(local));
    local.family = SOC_AF_INET;
    local.addr.addr = func_ov062_0217afb8(AOSS_LOCAL_ADDRESS);
    local.port = func_ov062_0217afe0(AOSS_PORT);
    if (func_ov062_0217afa4(sSocket, &local, sizeof(local)) < 0) {
        work->status = 15;
        func_ov062_021799c4();
        return -1;
    }
restart:
    packet = sPacket;
    func_ov062_0217af14(&addresses, 0, sizeof(addresses));
    addresses.local = AOSS_LOCAL_ADDRESS;
    addresses.router = AOSS_ROUTER_ADDRESS;
    seconds = timeout / 1000;
    usec = (timeout % 1000) * 1000;
    while (TRUE) {
        if (state == 1 && sClient.configured != 1) {
            if (sSocket != -1) {
                func_ov062_0217afb0(sSocket);
            }
            sSocket = -1;
            if (func_ov062_0217aec0() != 0) {
                work->status = 15;
                func_ov062_021799c4();
                return -1;
            }
            sNetworks = func_ov062_02178e84(sizeof(UtilAossList));
            if (!sNetworks) {
                work->status = 15;
                func_ov062_021799c4();
                return -1;
            }
            for (;; i++) {
                if (sNetworks) {
                    func_ov062_02178e94(sNetworks);
                    sNetworks = NULL;
                }
                scanResult = func_ov062_0217b34c(&sNetworks);
                if (scanResult == -1) {
                    work->status = 15;
                    func_ov062_021799c4();
                    return -1;
                }
                result = func_ov062_02179c7c(sNetworks);
                if (result == 4) {
                    work->status = 2;
                    func_ov062_021799c4();
                    return -1;
                }
                if (result == 0) {
                    break;
                }
                if (i >= scan.count) {
                    work->status = 1;
                    func_ov062_021799c4();
                    return -1;
                }
                func_ov062_0217b694(scanDelay);
            }
            if (scanResult == -1) {
                work->status = 15;
                func_ov062_021799c4();
                return -1;
            }
            sResult = func_ov062_02178e84(sizeof(UtilAossResult));
            if (!sResult) {
                work->status = 15;
                func_ov062_021799c4();
                return -1;
            }
            func_ov062_0217af14(sResult, 0, sizeof(UtilAossResult));
            for (i = 0; i < scan.count; i++) {
                result = func_ov062_0217b4c4(&target, sResult);
                if (result == -1) {
                    work->status = 15;
                    func_ov062_021799c4();
                    return -1;
                }
                if (result == 0) {
                    if (result != 0 || sResult->connected == TRUE) {
                        break;
                    }
                }
                func_ov062_0217b694(scanDelay);
            }
            if (i == scan.count) {
                work->status = 15;
                func_ov062_021799c4();
                return -1;
            }
            address = func_ov062_021799ac(sClient.router, sClient.netmask);
            if (func_ov062_0217ae68(address, sClient.netmask, address) != 0) {
                func_ov062_02179a48(12);
                work->status = 15;
                func_ov062_021799c4();
                return -1;
            }
            sClient.configured = TRUE;
            func_ov062_021799c4();
            sSocket = func_ov062_0217af9c(SOC_AF_INET, SOC_SOCK_DGRAM, 0);
            if (sSocket < 0) {
                work->status = 15;
                func_ov062_021799c4();
                return -1;
            }
            if (func_ov062_0217af98(sSocket, SOC_SOL_SOCKET, 1, &enabled, sizeof(enabled)) < 0) {
                func_ov062_02179a48(11);
                work->status = 15;
                func_ov062_021799c4();
                return -1;
            }
            func_ov062_0217af14(&local, 0, sizeof(local));
            local.family = SOC_AF_INET;
            local.addr.addr = func_ov062_0217afb8(address);
            local.port = func_ov062_0217afe0(AOSS_PORT);
            if (func_ov062_0217afa4(sSocket, &local, sizeof(local)) < 0) {
                work->status = 15;
                func_ov062_021799c4();
                return -1;
            }
        }
        if (func_ov062_0217a650(state, &addresses, ids, sSocket) == -1) {
            func_ov062_02179a48(state + 0x1000);
            work->status = 15;
            func_ov062_021799c4();
            return -1;
        }
        func_ov062_0217af14(packet, 0, sizeof(*packet));
        func_ov062_0217b0bc(&set);
        func_ov062_0217b0c8(sSocket, &set);
        limit.seconds = seconds;
        limit.usec = usec;
        if (func_ov062_0217af34(sSocket + 1, &set, NULL, NULL, &limit) <= 0) {
            retries++;
            if (retries > exchange.count) {
                if (state == 0) {
                    func_ov062_02179a48(15);
                } else if (state == 1) {
                    func_ov062_02179a48(16);
                } else {
                    func_ov062_02179a48(17);
                }
                result = -1;
                break;
            }
            func_ov062_0217b694(exchange.delay);
            continue;
        }
        peerLength = sizeof(peer);
        result = func_ov062_0217af20(sSocket, &packet->header, AOSS_MTU, 0, &peer, &peerLength);
        packet->socket = sSocket;
        packet->length = func_ov062_0217b020(result);
        next = func_ov062_02179d98(state, packet, &retries, ids, sSocket);
        if (next == 100) {
            result = 0;
            break;
        }
        if (next == -1) {
            result = -1;
            break;
        }
        if (state != next) {
            if (next == 2) {
                if (sSocket != -1) {
                    func_ov062_0217afb0(sSocket);
                }
                sSocket = -1;
                if (func_ov062_0217aec0() != 0) {
                    work->status = 15;
                    func_ov062_021799c4();
                    return -1;
                }
                i = 0;
                func_ov062_02179d6c(4);
                for (;; i++) {
                    if (sNetworks) {
                        func_ov062_02178e94(sNetworks);
                        sNetworks = NULL;
                    }
                    if (func_ov062_0217b34c(&sNetworks) == -1) {
                        work->status = 15;
                        func_ov062_021799c4();
                        return -1;
                    }
                    result = func_ov062_02179c7c(sNetworks);
                    if (result == 4) {
                        work->status = 2;
                        func_ov062_021799c4();
                        return -1;
                    }
                    if (result == 0) {
                        break;
                    }
                    if (i >= scan.count) {
                        work->status = 1;
                        func_ov062_021799c4();
                        return -1;
                    }
                    func_ov062_0217b694(scanDelay);
                }
                sResult = func_ov062_02178e84(sizeof(UtilAossResult));
                if (!sResult) {
                    work->status = 15;
                    func_ov062_021799c4();
                    return -1;
                }
                func_ov062_0217af14(sResult, 0, sizeof(UtilAossResult));
                for (i = 0; i < scan.count; i++) {
                    result = func_ov062_0217b4c4(&target, sResult);
                    if (result == -1) {
                        work->status = 15;
                        func_ov062_021799c4();
                        return -1;
                    }
                    if (result == 0) {
                        if (result != 0 || sResult->connected == TRUE) {
                            break;
                        }
                    }
                    func_ov062_0217b694(scanDelay);
                }
                if (i == scan.count) {
                    work->status = 15;
                    func_ov062_021799c4();
                    return -1;
                }
                if (func_ov062_0217ae68(address, sClient.netmask, address) != 0) {
                    func_ov062_02179a48(12);
                    work->status = 15;
                    func_ov062_021799c4();
                    return -1;
                }
                func_ov062_021799c4();
                sSocket = func_ov062_0217af9c(SOC_AF_INET, SOC_SOCK_DGRAM, 0);
                if (sSocket < 0) {
                    work->status = 15;
                    func_ov062_021799c4();
                    return -1;
                }
                if (func_ov062_0217af98(sSocket, SOC_SOL_SOCKET, 1, &enabled, sizeof(enabled)) < 0) {
                    func_ov062_02179a48(11);
                    work->status = 15;
                    func_ov062_021799c4();
                    return -1;
                }
                func_ov062_0217af14(&local, 0, sizeof(local));
                local.family = SOC_AF_INET;
                local.addr.addr = func_ov062_0217afb8(address);
                local.port = func_ov062_0217afe0(AOSS_PORT);
                if (func_ov062_0217afa4(sSocket, &local, sizeof(local)) < 0) {
                    work->status = 15;
                    func_ov062_021799c4();
                    return -1;
                }
            }
            state = next;
            goto restart;
        }
        state = next;
        if (retries > exchange.count) {
            if (state == 0) {
                func_ov062_02179a48(15);
            } else if (state == 1) {
                func_ov062_02179a48(16);
            } else {
                func_ov062_02179a48(17);
            }
            result = -1;
            break;
        }
        func_ov062_0217b694(exchange.delay);
        goto restart;
    }
    if (sSocket != -1) {
        func_ov062_0217afb0(sSocket);
    }
    sSocket = -1;
    if (func_ov062_0217aec0() != 0) {
        work->status = 15;
        func_ov062_021799c4();
        return -1;
    }
    if (result != 0) {
        int status;
        switch (func_ov062_02179a54()) {
            case 15:
                status = 3;
                break;
            case 16:
                status = 4;
                break;
            case 17:
                status = 5;
                break;
            case 20:
                status = 7;
                break;
            case 21:
                status = 8;
                break;
            default:
                status = 15;
                break;
        }
        work->status = status;
        func_ov062_021799c4();
        return -1;
    }
    if (func_ov062_02179a60(work) != 0) {
        work->status = 6;
        func_ov062_021799c4();
        return -1;
    }
    return 0;
}

#pragma pop

static u32 func_ov062_021799ac(u32 address, u32 mask) {
    u32 network = address & mask;
    u32 next = network | ((address & ~mask) + 1);
    if (next >= (network | ~mask)) {
        next = network | 1;
    }
    return next;
}

static void func_ov062_021799c4(void) {
    if (sResult) {
        func_ov062_02178e94(sResult);
        sResult = NULL;
    }
    if (sNetworks) {
        func_ov062_02178e94(sNetworks);
        sNetworks = NULL;
    }
}

static void func_ov062_021799f0(UtilAossWork *work) {
    func_ov062_0217af14(sStation, 0, sizeof(sStation));
    sError = 1;
    func_ov062_0217af14(&sClient, 0, sizeof(sClient));
    sClient.name = work->name.name;
    sClient.length = work->name.length;
    sClient.requested = work->profileMask & 15;
    sClient.type = work->name.type;
    sClient.available = 0;
    sClient.router = AOSS_ROUTER_ADDRESS;
    sClient.configured = FALSE;
}

static void func_ov062_02179a48(int error) {
    sError = error;
}

static int func_ov062_02179a54(void) {
    return sError;
}

static int func_ov062_02179a60(UtilAossWork *work) {
    UtilAossConfig *config = &work->config;
    WepProfile *wep40 = &sProfiles[0].wep[0];
    WepProfile *wep104 = &sProfiles[0].wep[1];
    Profile *p2 = &sProfiles[0].other[0];
    Profile *p3 = &sProfiles[0].other[1];
    if (!config) {
        return -1;
    }
    work->profileMask = sClient.requested & sClient.available;
    func_ov062_0217af14(config, 0, sizeof(*config));
    if (work->profileMask & 1) {
        func_ov062_0217af04(config->keys40[0], wep40->keys[0], wep40->length);
        func_ov062_0217af04(config->keys40[1], wep40->keys[1], wep40->length);
        func_ov062_0217af04(config->keys40[2], wep40->keys[2], wep40->length);
        func_ov062_0217af04(config->keys40[3], wep40->keys[3], wep40->length);
        if (func_ov062_02179c58(wep40->ssid, func_ov062_0217b038(wep40->ssid))) {
            goto fail;
        }
        func_ov062_0217af04(config->ssid40, wep40->ssid, func_ov062_0217b038(wep40->ssid));
    }
    if (work->profileMask & 2) {
        func_ov062_0217af04(config->keys104[0], wep104->keys[0], wep104->length);
        func_ov062_0217af04(config->keys104[1], wep104->keys[1], wep104->length);
        func_ov062_0217af04(config->keys104[2], wep104->keys[2], wep104->length);
        func_ov062_0217af04(config->keys104[3], wep104->keys[3], wep104->length);
        if (func_ov062_02179c58(wep104->ssid, func_ov062_0217b038(wep104->ssid))) {
            goto fail;
        }
        func_ov062_0217af04(config->ssid104, wep104->ssid, func_ov062_0217b038(wep104->ssid));
    }

    if (work->profileMask & 4) {
        if (func_ov062_02179c58(p2->key, p2->length - 1)) {
            goto fail;
        }
        func_ov062_0217af04(config->key_92, p2->key, p2->length);
        if (func_ov062_02179c58(p2->ssid, func_ov062_0217b038(p2->ssid))) {
            goto fail;
        }
        func_ov062_0217af04(config->ssid_d2, p2->ssid, func_ov062_0217b038(p2->ssid));
    }
    if (work->profileMask & 8) {
        if (func_ov062_02179c58(p3->key, p3->length - 1)) {
            goto fail;
        }
        func_ov062_0217af04(config->key_f3, p3->key, p3->length);
        if (func_ov062_02179c58(p3->ssid, func_ov062_0217b038(p3->ssid))) {
            goto fail;
        }
        func_ov062_0217af04(config->ssid_133, p3->ssid, func_ov062_0217b038(p3->ssid));
    }
    work->status = 0;
    return 0;
fail:
    func_ov062_0217af14(config, 0, sizeof(*config));
    return -1;
}

static int func_ov062_02179c58(const u8 *text, int length) {
    int i;
    u8 c;
    for (i = 0; i < length; i++) {
        c = *text++;
        if (c < 0x20 || c > 0x7f) {
            return -1;
        }
    }
    return 0;
}

static int func_ov062_02179c7c(const UtilAossList *list) {
    int result = 0;
    int matches;
    int i;
    int count;
    matches = 0;
    count = list->count;
    if (count == 0) {
        return 5;
    }
    if ((u32)count > 64) {
        count = 64;
    }
    for (i = 0; i < count; i++) {
        if ((list->networks[i].type & 1) && list->networks[i].length == func_ov062_0217b038(AOSS_SSID) &&
            func_ov062_0217aee4(list->networks[i].ssid, AOSS_SSID, func_ov062_0217b038(AOSS_SSID)) == 0) {
            matches++;
        }
    }
    if (matches > 1) {
        result = 4;
    }
    if (matches == 0) {
        result = 5;
    }
    return result;
}

static int func_ov062_02179cf8(UtilAossTarget *target) {
    target->length = func_ov062_0217b038(AOSS_SSID);
    func_ov062_0217af04(target->ssid, AOSS_SSID, target->length);
    target->auth = 1;
    target->keyLength = func_ov062_0217b038(AOSS_VENDOR);
    if ((u32)target->keyLength > 13) {
        return -1;
    }
    func_ov062_0217af04(target->key, AOSS_VENDOR, target->keyLength);
    return 0;
}

static void func_ov062_02179d3c(int count, StationId *ids, const u8 *mac) {
    int i;
    for (i = 0; i < count; i++) {
        func_ov062_0217af04(ids[i].mac, mac, 6);
        ids[i].sequence = func_ov062_0217b04c();
        ids[i].sequence = func_ov062_0217afe0(ids[i].sequence);
    }
}

static int func_ov062_02179d6c(int status) {
    if (status == -1) {
        sLastStatus = status;
        return 0;
    }
    if (sLastStatus != status) {
        sLastStatus = status;
        return func_ov062_0217b69c(status);
    }
    return 0;
}

static int func_ov062_02179d98(int state, Datagram *packet, int *retries, StationId *ids, int socket) {
    AossHeader *header = &packet->header;
    if (func_ov062_0217b020(header->version) < 1) {
        (*retries)++;
        return state;
    }
    if (header->protocol != 0x11) {
        (*retries)++;
        return state;
    }
    if (func_ov062_0217a090(&packet->header) > 0) {
        (*retries)++;
        return state;
    }
    switch (func_ov062_0217b020(header->command)) {
        case 0x1010:
            state = func_ov062_02179e38(state, packet, retries, ids);
            break;
        case 0x2010:
            state = func_ov062_02179f14(state, packet, retries, ids);
            break;
        case 0x3010:
            state = func_ov062_02179fec(state, packet, retries, ids);
            break;
    }
    return state;
}

static int func_ov062_02179e38(int state, Datagram *packet, int *retries, StationId *ids) {
    AossHeader *header;
    Block *block;
    int result;
    if (state != 0) {
        (*retries)++;
        return state;
    }
    header = &packet->header;
    block = (Block *)packet->data;
    if (func_ov062_0217a1c8(&ids[0], &header->id) < 0) {
        (*retries)++;
        return state;
    }
    if (!func_ov062_0217b020(block->length)) {
        (*retries)++;
        return state;
    }
    if (block->type == 7) {
        if (func_ov062_0217aff8(*(u32 *)block->data) == -2) {
            func_ov062_02179a48(20);
        } else if (func_ov062_0217aff8(*(u32 *)block->data) == -3) {
            func_ov062_02179a48(21);
        } else {
            func_ov062_02179a48(24);
        }
        return -1;
    }
    if (block->type != 1) {
        (*retries)++;
        return state;
    }
    result = func_ov062_0217a214(block->data, &sContext);
    if (result < 0) {
        if (result == -2) {
            func_ov062_02179a48(22);
            return -1;
        }
        (*retries)++;
        return state;
    }
    sUseCipher = func_ov062_0217a640(func_ov062_0217b020(header->flags));
    *retries = 0;
    return 1;
}

static int func_ov062_02179f14(int state, Datagram *packet, int *retries, StationId *ids) {
    AossHeader *header;
    Block *block;
    if (state != 1) {
        (*retries)++;
        return state;
    }
    header = &packet->header;
    block = (Block *)packet->data;
    if (func_ov062_0217a1c8(&ids[1], &header->id) < 0) {
        (*retries)++;
        return state;
    }
    if (!func_ov062_0217b020(block->length)) {
        (*retries)++;
        return state;
    }
    if (block->type == 7) {
        if (func_ov062_0217aff8(*(u32 *)block->data) == -2) {
            func_ov062_02179a48(20);
        } else if (func_ov062_0217aff8(*(u32 *)block->data) == -3) {
            func_ov062_02179a48(21);
        } else {
            func_ov062_02179a48(24);
        }
        return -1;
    }
    func_ov062_0217af14(sProfiles, 0, sizeof(sProfiles));
    if (func_ov062_0217a530(0, block, func_ov062_0217b020(header->length), sProfiles, &sContext) < 0) {
        (*retries)++;
        return state;
    }
    if (!(sClient.available & sClient.requested)) {
        return state;
    }
    *retries = 0;
    return 2;
}

static int func_ov062_02179fec(int state, Datagram *packet, int *retries, StationId *ids) {
    AossHeader *header;
    Block *block;
    StationId *id;
    if (state != 2) {
        (*retries)++;
        return state;
    }
    block = (Block *)packet->data;
    header = (AossHeader *)((u8 *)packet + offsetof(Datagram, header));
    id = &header->id;
    if (func_ov062_0217a1c8(ids + 2, id) < 0) {
        (*retries)++;
        return state;
    }
    if (block->type != 7) {
        (*retries)++;
        return state;
    }
    if (!func_ov062_0217b020(block->length)) {
        (*retries)++;
        return state;
    }
    if (func_ov062_0217aff8(*(u32 *)block->data) == 0) {
        return 100;
    }
    if (func_ov062_0217aff8(*(u32 *)block->data) == -2) {
        func_ov062_02179a48(20);
        return -1;
    }
    if (func_ov062_0217aff8(*(u32 *)block->data) == -3) {
        func_ov062_02179a48(21);
        return -1;
    }
    func_ov062_02179a48(24);
    return -1;
}

static int func_ov062_0217a090(AossHeader *header) {
    u8 id[8];
    u8 *plain;
    int size, result;
    u8 *data = (u8 *)(header + 1);
    func_ov062_0217af04(id, &header->id, 8);
    if (func_ov062_0217ad3c(id, 8, AOSS_VENDOR, func_ov062_0217b038(AOSS_VENDOR)) == -1) {
        func_ov062_02179a48(2);
        return -100;
    }
    result = func_ov062_0217a184(func_ov062_0217b020(header->command), id);
    if (result) {
        return result;
    }
    if (func_ov062_0217b020(header->command) == 0x1000) {
        func_ov062_0217af04(sStation, id, 8);
    }
    if (!(func_ov062_0217b020(header->flags) & 15)) {
        return 0;
    }
    size = func_ov062_0217b020(*(u16 *)data);
    plain = func_ov062_02178e84(size);
    if (!plain) {
        func_ov062_02179a48(2);
        return 100;
    }
    if (func_ov062_0217ab4c(data + 4, plain, size, header->checksum, data + 2, sStation, 8) < 0) {
        func_ov062_02178e94(plain);
        if (func_ov062_02179a54() == 2) {
            return 100;
        }
        return 200;
    }
    func_ov062_0217af04(data, plain, size);
    header->length = func_ov062_0217afe0(size);
    func_ov062_02178e94(plain);
    return 0;
}

static int func_ov062_0217a184(int command, const u8 *id) {
    int result = 0;
    int i;
    BOOL known = FALSE;
    for (i = 0; i < 6; i++) {
        if (sStation[i]) {
            known = TRUE;
            break;
        }
    }
    if (known) {
        if (func_ov062_0217aee4(sStation, id, 6) != 0) {
            result = 1;
        }
    } else if (command != 0x1000) {
        result = 2;
    }
    return result;
}

static int func_ov062_0217a1c8(const StationId *expected, StationId *actual) {
    int status = 0;
    func_ov062_0217ad3c(actual, 8, AOSS_VENDOR, func_ov062_0217b038(AOSS_VENDOR));
    if (func_ov062_0217aee4(expected, actual, 6)) {
        status = -1;
    } else if (func_ov062_0217b020(expected->sequence) + 1 != func_ov062_0217b020(actual->sequence)) {
        status = -2;
    }
    return status;
}

static int func_ov062_0217a214(const u8 *data, AossContext *context) {
    const Field *field;
    int n;
    func_ov062_0217af14(context, 0, 0x104);
    field = (const Field *)data;
    while (TRUE) {
        n = func_ov062_0217b020(field->length);
        if (n <= 0) {
            return -1;
        }
        switch (field->type) {
            case 0:
                func_ov062_0217af04(context->field0, field->data, n);
                break;
            case 1:
                func_ov062_0217af04(context->field1, field->data, n);
                break;
            case 2:
                func_ov062_0217af04(&context->field2, field->data, n);
                break;
            case 3:
            case 4:
                n = func_ov062_0217b020(field->data[0]);
                if (n <= 0) {
                    return -2;
                }
                break;
            case 5:
                sClient.router = func_ov062_0217aff8(func_ov062_0217a2d0(field->data, n));
                break;
            case 6:
                sClient.netmask = func_ov062_0217aff8(func_ov062_0217a2d0(field->data, n));
                break;
            default:
                return -1;
        }
        if (!field->next) {
            break;
        }
        field = (const Field *)(data + func_ov062_0217b020(field->next));
    }
    return 0;
}

static u32 func_ov062_0217a2d0(const u8 *data, int length) {
    u32 value = 0;
    const u8 *p = data + (length - 1);
    int i;
    for (i = 0; i < length; i++) {
        value = (value << 8) + *p--;
    }
    return value;
}

static int func_ov062_0217a2f4(const Block *block, WepProfile *profile) {
    u32 n;
    const Field *field = (const Field *)(block->data + 2);
    const u8 *base;
    u8 *name = profile->ssid;
    u8 *key3 = profile->keys[3], *key2 = profile->keys[2], *key1 = profile->keys[1], *key0 = profile->keys[0];
    base = (const u8 *)field;
    while (TRUE) {
        n = func_ov062_0217b020(field->length);
        switch (field->type) {
            case 0x10:
            case 0x11:
            case 0x12:
            case 0x13:
                if (n > 5) {
                    return -1;
                }
                break;
            case 0x20:
            case 0x21:
            case 0x22:
            case 0x23:
                if (n > 13) {
                    return -1;
                }
                break;
            case 0x15:
            case 0x25:
                if (n > 33) {
                    return -1;
                }
                break;
        }
        switch (field->type) {
            case 0x10:
            case 0x20:
                func_ov062_0217af04(key0, field->data, n);
                profile->length = n;
                break;
            case 0x11:
            case 0x21:
                func_ov062_0217af04(key1, field->data, n);
                profile->length = n;
                break;
            case 0x12:
            case 0x22:
                func_ov062_0217af04(key2, field->data, n);
                profile->length = n;
                break;
            case 0x13:
            case 0x23:
                func_ov062_0217af04(key3, field->data, n);
                profile->length = n;
                break;

            case 0x15:
            case 0x25:
                if (n && field->data[n - 1] != 0) {
                    return -1;
                }
                func_ov062_0217af04(name, field->data, n);
                break;
            default:
                return -1;
        }
        if (!field->next) {
            break;
        }
        field = (const Field *)(base + func_ov062_0217b020(field->next));
    }
    return 0;
}

static int func_ov062_0217a448(const Block *block, Profile *profile) {
    const Field *field = (const Field *)(block->data + 2);
    u32 n;
    const u8 *base;
    u8 *name = profile->ssid, *key = profile->key;
    base = (const u8 *)field;
    while (TRUE) {
        n = func_ov062_0217b020(field->length);
        switch (field->type) {
            case 0x30:
            case 0x40:
                if (n > 64) {
                    return -1;
                }
                break;
            case 0x35:
            case 0x45:
                if (n > 33) {
                    return -1;
                }
                break;
        }
        switch (field->type) {
            case 0x30:
            case 0x40:
                func_ov062_0217af04(key, field->data, n);
                profile->length = n;
                break;
            case 0x35:
            case 0x45:
                if (n && field->data[n - 1] != 0) {
                    return -1;
                }
                func_ov062_0217af04(name, field->data, n);
                break;
            default:
                return -1;
        }
        if (!field->next) {
            break;
        }
        field = (const Field *)(base + func_ov062_0217b020(field->next));
    }
    return 0;
}

static int func_ov062_0217a500(const Block *block, u8 *out) {
    const Field *field = (const Field *)(block->data + 2);
    int n = func_ov062_0217b020(field->length);
    if (n <= 0) {
        return -1;
    }
    if (field->type != 0x70) {
        return -1;
    }
    func_ov062_0217af04(out, field->data, n);
    return 0;
}

static int func_ov062_0217a530(int index, const Block *block, int length, ProfileSet *profiles, AossContext *context) {
    int found = 0;
    int size, result;
    ProfileSet *set;
    int remaining;
    const Block *current;
    if (length <= 0) {
        return -2;
    }
    do {
        current = block;
        if (current->type == sProfileTypes[index]) {
            break;
        }
        size = func_ov062_0217b020(block->length) + 4;
        length -= size;
        block = (const Block *)((u8 *)block + size);
        if (length <= 0) {
            return -4;
        }
    } while (TRUE);
    block = (const Block *)block->data;
    remaining = func_ov062_0217b020(current->length);
    set = &profiles[index];
    do {
        switch (block->type) {
            case 3:
                result = func_ov062_0217a2f4(block, &set->wep[0]);
                found |= 1;
                break;
            case 4:
                result = func_ov062_0217a2f4(block, &set->wep[1]);
                found |= 2;
                break;
            case 5:
                result = func_ov062_0217a448(block, &set->other[0]);
                found |= 4;
                break;
            case 6:
                result = func_ov062_0217a448(block, &set->other[1]);
                found |= 8;
                break;
            case 10:
                result = func_ov062_0217a500(block, (u8 *)context + (index + 3) * 128);
                break;
            case 0:
            default:
                result = -3;
                break;
        }
        if (result) {
            return result;
        }
        size = func_ov062_0217b020(block->length) + 4;
        remaining -= size;
        block = (const Block *)((u8 *)block + size);
    } while (remaining > 0);
    sClient.available |= found;
    return 0;
}

static int func_ov062_0217a640(int flags) {
    int enabled = 0;
    if (flags & 0x10) {
        enabled = 1;
    }
    return enabled;
}

static int func_ov062_0217a650(int state, AossAddress *addresses, StationId *ids, int socket) {
    switch (state) {
        case 0:
            func_ov062_02179d6c(2);
            return func_ov062_0217a6a4(addresses, ids, socket);
        case 1:
            func_ov062_02179d6c(3);
            return func_ov062_0217a7e8(addresses, ids, socket);
        case 2:
            func_ov062_02179d6c(5);
            return func_ov062_0217a8c4(addresses, ids, socket);
    }
    return -1;
}

static int func_ov062_0217a6a4(AossAddress *addresses, StationId *ids, int socket) {
    StationId id;
    s16 length;
    s16 flags;
    s8 checksum;
    AossHeader *header;
    Block *block;
    u8 *data;
    checksum = 0;
    length = 0;
    flags = 0;
    header = (AossHeader *)sPacket;
    func_ov062_0217af14(header, 0, AOSS_MTU);
    block = func_ov062_02178e84(0x210);
    if (!block) {
        func_ov062_02179a48(2);
        return -1;
    }
    func_ov062_0217af14(block, 0, 0x210);
    data = (u8 *)(header + 1);
    func_ov062_0217af04(sStation, ids, 8);
    func_ov062_0217af04(&id, sStation, 8);
    length = func_ov062_0217a930((Field *)block->data);
    if (length < 0) {
        func_ov062_02179a48(3);
        if (block) {
            func_ov062_02178e94(block);
        }
        return -1;
    }
    block->type = 0;
    block->length = func_ov062_0217afe0(length);
    length += 4;
    func_ov062_0217a9bc(0, data, block, &length, &flags, &checksum);
    flags |= 0x10;
    if (func_ov062_0217ad3c(&id, 8, AOSS_VENDOR, sizeof(AOSS_VENDOR)) != 0) {
        func_ov062_02179a48(2);
        if (block) {
            func_ov062_02178e94(block);
        }
        return -1;
    }
    func_ov062_0217aa10(header, 0x1000, length, flags, checksum, 0x11, &id);
    length += sizeof(AossHeader);
    func_ov062_0217aa68(header, length, 0xff, socket);
    if (block) {
        func_ov062_02178e94(block);
    }
    return 0;
}

static int func_ov062_0217a7e8(AossAddress *addresses, StationId *ids, int socket) {
    StationId id;

    struct {
        u8 type, flags;
        u16 length;
        u32 options;
    } request;

    s16 length, flags;
    s8 checksum;
    AossHeader *header;
    checksum = 0;
    length = 0;
    flags = 0;
    header = (AossHeader *)sPacket;
    func_ov062_0217af14(&request, 0, sizeof(request));
    func_ov062_0217af14(header, 0, AOSS_MTU);
    request.type = 2;
    request.flags = 0;
    request.length = func_ov062_0217afe0(4);
    request.options = sClient.requested;
    request.options = func_ov062_0217afb8(request.options);
    length = sizeof(request);
    func_ov062_0217a9bc(sUseCipher, (u8 *)(header + 1), &request, &length, &flags, &checksum);
    func_ov062_0217af04(&id, &ids[1], 8);
    if (func_ov062_0217ad3c(&id, 8, AOSS_VENDOR, sizeof(AOSS_VENDOR)) != 0) {
        func_ov062_02179a48(2);
        return -1;
    }
    func_ov062_0217aa10(header, 0x2000, length, flags, checksum, 0x11, &id);
    length += sizeof(AossHeader);
    func_ov062_0217aa68(header, length, 0, socket);
    return 0;
}

static int func_ov062_0217a8c4(AossAddress *addresses, StationId *ids, int socket) {
    StationId id;
    AossHeader *header = (AossHeader *)sPacket;
    func_ov062_0217af14(header, 0, AOSS_MTU);
    func_ov062_0217af04(&id, &ids[2], 8);
    func_ov062_0217ad3c(&id, 8, AOSS_VENDOR, func_ov062_0217b038(AOSS_VENDOR));
    func_ov062_0217aa10(header, 0x3000, 0, 0, 0, 0x11, &id);
    func_ov062_0217aa68(header, sizeof(AossHeader), 0, socket);
    return 0;
}

static s16 func_ov062_0217a930(Field *field) {
    s16 total = 0;
    Field *next;
    s16 length;
    s16 size;
    u32 options;
    field->type = sClient.type;
    field->flags = 1;
    length = sClient.length;
    func_ov062_0217af04(field->data, sClient.name, length);
    field->length = func_ov062_0217afe0(length);
    size = length + 6;
    size = ((size + 1) / 2) * 2;
    field->next = func_ov062_0217afe0(size);
    total += size;
    next = (Field *)((u8 *)field + size);
    next->type = 0x60;
    next->flags = 0;
    next->next = func_ov062_0217afe0(0);
    options = func_ov062_0217afb8(14);
    func_ov062_0217af04(next->data, &options, 4);
    next->length = func_ov062_0217afe0(4);
    total += 10;
    return total;
}

static void func_ov062_0217a9bc(int useCipher, u8 *out, const void *data, s16 *length, s16 *flags, s8 *checksum) {
    if (useCipher == 1) {
        *flags = 1;
        func_ov062_0217aad0(data, out + 4, *length, checksum, out + 2, sStation, 8);
        *(u16 *)out = func_ov062_0217afe0(*length);
        *length += 4;
    } else {
        func_ov062_0217af04(out, data, *length);
    }
}

static void func_ov062_0217aa10(AossHeader *header, int command, int length, int flags, s8 checksum, s8 protocol,
                                const StationId *id) {
    header->version = func_ov062_0217afe0(1);
    header->reserved[0] = 0;
    header->reserved[1] = 0;
    header->command = func_ov062_0217afe0(command);
    header->reserved_08 = 0;
    header->length = func_ov062_0217afe0(length);
    header->flags = func_ov062_0217afe0(flags);
    header->checksum = checksum;
    header->protocol = protocol;
    func_ov062_0217af04(&header->id, id, 8);
}

static int func_ov062_0217aa68(const AossHeader *header, int length, int broadcast, int socket) {
    SOCSockAddrIn address;
    func_ov062_0217af14(&address, 0, sizeof(address));
    address.family = SOC_AF_INET;
    address.port = func_ov062_0217afe0(AOSS_PORT);
    address.addr.addr = func_ov062_0217afb8(sClient.router);
    if (broadcast == 0xff || !sClient.configured) {
        address.addr.addr = 0xffffffff;
    }
    return func_ov062_0217af88(socket, header, length, 0, &address, sizeof(address));
}

static int func_ov062_0217aad0(const u8 *input, u8 *output, int size, s8 *checksum, u8 *salt, const u8 *key,
                               int keySize) {
    StreamState state;
    u16 random;
    *checksum = func_ov062_0217aca4(input, size);
    state.table = func_ov062_02178e84(size);
    if (!state.table) {
        return -1;
    }
    random = func_ov062_0217b04c();
    func_ov062_0217af04(salt, &random, 2);
    func_ov062_0217af04(sStreamKey, salt, 2);
    func_ov062_0217af04(sStreamKey + 2, key, keySize);
    func_ov062_0217abd4(&state, sStreamKey, keySize + 2, size);
    func_ov062_0217ac38(&state, output, input, size);
    func_ov062_02178e94(state.table);
    return 0;
}

static int func_ov062_0217ab4c(const u8 *input, u8 *output, int size, int checksum, const u8 *salt, const u8 *key,
                               int keySize) {
    StreamState state;
    int computed;
    state.table = func_ov062_02178e84(size);
    if (!state.table) {
        func_ov062_02179a48(2);
        return -1;
    }
    func_ov062_0217af04(sStreamKey, salt, 2);
    func_ov062_0217af04(sStreamKey + 2, key, keySize);
    func_ov062_0217abd4(&state, sStreamKey, keySize + 2, size);
    func_ov062_0217ac38(&state, output, input, size);
    computed = func_ov062_0217aca4(output, size);
    if (computed != checksum) {
        func_ov062_02179a48(18);
        func_ov062_02178e94(state.table);
        return -1;
    }
    func_ov062_02178e94(state.table);
    return 0;
}

static void func_ov062_0217abd4(StreamState *state, const u8 *key, u32 keySize, u32 size) {
    u8 *table = state->table;
    u32 i, j, k;
    u8 tmp;
    state->j = 0;
    state->i = 0;
    state->size = size;
    for (i = 0; i < size; i++) {
        table[i] = i;
    }
    j = 0;
    k = 0;
    for (i = 0; i < size; i++) {
        tmp = table[i];
        j = (tmp + (j + key[k])) % state->size;
        {
            u8 t = table[j];
            table[j] = tmp;
            table[i] = t;
        }
        k++;
        if (k >= keySize) {
            k = 0;
        }
    }
}

static void func_ov062_0217ac38(StreamState *state, u8 *output, const u8 *input, u32 size) {
    u32 i;
    for (i = 0; i < size; i++) {
        u8 value = func_ov062_0217ac64(state);
        output[i] = input[i] ^ value;
    }
}

static int func_ov062_0217ac64(StreamState *state) {
    u8 *table = state->table;
    u32 size = state->size;
    u8 i = (state->i + 1) % size;
    u8 a = table[i];
    u8 j = (a + state->j) % size;
    u8 b = table[j];
    state->i = i;
    state->j = j;
    table[j] = a;
    table[i] = b;
    return table[(a + b) % state->size];
}

static u8 func_ov062_0217aca4(const u8 *data, int size) {
    return func_ov062_0217accc(~0U, data, size, 0, sCrcTable) ^ ~0U;
}

static u32 func_ov062_0217accc(u32 crc, const u8 *data, int size, int initialized, u32 *table) {
    int i;
    if (!initialized) {
        func_ov062_0217ad04(initialized, table);
    }
    for (i = 0; i < size; i++) {
        crc = (crc >> 8) ^ table[(crc ^ data[i]) & 255];
    }
    return crc;
}

static void func_ov062_0217ad04(int type, u32 *table) {
    u32 value;
    int i, j;
    for (i = 0; i < 256; i++) {
        value = i;
        for (j = 0; j < 8; j++) {
            if (value & 1) {
                value = (value >> 1) ^ 0xedb88320;
            } else {
                value >>= 1;
            }
        }
        table[i] = value;
    }
}

static int func_ov062_0217ad3c(void *data, int size, const char *key, int keySize) {
    char *mask = func_ov062_02178e84(size / 2);
    u8 *temp;
    int i;
    if (!mask) {
        return -1;
    }
    temp = func_ov062_02178e84(size);
    if (!temp) {
        func_ov062_02178e94(mask);
        return -1;
    }
    for (i = 0; i < 2; i++) {
        func_ov062_0217adb8(i, mask, size, key, keySize);
        func_ov062_0217adec(mask, data, size);
        func_ov062_0217ae10(data, size, temp);
    }
    func_ov062_02178e94(mask);
    func_ov062_02178e94(temp);
    return 0;
}

static void func_ov062_0217adb8(int round, char *out, int size, const char *key, int keySize) {
    int n = size / 2;
    int k = round % keySize;
    int i;
    for (i = 0; i < n; i++) {
        out[i] = i;
        out[i] ^= key[k];
        k++;
        if (k >= keySize) {
            k = 0;
        }
    }
}

static void func_ov062_0217adec(const char *mask, u8 *data, int size) {
    int i;
    int half = size / 2;
    for (i = 0; i < half; i++) {
        data[half + i] ^= mask[i];
    }
}

static void func_ov062_0217ae10(u8 *data, int size, u8 *temp) {
    int half = size / 2;
    func_ov062_0217af04(temp, data + half, half);
    func_ov062_0217af04(temp + half, data, half);
    func_ov062_0217af04(data, temp, size);
}

static void *func_ov062_0217ae40(u32 name, s32 size) {
    if (size > 0) {
        return gUtilAossAlloc(size);
    }
    return NULL;
}

static void func_ov062_0217ae58(u32 name, void *memory, s32 size) {
    gUtilAossFree(memory);
}

static int func_ov062_0217ae68(u32 address, u32 mask, u32 router) {
    sSoc.addr.addr = func_ov062_0217afb8(address);
    sSoc.netmask.addr = func_ov062_0217afb8(mask);
    sSoc.router.addr = func_ov062_0217afb8(router);
    if (SOC_Startup(&sSoc) < 0) {
        return -1;
    }
    while (CPSMyIp == 0) {
        OS_Sleep(100);
    }
    return 0;
}

static int func_ov062_0217aec0(void) {
    if (SOC_Cleanup() < 0) {
        return -1;
    }
    return func_ov062_0217b314() != 0 ? -1 : 0;
}

static int func_ov062_0217aee4(const void *a, const void *b, int size) {
    const u8 *x = a, *y = b;
    int diff = 0;
    while (size-- > 0 && (diff = *x - *y) == 0) {
        x++;
        y++;
    }
    return diff;
}

static void func_ov062_0217af04(void *dest, const void *src, int size) {
    MI_CpuCopy8(src, dest, size);
}

static void func_ov062_0217af14(void *dest, int value, int size) {
    MI_CpuFill8(dest, value, size);
}

static int func_ov062_0217af20(int socket, void *buffer, int size, int flags, SOCSockAddrIn *from, int *fromLength) {
    from->len = *fromLength;
    return SOC_RecvFrom(socket, buffer, size, flags, from);
}

static int func_ov062_0217af34(int count, SOCPollFD *read, SOCPollFD *write, SOCPollFD *except, TimeLimit *limit) {
    SOCPollFD fd = *read;
    OSTick ticks = 0;
    ticks += OS_SecondsToTicks(limit->seconds);
    // The utility applies the same conversion to both timeout fields.
    ticks += OS_SecondsToTicks(limit->usec);
    return SOC_Poll(&fd, 1, ticks);
}

static int func_ov062_0217af88(int socket, const void *buffer, int size, int flags, SOCSockAddrIn *to, int toLength) {
    to->len = toLength;
    return SOC_SendTo(socket, buffer, size, flags, to);
}

static int func_ov062_0217af98(int socket, int level, int option, void *value, int size) {
    return socket;
}

static int func_ov062_0217af9c(int family, int type, int protocol) {
    return SOC_Socket(family, type, protocol);
}

static int func_ov062_0217afa4(int socket, SOCSockAddrIn *address, int size) {
    address->len = size;
    return SOC_Bind(socket, address);
}

static int func_ov062_0217afb0(int socket) {
    return SOC_Close(socket);
}

static u32 func_ov062_0217afb8(u32 value) {
    return SOC_HtoNl(value);
}

static u16 func_ov062_0217afe0(u16 value) {
    return SOC_HtoNs(value);
}

static u32 func_ov062_0217aff8(u32 value) {
    return SOC_NtoHl(value);
}

static u16 func_ov062_0217b020(u16 value) {
    return SOC_NtoHs(value);
}

static int func_ov062_0217b038(const void *str) {
    const char *text = str;
    int i = 0;
    while (text[i]) {
        i++;
    }
    return i;
}

static u16 func_ov062_0217b04c(void) {
    RTCTime time;
    u32 seed;
    if (!sSeeded) {
        seed = 0;
        func_ov062_0217af14(&time, 0, sizeof(time));
        if (RTC_GetTime(&time) == RTC_RESULT_SUCCESS) {
            seed += time.hour << 10;
            seed += time.minute << 3;
            seed += time.second;
        }
        sRandom.seed = seed;
        sRandom.multiplier = 0x5d588b65;
        sRandom.increment = 0x269ec3;
        sSeeded = TRUE;
    }
    sRandom.seed = sRandom.multiplier * sRandom.seed + sRandom.increment;
    return ((sRandom.seed >> 16) * 0x7fff) >> 16;
}

static void func_ov062_0217b0bc(SOCPollFD *set) {
    set->fd = 0;
    set->events = 0;
    set->revents = 0;
}

static void func_ov062_0217b0c8(int socket, SOCPollFD *set) {
    set->fd = socket;
    set->events = 1;
}
