#include <util_private.h>

typedef struct ParentStatus {
    u16 state;
    u16 connected;
    u16 requested;
    u16 waiting;
    u16 sending;
    u16 sent;
    u16 booted;
} ParentStatus;

struct UtilMoveParent {
    ParentStatus status;
    UtilMoveChild children[1];
    u8 segmentBuffer[MB_SEGMENT_BUFFER_MIN];
    u8 padding_1002c[0x14];
    u8 workBuffer[0xb100];
    void *work;
    void *segment;
    u8 padding_1b148[0x18];
    u8 wireless[0x2620];
}; // size: 0x1d780

static UtilMoveParent *sParent;

// Group these word-aligned labels to keep the lookup table between the two runs of strings.
static struct {
    char idle[24];
    char connected[28];
    char entry[28];
    char requested[28];
    char error[28];
    char cancel[28];
    char memberFull[28];
    char waitToSend[28];
    char disconnected[28];
    char complete[28];
    char reqAccepted[28];
    char sendProceed[28];
    char bootRequest[28];
    char rebooting[32];
    char initComplete[32];
    char sendComplete[32];
    char bootStartable[32];
    char datasending[32];
} sLabels = {"DWCi_MOV_MBP_STATE_IDLE",      "MB_COMM_PSTATE_CONNECTED",      "DWCi_MOV_MBP_STATE_ENTRY",
             "MB_COMM_PSTATE_REQUESTED",     "DWCi_MOV_MBP_STATE_ERROR",      "DWCi_MOV_MBP_STATE_CANCEL",
             "MB_COMM_PSTATE_MEMBER_FULL",   "MB_COMM_PSTATE_WAIT_TO_SEND",   "MB_COMM_PSTATE_DISCONNECTED",
             "DWCi_MOV_MBP_STATE_COMPLETE",  "MB_COMM_PSTATE_REQ_ACCEPTED",   "MB_COMM_PSTATE_SEND_PROCEED",
             "MB_COMM_PSTATE_BOOT_REQUEST",  "DWCi_MOV_MBP_STATE_REBOOTING",  "MB_COMM_PSTATE_INIT_COMPLETE",
             "MB_COMM_PSTATE_SEND_COMPLETE", "MB_COMM_PSTATE_BOOT_STARTABLE", "DWCi_MOV_MBP_STATE_DATASENDING"};

// Both state name tables accompany the status bitmap lookup in the original.
static struct {
    u16 *masks[6];
    const char *parentNames[8];
    const char *commNames[15];
} sLookup = {{NULL},
             {"DWCi_MOV_MBP_STATE_STOP", sLabels.idle, sLabels.entry, sLabels.datasending, sLabels.rebooting,
              sLabels.complete, sLabels.cancel, sLabels.error},
             {"MB_COMM_PSTATE_NONE", sLabels.initComplete, sLabels.connected, sLabels.disconnected,
              "MB_COMM_PSTATE_KICKED", sLabels.reqAccepted, sLabels.sendProceed, sLabels.sendComplete,
              sLabels.bootRequest, sLabels.bootStartable, sLabels.requested, sLabels.memberFull, "MB_COMM_PSTATE_END",
              "MB_COMM_PSTATE_ERROR", sLabels.waitToSend}};

static inline void ClearChild(u16 aid) {
    u16 mask = ~(1 << aid);
    OSIntrMode interrupts = OS_DisableInterrupts();
    sParent->status.connected &= mask;
    sParent->status.requested &= mask;
    sParent->status.waiting &= mask;
    sParent->status.sending &= mask;
    sParent->status.sent &= mask;
    sParent->status.booted &= mask;
    OS_RestoreInterrupts(interrupts);
}

static inline void DisconnectChild(u16 aid) {
    ClearChild(aid);
    MB_DisconnectChild(aid);
}

