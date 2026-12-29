#include <nitroWiFi/cps.h>
#include <nitroWiFi/ssl.h>

#define SHA1_BLOCK_SIZE  64
#define SHA1_LENGTH_SIZE 8
#define SHA1_DIGEST_SIZE 20

#define ROTATE_LEFT(x, n) (((x) << (n)) | ((x) >> (32 - (n))))

#define CH(x, y, z)     ((z) ^ ((x) & ((y) ^ (z))))
#define PARITY(x, y, z) ((x) ^ (y) ^ (z))
#define MAJ(x, y, z)    (((x) & ((y) | (z))) | ((y) & (z)))

#define ROUND(func, a, b, c, d, e, word, k)                          \
    do {                                                             \
        (e) += ROTATE_LEFT(a, 5) + func(b, c, d) + (word) + (k);     \
        (b) = ROTATE_LEFT(b, 30);                                    \
    } while (0)

static u8 padding[SHA1_BLOCK_SIZE] = { 0x80 };

static u32 R(int t, u32 *w)
{
    u32 x = w[(t + 13) & 0xf] ^ w[t ^ 8] ^ w[(t + 2) & 0xf] ^ w[t];

    return w[t] = ROTATE_LEFT(x, 1);
}

static void char_from_long(u8 *d, u32 *s, u32 len)
{
    u32 i;

    len /= 4;
    for (i = 0; i < len; i++) {
        u32 value = *s++;

        d[0] = (u8)(value >> 24);
        d[1] = (u8)(value >> 16);
        d[2] = (u8)(value >> 8);
        d[3] = (u8)value;
        d += 4;
    }
}

static void long_from_char(u32 *d, u8 *s, u32 len)
{
    u32 i;

    for (i = 0; i < len; i += 4) {
        *d++ = (s[i] << 24) | (s[i + 1] << 16) | (s[i + 2] << 8) | s[i + 3];
    }
}

void CPSi_sha1_block(u32 *state, u8 *block)
{
    u32 a = state[0];
    u32 b = state[1];
    u32 c = state[2];
    u32 d = state[3];
    u32 e = state[4];
    u32 w[SHA1_BLOCK_SIZE / 4];
    int t;
    int i;

    long_from_char(w, block, SHA1_BLOCK_SIZE);

    t = 0;
    for (i = 0; i < 3; i++) {
        ROUND(CH, a, b, c, d, e, w[t], 0x5a827999);
        ROUND(CH, e, a, b, c, d, w[t + 1], 0x5a827999);
        ROUND(CH, d, e, a, b, c, w[t + 2], 0x5a827999);
        ROUND(CH, c, d, e, a, b, w[t + 3], 0x5a827999);
        ROUND(CH, b, c, d, e, a, w[t + 4], 0x5a827999);
        t += 5;
    }
    ROUND(CH, a, b, c, d, e, w[15], 0x5a827999);
    ROUND(CH, e, a, b, c, d, R(0, w), 0x5a827999);
    ROUND(CH, d, e, a, b, c, R(1, w), 0x5a827999);
    ROUND(CH, c, d, e, a, b, R(2, w), 0x5a827999);
    ROUND(CH, b, c, d, e, a, R(3, w), 0x5a827999);

    t = 4;
    for (i = 0; i < 4; i++) {
        ROUND(PARITY, a, b, c, d, e, R(t, w), 0x6ed9eba1);
        ROUND(PARITY, e, a, b, c, d, R(t + 1, w), 0x6ed9eba1);
        t = (t + 2) & 0xf;
        ROUND(PARITY, d, e, a, b, c, R(t, w), 0x6ed9eba1);
        ROUND(PARITY, c, d, e, a, b, R(t + 1, w), 0x6ed9eba1);
        ROUND(PARITY, b, c, d, e, a, R(t + 2, w), 0x6ed9eba1);
        t += 3;
    }
    for (i = 0; i < 4; i++) {
        ROUND(MAJ, a, b, c, d, e, R(t, w), 0x8f1bbcdc);
        ROUND(MAJ, e, a, b, c, d, R(t + 1, w), 0x8f1bbcdc);
        ROUND(MAJ, d, e, a, b, c, R(t + 2, w), 0x8f1bbcdc);
        t = (t + 3) & 0xf;
        ROUND(MAJ, c, d, e, a, b, R(t, w), 0x8f1bbcdc);
        ROUND(MAJ, b, c, d, e, a, R(t + 1, w), 0x8f1bbcdc);
        t += 2;
    }
    for (i = 0; i < 4; i++) {
        ROUND(PARITY, a, b, c, d, e, R(t, w), 0xca62c1d6);
        ROUND(PARITY, e, a, b, c, d, R(t + 1, w), 0xca62c1d6);
        ROUND(PARITY, d, e, a, b, c, R(t + 2, w), 0xca62c1d6);
        ROUND(PARITY, c, d, e, a, b, R(t + 3, w), 0xca62c1d6);
        t = (t + 4) & 0xf;
        ROUND(PARITY, b, c, d, e, a, R(t, w), 0xca62c1d6);
        t += 1;
    }

    state[0] += a;
    state[1] += b;
    state[2] += c;
    state[3] += d;
    state[4] += e;
}

void CPSi_sha1_init(CPSSha1Ctx *context)
{
    MI_CpuClear8(context, sizeof(CPSSha1Ctx));
    context->state[0] = 0x67452301;
    context->state[1] = 0xefcdab89;
    context->state[2] = 0x98badcfe;
    context->state[3] = 0x10325476;
    context->state[4] = 0xc3d2e1f0;
}

void CPSi_sha1_calc(CPSSha1Ctx *context, void *data, int len)
{
    u8 *input = data;
    u32 size = len;
    u32 index = (context->count[1] >> 3) & (SHA1_BLOCK_SIZE - 1);
    u32 i;

    if ((context->count[1] += size << 3) < (size << 3)) {
        context->count[0]++;
    }
    context->count[0] += size >> 29;

    i = SHA1_BLOCK_SIZE - index;
    if (size >= i) {
        MI_CpuCopy8(input, &context->buffer[index], i);
        index = 0;
        CPSi_sha1_block(context->state, context->buffer);
        for (; i + (SHA1_BLOCK_SIZE - 1) < size; i += SHA1_BLOCK_SIZE) {
            CPSi_sha1_block(context->state, input + i);
        }
    } else {
        i = 0;
    }
    MI_CpuCopy8(input + i, &context->buffer[index], size - i);
}

void CPSi_sha1_result(CPSSha1Ctx *context, u8 *digest)
{
    int index;

    char_from_long(digest, context->count, SHA1_LENGTH_SIZE);
    index = (context->count[1] >> 3) & (SHA1_BLOCK_SIZE - 1);
    CPSi_sha1_calc(context, padding,
        index < SHA1_BLOCK_SIZE - SHA1_LENGTH_SIZE ? SHA1_BLOCK_SIZE - SHA1_LENGTH_SIZE - index : 2 * SHA1_BLOCK_SIZE - SHA1_LENGTH_SIZE - index);
    CPSi_sha1_calc(context, digest, SHA1_LENGTH_SIZE);
    char_from_long(digest, context->state, SHA1_DIGEST_SIZE);
}

// The function G of FIPS 186, which pads its input with zeros only
void CPSi_sha1_result_prng(CPSSha1Ctx *context, u8 *digest)
{
    CPSi_sha1_calc(context, padding + 1, SHA1_BLOCK_SIZE - SHA1_DIGEST_SIZE);
    char_from_long(digest, context->state, SHA1_DIGEST_SIZE);
}
