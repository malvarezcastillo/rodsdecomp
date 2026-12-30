#include <nitro.h>
#include "hmac.h"

typedef void (* ProcessBlockFunc)(DGTHash2Context * context, const void * input, int length);

void DGTi_hash2_arm4_small(DGTHash2Context * context, const void * input, int length);

// Messages, repetitions and digests of the test vectors in FIPS 180-1 and RFC 3174
static const char * test_messages[4] = {
    "abc",
    "abcdbcdecdefdefgefghfghighijhijkijkljklmklmnlmnomnopnopq",
    "a",
    "0123456701234567012345670123456701234567012345670123456701234567",
};

static ProcessBlockFunc ProcessBlock = DGTi_hash2_arm4_small;

static int test_repeats[4] = { 1, 1, 1000000, 10 };

static const char * test_digests[4] = {
    "\xa9\x99\x3e\x36\x47\x06\x81\x6a\xba\x3e\x25\x71\x78\x50\xc2\x6c\x9c\xd0\xd8\x9d",
    "\x84\x98\x3e\x44\x1c\x3b\xd2\x6e\xba\xae\x4a\xa1\xf9\x51\x29\xe5\xe5\x46\x70\xf1",
    "\x34\xaa\x97\x3c\xd4\xc4\xda\xa4\xf6\x1e\xeb\x2b\xdb\xad\x27\x31\x65\x34\x01\x6f",
    "\xde\xa3\x56\xa2\xcd\xdd\x90\xc7\xa7\xec\xed\xc5\xeb\xb5\x63\x93\x4f\x46\x04\x52",
};

void DGT_Hash2Reset (DGTHash2Context * context) {
    context->h0 = 0x67452301;
    context->h1 = 0xefcdab89;
    context->h2 = 0x98badcfe;
    context->h3 = 0x10325476;
    context->h4 = 0xc3d2e1f0;
    context->Nl = 0;
    context->Nh = 0;
    context->num = 0;
}

void DGT_Hash2SetSource (DGTHash2Context * context, const unsigned char * input, unsigned long length) {
    unsigned char * p = (unsigned char *)context->data;
    unsigned long l;

    if (length == 0) {
        return;
    }

    l = context->Nl + (length << 3);
    if (l < context->Nl) {
        context->Nh++;
    }
    context->Nh += length >> 29;
    context->Nl = l;

    if (context->num != 0) {
        if (context->num + length >= 64) {
            unsigned long rest = 64 - context->num;

            MI_CpuCopy8(input, p + context->num, rest);
            length -= rest;
            input += rest;
            ProcessBlock(context, p, 64);
            context->num = 0;
        } else {
            MI_CpuCopy8(input, p + context->num, length);
            context->num += length;
            return;
        }
    }

    if (length >= 64) {
        int size = (int)(length & ~63);

        length -= size;
        if (((unsigned long)input & 3) == 0) {
            ProcessBlock(context, input, size);
            input += size;
        } else {
            do {
                MI_CpuCopy8(input, p, 64);
                input += 64;
                ProcessBlock(context, p, 64);
                size -= 64;
            } while (size > 0);
        }
    }

    context->num = (int)length;
    if (length != 0) {
        MI_CpuCopy8(input, p, length);
    }
}

#define PUT_WORD(p, value) \
    { \
        unsigned long word = (value); \
        (p)[0] = (unsigned char)(word >> 24); \
        (p)[1] = (unsigned char)(word >> 16); \
        (p)[2] = (unsigned char)(word >> 8); \
        (p)[3] = (unsigned char)word; \
    }

void DGT_Hash2GetDigest (DGTHash2Context * context, unsigned char * digest) {
    unsigned long * p = context->data;
    unsigned char * cp;
    unsigned long l;
    int n = context->num;
    int i = n >> 2;

    if ((n & 3) == 0) {
        p[i] = 0;
    }
    cp = (unsigned char *)context->data;
    cp[n++] = 0x80;
    while ((n & 3) != 0) {
        cp[n++] = 0;
    }
    i++;

    if (context->num >= 56) {
        for (; i < 16; i++) {
            p[i] = 0;
        }
        ProcessBlock(context, p, 64);
        i = 0;
    }
    for (; i < 14; i++) {
        p[i] = 0;
    }

    l = context->Nl;
    cp[63] = (unsigned char)l;
    cp[62] = (unsigned char)(l >> 8);
    cp[61] = (unsigned char)(l >> 16);
    cp[60] = (unsigned char)(l >> 24);
    l = context->Nh;
    cp[59] = (unsigned char)l;
    cp[58] = (unsigned char)(l >> 8);
    cp[57] = (unsigned char)(l >> 16);
    cp[56] = (unsigned char)(l >> 24);
    ProcessBlock(context, p, 64);

    PUT_WORD(digest, context->h0);
    PUT_WORD(digest + 4, context->h1);
    PUT_WORD(digest + 8, context->h2);
    PUT_WORD(digest + 12, context->h3);
    PUT_WORD(digest + 16, context->h4);

    context->num = 0;
    // Clears the pointer instead of the context
    MI_CpuClear32(&context, sizeof(context));
}

// Fake match: the linker drops this function, but it keeps the test vectors and two more parameter blocks. In Nintendo's
// code, these blocks probably belong to DGT_Hash2CalcHmacForRms and DGT_Hash2TestHmacForRms, which the game doesn't contain.
BOOL TestHash2 (void) {
    HmacParam calc_param = { DGT_HASH2_DIGEST_SIZE, DGT_HASH_BLOCK_SIZE, };
    HmacParam test_param = { DGT_HASH2_DIGEST_SIZE, DGT_HASH_BLOCK_SIZE, };
    DGTHash2Context context;
    unsigned char digest[DGT_HASH2_DIGEST_SIZE];
    int i, j;

    for (i = 0; i < 4; i++) {
        const char * message = test_messages[i];

        DGT_Hash2Reset(&context);
        for (j = 0; j < test_repeats[i]; j++) {
            DGT_Hash2SetSource(&context, (const unsigned char *)message, (unsigned long)STD_GetStringLength(message));
        }
        DGT_Hash2GetDigest(&context, digest);

        for (j = 0; j < DGT_HASH2_DIGEST_SIZE; j++) {
            if (digest[j] != (unsigned char)test_digests[i][j]) {
                return FALSE;
            }
        }
    }
    return TRUE;
}

void DGT_Hash2CalcHmac (void * digest, void * bin_ptr, int bin_len, void * key_ptr, int key_len) {
    DGTHash2Context context;
    unsigned char hash_buf[DGT_HASH2_DIGEST_SIZE];
    HmacParam param = {
        DGT_HASH2_DIGEST_SIZE,
        DGT_HASH_BLOCK_SIZE,
    };

    param.context = &context;
    param.hash_buf = hash_buf;
    param.Reset = (void (*)(void *))DGT_Hash2Reset;
    param.SetSource = (void (*)(void *, const void *, unsigned long))DGT_Hash2SetSource;
    param.GetDigest = (void (*)(void *, void *))DGT_Hash2GetDigest;

    HmacCalc(digest, bin_ptr, bin_len, key_ptr, key_len, &param);
}
