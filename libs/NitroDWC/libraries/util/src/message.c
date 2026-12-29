#include <util_private.h>

#define MESSAGE_MAX 8

struct UtilMessage {
    const u32 *offsets;
    u8 *text;
    void *file;
}; // size: 0xc

typedef struct MessageWork {
    UtilMessage messages[MESSAGE_MAX];
    UtilDeque *freeMessages;
} MessageWork; // size: 0x64

static MessageWork *sMessages;

void UtilMessage_Init(void) {
    sMessages = UtilHeap_AllocClear(sizeof(MessageWork), 4);
    sMessages->freeMessages = UtilDeque_CreateFromArray(MESSAGE_MAX, sMessages->messages, sizeof(UtilMessage));
}

void UtilMessage_Destroy(void) {
    UtilHeap_FreeAndClear(&sMessages);
}

// The BMG file header is followed by the INF1 index and DAT1 text blocks.
UtilMessage *UtilMessage_Load(const char *path) {
    UtilMessage *message = UtilDeque_Pop(sMessages->freeMessages);
    u32 size;
    u32 *info;

    message->file = UtilArchive_LoadFile(path, &size, 4);
    info = (u32 *)((u8 *)message->file + 0x20);
    message->offsets = info + 4;
    message->text = (u8 *)info + info[1] + 8;
    return message;
}

void UtilMessage_Unload(UtilMessage *message) {
    UtilArchive_UnloadFile(message->file);
    UtilDeque_Push(sMessages->freeMessages, message);
}

u16 *UtilMessage_GetText(UtilMessage *message, int id) {
    return (u16 *)(message->text + message->offsets[(u16)id]);
}

u16 *UtilMessage_GetTextWithDigit(UtilMessage *message, int id, int index, int digit) {
    u16 *text = (u16 *)(message->text + message->offsets[(u16)id]);

    if (index >= 0) {
        text[index] = '0' + digit;
    }
    return text;
}
