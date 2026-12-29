#include "System/SaveManager.hpp"
#include "System/GameData.hpp"
#include "System/Memory.hpp"
#include "System/cTaskManager.hpp"

#include <string.h>

#pragma thumb on

enum {
    WAIT_FIRST  = 0x10,
    NEXT_HEADER = 0x10,
    WAIT_HEADER = 0x11,
    WAIT_SECOND = 0x20,
    WAIT_DATA   = 0x30,
    FINISH      = 0xfff
};

static SaveManager *sInstance;

SaveManager::SaveManager() {
    mLockId    = OS_GetLockID();
    mOperation = IDLE;
    mStep      = 0;
    mIndex     = 0;
    mBuffer    = NULL;
    mResult    = SUCCESS;
    mAvailable = TRUE;
    mCount     = 0;
    memset(mRegions, 0, sizeof(mRegions));
    mRequests    = NULL;
    mVersions[0] = 0;
    mVersions[1] = 0;
}

void SaveManager::Create() {
    sInstance = new(0, NULL, 0) SaveManager;
}

SaveManager *SaveManager::GetInstance() {
    return sInstance;
}

void SaveManager::Identify() {
    CARD_LockBackup(mLockId);
    bool identified = CARD_IdentifyBackup(CARD_BACKUP_TYPE_EEPROM_512KBITS);
    if (!identified) {
        mAvailable = FALSE;
    }
    CARD_UnlockBackup(mLockId);
}

void SaveManager::Update() {
    switch (mOperation) {
        case IDLE:
            break;
        case WRITE:
            Write();
            break;
        case READ:
            Read();
            break;
        case CHECK:
            Check();
            break;
        case CLEAR_HEADER:
            ClearHeader();
            break;
        case CLEAR_REGION:
            ClearRegion();
            break;
        case CLEAR_HEADERS:
            ClearHeaders();
            break;
        case ERASE:
            Erase();
            break;
    }
}

inline void SaveManager::Lock() {
    CARD_LockBackup(mLockId);
    ++cTaskManager::GetInstance()->mResetLocks;
    ++cTaskManager::GetInstance()->mSleepLocks;
}

inline void SaveManager::Finish() {
    --cTaskManager::GetInstance()->mResetLocks;
    --cTaskManager::GetInstance()->mSleepLocks;
    CARD_UnlockBackup(mLockId);
    if (mBuffer) {
        delete[] mBuffer;
        mBuffer = NULL;
    }
    mOperation = IDLE;
    mStep      = 0;
}

void SaveManager::Write() {
    Region *region = &mRegions[mIndex];
    Result result;
    switch (mStep) {
        case 0:
            Lock();
            mBuffer = new(0, NULL, 0) u8[region->mSize];
            memset(mBuffer, 0, region->mSize);
            if (region->mAddress[0] != region->mAddress[1]) {
                CARD_ReadEepromAsync(region->mAddress[0], &mVersions[0], sizeof(u32), NULL, NULL);
                mStep = WAIT_FIRST;
            } else {
                // A region with one copy always uses version 1.
                data_020ddb30->mSaveVersion = 1;
                region->mEncode(mBuffer);
                CARD_WriteAndVerifyEepromAsync(region->mAddress[0], mBuffer, region->mSize, NULL, NULL);
                mStep = WAIT_DATA;
            }
            break;
        case WAIT_FIRST:
            result = Poll();
            if (result == BUSY) {
                break;
            }
            if (result == SUCCESS) {
                CARD_ReadEepromAsync(region->mAddress[1], &mVersions[1], sizeof(u32), NULL, NULL);
                mStep = WAIT_SECOND;
            } else {
                mResult = result;
                mStep   = FINISH;
            }
            break;
        case WAIT_SECOND:
            result = Poll();
            if (result == BUSY) {
                break;
            }
            if (result == SUCCESS) {
                s32 slot;
                if (mVersions[0] == mVersions[1]) {
                    slot                        = 0;
                    data_020ddb30->mSaveVersion = mVersions[0] + 1;
                } else if (mVersions[0] < mVersions[1]) {
                    slot                        = 0;
                    data_020ddb30->mSaveVersion = mVersions[1] + 1;
                } else {
                    slot                        = 1;
                    data_020ddb30->mSaveVersion = mVersions[0] + 1;
                }
                region->mEncode(mBuffer);
                CARD_WriteAndVerifyEepromAsync(region->mAddress[slot], mBuffer, region->mSize, NULL, NULL);
                mStep = WAIT_DATA;
            } else {
                mResult = result;
                mStep   = FINISH;
            }
            break;
        case WAIT_DATA:
            result = Poll();
            if (result == BUSY) {
                break;
            }
            mResult = result;
            mStep   = FINISH;
            // Fall through.
        case FINISH:
            Finish();
            break;
    }
}

