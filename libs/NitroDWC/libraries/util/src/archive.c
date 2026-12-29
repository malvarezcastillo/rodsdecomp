#include <util_private.h>

#define ARCHIVE_FILE_MAX 32

typedef struct ArchiveWork {
    void *tables;
    u32 files[ARCHIVE_FILE_MAX];
    UtilDeque *freeFiles;
    FSArchive archive;
    u16 lockId;
} ArchiveWork; // size: 0xe8

typedef struct ArchiveTable {
    u32 offset;
    u32 size;
} ArchiveTable; // size: 0x8

static const char data_ov062_021c9a8c[] = "dwc";
static ArchiveWork *data_ov062_021d2650;

static FSResult func_ov062_02197f28(FSFile *file, FSCommandType command);
static FSResult func_ov062_02197f8c(FSArchive *archive, void *dest, u32 offset, u32 size);
static void func_ov062_02197fcc(void *arg);
static FSResult func_ov062_02197fdc(FSArchive *archive, const void *src, u32 offset, u32 size);
static BOOL func_ov062_0219810c(const char *str, const char *suffix, int length);

void func_ov062_02197cec(void) {
    FSFile file;
    char path[128];
    ArchiveTable fnt;
    ArchiveTable fat;
    u32 base;
    u32 size;

    data_ov062_021d2650 = func_ov062_02199914(sizeof(ArchiveWork), 4);
    FS_InitFile(&file);
    if (!FS_OpenFile(&file, "rom:/dwc/utility.bin")) {
        OS_Terminate();
    }
    data_ov062_021d2650->lockId = OS_GetLockID();
    base = FS_GetFileImageTop(&file);
    FS_ReadFile(&file, &fnt, sizeof(fnt));
    FS_ReadFile(&file, &fat, sizeof(fat));
    FS_CloseFile(&file);

    FS_InitArchive(&data_ov062_021d2650->archive);
    if (!FS_RegisterArchiveName(&data_ov062_021d2650->archive, data_ov062_021c9a8c, sizeof(data_ov062_021c9a8c) - 1)) {
        OS_Terminate();
    }
    FS_SetArchiveProc(&data_ov062_021d2650->archive, func_ov062_02197f28,
                      FS_ARCHIVE_PROC_ACTIVATE | FS_ARCHIVE_PROC_IDLE | FS_ARCHIVE_PROC_WRITEFILE);
    if (!FS_LoadArchive(&data_ov062_021d2650->archive, base, fat.offset, fat.size, fnt.offset, fnt.size,
                        func_ov062_02197f8c, func_ov062_02197fdc)) {
        OS_Terminate();
    }
    size = FS_LoadArchiveTables(&data_ov062_021d2650->archive, NULL, 0);
    data_ov062_021d2650->tables = func_ov062_02199914(size, 4);
    FS_LoadArchiveTables(&data_ov062_021d2650->archive, data_ov062_021d2650->tables, size);
    data_ov062_021d2650->freeFiles = func_ov062_021988b4(ARCHIVE_FILE_MAX, data_ov062_021d2650->files, sizeof(u32));
    OS_SPrintf(path, "%s:/", data_ov062_021c9a8c);
    FS_ChangeDir(path);
}

void func_ov062_02197e9c(void) {
    FS_ChangeDir("rom:/");
    FS_UnloadArchiveTables(&data_ov062_021d2650->archive);
    FS_UnloadArchive(&data_ov062_021d2650->archive);
    FS_ReleaseArchiveName(&data_ov062_021d2650->archive);
    OS_ReleaseLockID(data_ov062_021d2650->lockId);
    data_ov062_021d2650->lockId = 0;
    func_ov062_02199938(&data_ov062_021d2650->tables);
    data_ov062_021d2650->tables = NULL;
    func_ov062_02199938(&data_ov062_021d2650);
}

static FSResult func_ov062_02197f28(FSFile *file, FSCommandType command) {
#pragma unused(file)
    switch (command) {
        case FS_COMMAND_ACTIVATE:
            CARD_LockRom(data_ov062_021d2650->lockId);
            return FS_RESULT_SUCCESS;

        case FS_COMMAND_IDLE:
            CARD_UnlockRom(data_ov062_021d2650->lockId);
            return FS_RESULT_SUCCESS;

        case FS_COMMAND_WRITEFILE:
            return FS_RESULT_UNSUPPORTED;
    }
    return FS_RESULT_PROC_UNKNOWN;
}

static FSResult func_ov062_02197f8c(FSArchive *archive, void *dest, u32 offset, u32 size) {
    CARD_ReadRomAsync(FS_DMA_NOT_USE, (void *)(offset + FS_GetArchiveBase(archive)), dest, size, func_ov062_02197fcc,
                      archive);
    return FS_RESULT_PROC_ASYNC;
}

static void func_ov062_02197fcc(void *arg) {
    FS_NotifyArchiveAsyncEnd(arg, FS_RESULT_SUCCESS);
}

static FSResult func_ov062_02197fdc(FSArchive *archive, const void *src, u32 offset, u32 size) {
#pragma unused(archive, src, offset, size)
    return FS_RESULT_FAILURE;
}

// Loads a file. Files with the suffix ".l" are compressed.
void *func_ov062_02197fe4(const char *path, u32 *size, int align) {
    FSFile file;
    void *data;
    void *result;
    u32 length;
    int fileAlign;

    func_ov062_02198968(data_ov062_021d2650->freeFiles);
    FS_InitFile(&file);
    if (!FS_OpenFile(&file, path)) {
        OS_Terminate();
    }
    length = FS_GetLength(&file);
    if (size != NULL) {
        *size = length;
    }
    fileAlign = func_ov062_0219810c(path, ".l", 2) ? -4 : align;
    data = func_ov062_02199914(length, fileAlign);
    FS_ReadFile(&file, data, length);
    FS_CloseFile(&file);
    if (fileAlign > 0) {
        return data;
    }

    length = MI_GetUncompressedSize(data);
    if (size != NULL) {
        *size = length;
    }
    result = func_ov062_02199914(length, align);
    MI_UncompressLZ8(data, result);
    func_ov062_02199938(&data);
    return result;
}

void func_ov062_021980d8(void *data) {
    func_ov062_02199938(&data);
    func_ov062_02198910(data_ov062_021d2650->freeFiles, data);
}

static BOOL func_ov062_0219810c(const char *str, const char *suffix, int length) {
    int strLength = strlen(str);
    int suffixLength = strlen(suffix);

    if (strLength < length || suffixLength < length) {
        return FALSE;
    }
    return memcmp(&str[strLength - length], &suffix[suffixLength - length], length) == 0 ? TRUE : FALSE;
}
