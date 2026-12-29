#include <util_private.h>

enum {
    MOVE_IDLE = 1,
    MOVE_MEASURE,
    MOVE_INIT_PARENT,
    MOVE_WAIT_CHILD,
    MOVE_CHILD_READY,
    MOVE_DOWNLOADING,
    MOVE_START_SHARING,
    MOVE_WAIT_SHARING,
    MOVE_HANDSHAKE,
    MOVE_SENDING,
    MOVE_FINISH,
    MOVE_COMPLETE,
    MOVE_DISCONNECTED,
    MOVE_END_PARENT = 16,
    MOVE_WAIT_PARENT_END,
    MOVE_CHILD_LOST,
    MOVE_FAILED = 27,
    MOVE_STOPPING = 32,
    MOVE_WAIT_STOP,
    MOVE_STOPPED
};

static UtilMoveTransfer *sTransfer;

static void func_ov062_02197060(void);
static void func_ov062_02197534(void);
static void func_ov062_021975dc(void);
static void func_ov062_02197600(void);
static void func_ov062_021977b8(void);
static void func_ov062_021977e4(void);
static void func_ov062_021979c0(void);
static BOOL func_ov062_021979d8(void);
static BOOL func_ov062_02197a08(const WMStartParentCallback *child);
static void func_ov062_02197a44(void);
static void func_ov062_02197a88(u16 command, u16 index, const u8 *data);
static void func_ov062_02197bf0(void);
static int func_ov062_02197cd4(void);

void func_ov062_02196e94(UtilMoveTransfer *work, const UtilMoveConfig *config) {
    sTransfer = work;
    func_ov062_0219505c(&work->parent);
    sTransfer->tgid = 0;
    sTransfer->channel = 0;
    sTransfer->state = MOVE_IDLE;
    sTransfer->previous = MOVE_IDLE;
    sTransfer->endFrames = 0;
    func_ov062_02197a44();
    sTransfer->registry.romFilePathp = config->child;
    sTransfer->registry.gameNamep = (u16 *)config->title;
    sTransfer->registry.gameIntroductionp = (u16 *)config->description;
    sTransfer->registry.iconCharPathp = config->icon;
    sTransfer->registry.iconPalettePathp = config->palette;
    sTransfer->registry.ggid = config->ggid;
    sTransfer->language = config->language;
    sTransfer->registry.maxPlayerNum = 2;
    OS_GetTick();
    DWCi_BACKUPlRead(sTransfer->backup);
    OS_GetTick();
    sTransfer->pages = func_ov062_02192e3c();
}

BOOL func_ov062_02196f84(void) {
    if (sTransfer->state == MOVE_IDLE || sTransfer->state == 20 || sTransfer->state == 23 || sTransfer->state == 26 ||
        sTransfer->state == 29) {
        sTransfer->state = MOVE_STOPPED;
        sTransfer->pending = 0;
        return TRUE;
    }
    if (sTransfer->state == MOVE_WAIT_CHILD || sTransfer->state == MOVE_CHILD_READY ||
        sTransfer->state == MOVE_DOWNLOADING || sTransfer->state == MOVE_DISCONNECTED) {
        if (sTransfer->state == MOVE_WAIT_CHILD && sTransfer->entryFrames < 6) {
            return FALSE;
        }
        MB_EndToIdle();
        sTransfer->state = MOVE_END_PARENT;
        sTransfer->pending = 2;
        return TRUE;
    }
    if (sTransfer->state == MOVE_HANDSHAKE || sTransfer->state == MOVE_SENDING) {
        sTransfer->state = MOVE_STOPPING;
        return TRUE;
    }
    if (sTransfer->state == MOVE_COMPLETE) {
        sTransfer->state = MOVE_STOPPED;
        return TRUE;
    }
    return FALSE;
}

static void func_ov062_02197060(void) {
    func_ov062_02196588(sTransfer->registry.ggid);
    sTransfer->state = MOVE_IDLE;
    sTransfer->tgid = WM_GetNextTgid();
    MI_CpuCopy8(sTransfer->pages, sTransfer->firstBlock, sizeof(sTransfer->firstBlock));
    sTransfer->ready = FALSE;
    sTransfer->timeout = 0;
    sTransfer->tgid++;
}

BOOL func_ov062_021970e0(void) {
    if (sTransfer->state != MOVE_IDLE && sTransfer->state != 26 && sTransfer->state != 29) {
        return FALSE;
    }
    func_ov062_02197060();
    func_ov062_02196990();
    sTransfer->state = MOVE_MEASURE;
    return TRUE;
}

