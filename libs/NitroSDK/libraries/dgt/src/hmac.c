#include <nitro.h>
#include "hmac.h"

#define IPAD 0x36
#define OPAD 0x5c

void HmacCalc (void * digest, void * bin_ptr, int bin_len, void * key_ptr, int key_len, HmacParam * param) {
    unsigned char * key = (unsigned char *)key_ptr;
    unsigned char key_digest[DGT_HASH_BLOCK_SIZE];
    unsigned char ipad[DGT_HASH_BLOCK_SIZE];
    unsigned char opad[DGT_HASH_BLOCK_SIZE];
    int i;

    if (!digest || !bin_ptr || !bin_len || !key || !key_len || !param) {
        return;
    }

    if (key_len > param->block_size) {
        param->Reset(param->context);
        param->SetSource(param->context, key, (unsigned long)key_len);
        param->GetDigest(param->context, key_digest);
        key = key_digest;
        key_len = param->digest_size;
    }

    for (i = 0; i < key_len; i++) {
        ipad[i] = (unsigned char)(key[i] ^ IPAD);
    }
    for (; i < param->block_size; i++) {
        ipad[i] = IPAD;
    }
    param->Reset(param->context);
    param->SetSource(param->context, ipad, (unsigned long)param->block_size);
    param->SetSource(param->context, bin_ptr, (unsigned long)bin_len);
    param->GetDigest(param->context, param->hash_buf);

    for (i = 0; i < key_len; i++) {
        opad[i] = (unsigned char)(key[i] ^ OPAD);
    }
    for (; i < param->block_size; i++) {
        opad[i] = OPAD;
    }
    param->Reset(param->context);
    param->SetSource(param->context, opad, (unsigned long)param->block_size);
    param->SetSource(param->context, param->hash_buf, (unsigned long)param->digest_size);
    param->GetDigest(param->context, digest);
}