static BOOL func_ov062_02195204(const MBGameRegistry *registry);
static void func_ov062_021952d8(u16 aid);
static void func_ov062_02195378(u16 aid);
static void func_ov062_02195450(u16 aid);
static void func_ov062_0219577c(void);
static void func_ov062_021957ac(u16 aid, u32 state, void *arg);
static void func_ov062_02195ad0(int state);
static int func_ov062_02195b50(u16 aid);

void func_ov062_0219505c(UtilMoveParent *work) {
    sParent = work;
    func_ov062_02195cf4((UtilMoveWireless *)work->wireless);
    sParent->work = NULL;
    sParent->segment = NULL;
}

void func_ov062_0219509c(u32 ggid, u32 tgid) {
    OSOwnerInfo owner;
    MBUserInfo user;
    OS_GetOwnerInfo(&owner);
    user.favoriteColor = owner.favoriteColor;
    user.nameLength = owner.nickNameLength;
    MI_CpuCopy8(owner.nickName, user.name, owner.nickNameLength * sizeof(u16));
    user.playerNo = 0;
    {
        ParentStatus status = {0};
        sParent->status = status;
    }
    sParent->work = sParent->workBuffer;
    if (MB_Init(sParent->work, &user, ggid, tgid, 2) != MB_SUCCESS) {
        OS_Terminate();
    }
    MB_SetParentCommParam(MB_COMM_PARENT_SEND_MIN, 1);
    MB_CommSetParentStateCallback(func_ov062_021957ac);
    func_ov062_02195ad0(DWCi_MOV_MBP_STATE_IDLE);
}

void func_ov062_021951bc(const MBGameRegistry *registry, int channel) {
    func_ov062_02195ad0(DWCi_MOV_MBP_STATE_ENTRY);
    if (MB_StartParentFromIdle(channel) != MB_SUCCESS) {
        func_ov062_02195ad0(DWCi_MOV_MBP_STATE_ERROR);
        return;
    }
    if (!func_ov062_02195204(registry)) {
        OS_Terminate();
    }
}

static BOOL func_ov062_02195204(const MBGameRegistry *registry) {
    FSFile file;
    FSFile *source;
    BOOL ok = FALSE;
    if (!registry->romFilePathp) {
        source = NULL;
    } else {
        FS_InitFile(&file);
        if (!FS_OpenFile(&file, registry->romFilePathp)) {
            return FALSE;
        }
        source = &file;
    }
    if (MB_GetSegmentLength(source)) {
        sParent->segment = sParent->segmentBuffer;
        if (sParent->segment && MB_ReadSegment(source, sParent->segment, MB_SEGMENT_BUFFER_MIN) &&
            MB_RegisterFile(registry, sParent->segment)) {
            ok = TRUE;
        }
    }
    if (source == &file) {
        FS_CloseFile(&file);
    }
    return ok;
}

static void func_ov062_021952d8(u16 aid) {
    if (!MB_CommResponseRequest(aid, MB_COMM_RESPONSE_REQUEST_ACCEPT)) {
        DisconnectChild(aid);
    }
}

static void func_ov062_02195378(u16 aid) {
    OSIntrMode interrupts;
    if (!MB_CommResponseRequest(aid, MB_COMM_RESPONSE_REQUEST_KICK)) {
        DisconnectChild(aid);
        return;
    }
    interrupts = OS_DisableInterrupts();
    sParent->status.requested &= ~(1 << aid);
    sParent->status.connected &= ~(1 << aid);
    OS_RestoreInterrupts(interrupts);
}

static void func_ov062_02195450(u16 aid) {
    OSIntrMode interrupts;
    if (!MB_CommStartSending(aid)) {
        DisconnectChild(aid);
        return;
    }
    interrupts = OS_DisableInterrupts();
    sParent->status.waiting &= ~(1 << aid);
    sParent->status.sending |= 1 << aid;
    OS_RestoreInterrupts(interrupts);
}

