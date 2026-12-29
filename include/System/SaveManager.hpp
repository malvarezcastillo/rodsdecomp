#pragma once

#include "types.h"

class SaveManager {
public:
    enum Operation {
        IDLE,
        WRITE,
        READ,
        CHECK,
        CLEAR_HEADER,
        CLEAR_REGION,
        CLEAR_HEADERS,
        ERASE
    };
    enum Result {
        SUCCESS,
        FAILURE,
        CANCELED,
        EMPTY,
        INVALID,
        TIMEOUT,
        NO_RESPONSE,
        ERROR,
        BUSY
    };
    struct Region {
        /* 00 */ u32 mAddress[2];
        /* 08 */ u32 mSize;
        /* 0C */ void (*mEncode)(u8 *buffer);
        /* 10 */ s32 (*mDecode)(const u8 *buffer);
        /* 14 */
    };
    struct Request {
        /* 00 */ Operation mOperation;
        /* 04 */ s32 mRegion;
        /* 08 */
    };

    /* 00 */ BOOL mAvailable;
    /* 04 */ u16 mLockId;
    /* 08 */ Operation mOperation;
    /* 0C */ s32 mStep;
    /* 10 */ s32 mIndex;
    /* 14 */ u8 *mBuffer;
    /* 18 */ Result mResult;
    /* 1C */ s32 mCount;
    /* 20 */ Region mRegions[4];
    /* 70 */ const Request *mRequests;
    /* 74 */ u32 mVersions[2];
    /* 7C */

    SaveManager();
    static void Create();
    static SaveManager *GetInstance();
    void Identify();
    void Update();
    void SetRegions(const Region *regions, s32 count);
    void Start(s32 request);

private:
    void Write();
    void Read();
    void Check();
    void ClearHeader();
    void ClearRegion();
    void ClearHeaders();
    void Erase();
    Result Poll();

    inline void Lock();
    inline void Finish();
    /* 00 */ u8 mUnk_00[8];
    /* 08 */ s32 mOperation;
    /* 0C */ u8 mUnk_0C[0xC];
    /* 18 */ s32 mResult;
    /* 1C ... */

    static SaveManager *GetInstance();
    void Update();
    void Start(s32 operation);
};
