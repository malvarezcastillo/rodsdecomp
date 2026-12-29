#include "Text/cStrTbl.hpp"

struct StringTable {
    u32 count;
    u32 dataOffset;
    u32 offsets[1];
};

cStrTbl::cStrTbl() :
    mBuffer(0) {}

cStrTbl::~cStrTbl() {}

bool cStrTbl::Load(const char *path) {
    this->Free();
    if (!mBuffer.Read(path)) {
        return false;
    }
    DC_StoreRange(mBuffer.mData, mBuffer.mSize);
    return true;
}

void cStrTbl::Free() {
    mBuffer.Free();
}

u32 cStrTbl::GetCount() const {
    const StringTable *table = (const StringTable *) mBuffer.mData;
    return table ? table->count : 0;
}

const char *cStrTbl::GetString(u32 index) const {
    const StringTable *table = (const StringTable *) mBuffer.mData;
    if (table && index < table->count) {
        return (const char *) table + table->dataOffset + table->offsets[index];
    }
    return NULL;
}
