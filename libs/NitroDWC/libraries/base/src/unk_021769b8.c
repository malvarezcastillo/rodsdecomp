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
} data_ov062_021cffc8;


void func_ov062_021769b8(void) {
    data_ov062_021cffc8.head = NULL;
    data_ov062_021cffc8.totalSize = 0;
}

void func_ov062_021769d0(void) {
    SendQueueEntry *entry = data_ov062_021cffc8.head;

    while (entry != NULL) {
        data_ov062_021cffc8.head = entry->next;
        DWC_Free(DWC_ALLOCTYPE_BASE, entry->message, entry->size);
        DWC_Free(DWC_ALLOCTYPE_BASE, entry, 0);
        entry = data_ov062_021cffc8.head;
    }

    data_ov062_021cffc8.head = NULL;
    data_ov062_021cffc8.totalSize = 0;
}

BOOL func_ov062_02176a38(void) {
    return (data_ov062_021cffc8.totalSize < SEND_QUEUE_BUSY_SIZE) ? TRUE : FALSE;
}

BOOL func_ov062_02176a54(void) {
    return func_ov062_02176a68(gt2Send);
}

BOOL func_ov062_02176a68(UnkSendFunc_02176a68 send) {
    SendQueueEntry *entry = data_ov062_021cffc8.head;
    int i;

    while (entry != NULL) {
        for (i = 0; i < SEND_RETRY_COUNT; i++) {
            if (send(entry->connection, entry->message, entry->size, TRUE) == GT2Success) {
                data_ov062_021cffc8.totalSize -= entry->size;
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

    entry = data_ov062_021cffc8.head;

    while (entry != NULL) {
        if (entry->message != NULL) {
            break;
        }

        data_ov062_021cffc8.head = entry->next;
        DWC_Free(DWC_ALLOCTYPE_BASE, entry, 0);
        entry = data_ov062_021cffc8.head;
    }

    return (entry == NULL) ? TRUE : FALSE;
}

BOOL func_ov062_02176b48(GT2Connection connection, const u8 *message, int size) {
    SendQueueEntry **entry = &data_ov062_021cffc8.head;
    SendQueueEntry *last;

    if (data_ov062_021cffc8.totalSize + size > SEND_QUEUE_MAX_SIZE) {
        return FALSE;
    }

    for (last = data_ov062_021cffc8.head; last != NULL; last = last->next) {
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
    data_ov062_021cffc8.totalSize += size;

    return TRUE;
}
