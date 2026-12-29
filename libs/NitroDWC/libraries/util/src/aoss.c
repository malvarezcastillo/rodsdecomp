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

static void *UtilAoss_SocAlloc(u32 name, s32 size);
static void UtilAoss_SocFree(u32 name, void *memory, s32 size);

static u8 sProfileTypes[] = {9, 8};
static int sLastStatus = -1;
static int sSocket = -1;
static SOCConfig sSoc = {
    SOC_VENDOR_NINTENDO, SOC_VERSION, UtilAoss_SocAlloc, UtilAoss_SocFree, 0, {0}, {0}, {0}, {0}, {0}, 4096, 4096};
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

static void *UtilAoss_Alloc(u32 size);
static void UtilAoss_Free(void *memory);
static int UtilAoss_RunSession(UtilAossWork *work);
static u32 UtilAoss_GetNextHostAddress(u32 address, u32 mask);
static void UtilAoss_FreeNetworkData(void);
static void UtilAoss_InitClient(UtilAossWork *work);
static void UtilAoss_SetError(int error);
static int UtilAoss_GetError(void);
static int UtilAoss_ExportConfig(UtilAossWork *work);
static int UtilAoss_CheckPrintable(const u8 *text, int length);
static int UtilAoss_CheckSetupNetwork(const UtilAossList *list);
static int UtilAoss_InitTarget(UtilAossTarget *target);
static void UtilAoss_InitStationIds(int count, StationId *ids, const u8 *mac);
static int UtilAoss_NotifyStatus(int status);
static int UtilAoss_HandlePacket(int state, Datagram *packet, int *retries, StationId *ids, int socket);
static int UtilAoss_HandleClientInfoReply(int state, Datagram *packet, int *retries, StationId *ids);
static int UtilAoss_HandleProfileReply(int state, Datagram *packet, int *retries, StationId *ids);
static int UtilAoss_HandleCompletionReply(int state, Datagram *packet, int *retries, StationId *ids);
static int UtilAoss_DecodePacket(AossHeader *header);
static int UtilAoss_CheckStation(int command, const u8 *id);
static int UtilAoss_CheckReplyId(const StationId *expected, StationId *actual);
static int UtilAoss_ParseContext(const u8 *data, AossContext *context);
static u32 UtilAoss_ReadLittleEndian(const u8 *data, int length);
static int UtilAoss_ParseWepProfile(const Block *block, WepProfile *profile);
static int UtilAoss_ParsePassphraseProfile(const Block *block, Profile *profile);
static int UtilAoss_ParseExtraField(const Block *block, u8 *out);
static int UtilAoss_ParseProfiles(int index, const Block *block, int length, ProfileSet *profiles,
                                  AossContext *context);
static int UtilAoss_IsCipherEnabled(int flags);
static int UtilAoss_SendRequest(int state, AossAddress *addresses, StationId *ids, int socket);
static int UtilAoss_SendClientInfo(AossAddress *addresses, StationId *ids, int socket);
static int UtilAoss_SendProfileRequest(AossAddress *addresses, StationId *ids, int socket);
static int UtilAoss_SendCompletion(AossAddress *addresses, StationId *ids, int socket);
static s16 UtilAoss_WriteClientInfo(Field *field);
static void UtilAoss_EncodePayload(int useCipher, u8 *out, const void *data, s16 *length, s16 *flags, s8 *checksum);
static void UtilAoss_InitHeader(AossHeader *header, int command, int length, int flags, s8 checksum, s8 protocol,
                                const StationId *id);
static int UtilAoss_SendPacket(const AossHeader *header, int length, int broadcast, int socket);
static int UtilAoss_Encrypt(const u8 *input, u8 *output, int size, s8 *checksum, u8 *salt, const u8 *key, int keySize);
static int UtilAoss_Decrypt(const u8 *input, u8 *output, int size, int checksum, const u8 *salt, const u8 *key,
                            int keySize);
static void UtilAoss_InitStreamCipher(StreamState *state, const u8 *key, u32 keySize, u32 size);
static void UtilAoss_ApplyStreamCipher(StreamState *state, u8 *output, const u8 *input, u32 size);
static int UtilAoss_GetStreamByte(StreamState *state);
static u8 UtilAoss_CalcChecksum(const u8 *data, int size);
static u32 UtilAoss_UpdateCrc32(u32 crc, const u8 *data, int size, int initialized, u32 *table);
static void UtilAoss_InitCrc32Table(int type, u32 *table);
static int UtilAoss_ScrambleData(void *data, int size, const char *key, int keySize);
static void UtilAoss_MakeScrambleMask(int round, char *out, int size, const char *key, int keySize);
static void UtilAoss_ApplyScrambleMask(const char *mask, u8 *data, int size);
static void UtilAoss_SwapHalves(u8 *data, int size, u8 *temp);
static void *UtilAoss_SocAlloc(u32 name, s32 size);
static void UtilAoss_SocFree(u32 name, void *memory, s32 size);
static int UtilAoss_StartNetwork(u32 address, u32 mask, u32 router);
static int UtilAoss_StopNetwork(void);
static int UtilAoss_CompareMemory(const void *a, const void *b, int size);
static void UtilAoss_CopyMemory(void *dest, const void *src, int size);
static void UtilAoss_FillMemory(void *dest, int value, int size);
static int UtilAoss_ReceiveFrom(int socket, void *buffer, int size, int flags, SOCSockAddrIn *from, int *fromLength);
static int UtilAoss_Select(int count, SOCPollFD *read, SOCPollFD *write, SOCPollFD *except, TimeLimit *limit);
static int UtilAoss_SendTo(int socket, const void *buffer, int size, int flags, SOCSockAddrIn *to, int toLength);
static int UtilAoss_SetSocketOption(int socket, int level, int option, void *value, int size);
static int UtilAoss_CreateSocket(int family, int type, int protocol);
static int UtilAoss_BindSocket(int socket, SOCSockAddrIn *address, int size);
static int UtilAoss_CloseSocket(int socket);
static u32 UtilAoss_HostToNetwork32(u32 value);
static u16 UtilAoss_HostToNetwork16(u16 value);
static u32 UtilAoss_NetworkToHost32(u32 value);
static u16 UtilAoss_NetworkToHost16(u16 value);
static int UtilAoss_GetStringLength(const void *str);
static u16 UtilAoss_GetRandom(void);
static void UtilAoss_ClearPollSet(SOCPollFD *set);
static void UtilAoss_SetPollSocket(int socket, SOCPollFD *set);

static void *UtilAoss_Alloc(u32 size) {
    return gUtilAossAlloc(size);
}

static void UtilAoss_Free(void *memory) {
    gUtilAossFree(memory);
}

