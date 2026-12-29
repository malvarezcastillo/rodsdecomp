// Queue for reliable packets that gt2Send could not accept. The original file name is unknown.

#include <nitro.h>
#include <base/dwc_base_gamespy.h>

#include <base/dwc_memfunc.h>
#include <base/unk_021769b8.h>

#define SEND_QUEUE_BUSY_SIZE 0x6000
#define SEND_QUEUE_MAX_SIZE 0x8000
#define SEND_RETRY_COUNT 3

typedef struct SendQueueEntry {
    GT2Connection connection;
    u8 *message;
    int size;
    struct SendQueueEntry *next;
} SendQueueEntry;

static struct {
    SendQueueEntry *head;
    int totalSize;
} sSendQueue;

void DWCi_InitSendQueue(void) {
    sSendQueue.head = NULL;
    sSendQueue.totalSize = 0;
}

void DWCi_ShutdownSendQueue(void) {
    SendQueueEntry *entry = sSendQueue.head;

    while (entry != NULL) {
        sSendQueue.head = entry->next;
        DWC_Free(DWC_ALLOCTYPE_BASE, entry->message, entry->size);
        DWC_Free(DWC_ALLOCTYPE_BASE, entry, 0);
        entry = sSendQueue.head;
    }

    sSendQueue.head = NULL;
    sSendQueue.totalSize = 0;
}

BOOL DWCi_IsSendQueueAvailable(void) {
    return (sSendQueue.totalSize < SEND_QUEUE_BUSY_SIZE) ? TRUE : FALSE;
}

BOOL DWCi_FlushSendQueue(void) {
    return DWCi_FlushSendQueueWith(gt2Send);
}

BOOL DWCi_FlushSendQueueWith(UnkSendFunc_02176a68 send) {
    SendQueueEntry *entry = sSendQueue.head;
    int i;

    while (entry != NULL) {
        for (i = 0; i < SEND_RETRY_COUNT; i++) {
            if (send(entry->connection, entry->message, entry->size, TRUE) == GT2Success) {
                sSendQueue.totalSize -= entry->size;
                DWC_Free(DWC_ALLOCTYPE_BASE, entry->message, entry->size);
                entry->message = NULL;
                entry->size = 0;
                entry->connection = NULL;
                break;
            }
        }

        if (i == SEND_RETRY_COUNT) {
            break;
        }

        entry = entry->next;
    }

    entry = sSendQueue.head;

    while (entry != NULL) {
        if (entry->message != NULL) {
            break;
        }

        sSendQueue.head = entry->next;
        DWC_Free(DWC_ALLOCTYPE_BASE, entry, 0);
        entry = sSendQueue.head;
    }

    return (entry == NULL) ? TRUE : FALSE;
}

BOOL DWCi_AddToSendQueue(GT2Connection connection, const u8 *message, int size) {
    SendQueueEntry **entry = &sSendQueue.head;
    SendQueueEntry *last;

    if (sSendQueue.totalSize + size > SEND_QUEUE_MAX_SIZE) {
        return FALSE;
    }

    for (last = sSendQueue.head; last != NULL; last = last->next) {
        entry = &last->next;
    }

    *entry = DWC_Alloc(DWC_ALLOCTYPE_BASE, sizeof(SendQueueEntry));

    if (*entry == NULL) {
        return FALSE;
    }

    (*entry)->message = DWC_Alloc(DWC_ALLOCTYPE_BASE, (u32)size);

    if ((*entry)->message == NULL) {
        DWC_Free(DWC_ALLOCTYPE_BASE, *entry, sizeof(SendQueueEntry));
        *entry = NULL;
        return FALSE;
    }

    (*entry)->connection = connection;
    (*entry)->size = size;
    (*entry)->next = NULL;
    MI_CpuCopy8(message, (*entry)->message, (u32)size);
    sSendQueue.totalSize += size;

    return TRUE;
}
