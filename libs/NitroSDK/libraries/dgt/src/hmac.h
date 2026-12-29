#ifndef NITRO_DGT_SRC_HMAC_H_
#define NITRO_DGT_SRC_HMAC_H_

#ifdef __cplusplus
extern "C" {
#endif

typedef struct HmacParam {
    int digest_size;
    int block_size;
    void * context;
    unsigned char * hash_buf;
    void (* Reset)(void * context);
    void (* SetSource)(void * context, const void * input, unsigned long length);
    void (* GetDigest)(void * context, void * digest);
} HmacParam;

void HmacCalc(void * digest, void * bin_ptr, int bin_len, void * key_ptr, int key_len, HmacParam * param);

#ifdef __cplusplus
}
#endif

#endif