int UtilAoss_Run(UtilAossWork *work) {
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
        UtilAoss_FreeNetworkData();
        return -1;
    }
    sPacket = UtilAoss_Alloc(sizeof(Datagram));
    if (!sPacket) {
        work->status = 15;
        UtilAoss_FreeNetworkData();
        return -1;
    }
    UtilAoss_NotifyStatus(-1);
    invalid = UtilAoss_RunSession(work);
    UtilAoss_Free(sPacket);
    UtilAoss_FreeNetworkData();
    if (sSocket != -1) {
        UtilAoss_CloseSocket(sSocket);
    }
    return invalid;
}

// Fake match: the original computes both parts of the timeout again when the state changes.
#pragma push
#pragma opt_loop_invariants off

static int UtilAoss_RunSession(UtilAossWork *work) {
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
    UtilAoss_FillMemory(ids, 0, sizeof(ids));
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
    UtilAoss_InitClient(work);
    if ((sClient.requested & 1) != 1) {
        UtilAoss_SetError(19);
        work->status = 15;
        UtilAoss_FreeNetworkData();
        return -1;
    }
    i = 0;
    UtilAoss_NotifyStatus(0);
    scanDelay = scan.delay;
    for (;; i++) {
        if (sNetworks) {
            UtilAoss_Free(sNetworks);
            sNetworks = NULL;
        }
        if (UtilAossLink_Scan(&sNetworks) == -1) {
            work->status = 15;
            UtilAoss_FreeNetworkData();
            return -1;
        }
        result = UtilAoss_CheckSetupNetwork(sNetworks);
        if (result == 4) {
            work->status = 2;
            UtilAoss_FreeNetworkData();
            return -1;
        }
        if (result == 0) {
            break;
        }
        if (i >= scan.count) {
            work->status = 1;
            UtilAoss_FreeNetworkData();
            return -1;
        }
        UtilAossLink_Sleep(scanDelay);
    }
    UtilAoss_NotifyStatus(1);
    UtilAoss_FillMemory(&target, 0, sizeof(target));
    if (UtilAoss_InitTarget(&target) != 0) {
        work->status = 15;
        UtilAoss_FreeNetworkData();
        return -1;
    }
    sResult = UtilAoss_Alloc(sizeof(UtilAossResult));
    if (!sResult) {
        work->status = 15;
        UtilAoss_FreeNetworkData();
        return -1;
    }
    UtilAoss_FillMemory(sResult, 0, sizeof(UtilAossResult));
    for (i = 0; i < scan.count; i++) {
        result = UtilAossLink_Connect(&target, sResult);
        if (result == -1) {
            work->status = 15;
            UtilAoss_FreeNetworkData();
            return -1;
        }
        // The original checks the result a second time in each connection loop.
        if (result == 0) {
            if (result != 0 || sResult->connected == TRUE) {
                break;
            }
        }
        UtilAossLink_Sleep(scanDelay);
    }
    if (i == scan.count) {
        work->status = 15;
        UtilAoss_FreeNetworkData();
        return -1;
    }
    if (UtilAoss_StartNetwork(AOSS_LOCAL_ADDRESS, 0xffffff00, AOSS_LOCAL_ADDRESS) != 0) {
        UtilAoss_SetError(12);
        work->status = 15;
        UtilAoss_FreeNetworkData();
        return -1;
    }
    UtilAoss_FreeNetworkData();
    UtilAoss_InitStationIds(3, ids, work->mac);

    sSocket = UtilAoss_CreateSocket(SOC_AF_INET, SOC_SOCK_DGRAM, 0);
    if (sSocket < 0) {
        work->status = 15;
        UtilAoss_FreeNetworkData();
        return -1;
    }
    if (UtilAoss_SetSocketOption(sSocket, SOC_SOL_SOCKET, 1, &enabled, sizeof(enabled)) < 0) {
        UtilAoss_SetError(11);
        work->status = 15;
        UtilAoss_FreeNetworkData();
        return -1;
    }
    UtilAoss_FillMemory(&local, 0, sizeof(local));
    local.family = SOC_AF_INET;
    local.addr.addr = UtilAoss_HostToNetwork32(AOSS_LOCAL_ADDRESS);
    local.port = UtilAoss_HostToNetwork16(AOSS_PORT);
    if (UtilAoss_BindSocket(sSocket, &local, sizeof(local)) < 0) {
        work->status = 15;
        UtilAoss_FreeNetworkData();
        return -1;
    }
restart:
    packet = sPacket;
    UtilAoss_FillMemory(&addresses, 0, sizeof(addresses));
    addresses.local = AOSS_LOCAL_ADDRESS;
    addresses.router = AOSS_ROUTER_ADDRESS;
    seconds = timeout / 1000;
    usec = (timeout % 1000) * 1000;
    while (TRUE) {
        if (state == 1 && sClient.configured != 1) {
            if (sSocket != -1) {
                UtilAoss_CloseSocket(sSocket);
            }
            sSocket = -1;
            if (UtilAoss_StopNetwork() != 0) {
                work->status = 15;
                UtilAoss_FreeNetworkData();
                return -1;
            }
            sNetworks = UtilAoss_Alloc(sizeof(UtilAossList));
            if (!sNetworks) {
                work->status = 15;
                UtilAoss_FreeNetworkData();
                return -1;
            }
            for (;; i++) {
                if (sNetworks) {
                    UtilAoss_Free(sNetworks);
                    sNetworks = NULL;
                }
                scanResult = UtilAossLink_Scan(&sNetworks);
                if (scanResult == -1) {
                    work->status = 15;
                    UtilAoss_FreeNetworkData();
                    return -1;
                }
                result = UtilAoss_CheckSetupNetwork(sNetworks);
                if (result == 4) {
                    work->status = 2;
                    UtilAoss_FreeNetworkData();
                    return -1;
                }
                if (result == 0) {
                    break;
                }
                if (i >= scan.count) {
                    work->status = 1;
                    UtilAoss_FreeNetworkData();
                    return -1;
                }
                UtilAossLink_Sleep(scanDelay);
            }
            if (scanResult == -1) {
                work->status = 15;
                UtilAoss_FreeNetworkData();
                return -1;
            }
            sResult = UtilAoss_Alloc(sizeof(UtilAossResult));
            if (!sResult) {
                work->status = 15;
                UtilAoss_FreeNetworkData();
                return -1;
            }
            UtilAoss_FillMemory(sResult, 0, sizeof(UtilAossResult));
            for (i = 0; i < scan.count; i++) {
                result = UtilAossLink_Connect(&target, sResult);
                if (result == -1) {
                    work->status = 15;
                    UtilAoss_FreeNetworkData();
                    return -1;
                }
                if (result == 0) {
                    if (result != 0 || sResult->connected == TRUE) {
                        break;
                    }
                }
                UtilAossLink_Sleep(scanDelay);
            }
            if (i == scan.count) {
                work->status = 15;
                UtilAoss_FreeNetworkData();
                return -1;
            }
            address = UtilAoss_GetNextHostAddress(sClient.router, sClient.netmask);
            if (UtilAoss_StartNetwork(address, sClient.netmask, address) != 0) {
                UtilAoss_SetError(12);
                work->status = 15;
                UtilAoss_FreeNetworkData();
                return -1;
            }
            sClient.configured = TRUE;
            UtilAoss_FreeNetworkData();
            sSocket = UtilAoss_CreateSocket(SOC_AF_INET, SOC_SOCK_DGRAM, 0);
            if (sSocket < 0) {
                work->status = 15;
                UtilAoss_FreeNetworkData();
                return -1;
            }
            if (UtilAoss_SetSocketOption(sSocket, SOC_SOL_SOCKET, 1, &enabled, sizeof(enabled)) < 0) {
                UtilAoss_SetError(11);
                work->status = 15;
                UtilAoss_FreeNetworkData();
                return -1;
            }
            UtilAoss_FillMemory(&local, 0, sizeof(local));
            local.family = SOC_AF_INET;
            local.addr.addr = UtilAoss_HostToNetwork32(address);
            local.port = UtilAoss_HostToNetwork16(AOSS_PORT);
            if (UtilAoss_BindSocket(sSocket, &local, sizeof(local)) < 0) {
                work->status = 15;
                UtilAoss_FreeNetworkData();
                return -1;
            }
        }
        if (UtilAoss_SendRequest(state, &addresses, ids, sSocket) == -1) {
            UtilAoss_SetError(state + 0x1000);
            work->status = 15;
            UtilAoss_FreeNetworkData();
            return -1;
        }
        UtilAoss_FillMemory(packet, 0, sizeof(*packet));
        UtilAoss_ClearPollSet(&set);
        UtilAoss_SetPollSocket(sSocket, &set);
        limit.seconds = seconds;
        limit.usec = usec;
        if (UtilAoss_Select(sSocket + 1, &set, NULL, NULL, &limit) <= 0) {
            retries++;
            if (retries > exchange.count) {
                if (state == 0) {
                    UtilAoss_SetError(15);
                } else if (state == 1) {
                    UtilAoss_SetError(16);
                } else {
                    UtilAoss_SetError(17);
                }
                result = -1;
                break;
            }
            UtilAossLink_Sleep(exchange.delay);
            continue;
        }
        peerLength = sizeof(peer);
        result = UtilAoss_ReceiveFrom(sSocket, &packet->header, AOSS_MTU, 0, &peer, &peerLength);
        packet->socket = sSocket;
        packet->length = UtilAoss_NetworkToHost16(result);
        next = UtilAoss_HandlePacket(state, packet, &retries, ids, sSocket);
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
                    UtilAoss_CloseSocket(sSocket);
                }
                sSocket = -1;
                if (UtilAoss_StopNetwork() != 0) {
                    work->status = 15;
                    UtilAoss_FreeNetworkData();
                    return -1;
                }
                i = 0;
                UtilAoss_NotifyStatus(4);
                for (;; i++) {
                    if (sNetworks) {
                        UtilAoss_Free(sNetworks);
                        sNetworks = NULL;
                    }
                    if (UtilAossLink_Scan(&sNetworks) == -1) {
                        work->status = 15;
                        UtilAoss_FreeNetworkData();
                        return -1;
                    }
                    result = UtilAoss_CheckSetupNetwork(sNetworks);
                    if (result == 4) {
                        work->status = 2;
                        UtilAoss_FreeNetworkData();
                        return -1;
                    }
                    if (result == 0) {
                        break;
                    }
                    if (i >= scan.count) {
                        work->status = 1;
                        UtilAoss_FreeNetworkData();
                        return -1;
                    }
                    UtilAossLink_Sleep(scanDelay);
                }
                sResult = UtilAoss_Alloc(sizeof(UtilAossResult));
                if (!sResult) {
                    work->status = 15;
                    UtilAoss_FreeNetworkData();
                    return -1;
                }
                UtilAoss_FillMemory(sResult, 0, sizeof(UtilAossResult));
                for (i = 0; i < scan.count; i++) {
                    result = UtilAossLink_Connect(&target, sResult);
                    if (result == -1) {
                        work->status = 15;
                        UtilAoss_FreeNetworkData();
                        return -1;
                    }
                    if (result == 0) {
                        if (result != 0 || sResult->connected == TRUE) {
                            break;
                        }
                    }
                    UtilAossLink_Sleep(scanDelay);
                }
                if (i == scan.count) {
                    work->status = 15;
                    UtilAoss_FreeNetworkData();
                    return -1;
                }
                if (UtilAoss_StartNetwork(address, sClient.netmask, address) != 0) {
                    UtilAoss_SetError(12);
                    work->status = 15;
                    UtilAoss_FreeNetworkData();
                    return -1;
                }
                UtilAoss_FreeNetworkData();
                sSocket = UtilAoss_CreateSocket(SOC_AF_INET, SOC_SOCK_DGRAM, 0);
                if (sSocket < 0) {
                    work->status = 15;
                    UtilAoss_FreeNetworkData();
                    return -1;
                }
                if (UtilAoss_SetSocketOption(sSocket, SOC_SOL_SOCKET, 1, &enabled, sizeof(enabled)) < 0) {
                    UtilAoss_SetError(11);
                    work->status = 15;
                    UtilAoss_FreeNetworkData();
                    return -1;
                }
                UtilAoss_FillMemory(&local, 0, sizeof(local));
                local.family = SOC_AF_INET;
                local.addr.addr = UtilAoss_HostToNetwork32(address);
                local.port = UtilAoss_HostToNetwork16(AOSS_PORT);
                if (UtilAoss_BindSocket(sSocket, &local, sizeof(local)) < 0) {
                    work->status = 15;
                    UtilAoss_FreeNetworkData();
                    return -1;
                }
            }
            state = next;
            goto restart;
        }
        state = next;
        if (retries > exchange.count) {
            if (state == 0) {
                UtilAoss_SetError(15);
            } else if (state == 1) {
                UtilAoss_SetError(16);
            } else {
                UtilAoss_SetError(17);
            }
            result = -1;
            break;
        }
        UtilAossLink_Sleep(exchange.delay);
        goto restart;
    }
    if (sSocket != -1) {
        UtilAoss_CloseSocket(sSocket);
    }
    sSocket = -1;
    if (UtilAoss_StopNetwork() != 0) {
        work->status = 15;
        UtilAoss_FreeNetworkData();
        return -1;
    }
    if (result != 0) {
        int status;
        switch (UtilAoss_GetError()) {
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
        UtilAoss_FreeNetworkData();
        return -1;
    }
    if (UtilAoss_ExportConfig(work) != 0) {
        work->status = 6;
        UtilAoss_FreeNetworkData();
        return -1;
    }
    return 0;
}

