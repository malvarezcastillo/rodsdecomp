#pragma once

#include "types.h"

namespace Compression {
    enum Type {
        Invalid = -1,
        None    = 0,
        LZ,
        Huffman,
        RL
    };

    Type GetType(const void *src);
    u32 GetSize(const void *src);
    bool Decompress(void *dst, const void *src);
    u8 *Decompress(const void *src);
} // namespace Compression