void SaveManager::Read() {
    Region *region = &mRegions[mIndex];
    Result result;
    switch (mStep) {
        case 0:
            Lock();
            mBuffer = new(0, NULL, 0) u8[region->mSize];
            memset(mBuffer, 0, region->mSize);
            if (region->mAddress[0] != region->mAddress[1]) {
                CARD_ReadEepromAsync(region->mAddress[0], &mVersions[0], sizeof(u32), NULL, NULL);
                mStep = WAIT_FIRST;
            } else {
                CARD_ReadEepromAsync(region->mAddress[0], mBuffer, region->mSize, NULL, NULL);
                mStep = WAIT_DATA;
            }
            break;
        case WAIT_FIRST:
            result = Poll();
            if (result == BUSY) {
                break;
            }
            if (result == SUCCESS) {
                CARD_ReadEepromAsync(region->mAddress[1], &mVersions[1], sizeof(u32), NULL, NULL);
                mStep = WAIT_SECOND;
            } else {
                mResult = result;
                mStep   = FINISH;
            }
            break;
        case WAIT_SECOND:
            result = Poll();
            if (result == BUSY) {
                break;
            }
            if (result == SUCCESS) {
                s32 slot;
                if (mVersions[0] == mVersions[1]) {
                    slot = 0;
                } else if (mVersions[0] + mVersions[1] == 0xffffffff) {
                    if (mVersions[0] >= mVersions[1]) {
                        slot = 1;
                    } else {
                        slot = 0;
                    }
                } else {
                    if (mVersions[0] < mVersions[1]) {
                        slot = 1;
                    } else {
                        slot = 0;
                    }
                }
                CARD_ReadEepromAsync(region->mAddress[slot], mBuffer, region->mSize, NULL, NULL);
                mStep = WAIT_DATA;
            } else {
                mResult = result;
                mStep   = FINISH;
            }
            break;
        case WAIT_DATA:
            result = Poll();
            if (result == BUSY) {
                break;
            }
            if (result == SUCCESS) {
                switch (region->mDecode(mBuffer)) {
                    case 0:
                        mResult = result;
                        break;
                    case 1:
                        mResult = EMPTY;
                        break;
                    case 2:
                    case 3:
                    default:
                        mResult = INVALID;
                        break;
                }
            } else {
                mResult = result;
            }
            mStep = FINISH;
        case FINISH:
            Finish();
            break;
    }
}

void SaveManager::Check() {
    Region *region = &mRegions[mIndex];
    Result result;
    switch (mStep) {
        case 0:
            Lock();
            mBuffer = new(0, NULL, 0) u8[32];
            memset(mBuffer, 0, 32);
            if (region->mAddress[0] != region->mAddress[1]) {
                CARD_ReadEepromAsync(region->mAddress[0], mBuffer, 8, NULL, NULL);
                mStep = WAIT_FIRST;
            } else {
                CARD_ReadEepromAsync(region->mAddress[0], mBuffer, 8, NULL, NULL);
                mStep = WAIT_DATA;
            }
            break;
        case WAIT_FIRST:
            result = Poll();
            if (result == BUSY) {
                break;
            }
            if (result == SUCCESS) {
                CARD_ReadEepromAsync(region->mAddress[1], mBuffer + 8, 8, NULL, NULL);
                mStep = WAIT_SECOND;
            } else {
                mResult = result;
                mStep   = FINISH;
            }
            break;
        case WAIT_SECOND:
            result = Poll();
            if (result == BUSY) {
                break;
            }
            if (result == SUCCESS) {
                const u64 *headers = (const u64 *) mBuffer;
                u64 first          = headers[0];
                u64 second         = headers[1];
                if (first == 0 && second == 0) {
                    mResult = EMPTY;
                } else {
                    mResult = SUCCESS;
                }
                mStep = FINISH;
            } else {
                mResult = result;
                mStep   = FINISH;
            }
            break;
        case WAIT_DATA:
            result = Poll();
            if (result == BUSY) {
                break;
            }
            if (result == SUCCESS) {
                if (*(const u64 *) mBuffer == 0) {
                    mResult = EMPTY;
                } else {
                    mResult = SUCCESS;
                }
            } else {
                mResult = result;
            }
            mStep = FINISH;
        case FINISH:
            Finish();
            break;
    }
}

void SaveManager::ClearHeader() {
    Region *region = &mRegions[mIndex];
    Result result;
    switch (mStep) {
        case 0:
            Lock();
            mBuffer = new(0, NULL, 0) u8[8];
            memset(mBuffer, 0, 8);
            CARD_WriteAndVerifyEepromAsync(region->mAddress[0], mBuffer, 8, NULL, NULL);
            mStep = WAIT_FIRST;
            break;
        case WAIT_FIRST:
            result = Poll();
            if (result == BUSY) {
                break;
            }
            if (result == SUCCESS) {
                if (region->mAddress[0] != region->mAddress[1]) {
                    CARD_WriteAndVerifyEepromAsync(region->mAddress[1], mBuffer, 8, NULL, NULL);
                    mStep = WAIT_SECOND;
                } else {
                    mResult = result;
                    mStep   = FINISH;
                }
            } else {
                mResult = result;
                mStep   = FINISH;
            }
            break;
        case WAIT_SECOND:
            result = Poll();
            if (result == BUSY) {
                break;
            }
            mResult = result;
            mStep   = FINISH;
            break;
        case FINISH:
            Finish();
            break;
    }
}