#pragma pop

static u32 UtilAoss_GetNextHostAddress(u32 address, u32 mask) {
    u32 network = address & mask;
    u32 next = network | ((address & ~mask) + 1);
    if (next >= (network | ~mask)) {
        next = network | 1;
    }
    return next;
}

static void UtilAoss_FreeNetworkData(void) {
    if (sResult) {
        UtilAoss_Free(sResult);
        sResult = NULL;
    }
    if (sNetworks) {
        UtilAoss_Free(sNetworks);
        sNetworks = NULL;
    }
}

static void UtilAoss_InitClient(UtilAossWork *work) {
    UtilAoss_FillMemory(sStation, 0, sizeof(sStation));
    sError = 1;
    UtilAoss_FillMemory(&sClient, 0, sizeof(sClient));
    sClient.name = work->name.name;
    sClient.length = work->name.length;
    sClient.requested = work->profileMask & 15;
    sClient.type = work->name.type;
    sClient.available = 0;
    sClient.router = AOSS_ROUTER_ADDRESS;
    sClient.configured = FALSE;
}

static void UtilAoss_SetError(int error) {
    sError = error;
}

static int UtilAoss_GetError(void) {
    return sError;
}

static int UtilAoss_ExportConfig(UtilAossWork *work) {
    UtilAossConfig *config = &work->config;
    WepProfile *wep40 = &sProfiles[0].wep[0];
    WepProfile *wep104 = &sProfiles[0].wep[1];
    Profile *p2 = &sProfiles[0].other[0];
    Profile *p3 = &sProfiles[0].other[1];
    if (!config) {
        return -1;
    }
    work->profileMask = sClient.requested & sClient.available;
    UtilAoss_FillMemory(config, 0, sizeof(*config));
    if (work->profileMask & 1) {
        UtilAoss_CopyMemory(config->keys40[0], wep40->keys[0], wep40->length);
        UtilAoss_CopyMemory(config->keys40[1], wep40->keys[1], wep40->length);
        UtilAoss_CopyMemory(config->keys40[2], wep40->keys[2], wep40->length);
        UtilAoss_CopyMemory(config->keys40[3], wep40->keys[3], wep40->length);
        if (UtilAoss_CheckPrintable(wep40->ssid, UtilAoss_GetStringLength(wep40->ssid))) {
            goto fail;
        }
        UtilAoss_CopyMemory(config->ssid40, wep40->ssid, UtilAoss_GetStringLength(wep40->ssid));
    }
    if (work->profileMask & 2) {
        UtilAoss_CopyMemory(config->keys104[0], wep104->keys[0], wep104->length);
        UtilAoss_CopyMemory(config->keys104[1], wep104->keys[1], wep104->length);
        UtilAoss_CopyMemory(config->keys104[2], wep104->keys[2], wep104->length);
        UtilAoss_CopyMemory(config->keys104[3], wep104->keys[3], wep104->length);
        if (UtilAoss_CheckPrintable(wep104->ssid, UtilAoss_GetStringLength(wep104->ssid))) {
            goto fail;
        }
        UtilAoss_CopyMemory(config->ssid104, wep104->ssid, UtilAoss_GetStringLength(wep104->ssid));
    }

    if (work->profileMask & 4) {
        if (UtilAoss_CheckPrintable(p2->key, p2->length - 1)) {
            goto fail;
        }
        UtilAoss_CopyMemory(config->key_92, p2->key, p2->length);
        if (UtilAoss_CheckPrintable(p2->ssid, UtilAoss_GetStringLength(p2->ssid))) {
            goto fail;
        }
        UtilAoss_CopyMemory(config->ssid_d2, p2->ssid, UtilAoss_GetStringLength(p2->ssid));
    }
    if (work->profileMask & 8) {
        if (UtilAoss_CheckPrintable(p3->key, p3->length - 1)) {
            goto fail;
        }
        UtilAoss_CopyMemory(config->key_f3, p3->key, p3->length);
        if (UtilAoss_CheckPrintable(p3->ssid, UtilAoss_GetStringLength(p3->ssid))) {
            goto fail;
        }
        UtilAoss_CopyMemory(config->ssid_133, p3->ssid, UtilAoss_GetStringLength(p3->ssid));
    }
    work->status = 0;
    return 0;
fail:
    UtilAoss_FillMemory(config, 0, sizeof(*config));
    return -1;
}