void func_ov062_02195528(void) {
    u16 aid;
    func_ov062_02195ad0(DWCi_MOV_MBP_STATE_DATASENDING);
    for (aid = 1; aid < MB_MAX_CHILD + 1; aid++) {
        if (!(sParent->status.connected & (1 << aid))) {
            continue;
        }
        if (sParent->status.requested & (1 << aid)) {
            continue;
        }
        if (!(sParent->status.waiting & (1 << aid))) {
            DisconnectChild(aid);
            continue;
        }
        func_ov062_02195450(aid);
    }
}

BOOL func_ov062_02195608(void) {
    u16 aid;
    if (!sParent->status.connected) {
        return FALSE;
    }
    for (aid = 1; aid < MB_MAX_CHILD + 1; aid++) {
        if ((sParent->status.connected & (1 << aid)) && !MB_CommIsBootable(aid)) {
            return FALSE;
        }
    }
    return TRUE;
}

void func_ov062_02195670(void) {
    u16 aid, booting = 0;
    for (aid = 1; aid < MB_MAX_CHILD + 1; aid++) {
        if (!(sParent->status.sent & (1 << aid))) {
            continue;
        }
        if (!MB_CommBootRequest(aid)) {
            DisconnectChild(aid);
        } else {
            booting |= 1 << aid;
        }
    }
    if (!booting) {
        func_ov062_02195ad0(DWCi_MOV_MBP_STATE_ERROR);
        return;
    }
    func_ov062_02195ad0(DWCi_MOV_MBP_STATE_REBOOTING);
}

void func_ov062_02195768(void) {
    func_ov062_02195ad0(DWCi_MOV_MBP_STATE_CANCEL);
    MB_EndToIdle();
}

static void func_ov062_0219577c(void) {
    if (sParent->status.state == DWCi_MOV_MBP_STATE_REBOOTING && sParent->status.connected == sParent->status.booted) {
        MB_EndToIdle();
    }
}

static void func_ov062_021957ac(u16 aid, u32 state, void *arg) {
    const MBUserInfo *user;
    const WMStartParentCallback *parent = arg;
    OSIntrMode interrupts;
    ParentStatus *status;
    u8 *mac;
    switch (state) {
        case MB_COMM_PSTATE_INIT_COMPLETE:
            break;
        case MB_COMM_PSTATE_CONNECTED:
            if (func_ov062_02195ae4() != DWCi_MOV_MBP_STATE_ENTRY) {
                return;
            }
            status = &sParent->status;
            interrupts = OS_DisableInterrupts();
            status->connected |= 1 << aid;
            OS_RestoreInterrupts(interrupts);
            mac = sParent->children[aid - 1].mac;
            mac[0] = parent->macAddress[0];
            mac[1] = parent->macAddress[1];
            mac[2] = parent->macAddress[2];
            mac[3] = parent->macAddress[3];
            mac[4] = parent->macAddress[4];
            mac[5] = parent->macAddress[5];
            sParent->children[aid - 1].aid = aid;
            break;
        case MB_COMM_PSTATE_DISCONNECTED:
            if (func_ov062_02195b50(aid) == 6) {
                return;
            }
            ClearChild(aid);
            func_ov062_0219577c();
            break;
        case MB_COMM_PSTATE_REQUESTED:
            if (func_ov062_02195ae4() != DWCi_MOV_MBP_STATE_ENTRY) {
                func_ov062_02195378(aid);
                return;
            }
            sParent->status.requested |= 1 << aid;
            func_ov062_021952d8(aid);
            user = MB_CommGetChildUser(aid);
            if (user) {
                MI_CpuCopy8(user, &sParent->children[aid - 1].user, sizeof(MBUserInfo));
            }
            break;
        case MB_COMM_PSTATE_WAIT_TO_SEND:
            sParent->status.requested &= ~(1 << aid);
            sParent->status.waiting |= 1 << aid;
            if (func_ov062_02195ae4() == DWCi_MOV_MBP_STATE_DATASENDING) {
                func_ov062_02195450(aid);
            }
            break;
        case MB_COMM_PSTATE_SEND_COMPLETE:
            sParent->status.sending &= ~(1 << aid);
            sParent->status.sent |= 1 << aid;
            break;
        case MB_COMM_PSTATE_BOOT_STARTABLE:
            sParent->status.sent &= ~(1 << aid);
            sParent->status.booted |= 1 << aid;
            func_ov062_0219577c();
            break;
        case MB_COMM_PSTATE_END:
            if (func_ov062_02195ae4() == DWCi_MOV_MBP_STATE_REBOOTING) {
                func_ov062_02195ad0(DWCi_MOV_MBP_STATE_COMPLETE);
            } else {
                func_ov062_02195ad0(DWCi_MOV_MBP_STATE_STOP);
            }
            if (sParent->segment) {
                sParent->segment = NULL;
            }
            if (sParent->work) {
                sParent->work = NULL;
            }
            break;
        case MB_COMM_PSTATE_ERROR:
            switch (((MBErrorStatus *)arg)->errcode) {
                case MB_ERRCODE_INVALID_PARAM:
                case MB_ERRCODE_INVALID_STATE:
                case MB_ERRCODE_FATAL:
                    func_ov062_02195ad0(DWCi_MOV_MBP_STATE_ERROR);
                    break;
                case MB_ERRCODE_WM_FAILURE:
                    break;
            }
            break;
        case MB_COMM_PSTATE_KICKED:
        case MB_COMM_PSTATE_REQ_ACCEPTED:
        case MB_COMM_PSTATE_SEND_PROCEED:
        case MB_COMM_PSTATE_BOOT_REQUEST:
        case MB_COMM_PSTATE_MEMBER_FULL:
            break;
        default:
            OS_Terminate();
            break;
    }
}

