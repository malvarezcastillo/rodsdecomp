#include <crypto/rc4.h>

#define MAX_KEY_LEN 16

void CRYPTO_RC4Init(CRYPTORC4Context *context, const void *key, u32 key_len)
{
    u8 *s;
    u8 key_index;
    u8 j;
    int i;

    if (key_len > MAX_KEY_LEN) {
        key_len = MAX_KEY_LEN;
    }

    context->i = 0;
    context->j = 0;
    s = context->s;
    for (i = 0; i < CRYPTO_RC4_TABLE_SIZE; i++) {
        s[i] = i;
    }

    key_index = j = 0;
    for (i = 0; i < CRYPTO_RC4_TABLE_SIZE; i++) {
        u8 value = s[i];

        j = ((const u8 *)key)[key_index] + value + j;
        if (++key_index == (u8)key_len) {
            key_index = 0;
        }
        s[i] = s[j];
        s[j] = value;
    }
}
