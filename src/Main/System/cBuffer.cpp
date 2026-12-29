#include "System/cBuffer.hpp"
#include "System/HeapManager.hpp"
#include "System/Memory.hpp"
#include "System/cFile.hpp"

#include <nitro/mi/uncomp_stream.h>

static u8 sReadBuffers[2][4096];

cBuffer::cBuffer(int arg) :
    mData(NULL),
    mSize(0) {}

cBuffer::~cBuffer() {
    this->Free();
}

bool cBuffer::Allocate(u32 size, int alignment) {
    this->Free();
    u8 *data = (u8 *) Memory::AllocAligned(size, gHeapManager.mDefaultHeap, alignment, NULL, 0);
    if (data) {
        mData = data;
        mSize = size;
        return true;
    }
    return false;
}

void cBuffer::Free() {
    if (!mData) {
        return;
    }
    // The array deletion path also clears the pointer before the buffer reset.
    if (mData) {
        delete[] mData;
        mData = NULL;
    }
    mData = NULL;
    mSize = 0;
}

bool cBuffer::Resize(u32 size) {
    u8 *data = (u8 *) Memory::Realloc(0, mData, size, NULL, 0);
    if (data) {
        mData = data;
        mSize = size;
        return true;
    }
    return false;
}

bool cBuffer::Read(cFile *file, int alignment) {
    if (file->IsOpen()) {
        u32 length = file->GetLength();
        if (this->Allocate(length, alignment)) {
            file->Read(mData, length);
            return true;
        }
    }
    return false;
}

bool cBuffer::Read(const char *path, int alignment) {
    cFile file;
    if (file.Open(path)) {
        return this->Read(&file, alignment);
    }
    return false;
}

static void InitStream(MIUncompContextRL *ctx, u8 *dst, const MICompressionHeader *header) {
    MI_InitUncompContextRL(ctx, dst, header);
}
static void InitStream(MIUncompContextLZ *ctx, u8 *dst, const MICompressionHeader *header) {
    MI_InitUncompContextLZ(ctx, dst, header);
}
static void InitStream(MIUncompContextHuffman *ctx, u8 *dst, const MICompressionHeader *header) {
    MI_InitUncompContextHuffman(ctx, dst, header);
}

static s32 Read8(MIUncompContextRL *ctx, const u8 *src, u32 size) {
    return MI_ReadUncompRL8(ctx, src, size);
}
static s32 Read16(MIUncompContextRL *ctx, const u8 *src, u32 size) {
    return MI_ReadUncompRL16(ctx, src, size);
}
static s32 Read8(MIUncompContextLZ *ctx, const u8 *src, u32 size) {
    return MI_ReadUncompLZ8(ctx, src, size);
}
static s32 Read16(MIUncompContextLZ *ctx, const u8 *src, u32 size) {
    return MI_ReadUncompLZ16(ctx, src, size);
}
static s32 Read8(MIUncompContextHuffman *ctx, const u8 *src, u32 size) {
    return MI_ReadUncompHuffman(ctx, src, size);
}
static s32 Read16(MIUncompContextHuffman *ctx, const u8 *src, u32 size) {
    return MI_ReadUncompHuffman(ctx, src, size);
}

template <class T> static void ReadStream(u8 *dst, cFile *file, T *ctx, const MICompressionHeader *header) {
    s32 sizes[2] = {0, 0};
    u8 read      = 0;
    u8 decode    = 1;
    InitStream(ctx, dst, header);
    // Finish the first sector after the header, then overlap reads with decompression.
    sizes[0] = file->Read(sReadBuffers[0], 512 - sizeof(*header), true);
    for (;;) {
        s32 remaining;
        read ^= 1;
        decode ^= 1;
        file->WaitAsync();
        sizes[read] = file->Read(sReadBuffers[read], sizeof(sReadBuffers[read]), true);
        if (!sizes[decode]) {
            continue;
        }
        if ((u32) dst < HW_IOREG) {
            remaining = Read8(ctx, sReadBuffers[decode], sizes[decode]);
        } else {
            remaining = Read16(ctx, sReadBuffers[decode], sizes[decode]);
        }
        if (!remaining) {
            break;
        }
    }
}

bool cBuffer::Load(cFile *file, int alignment) {
    if (!file->IsOpen()) {
        return false;
    }
    u32 length = file->GetLength();
    if (length >= sizeof(MICompressionHeader)) {
        MICompressionHeader header;
        file->Read(&header, sizeof(header));
        switch (MI_GetCompressionType(&header)) {
            case MI_COMPRESSION_RL: {
                MIUncompContextRL ctx;
                if (!this->Allocate(header.destSize, alignment)) {
                    return false;
                }
                ReadStream(mData, file, &ctx, &header);
                return true;
            }
            case MI_COMPRESSION_LZ: {
                MIUncompContextLZ ctx;
                if (!this->Allocate(header.destSize, alignment)) {
                    return false;
                }
                ReadStream(mData, file, &ctx, &header);
                return true;
            }
            case MI_COMPRESSION_HUFFMAN: {
                MIUncompContextHuffman ctx;
                if (!this->Allocate(header.destSize, alignment)) {
                    return false;
                }
                ReadStream(mData, file, &ctx, &header);
                return true;
            }
        }
        file->Rewind();
    }
    if (!this->Allocate(length, alignment)) {
        return false;
    }
    file->Read(mData, length);
    return true;
}

bool cBuffer::Load(const char *path, int alignment) {
    cFile file;
    if (file.Open(path)) {
        return this->Load(&file, alignment);
    }
    return false;
}

bool cBuffer::Load(FSFileID id, int alignment) {
    cFile file;
    if (file.Open(id)) {
        return this->Load(&file, alignment);
    }
    return false;
}

bool cBuffer::func_02040528(const char *path, int alignment) {
    return this->Load(path, alignment);
}