BOOL func_ov062_02197128(void) {
    if (sTransfer->state != MOVE_CHILD_READY) {
        return FALSE;
    }
    sTransfer->state = MOVE_DOWNLOADING;
    func_ov062_02195528();
    return TRUE;
}

void func_ov062_0219715c(void) {
    switch (sTransfer->state) {
        case 0:
            break;
        case MOVE_IDLE:
            if (sTransfer->pending == 1) {
                sTransfer->pending = 0;
                func_ov062_021970e0();
            } else if (sTransfer->pending == 2) {
                sTransfer->pending = 0;
                sTransfer->state = MOVE_STOPPED;
            }
            break;
        case MOVE_MEASURE:
            func_ov062_02197534();
            break;
        case MOVE_INIT_PARENT:
            func_ov062_021975dc();
            sTransfer->state = MOVE_WAIT_CHILD;
            break;
        case MOVE_WAIT_CHILD:
            sTransfer->entryFrames++;
            func_ov062_02197600();
            break;
        case MOVE_CHILD_READY:
        case MOVE_DOWNLOADING:
            func_ov062_02197600();
            break;
        case MOVE_START_SHARING:
            func_ov062_021977b8();
            break;
        case MOVE_WAIT_SHARING:
        case MOVE_HANDSHAKE:
        case MOVE_SENDING:
            func_ov062_021977e4();
            break;
        case MOVE_FINISH:
            func_ov062_021979c0();
            break;
        case MOVE_END_PARENT:
            sTransfer->endFrames = 0;
            sTransfer->state = MOVE_WAIT_PARENT_END;
            break;
        case MOVE_WAIT_PARENT_END:
            if (sTransfer->endFrames++ > 30) {
                func_ov062_021979d8();
            }
            break;
        case MOVE_CHILD_LOST:
            MB_EndToIdle();
            sTransfer->endFrames = 0;
            sTransfer->state = 22;
            break;
        case 19:
            if (sTransfer->endFrames++ > 30 && func_ov062_021965b0() == DWCi_MOV_WH_SYSSTATE_IDLE) {
                func_ov062_02196e44();
                sTransfer->state = 20;
            }
            break;
        case 21:
            func_ov062_02196d3c();
            sTransfer->endFrames = 0;
            sTransfer->state = 22;
            break;
        case 22:
            if (sTransfer->endFrames++ > 30 && func_ov062_021965b0() == DWCi_MOV_WH_SYSSTATE_IDLE) {
                func_ov062_02196e44();
                sTransfer->state = 23;
            }
            break;
        case 24:
            func_ov062_02196d3c();
            sTransfer->endFrames = 0;
            sTransfer->state = 25;
            break;
        case 25:
            if (sTransfer->endFrames++ > 30 && func_ov062_021965b0() == DWCi_MOV_WH_SYSSTATE_IDLE) {
                func_ov062_02196e44();
                sTransfer->state = 26;
            }
            break;
        case MOVE_FAILED:
            func_ov062_02196d3c();
            sTransfer->endFrames = 0;
            sTransfer->state = 28;
            break;
        case 28:
            if (sTransfer->endFrames++ > 30) {
                if (func_ov062_021965b0() == DWCi_MOV_WH_SYSSTATE_IDLE) {
                    func_ov062_02196e44();
                    sTransfer->state = 29;
                } else if (sTransfer->endFrames % 30 == 1 && sTransfer->endFrames > 55) {
                    func_ov062_02196d3c();
                }
            }
            break;
        case MOVE_STOPPING:
            func_ov062_02196d3c();
            sTransfer->endFrames = 0;
            sTransfer->state = MOVE_WAIT_STOP;
            break;
        case MOVE_WAIT_STOP:
            if (sTransfer->endFrames++ > 30 && func_ov062_021965b0() == DWCi_MOV_WH_SYSSTATE_IDLE) {
                func_ov062_02196e44();
                sTransfer->state = MOVE_STOPPED;
            }
            break;
        case 30:
            func_ov062_02196d3c();
            break;
        case MOVE_STOPPED:
            break;
    }
}

void func_ov062_021974e0(u8 *state, u8 *changed) {
    *state = sTransfer->state;
    if (sTransfer->state != sTransfer->previous) {
        *changed = TRUE;
    } else {
        *changed = FALSE;
    }
    sTransfer->previous = sTransfer->state;
}

