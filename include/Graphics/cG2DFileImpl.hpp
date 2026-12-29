#pragma once

#include "Graphics/cG2DFile.hpp"
#include "System/Compression.hpp"
#include "System/cFile.hpp"

template <class T, unsigned long Signature> cG2DFile<T, Signature>::cG2DFile() {
    mSignature = Signature;
    mData      = NULL;
}

template <class T, unsigned long Signature> bool cG2DFile<T, Signature>::LoadData(const void *src) {
    switch (Compression::GetType(src)) {
        case Compression::LZ:
        case Compression::Huffman:
        case Compression::RL:
            if (!mBuffer.Allocate(Compression::GetSize(src), 4)) {
                return false;
            }
            Compression::Decompress(mBuffer.mData, src);
            break;
        default:
            u32 size = ((const NNSG2dBinaryFileHeader *) src)->fileSize;
            if (!mBuffer.Allocate(size, 4)) {
                return false;
            }
            MI_CpuCopy8(src, mBuffer.mData, size);
            break;
    }
    if (UnpackG2D(mBuffer.mData, &mData)) {
        return true;
    }
    Free();
    return false;
}

template <class T, unsigned long Signature> void cG2DFile<T, Signature>::Free() {
    mData = NULL;
    mBuffer.Free();
}

template <class T, unsigned long Signature> bool cG2DFile<T, Signature>::Load(const char *path) {
    cFile file;
    if (file.Open(path) && mBuffer.Load(path)) {
        if (((NNSG2dBinaryFileHeader *) mBuffer.mData)->signature == mSignature && UnpackG2D(mBuffer.mData, &mData)) {
            return true;
        }
        Free();
    }
    return false;
}
