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

static void UtilMoveId_ResetTransfer(void);
static void UtilMoveId_UpdateMeasure(void);
static void UtilMoveId_InitParent(void);
static void UtilMoveId_UpdateParent(void);
static void UtilMoveId_StartSharing(void);
static void UtilMoveId_UpdateSharing(void);
static void UtilMoveId_SetComplete(void);
static BOOL UtilMoveId_EndWireless(void);
static BOOL UtilMoveId_AcceptChild(const WMStartParentCallback *child);
static void UtilMoveId_ClearBuffers(void);
static void UtilMoveId_ExchangePackets(u16 command, u16 index, const u8 *data);
static void UtilMoveId_HandlePackets(void);
static int UtilMoveId_GetChildCommand(void);

void UtilMoveId_Init(UtilMoveTransfer *work, const UtilMoveConfig *config) {
    sTransfer = work;
    DWCi_MOV_MBP_SetWork(&work->parent);
    sTransfer->tgid = 0;
    sTransfer->channel = 0;
    sTransfer->state = MOVE_IDLE;
    sTransfer->previous = MOVE_IDLE;
    sTransfer->endFrames = 0;
    UtilMoveId_ClearBuffers();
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
    sTransfer->pages = UtilSetting_GetPages();
}

BOOL UtilMoveId_Stop(void) {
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

static void UtilMoveId_ResetTransfer(void) {
    DWCi_MOV_WH_SetGgid(sTransfer->registry.ggid);
    sTransfer->state = MOVE_IDLE;
    sTransfer->tgid = WM_GetNextTgid();
    MI_CpuCopy8(sTransfer->pages, sTransfer->firstBlock, sizeof(sTransfer->firstBlock));
    sTransfer->ready = FALSE;
    sTransfer->timeout = 0;
    sTransfer->tgid++;
}

BOOL UtilMoveId_Start(void) {
    if (sTransfer->state != MOVE_IDLE && sTransfer->state != 26 && sTransfer->state != 29) {
        return FALSE;
    }
    UtilMoveId_ResetTransfer();
    DWCi_MOV_WH_Init();
    sTransfer->state = MOVE_MEASURE;
    return TRUE;
}

BOOL UtilMoveId_StartDownload(void) {
    if (sTransfer->state != MOVE_CHILD_READY) {
        return FALSE;
    }
    sTransfer->state = MOVE_DOWNLOADING;
    DWCi_MOV_MBP_StartDownloadAll();
    return TRUE;
}

void UtilMoveId_Update(void) {
    switch (sTransfer->state) {
        case 0:
            break;
        case MOVE_IDLE:
            if (sTransfer->pending == 1) {
                sTransfer->pending = 0;
                UtilMoveId_Start();
            } else if (sTransfer->pending == 2) {
                sTransfer->pending = 0;
                sTransfer->state = MOVE_STOPPED;
            }
            break;
        case MOVE_MEASURE:
            UtilMoveId_UpdateMeasure();
            break;
        case MOVE_INIT_PARENT:
            UtilMoveId_InitParent();
            sTransfer->state = MOVE_WAIT_CHILD;
            break;
        case MOVE_WAIT_CHILD:
            sTransfer->entryFrames++;
            UtilMoveId_UpdateParent();
            break;
        case MOVE_CHILD_READY:
        case MOVE_DOWNLOADING:
            UtilMoveId_UpdateParent();
            break;
        case MOVE_START_SHARING:
            UtilMoveId_StartSharing();
            break;
        case MOVE_WAIT_SHARING:
        case MOVE_HANDSHAKE:
        case MOVE_SENDING:
            UtilMoveId_UpdateSharing();
            break;
        case MOVE_FINISH:
            UtilMoveId_SetComplete();
            break;
        case MOVE_END_PARENT:
            sTransfer->endFrames = 0;
            sTransfer->state = MOVE_WAIT_PARENT_END;
            break;
        case MOVE_WAIT_PARENT_END:
            if (sTransfer->endFrames++ > 30) {
                UtilMoveId_EndWireless();
            }
            break;
        case MOVE_CHILD_LOST:
            MB_EndToIdle();
            sTransfer->endFrames = 0;
            sTransfer->state = 22;
            break;
        case 19:
            if (sTransfer->endFrames++ > 30 && DWCi_MOV_WH_GetSysState() == DWCi_MOV_WH_SYSSTATE_IDLE) {
                DWCi_MOV_WH_End();
                sTransfer->state = 20;
            }
            break;
        case 21:
            DWCi_MOV_WH_Finalize();
            sTransfer->endFrames = 0;
            sTransfer->state = 22;
            break;
        case 22:
            if (sTransfer->endFrames++ > 30 && DWCi_MOV_WH_GetSysState() == DWCi_MOV_WH_SYSSTATE_IDLE) {
                DWCi_MOV_WH_End();
                sTransfer->state = 23;
            }
            break;
        case 24:
            DWCi_MOV_WH_Finalize();
            sTransfer->endFrames = 0;
            sTransfer->state = 25;
            break;
        case 25:
            if (sTransfer->endFrames++ > 30 && DWCi_MOV_WH_GetSysState() == DWCi_MOV_WH_SYSSTATE_IDLE) {
                DWCi_MOV_WH_End();
                sTransfer->state = 26;
            }
            break;
        case MOVE_FAILED:
            DWCi_MOV_WH_Finalize();
            sTransfer->endFrames = 0;
            sTransfer->state = 28;
            break;
        case 28:
            if (sTransfer->endFrames++ > 30) {
                if (DWCi_MOV_WH_GetSysState() == DWCi_MOV_WH_SYSSTATE_IDLE) {
                    DWCi_MOV_WH_End();
                    sTransfer->state = 29;
                } else if (sTransfer->endFrames % 30 == 1 && sTransfer->endFrames > 55) {
                    DWCi_MOV_WH_Finalize();
                }
            }
            break;
        case MOVE_STOPPING:
            DWCi_MOV_WH_Finalize();
            sTransfer->endFrames = 0;
            sTransfer->state = MOVE_WAIT_STOP;
            break;
        case MOVE_WAIT_STOP:
            if (sTransfer->endFrames++ > 30 && DWCi_MOV_WH_GetSysState() == DWCi_MOV_WH_SYSSTATE_IDLE) {
                DWCi_MOV_WH_End();
                sTransfer->state = MOVE_STOPPED;
            }
            break;
        case 30:
            DWCi_MOV_WH_Finalize();
            break;
        case MOVE_STOPPED:
            break;
    }
}

void UtilMoveId_GetState(u8 *state, u8 *changed) {
    *state = sTransfer->state;
    if (sTransfer->state != sTransfer->previous) {
        *changed = TRUE;
    } else {
        *changed = FALSE;
    }
    sTransfer->previous = sTransfer->state;
}

const MBUserInfo *UtilMoveId_GetChildUser(void) {
    return MB_CommGetChildUser(1);
}

static void UtilMoveId_UpdateMeasure(void) {
    switch (DWCi_MOV_WH_GetSysState()) {
        case DWCi_MOV_WH_SYSSTATE_IDLE:
            DWCi_MOV_WH_StartMeasureChannel();
            break;
        case DWCi_MOV_WH_SYSSTATE_MEASURECHANNEL:
            sTransfer->channel = DWCi_MOV_WH_GetMeasuredChannel();
            sTransfer->entryFrames = 0;
            sTransfer->state = MOVE_INIT_PARENT;
            break;
        case DWCi_MOV_WH_SYSSTATE_STOP:
            sTransfer->entryFrames = 0;
            sTransfer->state = MOVE_INIT_PARENT;
            break;
        case DWCi_MOV_WH_SYSSTATE_ERROR:
            DWCi_MOV_WH_Reset();
            break;
        case DWCi_MOV_WH_SYSSTATE_BUSY:
            break;
        default:
            OS_Terminate();
    }
}

static void UtilMoveId_InitParent(void) {
    DWCi_MOV_MBP_Init(sTransfer->registry.ggid, sTransfer->tgid);
}

static void UtilMoveId_UpdateParent(void) {
    switch (DWCi_MOV_MBP_GetState()) {
        case DWCi_MOV_MBP_STATE_IDLE:
            DWCi_MOV_MBP_Start(&sTransfer->registry, sTransfer->channel);
            break;
        case DWCi_MOV_MBP_STATE_ENTRY:
            if (DWCi_MOV_MBP_GetChildBitmap(2)) {
                sTransfer->state = MOVE_CHILD_READY;
                return;
            }
            if (DWCi_MOV_MBP_GetChildBitmap(3) || DWCi_MOV_MBP_GetChildBitmap(4)) {
                sTransfer->state = MOVE_DOWNLOADING;
                return;
            }
            if (sTransfer->state == MOVE_CHILD_READY && !DWCi_MOV_MBP_GetChildBitmap(2)) {
                sTransfer->state = MOVE_DISCONNECTED;
            }
            break;
        case DWCi_MOV_MBP_STATE_DATASENDING:
            if (DWCi_MOV_MBP_IsBootableAll()) {
                DWCi_MOV_MBP_StartRebootAll();
                return;
            }
            if ((sTransfer->state == MOVE_DOWNLOADING || sTransfer->state == MOVE_START_SHARING) &&
                !DWCi_MOV_MBP_GetChildBitmap(3)) {
                sTransfer->state = MOVE_CHILD_LOST;
            }
            break;
        case DWCi_MOV_MBP_STATE_COMPLETE:
            sTransfer->state = MOVE_START_SHARING;
            break;
        case DWCi_MOV_MBP_STATE_ERROR:
            DWCi_MOV_MBP_Cancel();
            sTransfer->state = MOVE_IDLE;
            break;
        case DWCi_MOV_MBP_STATE_STOP:
            switch (DWCi_MOV_WH_GetSysState()) {
                case DWCi_MOV_WH_SYSSTATE_IDLE:
                    DWCi_MOV_WH_End();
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

static void UtilMoveId_StartSharing(void) {
    UtilMoveId_ClearBuffers();
    DWCi_MOV_WH_SetAccept(UtilMoveId_AcceptChild);
    sTransfer->state = MOVE_WAIT_SHARING;
}

static void UtilMoveId_UpdateSharing(void) {
    switch (DWCi_MOV_WH_GetSysState()) {
        case DWCi_MOV_WH_SYSSTATE_STOP:
            break;
        case DWCi_MOV_WH_SYSSTATE_IDLE:
            DWCi_MOV_WH_ConnectParent(4, sTransfer->tgid + 1, sTransfer->channel);
            break;
        case DWCi_MOV_WH_SYSSTATE_CONNECTED:
        case DWCi_MOV_WH_SYSSTATE_DATASHARING:
        case DWCi_MOV_WH_SYSSTATE_KEYSHARING:
            UtilMoveId_ExchangePackets(0, sTransfer->index,
                                       (const u8 *)sTransfer->pages + (sTransfer->index % 16) * 64);
            UtilMoveId_HandlePackets();
            if (sTransfer->state == MOVE_FAILED) {
                return;
            }
            if (sTransfer->timeout > 480) {
                sTransfer->state = MOVE_FAILED;
                return;
            }
            if (UtilMoveId_GetChildCommand() == 0x10 || UtilMoveId_GetChildCommand() == 0x20) {
                UtilMoveId_GetChildCommand();
                sTransfer->state = MOVE_SENDING;
                return;
            }
            if (UtilMoveId_GetChildCommand() == 0x40) {
                sTransfer->state = MOVE_FINISH;
                return;
            }
            if (UtilMoveId_GetChildCommand() == 0xff) {
                sTransfer->state = MOVE_FAILED;
                return;
            }
            if (UtilMoveId_GetChildCommand() == 0x50) {
                sTransfer->state = 21;
                return;
            }
            if (UtilMoveId_GetChildCommand() == 0x60) {
                sTransfer->state = 24;
                return;
            }
            if (UtilMoveId_GetChildCommand() == 0x70) {
                sTransfer->state = MOVE_FAILED;
                return;
            }
            if (UtilMoveId_GetChildCommand() == 0) {
                sTransfer->state = MOVE_WAIT_SHARING;
                return;
            }
            if (UtilMoveId_GetChildCommand() == 0xbd) {
                sTransfer->state = MOVE_HANDSHAKE;
                return;
            }
            sTransfer->state = 31;
            break;
    }
}

static void UtilMoveId_SetComplete(void) {
    sTransfer->state = MOVE_COMPLETE;
}

static BOOL UtilMoveId_EndWireless(void) {
    if (DWCi_MOV_WH_GetSysState() != DWCi_MOV_WH_SYSSTATE_IDLE) {
        return FALSE;
    }
    DWCi_MOV_WH_End();
    sTransfer->state = MOVE_IDLE;
    return TRUE;
}

static BOOL UtilMoveId_AcceptChild(const WMStartParentCallback *child) {
    u16 aid = DWCi_MOV_MBP_GetChildAid(child->macAddress);
    if (!aid) {
        return FALSE;
    }
    sTransfer->child[aid - 1] = DWCi_MOV_MBP_GetChild(aid);
    return TRUE;
}

static void UtilMoveId_ClearBuffers(void) {
    MI_CpuClear8(sTransfer->receive, sizeof(sTransfer->receive));
    MI_CpuClear8(sTransfer->send, sizeof(sTransfer->send));
    sTransfer->out = (UtilMovePacket *)sTransfer->send;
}

static void UtilMoveId_ExchangePackets(u16 command, u16 index, const u8 *data) {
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
    if (DWCi_MOV_WH_GetSysState() != DWCi_MOV_WH_SYSSTATE_DATASHARING) {
        return;
    }
    if (!DWCi_MOV_WH_StepDataSharing(sTransfer->send)) {
        sTransfer->timeout += 4;
        return;
    }
    if (!sTransfer->ready) {
        sTransfer->timeout++;
    } else {
        sTransfer->timeout = 0;
        if (DWCi_MOV_WH_GetConnectedBitmap() != 3) {
            sTransfer->state = MOVE_FAILED;
            return;
        }
    }
    for (aid = 0; aid < 2; aid++) {
        shared = DWCi_MOV_WH_GetSharedData(aid);
        if (shared) {
            MI_CpuCopy8(shared, &sTransfer->packets[aid], sizeof(UtilMovePacket));
            sTransfer->received[aid] = TRUE;
        } else {
            sTransfer->received[aid] = FALSE;
        }
    }
}

static void UtilMoveId_HandlePackets(void) {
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

static int UtilMoveId_GetChildCommand(void) {
    return sTransfer->packets[1].command;
}
