#include <nitroWiFi/cps.h>
#include <nitroWiFi/ssl.h>

#define MD5_BLOCK_SIZE  64
#define MD5_LENGTH_SIZE 8
#define MD5_DIGEST_SIZE 16

#define ROTATE_LEFT(x, n) (((x) << (n)) | ((x) >> (32 - (n))))

#define F(x, y, z) ((z) ^ ((x) & ((y) ^ (z))))
#define G(x, y, z) ((y) ^ ((z) & ((x) ^ (y))))
#define H(x, y, z) ((x) ^ (y) ^ (z))
#define I(x, y, z) ((y) ^ ((x) | ~(z)))

#define ROUND(func, a, b, c, d, i, s)                         \
    do {                                                      \
        (a) += func(b, c, d) + x[word_index[i]] + sine[i];    \
        (a) = (b) + ROTATE_LEFT(a, s);                        \
    } while (0)

static u8 padding[MD5_BLOCK_SIZE] = { 0x80 };

static u8 word_index[64] = {
    0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15,
    1, 6, 11, 0, 5, 10, 15, 4, 9, 14, 3, 8, 13, 2, 7, 12,
    5, 8, 11, 14, 1, 4, 7, 10, 13, 0, 3, 6, 9, 12, 15, 2,
    0, 7, 14, 5, 12, 3, 10, 1, 8, 15, 6, 13, 4, 11, 2, 9,
};

static u32 sine[64] = {
    0xd76aa478, 0xe8c7b756, 0x242070db, 0xc1bdceee,
    0xf57c0faf, 0x4787c62a, 0xa8304613, 0xfd469501,
    0x698098d8, 0x8b44f7af, 0xffff5bb1, 0x895cd7be,
    0x6b901122, 0xfd987193, 0xa679438e, 0x49b40821,
    0xf61e2562, 0xc040b340, 0x265e5a51, 0xe9b6c7aa,
    0xd62f105d, 0x02441453, 0xd8a1e681, 0xe7d3fbc8,
    0x21e1cde6, 0xc33707d6, 0xf4d50d87, 0x455a14ed,
    0xa9e3e905, 0xfcefa3f8, 0x676f02d9, 0x8d2a4c8a,
    0xfffa3942, 0x8771f681, 0x6d9d6122, 0xfde5380c,
    0xa4beea44, 0x4bdecfa9, 0xf6bb4b60, 0xbebfbc70,
    0x289b7ec6, 0xeaa127fa, 0xd4ef3085, 0x04881d05,
    0xd9d4d039, 0xe6db99e5, 0x1fa27cf8, 0xc4ac5665,
    0xf4292244, 0x432aff97, 0xab9423a7, 0xfc93a039,
    0x655b59c3, 0x8f0ccc92, 0xffeff47d, 0x85845dd1,
    0x6fa87e4f, 0xfe2ce6e0, 0xa3014314, 0x4e0811a1,
    0xf7537e82, 0xbd3af235, 0x2ad7d2bb, 0xeb86d391,
};

static void char_from_long(u8 *d, u32 *s, int len)
{
    MI_CpuCopy8_inverse(d, s, len);
}

static void long_from_char(u32 *d, u8 *s, int len)
{
    MI_CpuCopy8_inverse(d, s, len);
}

void CPSi_md5_block(u32 *state, u8 *block)
{
    u32 a = state[0];
    u32 b = state[1];
    u32 c = state[2];
    u32 d = state[3];
    u32 x[MD5_BLOCK_SIZE / 4];
    int i;
    int j;

    long_from_char(x, block, MD5_BLOCK_SIZE);

    i = 0;
    for (j = 0; j < 4; j++) {
        ROUND(F, a, b, c, d, i, 7);
        ROUND(F, d, a, b, c, i + 1, 12);
        ROUND(F, c, d, a, b, i + 2, 17);
        ROUND(F, b, c, d, a, i + 3, 22);
        i += 4;
    }
    for (j = 0; j < 4; j++) {
        ROUND(G, a, b, c, d, i, 5);
        ROUND(G, d, a, b, c, i + 1, 9);
        ROUND(G, c, d, a, b, i + 2, 14);
        ROUND(G, b, c, d, a, i + 3, 20);
        i += 4;
    }
    for (j = 0; j < 4; j++) {
        ROUND(H, a, b, c, d, i, 4);
        ROUND(H, d, a, b, c, i + 1, 11);
        ROUND(H, c, d, a, b, i + 2, 16);
        ROUND(H, b, c, d, a, i + 3, 23);
        i += 4;
    }
    for (j = 0; j < 4; j++) {
        ROUND(I, a, b, c, d, i, 6);
        ROUND(I, d, a, b, c, i + 1, 10);
        ROUND(I, c, d, a, b, i + 2, 15);
        ROUND(I, b, c, d, a, i + 3, 21);
        i += 4;
    }

    state[0] += a;
    state[1] += b;
    state[2] += c;
    state[3] += d;
}

void CPSi_md5_init(CPSMd5Ctx *context)
{
    MI_CpuClear8(context, sizeof(CPSMd5Ctx));
    context->state[0] = 0x67452301;
    context->state[1] = 0xefcdab89;
    context->state[2] = 0x98badcfe;
    context->state[3] = 0x10325476;
}

void CPSi_md5_calc(CPSMd5Ctx *context, void *data, int len)
{
    u8 *input = data;
    u32 size = len;
    u32 index = (context->count[0] >> 3) & (MD5_BLOCK_SIZE - 1);
    u32 i;

    if ((context->count[0] += size << 3) < (size << 3)) {
        context->count[1]++;
    }
    context->count[1] += size >> 29;

    i = MD5_BLOCK_SIZE - index;
    if (size >= i) {
        MI_CpuCopy8(input, &context->buffer[index], i);
        index = 0;
        CPSi_md5_block(context->state, context->buffer);
        for (; i + (MD5_BLOCK_SIZE - 1) < size; i += MD5_BLOCK_SIZE) {
            CPSi_md5_block(context->state, input + i);
        }
    } else {
        i = 0;
    }
    MI_CpuCopy8(input + i, &context->buffer[index], size - i);
}

void CPSi_md5_result(CPSMd5Ctx *context, u8 *digest)
{
    int index;

    char_from_long(digest, context->count, MD5_LENGTH_SIZE);
    index = (context->count[0] >> 3) & (MD5_BLOCK_SIZE - 1);
    CPSi_md5_calc(context, padding,
        index < MD5_BLOCK_SIZE - MD5_LENGTH_SIZE ? MD5_BLOCK_SIZE - MD5_LENGTH_SIZE - index : 2 * MD5_BLOCK_SIZE - MD5_LENGTH_SIZE - index);
    CPSi_md5_calc(context, digest, MD5_LENGTH_SIZE);
    char_from_long(digest, context->state, MD5_DIGEST_SIZE);
}