const MBUserInfo *func_ov062_02197524(void) {
    return MB_CommGetChildUser(1);
}

static void func_ov062_02197534(void) {
    switch (func_ov062_021965b0()) {
        case DWCi_MOV_WH_SYSSTATE_IDLE:
            func_ov062_021965c4();
            break;
        case DWCi_MOV_WH_SYSSTATE_MEASURECHANNEL:
            sTransfer->channel = func_ov062_02196830();
            sTransfer->entryFrames = 0;
            sTransfer->state = MOVE_INIT_PARENT;
            break;
        case DWCi_MOV_WH_SYSSTATE_STOP:
            sTransfer->entryFrames = 0;
            sTransfer->state = MOVE_INIT_PARENT;
            break;
        case DWCi_MOV_WH_SYSSTATE_ERROR:
            func_ov062_02196d20();
            break;
        case DWCi_MOV_WH_SYSSTATE_BUSY:
            break;
        default:
            OS_Terminate();
    }
}

static void func_ov062_021975dc(void) {
    func_ov062_0219509c(sTransfer->registry.ggid, sTransfer->tgid);
}

static void func_ov062_02197600(void) {
    switch (func_ov062_02195ae4()) {
        case DWCi_MOV_MBP_STATE_IDLE:
            func_ov062_021951bc(&sTransfer->registry, sTransfer->channel);
            break;
        case DWCi_MOV_MBP_STATE_ENTRY:
            if (func_ov062_02195af8(2)) {
                sTransfer->state = MOVE_CHILD_READY;
                return;
            }
            if (func_ov062_02195af8(3) || func_ov062_02195af8(4)) {
                sTransfer->state = MOVE_DOWNLOADING;
                return;
            }
            if (sTransfer->state == MOVE_CHILD_READY && !func_ov062_02195af8(2)) {
                sTransfer->state = MOVE_DISCONNECTED;
            }
            break;
        case DWCi_MOV_MBP_STATE_DATASENDING:
            if (func_ov062_02195608()) {
                func_ov062_02195670();
                return;
            }
            if ((sTransfer->state == MOVE_DOWNLOADING || sTransfer->state == MOVE_START_SHARING) &&
                !func_ov062_02195af8(3)) {
                sTransfer->state = MOVE_CHILD_LOST;
            }
            break;
        case DWCi_MOV_MBP_STATE_COMPLETE:
            sTransfer->state = MOVE_START_SHARING;
            break;
        case DWCi_MOV_MBP_STATE_ERROR:
            func_ov062_02195768();
            sTransfer->state = MOVE_IDLE;
            break;
        case DWCi_MOV_MBP_STATE_STOP:
            switch (func_ov062_021965b0()) {
                case DWCi_MOV_WH_SYSSTATE_IDLE:
                    func_ov062_02196e44();
                    break;
                case DWCi_MOV_WH_SYSSTATE_STOP:
                    sTransfer->state = 31;
                    break;
                case DWCi_MOV_WH_SYSSTATE_BUSY:
                    break;
                default:
                    sTransfer->state = 31;
                    break;
            }
            break;
    }
}

static void func_ov062_021977b8(void) {
    func_ov062_02197a44();
    func_ov062_02196c3c(func_ov062_02197a08);
    sTransfer->state = MOVE_WAIT_SHARING;
}