static int UtilAoss_CheckPrintable(const u8 *text, int length) {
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

static int UtilAoss_CheckSetupNetwork(const UtilAossList *list) {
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
        if ((list->networks[i].type & 1) && list->networks[i].length == UtilAoss_GetStringLength(AOSS_SSID) &&
            UtilAoss_CompareMemory(list->networks[i].ssid, AOSS_SSID, UtilAoss_GetStringLength(AOSS_SSID)) == 0) {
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

static int UtilAoss_InitTarget(UtilAossTarget *target) {
    target->length = UtilAoss_GetStringLength(AOSS_SSID);
    UtilAoss_CopyMemory(target->ssid, AOSS_SSID, target->length);
    target->auth = 1;
    target->keyLength = UtilAoss_GetStringLength(AOSS_VENDOR);
    if ((u32)target->keyLength > 13) {
        return -1;
    }
    UtilAoss_CopyMemory(target->key, AOSS_VENDOR, target->keyLength);
    return 0;
}

static void UtilAoss_InitStationIds(int count, StationId *ids, const u8 *mac) {
    int i;
    for (i = 0; i < count; i++) {
        UtilAoss_CopyMemory(ids[i].mac, mac, 6);
        ids[i].sequence = UtilAoss_GetRandom();
        ids[i].sequence = UtilAoss_HostToNetwork16(ids[i].sequence);
    }
}

static int UtilAoss_NotifyStatus(int status) {
    if (status == -1) {
        sLastStatus = status;
        return 0;
    }
    if (sLastStatus != status) {
        sLastStatus = status;
        return UtilAossLink_NotifyStatus(status);
    }
    return 0;
}

static int UtilAoss_HandlePacket(int state, Datagram *packet, int *retries, StationId *ids, int socket) {
    AossHeader *header = &packet->header;
    if (UtilAoss_NetworkToHost16(header->version) < 1) {
        (*retries)++;
        return state;
    }
    if (header->protocol != 0x11) {
        (*retries)++;
        return state;
    }
    if (UtilAoss_DecodePacket(&packet->header) > 0) {
        (*retries)++;
        return state;
    }
    switch (UtilAoss_NetworkToHost16(header->command)) {
        case 0x1010:
            state = UtilAoss_HandleClientInfoReply(state, packet, retries, ids);
            break;
        case 0x2010:
            state = UtilAoss_HandleProfileReply(state, packet, retries, ids);
            break;
        case 0x3010:
            state = UtilAoss_HandleCompletionReply(state, packet, retries, ids);
            break;
    }
    return state;
}

static int UtilAoss_HandleClientInfoReply(int state, Datagram *packet, int *retries, StationId *ids) {
    AossHeader *header;
    Block *block;
    int result;
    if (state != 0) {
        (*retries)++;
        return state;
    }
    header = &packet->header;
    block = (Block *)packet->data;
    if (UtilAoss_CheckReplyId(&ids[0], &header->id) < 0) {
        (*retries)++;
        return state;
    }
    if (!UtilAoss_NetworkToHost16(block->length)) {
        (*retries)++;
        return state;
    }
    if (block->type == 7) {
        if (UtilAoss_NetworkToHost32(*(u32 *)block->data) == -2) {
            UtilAoss_SetError(20);
        } else if (UtilAoss_NetworkToHost32(*(u32 *)block->data) == -3) {
            UtilAoss_SetError(21);
        } else {
            UtilAoss_SetError(24);
        }
        return -1;
    }
    if (block->type != 1) {
        (*retries)++;
        return state;
    }
    result = UtilAoss_ParseContext(block->data, &sContext);
    if (result < 0) {
        if (result == -2) {
            UtilAoss_SetError(22);
            return -1;
        }
        (*retries)++;
        return state;
    }
    sUseCipher = UtilAoss_IsCipherEnabled(UtilAoss_NetworkToHost16(header->flags));
    *retries = 0;
    return 1;
}

static int UtilAoss_HandleProfileReply(int state, Datagram *packet, int *retries, StationId *ids) {
    AossHeader *header;
    Block *block;
    if (state != 1) {
        (*retries)++;
        return state;
    }
    header = &packet->header;
    block = (Block *)packet->data;
    if (UtilAoss_CheckReplyId(&ids[1], &header->id) < 0) {
        (*retries)++;
        return state;
    }
    if (!UtilAoss_NetworkToHost16(block->length)) {
        (*retries)++;
        return state;
    }
    if (block->type == 7) {
        if (UtilAoss_NetworkToHost32(*(u32 *)block->data) == -2) {
            UtilAoss_SetError(20);
        } else if (UtilAoss_NetworkToHost32(*(u32 *)block->data) == -3) {
            UtilAoss_SetError(21);
        } else {
            UtilAoss_SetError(24);
        }
        return -1;
    }
    UtilAoss_FillMemory(sProfiles, 0, sizeof(sProfiles));
    if (UtilAoss_ParseProfiles(0, block, UtilAoss_NetworkToHost16(header->length), sProfiles, &sContext) < 0) {
        (*retries)++;
        return state;
    }
    if (!(sClient.available & sClient.requested)) {
        return state;
    }
    *retries = 0;
    return 2;
}

static int UtilAoss_HandleCompletionReply(int state, Datagram *packet, int *retries, StationId *ids) {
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
    if (UtilAoss_CheckReplyId(ids + 2, id) < 0) {
        (*retries)++;
        return state;
    }
    if (block->type != 7) {
        (*retries)++;
        return state;
    }
    if (!UtilAoss_NetworkToHost16(block->length)) {
        (*retries)++;
        return state;
    }
    if (UtilAoss_NetworkToHost32(*(u32 *)block->data) == 0) {
        return 100;
    }
    if (UtilAoss_NetworkToHost32(*(u32 *)block->data) == -2) {
        UtilAoss_SetError(20);
        return -1;
    }
    if (UtilAoss_NetworkToHost32(*(u32 *)block->data) == -3) {
        UtilAoss_SetError(21);
        return -1;
    }
    UtilAoss_SetError(24);
    return -1;
}

static int UtilAoss_DecodePacket(AossHeader *header) {
    u8 id[8];
    u8 *plain;
    int size, result;
    u8 *data = (u8 *)(header + 1);
    UtilAoss_CopyMemory(id, &header->id, 8);
    if (UtilAoss_ScrambleData(id, 8, AOSS_VENDOR, UtilAoss_GetStringLength(AOSS_VENDOR)) == -1) {
        UtilAoss_SetError(2);
        return -100;
    }
    result = UtilAoss_CheckStation(UtilAoss_NetworkToHost16(header->command), id);
    if (result) {
        return result;
    }
    if (UtilAoss_NetworkToHost16(header->command) == 0x1000) {
        UtilAoss_CopyMemory(sStation, id, 8);
    }
    if (!(UtilAoss_NetworkToHost16(header->flags) & 15)) {
        return 0;
    }
    size = UtilAoss_NetworkToHost16(*(u16 *)data);
    plain = UtilAoss_Alloc(size);
    if (!plain) {
        UtilAoss_SetError(2);
        return 100;
    }
    if (UtilAoss_Decrypt(data + 4, plain, size, header->checksum, data + 2, sStation, 8) < 0) {
        UtilAoss_Free(plain);
        if (UtilAoss_GetError() == 2) {
            return 100;
        }
        return 200;
    }
    UtilAoss_CopyMemory(data, plain, size);
    header->length = UtilAoss_HostToNetwork16(size);
    UtilAoss_Free(plain);
    return 0;
}

static int UtilAoss_CheckStation(int command, const u8 *id) {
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
        if (UtilAoss_CompareMemory(sStation, id, 6) != 0) {
            result = 1;
        }
    } else if (command != 0x1000) {
        result = 2;
    }
    return result;
}

static int UtilAoss_CheckReplyId(const StationId *expected, StationId *actual) {
    int status = 0;
    UtilAoss_ScrambleData(actual, 8, AOSS_VENDOR, UtilAoss_GetStringLength(AOSS_VENDOR));
    if (UtilAoss_CompareMemory(expected, actual, 6)) {
        status = -1;
    } else if (UtilAoss_NetworkToHost16(expected->sequence) + 1 != UtilAoss_NetworkToHost16(actual->sequence)) {
        status = -2;
    }
    return status;
}

static int UtilAoss_ParseContext(const u8 *data, AossContext *context) {
    const Field *field;
    int n;
    UtilAoss_FillMemory(context, 0, 0x104);
    field = (const Field *)data;
    while (TRUE) {
        n = UtilAoss_NetworkToHost16(field->length);
        if (n <= 0) {
            return -1;
        }
        switch (field->type) {
            case 0:
                UtilAoss_CopyMemory(context->field0, field->data, n);
                break;
            case 1:
                UtilAoss_CopyMemory(context->field1, field->data, n);
                break;
            case 2:
                UtilAoss_CopyMemory(&context->field2, field->data, n);
                break;
            case 3:
            case 4:
                n = UtilAoss_NetworkToHost16(field->data[0]);
                if (n <= 0) {
                    return -2;
                }
                break;
            case 5:
                sClient.router = UtilAoss_NetworkToHost32(UtilAoss_ReadLittleEndian(field->data, n));
                break;
            case 6:
                sClient.netmask = UtilAoss_NetworkToHost32(UtilAoss_ReadLittleEndian(field->data, n));
                break;
            default:
                return -1;
        }
        if (!field->next) {
            break;
        }
        field = (const Field *)(data + UtilAoss_NetworkToHost16(field->next));
    }
    return 0;
}

static u32 UtilAoss_ReadLittleEndian(const u8 *data, int length) {
    u32 value = 0;
    const u8 *p = data + (length - 1);
    int i;
    for (i = 0; i < length; i++) {
        value = (value << 8) + *p--;
    }
    return value;
}

static int UtilAoss_ParseWepProfile(const Block *block, WepProfile *profile) {
    u32 n;
    const Field *field = (const Field *)(block->data + 2);
    const u8 *base;
    u8 *name = profile->ssid;
    u8 *key3 = profile->keys[3], *key2 = profile->keys[2], *key1 = profile->keys[1], *key0 = profile->keys[0];
    base = (const u8 *)field;
    while (TRUE) {
        n = UtilAoss_NetworkToHost16(field->length);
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
                UtilAoss_CopyMemory(key0, field->data, n);
                profile->length = n;
                break;
            case 0x11:
            case 0x21:
                UtilAoss_CopyMemory(key1, field->data, n);
                profile->length = n;
                break;
            case 0x12:
            case 0x22:
                UtilAoss_CopyMemory(key2, field->data, n);
                profile->length = n;
                break;
            case 0x13:
            case 0x23:
                UtilAoss_CopyMemory(key3, field->data, n);
                profile->length = n;
                break;

            case 0x15:
            case 0x25:
                if (n && field->data[n - 1] != 0) {
                    return -1;
                }
                UtilAoss_CopyMemory(name, field->data, n);
                break;
            default:
                return -1;
        }
        if (!field->next) {
            break;
        }
        field = (const Field *)(base + UtilAoss_NetworkToHost16(field->next));
    }
    return 0;
}

static int UtilAoss_ParsePassphraseProfile(const Block *block, Profile *profile) {
    const Field *field = (const Field *)(block->data + 2);
    u32 n;
    const u8 *base;
    u8 *name = profile->ssid, *key = profile->key;
    base = (const u8 *)field;
    while (TRUE) {
        n = UtilAoss_NetworkToHost16(field->length);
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
                UtilAoss_CopyMemory(key, field->data, n);
                profile->length = n;
                break;
            case 0x35:
            case 0x45:
                if (n && field->data[n - 1] != 0) {
                    return -1;
                }
                UtilAoss_CopyMemory(name, field->data, n);
                break;
            default:
                return -1;
        }
        if (!field->next) {
            break;
        }
        field = (const Field *)(base + UtilAoss_NetworkToHost16(field->next));
    }
    return 0;
}

