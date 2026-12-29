#include <nitroWiFi/cps.h>
#include <nitroWiFi/ssl.h>

#include <string.h>

// Big numbers are arrays of n 16-bit digits, least significant digit first.

#define DIGIT_BITS 16
#define DIGIT_MASK 0xffff

#define BYTES(n) ((n) * sizeof(u16))
#define BITS(n)  (BYTES(n) * 8)

// Whether a bit of a number is set, counted from the most significant bit
#define TEST_BIT(a, n, bit) ((a)[(n) - ((bit) >> 4) - 1] & (0x8000u >> ((bit) & 0xf)))

#define MONTMULT_NONE   ((u16 *)0)
#define MONTMULT_SQUARE ((u16 *)1)

static int count_digits(u16 *a, int n)
{
    while (n != 0 && a[n - 1] == 0) {
        n--;
    }
    return n;
}

int CPSi_big_sign(u16 *a, int n)
{
    if (a[n - 1] & 0x8000) {
        return -1;
    }
    return count_digits(a, n) != 0;
}

void CPSi_big_add(u16 *d, u16 *a, u16 *b, int n)
{
    int len = count_digits(a, n);
    int len_b = count_digits(b, n);
    int i;
    u32 carry;

    if (len < len_b) {
        len = len_b;
    }
    if (len != n) {
        len++;
    }

    carry = 0;
    for (i = 0; i < len; i++) {
        carry += a[i] + b[i];
        d[i] = carry;
        carry >>= DIGIT_BITS;
    }

    if (d != a && d != b) {
        MI_CpuClear8(d + i, BYTES(n - i));
    }
}

void CPSi_big_add_small(u16 *d, u16 *a, u32 b, int n)
{
    int i;

    for (i = 0; i < n; i++) {
        b += a[i];
        d[i] = b;
        b >>= DIGIT_BITS;
        if (b == 0) {
            break;
        }
    }

    if (d != a) {
        for (i++; i < n; i++) {
            d[i] = a[i];
        }
    }
}

void CPSi_big_negate(u16 *a, int n)
{
    int i;

    for (i = 0; i < n; i++) {
        a[i] = ~a[i];
    }
    CPSi_big_add_small(a, a, 1, n);
}

void CPSi_big_sub(u16 *d, u16 *a, u16 *b, int n)
{
    int len = count_digits(a, n);
    int len_b = count_digits(b, n);
    int i;
    int borrow;

    if (len < len_b) {
        len = len_b;
    }
    if (len != n) {
        len++;
    }

    borrow = 0;
    i = 0;
    while (i < len || (i < n && borrow != 0)) {
        borrow += a[i] - b[i];
        d[i] = borrow;
        borrow >>= DIGIT_BITS;
        i++;
    }

    if (d != a && d != b) {
        MI_CpuClear8(d + i, BYTES(n - i));
    }
}

void CPSi_big_sub_small(u16 *d, u16 *a, u32 b, int n)
{
    int i;

    for (i = 0; i < n; i++) {
        u32 tmp = a[i] - b;

        d[i] = tmp;
        b = (tmp >> DIGIT_BITS) & 1;
        if (b == 0) {
            break;
        }
    }

    if (d != a) {
        for (i++; i < n; i++) {
            d[i] = a[i];
        }
    }
}

int CPSi_big_compare(u16 *a, u16 *b, int n)
{
    int i;

    for (i = n - 1; i >= 0; i--) {
        if (a[i] > b[i]) {
            return 1;
        }
        if (a[i] < b[i]) {
            return -1;
        }
    }
    return 0;
}

void CPSi_big_add_part(u16 *d, u32 value, int i, int n)
{
    while (value != 0 && i < n) {
        value += d[i];
        d[i++] = value;
        value >>= DIGIT_BITS;
    }
}

void CPSi_big_mult(u16 *d, u16 *a, u16 *b, int n)
{
    int len_a;
    int len_b;
    int i;
    int j;

    MI_CpuClear8(d, BYTES(n));
    len_a = count_digits(a, n);
    len_b = count_digits(b, n);
    for (i = 0; i < len_b; i++) {
        for (j = 0; j < len_a && j < n - i; j++) {
            CPSi_big_add_part(d, a[j] * b[i], i + j, n);
        }
    }
}

void CPSi_big_mult_small(u16 *d, u16 *a, u16 b, int n)
{
    int len = count_digits(a, n);
    int i;
    u32 carry;

    carry = 0;
    for (i = 0; i < len; i++) {
        carry += b * a[i];
        d[i] = carry;
        carry >>= DIGIT_BITS;
    }
    if (i < n) {
        d[i++] = carry;
    }
    MI_CpuClear8(d + i, BYTES(n - i));
}