static void func_ov062_02195ad0(int state) {
    sParent->status.state = state;
}

int func_ov062_02195ae4(void) {
    return sParent->status.state;
}

u16 func_ov062_02195af8(int index) {
    sLookup.masks[0] = &sParent->status.connected;
    sLookup.masks[1] = &sParent->status.requested;
    sLookup.masks[2] = &sParent->status.waiting;
    sLookup.masks[3] = &sParent->status.sending;
    sLookup.masks[4] = &sParent->status.sent;
    sLookup.masks[5] = &sParent->status.booted;
    return *sLookup.masks[index];
}

static int func_ov062_02195b50(u16 aid) {
    ParentStatus status;
    OSIntrMode interrupts = OS_DisableInterrupts();
    u16 mask = 1 << aid;
    if (!(sParent->status.connected & mask)) {
        OS_RestoreInterrupts(interrupts);
        return 0;
    }
    MI_CpuCopy8(&sParent->status, &status, sizeof(status));
    OS_RestoreInterrupts(interrupts);
    if (status.requested & mask) {
        return 2;
    }
    if (status.waiting & mask) {
        return 3;
    }
    if (status.sending & mask) {
        return 4;
    }
    if (status.sent & mask) {
        return 5;
    }
    if (status.booted & mask) {
        return 6;
    }
    return 1;
}

const UtilMoveChild *func_ov062_02195c18(u16 aid) {
    if (!(sParent->status.connected & (1 << aid))) {
        return NULL;
    }
    return &sParent->children[aid - 1];
}

u16 func_ov062_02195c4c(const u8 *mac) {
    u16 aid;
    const u8 *address;
    for (aid = 1; aid < 2; aid++) {
        if (!(sParent->status.connected & (1 << aid))) {
            continue;
        }
        address = sParent->children[aid - 1].mac;
        if (mac[0] == address[0] && mac[1] == address[1] && mac[2] == address[2] && mac[3] == address[3] &&
            mac[4] == address[4] && mac[5] == address[5]) {
            return sParent->children[aid - 1].aid;
        }
    }
    return 0;
}