static int UtilAoss_ParseExtraField(const Block *block, u8 *out) {
    const Field *field = (const Field *)(block->data + 2);
    int n = UtilAoss_NetworkToHost16(field->length);
    if (n <= 0) {
        return -1;
    }
    if (field->type != 0x70) {
        return -1;
    }
    UtilAoss_CopyMemory(out, field->data, n);
    return 0;
}

static int UtilAoss_ParseProfiles(int index, const Block *block, int length, ProfileSet *profiles,
                                  AossContext *context) {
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
        size = UtilAoss_NetworkToHost16(block->length) + 4;
        length -= size;
        block = (const Block *)((u8 *)block + size);
        if (length <= 0) {
            return -4;
        }
    } while (TRUE);
    block = (const Block *)block->data;
    remaining = UtilAoss_NetworkToHost16(current->length);
    set = &profiles[index];
    do {
        switch (block->type) {
            case 3:
                result = UtilAoss_ParseWepProfile(block, &set->wep[0]);
                found |= 1;
                break;
            case 4:
                result = UtilAoss_ParseWepProfile(block, &set->wep[1]);
                found |= 2;
                break;
            case 5:
                result = UtilAoss_ParsePassphraseProfile(block, &set->other[0]);
                found |= 4;
                break;
            case 6:
                result = UtilAoss_ParsePassphraseProfile(block, &set->other[1]);
                found |= 8;
                break;
            case 10:
                result = UtilAoss_ParseExtraField(block, (u8 *)context + (index + 3) * 128);
                break;
            case 0:
            default:
                result = -3;
                break;
        }
        if (result) {
            return result;
        }
        size = UtilAoss_NetworkToHost16(block->length) + 4;
        remaining -= size;
        block = (const Block *)((u8 *)block + size);
    } while (remaining > 0);
    sClient.available |= found;
    return 0;
}

