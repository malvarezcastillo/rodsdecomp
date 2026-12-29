#ifndef CRYPTO_RC4_H_
#define CRYPTO_RC4_H_

#include <nitro/types.h>

#ifdef __cplusplus
extern "C" {
#endif

#define CRYPTO_RC4_TABLE_SIZE 256

typedef struct CRYPTORC4Context {
    u8 i;
    u8 j;
    u8 padding[2];
    u8 s[CRYPTO_RC4_TABLE_SIZE];
} CRYPTORC4Context;

void CRYPTO_RC4Init(CRYPTORC4Context *context, const void *key, u32 key_len);
void CRYPTO_RC4Encrypt(CRYPTORC4Context *context, const void *in, u32 len, void *out);

#ifdef __cplusplus
}
#endif

#endif
