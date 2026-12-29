#include "System/cFile.hpp"

cFile::cFile() {
    FS_InitFile(&mFile);
}

cFile::~cFile() {
    this->Close();
}

bool cFile::IsOpen() const {
    return FS_IsFile(&mFile);
}

bool cFile::Open(const char *path) {
    this->Close();
    return FS_OpenFile(&mFile, path);
}

bool cFile::Open(FSFileID id) {
    this->Close();
    return FS_OpenFileFast(&mFile, id);
}

u32 cFile::GetLength() const {
    return FS_GetLength(&mFile);
}

bool cFile::Rewind() {
    return FS_SeekFileToBegin(&mFile);
}

bool cFile::WaitAsync() {
    return FS_WaitAsync(&mFile);
}

s32 cFile::Read(void *dst, s32 length, bool async) {
    if (async) {
        return FS_ReadFileAsync(&mFile, dst, length);
    }
    return FS_ReadFile(&mFile, dst, length);
}

void cFile::Close() {
    if (!this->IsOpen()) {
        return;
    }
    if (FS_IsBusy(&mFile)) {
        FS_CancelFile(&mFile);
        FS_WaitAsync(&mFile);
    }
    FS_CloseFile(&mFile);
}

bool cFile::ChangeDir(const char *path) {
    return FS_ChangeDir(path);
}