static int UtilAoss_IsCipherEnabled(int flags) {
    int enabled = 0;
    if (flags & 0x10) {
        enabled = 1;
    }
    return enabled;
}

static int UtilAoss_SendRequest(int state, AossAddress *addresses, StationId *ids, int socket) {
    switch (state) {
        case 0:
            UtilAoss_NotifyStatus(2);
            return UtilAoss_SendClientInfo(addresses, ids, socket);
        case 1:
            UtilAoss_NotifyStatus(3);
            return UtilAoss_SendProfileRequest(addresses, ids, socket);
        case 2:
            UtilAoss_NotifyStatus(5);
            return UtilAoss_SendCompletion(addresses, ids, socket);
    }
    return -1;
}

static int UtilAoss_SendClientInfo(AossAddress *addresses, StationId *ids, int socket) {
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
    UtilAoss_FillMemory(header, 0, AOSS_MTU);
    block = UtilAoss_Alloc(0x210);
    if (!block) {
        UtilAoss_SetError(2);
        return -1;
    }
    UtilAoss_FillMemory(block, 0, 0x210);
    data = (u8 *)(header + 1);
    UtilAoss_CopyMemory(sStation, ids, 8);
    UtilAoss_CopyMemory(&id, sStation, 8);
    length = UtilAoss_WriteClientInfo((Field *)block->data);
    if (length < 0) {
        UtilAoss_SetError(3);
        if (block) {
            UtilAoss_Free(block);
        }
        return -1;
    }
    block->type = 0;
    block->length = UtilAoss_HostToNetwork16(length);
    length += 4;
    UtilAoss_EncodePayload(0, data, block, &length, &flags, &checksum);
    flags |= 0x10;
    if (UtilAoss_ScrambleData(&id, 8, AOSS_VENDOR, sizeof(AOSS_VENDOR)) != 0) {
        UtilAoss_SetError(2);
        if (block) {
            UtilAoss_Free(block);
        }
        return -1;
    }
    UtilAoss_InitHeader(header, 0x1000, length, flags, checksum, 0x11, &id);
    length += sizeof(AossHeader);
    UtilAoss_SendPacket(header, length, 0xff, socket);
    if (block) {
        UtilAoss_Free(block);
    }
    return 0;
}