static void func_ov062_021977e4(void) {
    switch (func_ov062_021965b0()) {
        case DWCi_MOV_WH_SYSSTATE_STOP:
            break;
        case DWCi_MOV_WH_SYSSTATE_IDLE:
            func_ov062_02196ac4(4, sTransfer->tgid + 1, sTransfer->channel);
            break;
        case DWCi_MOV_WH_SYSSTATE_CONNECTED:
        case DWCi_MOV_WH_SYSSTATE_DATASHARING:
        case DWCi_MOV_WH_SYSSTATE_KEYSHARING:
            func_ov062_02197a88(0, sTransfer->index, (const u8 *)sTransfer->pages + (sTransfer->index % 16) * 64);
            func_ov062_02197bf0();
            if (sTransfer->state == MOVE_FAILED) {
                return;
            }
            if (sTransfer->timeout > 480) {
                sTransfer->state = MOVE_FAILED;
                return;
            }
            if (func_ov062_02197cd4() == 0x10 || func_ov062_02197cd4() == 0x20) {
                func_ov062_02197cd4();
                sTransfer->state = MOVE_SENDING;
                return;
            }
            if (func_ov062_02197cd4() == 0x40) {
                sTransfer->state = MOVE_FINISH;
                return;
            }
            if (func_ov062_02197cd4() == 0xff) {
                sTransfer->state = MOVE_FAILED;
                return;
            }
            if (func_ov062_02197cd4() == 0x50) {
                sTransfer->state = 21;
                return;
            }
            if (func_ov062_02197cd4() == 0x60) {
                sTransfer->state = 24;
                return;
            }
            if (func_ov062_02197cd4() == 0x70) {
                sTransfer->state = MOVE_FAILED;
                return;
            }
            if (func_ov062_02197cd4() == 0) {
                sTransfer->state = MOVE_WAIT_SHARING;
                return;
            }
            if (func_ov062_02197cd4() == 0xbd) {
                sTransfer->state = MOVE_HANDSHAKE;
                return;
            }
            sTransfer->state = 31;
            break;
    }
}

static void func_ov062_021979c0(void) {
    sTransfer->state = MOVE_COMPLETE;
}

static BOOL func_ov062_021979d8(void) {
    if (func_ov062_021965b0() != DWCi_MOV_WH_SYSSTATE_IDLE) {
        return FALSE;
    }
    func_ov062_02196e44();
    sTransfer->state = MOVE_IDLE;
    return TRUE;
}

static BOOL func_ov062_02197a08(const WMStartParentCallback *child) {
    u16 aid = func_ov062_02195c4c(child->macAddress);
    if (!aid) {
        return FALSE;
    }
    sTransfer->child[aid - 1] = func_ov062_02195c18(aid);
    return TRUE;
}

static void func_ov062_02197a44(void) {
    MI_CpuClear8(sTransfer->receive, sizeof(sTransfer->receive));
    MI_CpuClear8(sTransfer->send, sizeof(sTransfer->send));
    sTransfer->out = (UtilMovePacket *)sTransfer->send;
}

static void func_ov062_02197a88(u16 command, u16 index, const u8 *data) {
    u16 aid;
    const u16 *shared;
    if (sTransfer->ready == TRUE) {
        sTransfer->out->command = command;
        sTransfer->out->index = index;
        MI_CpuCopy8(data, sTransfer->out->data, 64);
    } else {
        sTransfer->timeout++;
        sTransfer->out->command = 0xbc;
        sTransfer->out->data[0] = sTransfer->language;
    }
    if (func_ov062_021965b0() != DWCi_MOV_WH_SYSSTATE_DATASHARING) {
        return;
    }
    if (!func_ov062_02196c78(sTransfer->send)) {
        sTransfer->timeout += 4;
        return;
    }
    if (!sTransfer->ready) {
        sTransfer->timeout++;
    } else {
        sTransfer->timeout = 0;
        if (func_ov062_0219659c() != 3) {
            sTransfer->state = MOVE_FAILED;
            return;
        }
    }
    for (aid = 0; aid < 2; aid++) {
        shared = func_ov062_02196c50(aid);
        if (shared) {
            MI_CpuCopy8(shared, &sTransfer->packets[aid], sizeof(UtilMovePacket));
            sTransfer->received[aid] = TRUE;
        } else {
            sTransfer->received[aid] = FALSE;
        }
    }
}

static void func_ov062_02197bf0(void) {
    int aid;
    UtilMovePacket *packet;
    for (aid = 0; aid < WM_NUM_MAX_CHILD + 1; aid++) {
        if (!sTransfer->received[aid]) {
            continue;
        }
        packet = (UtilMovePacket *)&sTransfer->receive[aid * sizeof(UtilMovePacket)];
        if (aid != 1) {
            continue;
        }
        if (sTransfer->ready == TRUE) {
            if (packet->command != 0x10) {
                return;
            }
            sTransfer->acknowledgements++;
            if (!(sTransfer->acknowledgements & 1)) {
                sTransfer->index++;
                if (sTransfer->index >= 36) {
                    sTransfer->index = 0;
                }
            }
        } else {
            sTransfer->command = 0xbc;
            if (packet->command == 0xbd) {
                sTransfer->ready = TRUE;
                sTransfer->index = 0;
                sTransfer->acknowledgements = 0;
            }
        }
    }
}

static int func_ov062_02197cd4(void) {
    return sTransfer->packets[1].command;
}
