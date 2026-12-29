#include <nitroWiFi/cps.h>
#include <nitroWiFi/ssl.h>

void CPSi_rc4_init(CPSRc4Ctx *context, u8 *key, int len)
{
    int i;
    u8 *m;
    u8 index2;
    u8 index1;

    context->x = 0;
    context->y = 0;
    m = context->m;

    for (i = 0; i < 256; i++) {
        m[i] = i;
    }

    index1 = 0;
    index2 = 0;
    for (i = 0; i < 256; i++) {
        u8 tmp = m[i];

        index2 += tmp + key[index1];
        m[i] = m[index2];
        m[index2] = tmp;
        if (++index1 >= len) {
            index1 = 0;
        }
    }
}

void CPSi_rc4_crypt(CPSRc4Ctx *context, u8 *data, int len)
{
    int i;
    u8 x = context->x;
    u8 y = context->y;
    u8 *m = context->m;

    for (i = 0; i < len; i++) {
        u8 mx;
        u8 my;

        x++;
        mx = m[x];
        y += mx;
        my = m[y];
        m[x] = my;
        m[y] = mx;
        data[i] ^= m[(u8)(mx + my)];
    }

    context->x = x;
    context->y = y;
}