void CPSi_big_sqr(u16 *d, u16 *a, int n)
{
    int len = count_digits(a, n);
    int i;
    int j;
    int k;
    u32 product;

    if (n > len * 2) {
        MI_CpuClear8(d + len * 2, BYTES(n - len * 2));
    }

    for (i = 0; i < len; i++) {
        k = i * 2;
        if (k >= n) {
            break;
        }
        product = a[i] * a[i];
        d[k] = product;
        if (k == n - 1) {
            break;
        }
        d[k + 1] = product >> DIGIT_BITS;
    }

    for (i = 0; i < len; i++) {
        for (j = i + 1; j < len && i + j < n; j++) {
            product = a[j] * a[i];
            if (product <= 0x7fff8000) {
                CPSi_big_add_part(d, product * 2, i + j, n);
            } else {
                CPSi_big_add_part(d, product, i + j, n);
                CPSi_big_add_part(d, product, i + j, n);
            }
        }
    }
}

static u64 get48bits_1(u16 *p)
{
    return (u64)p[0] << 32;
}

// clang-format off
static asm u64 get48bits_2(u16 *p)
{
    ldrh r1, [r0]
    ldrh r0, [r0, #-2]
    mov r0, r0, lsl #16
    bx lr
}

static asm u64 get48bits_3(u16 *p)
{
    ldrh r1, [r0]
    ldrh r2, [r0, #-2]
    ldrh r3, [r0, #-4]
    orr r0, r3, r2, lsl #16
    bx lr
}

static asm u64 get64bits(u16 *p)
{
    ldrh r2, [r0]
    ldrh r3, [r0, #-2]
    orr r1, r3, r2, lsl #16
    ldrh r2, [r0, #-4]
    ldrh r3, [r0, #-6]
    orr r0, r3, r2, lsl #16
    bx lr
}
// clang-format on

void CPSi_big_div(u16 *quotient, u16 *a, u16 *b, u16 *remainder, int n, u16 *work)
{
    int i;
    u64 divisor;
    u32 digit;
    u16 *q;
    u16 *r;
    int len_b;
    int len_a;

    q = work + n;
    r = q + n;
    MI_CpuClear8(q, n * (2 * sizeof(u16)));
    len_a = count_digits(a, n);
    len_b = count_digits(b, n);

    if (len_a > 0 && len_b > 0) {
        i = n - len_a + len_b - 1;
        if (i >= n) {
            MI_CpuCopy8(a, r, BYTES(n));
        } else {
            MI_CpuCopy8(a, q + i, BYTES(len_a));

            if (len_b > 2) {
                divisor = get48bits_3(b + len_b - 1);
            } else if (len_b > 1) {
                divisor = get48bits_2(b + len_b - 1);
            } else {
                divisor = get48bits_1(b + len_b - 1);
            }

            for (; i < n; i++) {
                memmove(q + 1, q, BYTES(n * 2 - 1));

                digit = get64bits(r + len_b) / divisor;
                if (digit > DIGIT_MASK) {
                    digit = DIGIT_MASK;
                }
                while (TRUE) {
                    CPSi_big_mult_small(work, b, digit, n);
                    if (CPSi_big_compare(r, work, n) >= 0) {
                        break;
                    }
                    digit--;
                }
                CPSi_big_sub(r, r, work, n);
                q[0] = digit;
            }
        }
    }

    if (quotient != NULL) {
        MI_CpuCopy8(q, quotient, BYTES(n));
    }
    if (remainder != NULL) {
        MI_CpuCopy8(r, remainder, BYTES(n));
    }
}

void CPSi_big_power(u16 *d, u16 *base, u16 *exponent, int n, u16 *modulus)
{
    u16 *buf = CPSiAlloc(BYTES(n * 4));
    u16 *work;
    int bit;

    if (buf == NULL) {
        return;
    }

    work = buf + n;
    MI_CpuClear8(d + 1, BYTES(n - 1));
    d[0] = 1;

    for (bit = (n - count_digits(exponent, n)) * DIGIT_BITS; bit < BITS(n); bit++) {
        if (TEST_BIT(exponent, n, bit)) {
            MI_CpuCopy8(base, d, BYTES(n));
            bit++;
            break;
        }
    }
    for (; bit < BITS(n); bit++) {
        CPSi_big_sqr(buf, d, n);
        MI_CpuCopy8(buf, d, BYTES(n));
        if (modulus != NULL) {
            CPSi_big_div(NULL, d, modulus, d, n, work);
        }
        if (TEST_BIT(exponent, n, bit)) {
            CPSi_big_mult(buf, d, base, n);
            MI_CpuCopy8(buf, d, BYTES(n));
            if (modulus != NULL) {
                CPSi_big_div(NULL, d, modulus, d, n, work);
            }
        }
    }

    CPSiFree(buf);
}

void CPSi_big_modinv(u16 *d, u16 *a, u16 *modulus, int n, u16 *work)
{
    u16 *y = work;
    u16 *q = y + n;
    u16 *x = q + n;
    u16 *v = x + n;
    u16 *u = v + n;
    u16 *t = u + n;
    u16 *div_work = t + n;

    MI_CpuCopy8(a, y, BYTES(n));
    MI_CpuCopy8(modulus, x, BYTES(n));
    v[0] = 1;

    while (CPSi_big_sign(y, n) > 0) {
        CPSi_big_div(q, x, y, t, n, div_work);
        MI_CpuCopy8(y, x, BYTES(n));
        MI_CpuCopy8(t, y, BYTES(n));

        CPSi_big_mult(t, q, v, n);
        CPSi_big_sub(t, u, t, n);
        MI_CpuCopy8(v, u, BYTES(n));
        MI_CpuCopy8(t, v, BYTES(n));
    }

    CPSi_big_add(u, u, modulus, n);
    CPSi_big_div(NULL, u, modulus, d, n, div_work);
}

static void CPSi_big_montmult(u16 *d, u16 *save, u16 *b, int n, int len, u16 *modulus, u16 *inverse, u16 *m, u16 *work)
{
    MI_CpuCopy8(d, save, BYTES(n));
    if (b == MONTMULT_SQUARE) {
        CPSi_big_sqr(d, save, n);
    } else if (b != MONTMULT_NONE) {
        CPSi_big_mult(d, save, b, n);
    }

    CPSi_big_mult(m, d, inverse, len);
    MI_CpuClear8(m + len, BYTES(n - len));
    CPSi_big_mult(work, m, modulus, n);
    CPSi_big_add(d, d, work, n);
    memmove(d, d + len, BYTES(n - len));
    MI_CpuClear8(d + n - len, BYTES(len));

    switch (CPSi_big_compare(d, modulus, n)) {
        case 0:
            MI_CpuClear8(d, BYTES(n));
            break;
        case 1:
            CPSi_big_sub(d, d, modulus, n);
            break;
    }
}

void CPSi_big_montpower(u16 *d, u16 *base, u16 *exponent, int n, u16 *modulus)
{
    u16 *r = CPSiAlloc(n * (11 * sizeof(u16)));
    int len;
    int i;
    u16 *div_work;
    u16 *inverse;
    u16 *mont_base;
    u16 *m;
    u16 *work;
    u16 *save;

    if (r == NULL) {
        return;
    }

    MI_CpuClear8(r, n * (11 * sizeof(u16)));
    inverse = r + n;
    mont_base = inverse + n;
    m = mont_base + n;
    work = m + n;
    save = work + n;
    div_work = save + n;

    len = count_digits(modulus, n);
    r[len] = 1;

    CPSi_big_modinv(inverse, r, modulus, n, mont_base);
    CPSi_big_mult(m, r, inverse, n);
    CPSi_big_sub_small(inverse, m, 1, n);
    CPSi_big_div(inverse, inverse, modulus, NULL, n, div_work);

    CPSi_big_mult(mont_base, base, r, n);
    CPSi_big_div(NULL, mont_base, modulus, mont_base, n, div_work);
    CPSi_big_div(NULL, r, modulus, d, n, div_work);

    for (i = 0; i < BITS(len); i++) {
        CPSi_big_montmult(d, save, MONTMULT_SQUARE, n, len, modulus, inverse, m, work);
        if (TEST_BIT(exponent, len, i)) {
            CPSi_big_montmult(d, save, mont_base, n, len, modulus, inverse, m, work);
        }
    }
    CPSi_big_montmult(d, save, MONTMULT_NONE, n, len, modulus, inverse, m, work);

    CPSiFree(r);
}

void CPSi_big_from_char(u16 *d, u8 *s, int len, int n)
{
    MI_CpuClear8(d, BYTES(n));
    s += len - 1;
    while (len > 1) {
        *d++ = s[0] + (s[-1] << 8);
        len -= 2;
        s -= 2;
    }
    if (len > 0) {
        *d = *s;
    }
}

void CPSi_char_from_big(u8 *d, u16 *s, int len, int n)
{
    d += len - 1;
    while (len > 1) {
        *d-- = *s;
        *d-- = *s++ >> 8;
        len -= 2;
    }
    if (len > 0) {
        *d = *s;
    }
}
