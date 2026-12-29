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

static const char sArchiveName[] = "dwc";
static ArchiveWork *sArchiveWork;

static FSResult UtilArchive_HandleCommand(FSFile *file, FSCommandType command);
static FSResult UtilArchive_Read(FSArchive *archive, void *dest, u32 offset, u32 size);
static void UtilArchive_NotifyReadEnd(void *arg);
static FSResult UtilArchive_Write(FSArchive *archive, const void *src, u32 offset, u32 size);
static BOOL UtilArchive_HasSuffix(const char *str, const char *suffix, int length);

void UtilArchive_Init(void) {
    FSFile file;
    char path[128];
    ArchiveTable fnt;
    ArchiveTable fat;
    u32 base;
    u32 size;

    sArchiveWork = UtilHeap_AllocClear(sizeof(ArchiveWork), 4);
    FS_InitFile(&file);
    if (!FS_OpenFile(&file, "rom:/dwc/utility.bin")) {
        OS_Terminate();
    }
    sArchiveWork->lockId = OS_GetLockID();
    base = FS_GetFileImageTop(&file);
    FS_ReadFile(&file, &fnt, sizeof(fnt));
    FS_ReadFile(&file, &fat, sizeof(fat));
    FS_CloseFile(&file);

    FS_InitArchive(&sArchiveWork->archive);
    if (!FS_RegisterArchiveName(&sArchiveWork->archive, sArchiveName, sizeof(sArchiveName) - 1)) {
        OS_Terminate();
    }
    FS_SetArchiveProc(&sArchiveWork->archive, UtilArchive_HandleCommand,
                      FS_ARCHIVE_PROC_ACTIVATE | FS_ARCHIVE_PROC_IDLE | FS_ARCHIVE_PROC_WRITEFILE);
    if (!FS_LoadArchive(&sArchiveWork->archive, base, fat.offset, fat.size, fnt.offset, fnt.size, UtilArchive_Read,
                        UtilArchive_Write)) {
        OS_Terminate();
    }
    size = FS_LoadArchiveTables(&sArchiveWork->archive, NULL, 0);
    sArchiveWork->tables = UtilHeap_AllocClear(size, 4);
    FS_LoadArchiveTables(&sArchiveWork->archive, sArchiveWork->tables, size);
    sArchiveWork->freeFiles = UtilDeque_CreateFromArray(ARCHIVE_FILE_MAX, sArchiveWork->files, sizeof(u32));
    OS_SPrintf(path, "%s:/", sArchiveName);
    FS_ChangeDir(path);
}

void UtilArchive_Destroy(void) {
    FS_ChangeDir("rom:/");
    FS_UnloadArchiveTables(&sArchiveWork->archive);
    FS_UnloadArchive(&sArchiveWork->archive);
    FS_ReleaseArchiveName(&sArchiveWork->archive);
    OS_ReleaseLockID(sArchiveWork->lockId);
    sArchiveWork->lockId = 0;
    UtilHeap_FreeAndClear(&sArchiveWork->tables);
    sArchiveWork->tables = NULL;
    UtilHeap_FreeAndClear(&sArchiveWork);
}

static FSResult UtilArchive_HandleCommand(FSFile *file, FSCommandType command) {
#pragma unused(file)
    switch (command) {
        case FS_COMMAND_ACTIVATE:
            CARD_LockRom(sArchiveWork->lockId);
            return FS_RESULT_SUCCESS;

        case FS_COMMAND_IDLE:
            CARD_UnlockRom(sArchiveWork->lockId);
            return FS_RESULT_SUCCESS;

        case FS_COMMAND_WRITEFILE:
            return FS_RESULT_UNSUPPORTED;
    }
    return FS_RESULT_PROC_UNKNOWN;
}

static FSResult UtilArchive_Read(FSArchive *archive, void *dest, u32 offset, u32 size) {
    CARD_ReadRomAsync(FS_DMA_NOT_USE, (void *)(offset + FS_GetArchiveBase(archive)), dest, size,
                      UtilArchive_NotifyReadEnd, archive);
    return FS_RESULT_PROC_ASYNC;
}

static void UtilArchive_NotifyReadEnd(void *arg) {
    FS_NotifyArchiveAsyncEnd(arg, FS_RESULT_SUCCESS);
}

static FSResult UtilArchive_Write(FSArchive *archive, const void *src, u32 offset, u32 size) {
#pragma unused(archive, src, offset, size)
    return FS_RESULT_FAILURE;
}

// Loads a file. Files with the suffix ".l" are compressed.
void *UtilArchive_LoadFile(const char *path, u32 *size, int align) {
    FSFile file;
    void *data;
    void *result;
    u32 length;
    int fileAlign;

    UtilDeque_Pop(sArchiveWork->freeFiles);
    FS_InitFile(&file);
    if (!FS_OpenFile(&file, path)) {
        OS_Terminate();
    }
    length = FS_GetLength(&file);
    if (size != NULL) {
        *size = length;
    }
    fileAlign = UtilArchive_HasSuffix(path, ".l", 2) ? -4 : align;
    data = UtilHeap_AllocClear(length, fileAlign);
    FS_ReadFile(&file, data, length);
    FS_CloseFile(&file);
    if (fileAlign > 0) {
        return data;
    }

    length = MI_GetUncompressedSize(data);
    if (size != NULL) {
        *size = length;
    }
    result = UtilHeap_AllocClear(length, align);
    MI_UncompressLZ8(data, result);
    UtilHeap_FreeAndClear(&data);
    return result;
}

void UtilArchive_UnloadFile(void *data) {
    UtilHeap_FreeAndClear(&data);
    UtilDeque_Push(sArchiveWork->freeFiles, data);
}

static BOOL UtilArchive_HasSuffix(const char *str, const char *suffix, int length) {
    int strLength = strlen(str);
    int suffixLength = strlen(suffix);

    if (strLength < length || suffixLength < length) {
        return FALSE;
    }
    return memcmp(&str[strLength - length], &suffix[suffixLength - length], length) == 0 ? TRUE : FALSE;
}