void SaveManager::ClearRegion() {
    Region *region = &mRegions[mIndex];
    Result result;
    switch (mStep) {
        case 0:
            Lock();
            mBuffer = new(0, NULL, 0) u8[region->mSize];
            memset(mBuffer, 0, region->mSize);
            CARD_WriteAndVerifyEepromAsync(region->mAddress[0], mBuffer, region->mSize, NULL, NULL);
            mStep = WAIT_FIRST;
            break;
        case WAIT_FIRST:
            result = Poll();
            if (result == BUSY) {
                break;
            }
            if (result == SUCCESS) {
                if (region->mAddress[0] != region->mAddress[1]) {
                    CARD_WriteAndVerifyEepromAsync(region->mAddress[1], mBuffer, region->mSize, NULL, NULL);
                    mStep = WAIT_SECOND;
                } else {
                    mResult = result;
                    mStep   = FINISH;
                }
            } else {
                mResult = result;
                mStep   = FINISH;
            }
            break;
        case WAIT_SECOND:
            result = Poll();
            if (result == BUSY) {
                break;
            }
            mResult = result;
            mStep   = FINISH;
            break;
        case FINISH:
            Finish();
            break;
    }
}

void SaveManager::ClearHeaders() {
    Result result;
    switch (mStep) {
        case 0:
            Lock();
            mBuffer = new(0, NULL, 0) u8[8];
            memset(mBuffer, 0, 8);
            mIndex = 0;
            mStep  = NEXT_HEADER;
            // Fall through.
        case NEXT_HEADER:
            for (;;) {
                if (mIndex < mCount * 2) {
                    Region *region = &mRegions[mIndex / 2];
                    s32 slot       = mIndex & 1;
                    if (slot == 1 && region->mAddress[0] == region->mAddress[1]) {
                        ++mIndex;
                        continue;
                    }
                    CARD_WriteAndVerifyEepromAsync(region->mAddress[slot], mBuffer, 8, NULL, NULL);
                    ++mStep;
                    return;
                } else {
                    mResult = SUCCESS;
                    mStep   = FINISH;
                    break;
                }
            }
            break;
        case WAIT_HEADER:
            result = Poll();
            if (result == BUSY) {
                break;
            }
            if (result == SUCCESS) {
                ++mIndex;
                mStep = NEXT_HEADER;
            } else {
                mResult = result;
                mStep   = FINISH;
            }
            break;
        case FINISH:
            Finish();
            break;
    }
}

void SaveManager::Erase() {
    Result result;
    switch (mStep) {
        case 0:
            Lock();
            mBuffer = new(0, NULL, 0) u8[0x10000];
            memset(mBuffer, 0, 0x10000);
            CARD_WriteAndVerifyEepromAsync(0, mBuffer, 0x10000, NULL, NULL);
            mStep = WAIT_FIRST;
            break;
        case WAIT_FIRST:
            result = Poll();
            if (result == BUSY) {
                break;
            }
            mResult = result;
            Finish();
            break;
    }
}

SaveManager::Result SaveManager::Poll() {
    Result result;
    if (CARD_TryWaitBackupAsync() == TRUE) {
        switch (CARD_GetResultCode()) {
            case CARD_RESULT_SUCCESS:
                result = SUCCESS;
                break;
            case CARD_RESULT_FAILURE:
                result = FAILURE;
                break;
            case CARD_RESULT_INVALID_PARAM:
            case CARD_RESULT_UNSUPPORTED:
                // The original leaves the result unset for these two codes.
                break;
            case CARD_RESULT_TIMEOUT:
                result = TIMEOUT;
                break;
            case CARD_RESULT_NO_RESPONSE:
                result = NO_RESPONSE;
                break;
            case CARD_RESULT_CANCELED:
                result = CANCELED;
                break;
            default:
                result = ERROR;
                break;
        }
    } else {
        result = BUSY;
    }
    return result;
}

void SaveManager::SetRegions(const Region *regions, s32 count) {
    memset(mRegions, 0, sizeof(mRegions));
    mCount = count;
    for (s32 i = 0; i < count; ++i) {
        mRegions[i] = regions[i];
    }
}

void SaveManager::Start(s32 request) {
    if (!mAvailable) {
        mResult = NO_RESPONSE;
        return;
    }
    if (request == 2) {
        data_020ddb30->mSaveSlot = 0;
    } else if (request == 4) {
        data_020ddb30->mSaveSlot = 1;
    }
    const Request *entry = &mRequests[request];
    mOperation           = entry->mOperation;
    mIndex               = entry->mRegion;
    mStep                = 0;
    mResult              = BUSY;
}