static int UtilAoss_SendProfileRequest(AossAddress *addresses, StationId *ids, int socket) {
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
    UtilAoss_FillMemory(&request, 0, sizeof(request));
    UtilAoss_FillMemory(header, 0, AOSS_MTU);
    request.type = 2;
    request.flags = 0;
    request.length = UtilAoss_HostToNetwork16(4);
    request.options = sClient.requested;
    request.options = UtilAoss_HostToNetwork32(request.options);
    length = sizeof(request);
    UtilAoss_EncodePayload(sUseCipher, (u8 *)(header + 1), &request, &length, &flags, &checksum);
    UtilAoss_CopyMemory(&id, &ids[1], 8);
    if (UtilAoss_ScrambleData(&id, 8, AOSS_VENDOR, sizeof(AOSS_VENDOR)) != 0) {
        UtilAoss_SetError(2);
        return -1;
    }
    UtilAoss_InitHeader(header, 0x2000, length, flags, checksum, 0x11, &id);
    length += sizeof(AossHeader);
    UtilAoss_SendPacket(header, length, 0, socket);
    return 0;
}

static int UtilAoss_SendCompletion(AossAddress *addresses, StationId *ids, int socket) {
    StationId id;
    AossHeader *header = (AossHeader *)sPacket;
    UtilAoss_FillMemory(header, 0, AOSS_MTU);
    UtilAoss_CopyMemory(&id, &ids[2], 8);
    UtilAoss_ScrambleData(&id, 8, AOSS_VENDOR, UtilAoss_GetStringLength(AOSS_VENDOR));
    UtilAoss_InitHeader(header, 0x3000, 0, 0, 0, 0x11, &id);
    UtilAoss_SendPacket(header, sizeof(AossHeader), 0, socket);
    return 0;
}

static s16 UtilAoss_WriteClientInfo(Field *field) {
    s16 total = 0;
    Field *next;
    s16 length;
    s16 size;
    u32 options;
    field->type = sClient.type;
    field->flags = 1;
    length = sClient.length;
    UtilAoss_CopyMemory(field->data, sClient.name, length);
    field->length = UtilAoss_HostToNetwork16(length);
    size = length + 6;
    size = ((size + 1) / 2) * 2;
    field->next = UtilAoss_HostToNetwork16(size);
    total += size;
    next = (Field *)((u8 *)field + size);
    next->type = 0x60;
    next->flags = 0;
    next->next = UtilAoss_HostToNetwork16(0);
    options = UtilAoss_HostToNetwork32(14);
    UtilAoss_CopyMemory(next->data, &options, 4);
    next->length = UtilAoss_HostToNetwork16(4);
    total += 10;
    return total;
}

static void UtilAoss_EncodePayload(int useCipher, u8 *out, const void *data, s16 *length, s16 *flags, s8 *checksum) {
    if (useCipher == 1) {
        *flags = 1;
        UtilAoss_Encrypt(data, out + 4, *length, checksum, out + 2, sStation, 8);
        *(u16 *)out = UtilAoss_HostToNetwork16(*length);
        *length += 4;
    } else {
        UtilAoss_CopyMemory(out, data, *length);
    }
}

static void UtilAoss_InitHeader(AossHeader *header, int command, int length, int flags, s8 checksum, s8 protocol,
                                const StationId *id) {
    header->version = UtilAoss_HostToNetwork16(1);
    header->reserved[0] = 0;
    header->reserved[1] = 0;
    header->command = UtilAoss_HostToNetwork16(command);
    header->reserved_08 = 0;
    header->length = UtilAoss_HostToNetwork16(length);
    header->flags = UtilAoss_HostToNetwork16(flags);
    header->checksum = checksum;
    header->protocol = protocol;
    UtilAoss_CopyMemory(&header->id, id, 8);
}

static int UtilAoss_SendPacket(const AossHeader *header, int length, int broadcast, int socket) {
    SOCSockAddrIn address;
    UtilAoss_FillMemory(&address, 0, sizeof(address));
    address.family = SOC_AF_INET;
    address.port = UtilAoss_HostToNetwork16(AOSS_PORT);
    address.addr.addr = UtilAoss_HostToNetwork32(sClient.router);
    if (broadcast == 0xff || !sClient.configured) {
        address.addr.addr = 0xffffffff;
    }
    return UtilAoss_SendTo(socket, header, length, 0, &address, sizeof(address));
}

static int UtilAoss_Encrypt(const u8 *input, u8 *output, int size, s8 *checksum, u8 *salt, const u8 *key, int keySize) {
    StreamState state;
    u16 random;
    *checksum = UtilAoss_CalcChecksum(input, size);
    state.table = UtilAoss_Alloc(size);
    if (!state.table) {
        return -1;
    }
    random = UtilAoss_GetRandom();
    UtilAoss_CopyMemory(salt, &random, 2);
    UtilAoss_CopyMemory(sStreamKey, salt, 2);
    UtilAoss_CopyMemory(sStreamKey + 2, key, keySize);
    UtilAoss_InitStreamCipher(&state, sStreamKey, keySize + 2, size);
    UtilAoss_ApplyStreamCipher(&state, output, input, size);
    UtilAoss_Free(state.table);
    return 0;
}

static int UtilAoss_Decrypt(const u8 *input, u8 *output, int size, int checksum, const u8 *salt, const u8 *key,
                            int keySize) {
    StreamState state;
    int computed;
    state.table = UtilAoss_Alloc(size);
    if (!state.table) {
        UtilAoss_SetError(2);
        return -1;
    }
    UtilAoss_CopyMemory(sStreamKey, salt, 2);
    UtilAoss_CopyMemory(sStreamKey + 2, key, keySize);
    UtilAoss_InitStreamCipher(&state, sStreamKey, keySize + 2, size);
    UtilAoss_ApplyStreamCipher(&state, output, input, size);
    computed = UtilAoss_CalcChecksum(output, size);
    if (computed != checksum) {
        UtilAoss_SetError(18);
        UtilAoss_Free(state.table);
        return -1;
    }
    UtilAoss_Free(state.table);
    return 0;
}

