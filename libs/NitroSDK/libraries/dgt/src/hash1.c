#include <nitro.h>

#define STEP(func, a, b, c, d, x, t, s) \
    (a) = (b) + RotateLeft((a) + func((b), (c), (d)) + (x) + (t), (s))

static void ProcessBlock(DGTHash1Context * context);

static unsigned char Padding[] = { 0x80 };

static unsigned long IndexTable[] = {
    1, 6, 11, 0, 5, 10, 15, 4, 9, 14, 3, 8, 13, 2, 7, 12,
    5, 8, 11, 14, 1, 4, 7, 10, 13, 0, 3, 6, 9, 12, 15, 2,
    0, 7, 14, 5, 12, 3, 10, 1, 8, 15, 6, 13, 4, 11, 2, 9
};

static unsigned long SineTable[] = {
    0xd76aa478, 0xe8c7b756, 0x242070db, 0xc1bdceee, 0xf57c0faf, 0x4787c62a, 0xa8304613, 0xfd469501,
    0x698098d8, 0x8b44f7af, 0xffff5bb1, 0x895cd7be, 0x6b901122, 0xfd987193, 0xa679438e, 0x49b40821,
    0xf61e2562, 0xc040b340, 0x265e5a51, 0xe9b6c7aa, 0xd62f105d, 0x02441453, 0xd8a1e681, 0xe7d3fbc8,
    0x21e1cde6, 0xc33707d6, 0xf4d50d87, 0x455a14ed, 0xa9e3e905, 0xfcefa3f8, 0x676f02d9, 0x8d2a4c8a,
    0xfffa3942, 0x8771f681, 0x6d9d6122, 0xfde5380c, 0xa4beea44, 0x4bdecfa9, 0xf6bb4b60, 0xbebfbc70,
    0x289b7ec6, 0xeaa127fa, 0xd4ef3085, 0x04881d05, 0xd9d4d039, 0xe6db99e5, 0x1fa27cf8, 0xc4ac5665,
    0xf4292244, 0x432aff97, 0xab9423a7, 0xfc93a039, 0x655b59c3, 0x8f0ccc92, 0xffeff47d, 0x85845dd1,
    0x6fa87e4f, 0xfe2ce6e0, 0xa3014314, 0x4e0811a1, 0xf7537e82, 0xbd3af235, 0x2ad7d2bb, 0xeb86d391
};

static inline unsigned long RotateLeft (unsigned long x, int n) {
    return (x << n) | (x >> (32 - n));
}

static inline unsigned long F (unsigned long x, unsigned long y, unsigned long z) {
    return (x & y) | (~x & z);
}

static inline unsigned long G (unsigned long x, unsigned long y, unsigned long z) {
    return (x & z) | (y & ~z);
}

static inline unsigned long H (unsigned long x, unsigned long y, unsigned long z) {
    return x ^ y ^ z;
}

static inline unsigned long I (unsigned long x, unsigned long y, unsigned long z) {
    return y ^ (x | ~z);
}

void DGT_Hash1Reset (DGTHash1Context * context) {
    context->a = 0x67452301;
    context->b = 0xefcdab89;
    context->c = 0x98badcfe;
    context->d = 0x10325476;
    context->length = 0;
}

void DGT_Hash1SetSource (DGTHash1Context * context, const void * input, unsigned long length) {
    const unsigned char * src;
    unsigned long index = (unsigned long)context->length & 63;
    unsigned long rest = 64 - index;
    int i;

    context->length += length;

    if (rest > length) {
        if (length) {
            MI_CpuCopy8(input, &context->buffer8[index], length);
        }
        return;
    }

    MI_CpuCopy8(input, &context->buffer8[index], rest);
    ProcessBlock(context);
    src = (const unsigned char *)input + rest;
    length -= rest;

    for (i = (int)(length / 64); i > 0; i--) {
        MI_CpuCopy8(src, context->buffer8, 64);
        src += 64;
        ProcessBlock(context);
    }

    length &= 63;
    if (length) {
        MI_CpuCopy8(src, context->buffer8, length);
    }
}

void DGT_Hash1GetDigest_R (void * digest, DGTHash1Context * context) {
    unsigned long long length = context->length << 3;
    unsigned long index;
    unsigned long rest;

    DGT_Hash1SetSource(context, Padding, 1);
    index = (unsigned long)(context->length % 64);
    rest = 64 - index;

    if (rest < 8) {
        MI_CpuFill8(&context->buffer8[index], 0, rest);
        ProcessBlock(context);
        index = 0;
        rest = 64;
    }
    if (rest > 8) {
        MI_CpuFill8(&context->buffer8[index], 0, rest - 8);
    }
    context->buffer32[14] = (unsigned long)length;
    context->buffer32[15] = (unsigned long)(length >> 32);
    ProcessBlock(context);

    MI_CpuCopy8(context->state, digest, DGT_HASH1_DIGEST_SIZE);
    MI_CpuFill8(context, 0, sizeof(*context));
}

static void ProcessBlock (DGTHash1Context * context) {
    unsigned long * index;
    unsigned long a = context->a;
    unsigned long b = context->b;
    unsigned long c = context->c;
    unsigned long d = context->d;
    unsigned long * block = context->buffer32;
    unsigned long * t = SineTable;
    unsigned long * x = block;
    int i;

    for (i = 0; i < 4; i++) {
        STEP(F, a, b, c, d, *x++, *t++, 7);
        STEP(F, d, a, b, c, *x++, *t++, 12);
        STEP(F, c, d, a, b, *x++, *t++, 17);
        STEP(F, b, c, d, a, *x++, *t++, 22);
    }

    index = IndexTable;
    for (i = 0; i < 4; i++) {
        STEP(G, a, b, c, d, block[*index++], *t++, 5);
        STEP(G, d, a, b, c, block[*index++], *t++, 9);
        STEP(G, c, d, a, b, block[*index++], *t++, 14);
        STEP(G, b, c, d, a, block[*index++], *t++, 20);
    }
    for (i = 0; i < 4; i++) {
        STEP(H, a, b, c, d, block[*index++], *t++, 4);
        STEP(H, d, a, b, c, block[*index++], *t++, 11);
        STEP(H, c, d, a, b, block[*index++], *t++, 16);
        STEP(H, b, c, d, a, block[*index++], *t++, 23);
    }
    for (i = 0; i < 4; i++) {
        STEP(I, a, b, c, d, block[*index++], *t++, 6);
        STEP(I, d, a, b, c, block[*index++], *t++, 10);
        STEP(I, c, d, a, b, block[*index++], *t++, 15);
        STEP(I, b, c, d, a, block[*index++], *t++, 21);
    }

    context->a += a;
    context->b += b;
    context->c += c;
    context->d += d;
}
