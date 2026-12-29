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

void func_ov062_02183fa8(void) {
    sMessages = func_ov062_02199914(sizeof(MessageWork), 4);
    sMessages->freeMessages = func_ov062_021988b4(MESSAGE_MAX, sMessages->messages, sizeof(UtilMessage));
}

void func_ov062_02183fe4(void) {
    func_ov062_02199938(&sMessages);
}

// The BMG file header is followed by the INF1 index and DAT1 text blocks.
UtilMessage *func_ov062_02183ff8(const char *path) {
    UtilMessage *message = func_ov062_02198968(sMessages->freeMessages);
    u32 size;
    u32 *info;

    message->file = func_ov062_02197fe4(path, &size, 4);
    info = (u32 *)((u8 *)message->file + 0x20);
    message->offsets = info + 4;
    message->text = (u8 *)info + info[1] + 8;
    return message;
}

void func_ov062_02184050(UtilMessage *message) {
    func_ov062_021980d8(message->file);
    func_ov062_02198910(sMessages->freeMessages, message);
}

u16 *func_ov062_0218407c(UtilMessage *message, int id) {
    return (u16 *)(message->text + message->offsets[(u16)id]);
}

u16 *func_ov062_02184094(UtilMessage *message, int id, int index, int digit) {
    u16 *text = (u16 *)(message->text + message->offsets[(u16)id]);

    if (index >= 0) {
        text[index] = '0' + digit;
    }
    return text;
}