static void UtilAoss_InitStreamCipher(StreamState *state, const u8 *key, u32 keySize, u32 size) {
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

static void UtilAoss_ApplyStreamCipher(StreamState *state, u8 *output, const u8 *input, u32 size) {
    u32 i;
    for (i = 0; i < size; i++) {
        u8 value = UtilAoss_GetStreamByte(state);
        output[i] = input[i] ^ value;
    }
}

static int UtilAoss_GetStreamByte(StreamState *state) {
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

static u8 UtilAoss_CalcChecksum(const u8 *data, int size) {
    return UtilAoss_UpdateCrc32(~0U, data, size, 0, sCrcTable) ^ ~0U;
}

static u32 UtilAoss_UpdateCrc32(u32 crc, const u8 *data, int size, int initialized, u32 *table) {
    int i;
    if (!initialized) {
        UtilAoss_InitCrc32Table(initialized, table);
    }
    for (i = 0; i < size; i++) {
        crc = (crc >> 8) ^ table[(crc ^ data[i]) & 255];
    }
    return crc;
}

static void UtilAoss_InitCrc32Table(int type, u32 *table) {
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

static int UtilAoss_ScrambleData(void *data, int size, const char *key, int keySize) {
    char *mask = UtilAoss_Alloc(size / 2);
    u8 *temp;
    int i;
    if (!mask) {
        return -1;
    }
    temp = UtilAoss_Alloc(size);
    if (!temp) {
        UtilAoss_Free(mask);
        return -1;
    }
    for (i = 0; i < 2; i++) {
        UtilAoss_MakeScrambleMask(i, mask, size, key, keySize);
        UtilAoss_ApplyScrambleMask(mask, data, size);
        UtilAoss_SwapHalves(data, size, temp);
    }
    UtilAoss_Free(mask);
    UtilAoss_Free(temp);
    return 0;
}

static void UtilAoss_MakeScrambleMask(int round, char *out, int size, const char *key, int keySize) {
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

static void UtilAoss_ApplyScrambleMask(const char *mask, u8 *data, int size) {
    int i;
    int half = size / 2;
    for (i = 0; i < half; i++) {
        data[half + i] ^= mask[i];
    }
}

static void UtilAoss_SwapHalves(u8 *data, int size, u8 *temp) {
    int half = size / 2;
    UtilAoss_CopyMemory(temp, data + half, half);
    UtilAoss_CopyMemory(temp + half, data, half);
    UtilAoss_CopyMemory(data, temp, size);
}

static void *UtilAoss_SocAlloc(u32 name, s32 size) {
    if (size > 0) {
        return gUtilAossAlloc(size);
    }
    return NULL;
}

static void UtilAoss_SocFree(u32 name, void *memory, s32 size) {
    gUtilAossFree(memory);
}

static int UtilAoss_StartNetwork(u32 address, u32 mask, u32 router) {
    sSoc.addr.addr = UtilAoss_HostToNetwork32(address);
    sSoc.netmask.addr = UtilAoss_HostToNetwork32(mask);
    sSoc.router.addr = UtilAoss_HostToNetwork32(router);
    if (SOC_Startup(&sSoc) < 0) {
        return -1;
    }
    while (CPSMyIp == 0) {
        OS_Sleep(100);
    }
    return 0;
}

static int UtilAoss_StopNetwork(void) {
    if (SOC_Cleanup() < 0) {
        return -1;
    }
    return UtilAossLink_Disconnect() != 0 ? -1 : 0;
}

static int UtilAoss_CompareMemory(const void *a, const void *b, int size) {
    const u8 *x = a, *y = b;
    int diff = 0;
    while (size-- > 0 && (diff = *x - *y) == 0) {
        x++;
        y++;
    }
    return diff;
}

static void UtilAoss_CopyMemory(void *dest, const void *src, int size) {
    MI_CpuCopy8(src, dest, size);
}

static void UtilAoss_FillMemory(void *dest, int value, int size) {
    MI_CpuFill8(dest, value, size);
}

static int UtilAoss_ReceiveFrom(int socket, void *buffer, int size, int flags, SOCSockAddrIn *from, int *fromLength) {
    from->len = *fromLength;
    return SOC_RecvFrom(socket, buffer, size, flags, from);
}

static int UtilAoss_Select(int count, SOCPollFD *read, SOCPollFD *write, SOCPollFD *except, TimeLimit *limit) {
    SOCPollFD fd = *read;
    OSTick ticks = 0;
    ticks += OS_SecondsToTicks(limit->seconds);
    // The utility applies the same conversion to both timeout fields.
    ticks += OS_SecondsToTicks(limit->usec);
    return SOC_Poll(&fd, 1, ticks);
}

static int UtilAoss_SendTo(int socket, const void *buffer, int size, int flags, SOCSockAddrIn *to, int toLength) {
    to->len = toLength;
    return SOC_SendTo(socket, buffer, size, flags, to);
}

static int UtilAoss_SetSocketOption(int socket, int level, int option, void *value, int size) {
    return socket;
}

static int UtilAoss_CreateSocket(int family, int type, int protocol) {
    return SOC_Socket(family, type, protocol);
}

static int UtilAoss_BindSocket(int socket, SOCSockAddrIn *address, int size) {
    address->len = size;
    return SOC_Bind(socket, address);
}

static int UtilAoss_CloseSocket(int socket) {
    return SOC_Close(socket);
}

static u32 UtilAoss_HostToNetwork32(u32 value) {
    return SOC_HtoNl(value);
}

static u16 UtilAoss_HostToNetwork16(u16 value) {
    return SOC_HtoNs(value);
}

static u32 UtilAoss_NetworkToHost32(u32 value) {
    return SOC_NtoHl(value);
}

static u16 UtilAoss_NetworkToHost16(u16 value) {
    return SOC_NtoHs(value);
}

static int UtilAoss_GetStringLength(const void *str) {
    const char *text = str;
    int i = 0;
    while (text[i]) {
        i++;
    }
    return i;
}

static u16 UtilAoss_GetRandom(void) {
    RTCTime time;
    u32 seed;
    if (!sSeeded) {
        seed = 0;
        UtilAoss_FillMemory(&time, 0, sizeof(time));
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

static void UtilAoss_ClearPollSet(SOCPollFD *set) {
    set->fd = 0;
    set->events = 0;
    set->revents = 0;
}

static void UtilAoss_SetPollSocket(int socket, SOCPollFD *set) {
    set->fd = socket;
    set->events = 1;
}
