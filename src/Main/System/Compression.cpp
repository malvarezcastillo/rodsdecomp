#include "System/Compression.hpp"
#include "System/Memory.hpp"
#include "System/Nitro.hpp"

namespace Compression {
    Type GetType(const void *src) {
        int type = (*(const u32 *) src & MI_COMPRESSION_TYPE_MASK) >> 4;
        return type < 4 ? (Type) type : Invalid;
    }

    u32 GetSize(const void *src) {
        u32 header = *(const u32 *) src;
        int type   = (header & MI_COMPRESSION_TYPE_MASK) >> 4;
        if (type < 4) {
            return (header & ~0xff) >> 8;
        }
        return 0;
    }

    bool Decompress(void *dst, const void *src) {
        switch (GetType(src)) {
            case LZ:
                if ((u32) dst < HW_IOREG) {
                    MI_UncompressLZ8(src, dst);
                } else {
                    MI_UncompressLZ16(src, dst);
                }
                return true;
            case Huffman:
                MI_UncompressHuffman(src, dst);
                return true;
            case RL:
                if ((u32) dst < HW_IOREG) {
                    MI_UncompressRL8(src, dst);
                } else {
                    MI_UncompressRL16(src, dst);
                }
                return true;
        }
        return false;
    }

    u8 *Decompress(const void *src) {
        u32 size = GetSize(src);
        if (size) {
            u8 *dst = (u8 *) Memory::Alloc(0, size, NULL, 0);
            Decompress(dst, src);
            return dst;
        }
        return NULL;
    }
} // namespace Compression
