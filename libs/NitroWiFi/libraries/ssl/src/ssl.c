#include <nitroWiFi/cps.h>
#include <nitroWiFi/ssl.h>

#include <string.h>

// SSL 3.0 with RSA key exchange and RC4. The records and messages are described in RFC 6101.

#define SSL_VERSION_MAJOR 3
#define SSL_VERSION_MINOR 0

#define RECORD_CHANGE_CIPHER_SPEC 20
#define RECORD_ALERT              21
#define RECORD_HANDSHAKE          22
#define RECORD_APPLICATION_DATA   23
// First byte of a hello in the format of SSL 2.0
#define RECORD_V2                 0x80

#define RECORD_HEADER_SIZE  5
#define RECORD_MAX_SIZE     (16384 + 2048 + RECORD_HEADER_SIZE)
#define RECORD_MAX_MAC_SIZE 20

#define HANDSHAKE_CLIENT_HELLO        1
#define HANDSHAKE_SERVER_HELLO        2
#define HANDSHAKE_CERTIFICATE         11
#define HANDSHAKE_CERTIFICATE_REQUEST 13
#define HANDSHAKE_SERVER_HELLO_DONE   14
#define HANDSHAKE_CLIENT_KEY_EXCHANGE 16
#define HANDSHAKE_FINISHED            20

#define HANDSHAKE_HEADER_SIZE 4

#define ALERT_WARNING 1
#define ALERT_FATAL   2

#define ALERT_CLOSE_NOTIFY   0
#define ALERT_NO_CERTIFICATE 41

#define METHOD_RSA_WITH_RC4_128_MD5 4
#define METHOD_RSA_WITH_RC4_128_SHA 5

#define MD5_SIZE     16
#define MD5_PAD_SIZE 48
#define SHA1_SIZE     20
#define SHA1_PAD_SIZE 40
#define RC4_KEY_SIZE  16

#define PAD1 0x36
#define PAD2 0x5c

#define RANDOM_SIZE        32
#define SESSION_ID_SIZE    32
#define MASTER_SECRET_SIZE 48

#define MAX_SESSIONS     4
#define SESSION_LIFETIME 957
#define CONNECT_TIMEOUT  239

#define WRITE_MAX_SIZE 2895

// Seconds from 1970 to 2000
#define UNIX_TIME_2000 946684800

#define GET16(p) (((p)[0] << 8) + (p)[1])
#define GET24(p) ((GET16(p) << 8) + (p)[2])

enum {
    STATE_START,
    STATE_CLIENT_HELLO,
    STATE_SERVER_HELLO,
    STATE_CERTIFICATE,
    STATE_SERVER_HELLO_DONE,
    STATE_CLIENT_KEY_EXCHANGE,
    STATE_FINISHED,
    STATE_CHANGE_CIPHER_SPEC,
    STATE_ESTABLISHED,
    STATE_ERROR
};

// Object identifiers in certificates
enum {
    OID_NONE,
    OID_RSA_ENCRYPTION,
    OID_RSA,
    OID_MD5_WITH_RSA,
    OID_SHA1_WITH_RSA,
    OID_COMMON_NAME,
    OID_COUNT
};

// ASN.1 tags
enum {
    TAG_INTEGER = 2,
    TAG_BIT_STRING = 3,
    TAG_OBJECT_IDENTIFIER = 6,
    TAG_UTF8_STRING = 12,
    TAG_SEQUENCE = 16,
    TAG_SET = 17,
    TAG_PRINTABLE_STRING = 19,
    TAG_TELETEX_STRING = 20,
    TAG_IA5_STRING = 22,
    TAG_UTC_TIME = 23,
    TAG_GENERALIZED_TIME = 24,
    TAG_VERSION = 0xa0
};

#define TAG_NUMBER_MASK 0x1f

// What to extract from a certificate
enum {
    CERT_PEER,
    CERT_CHAIN,
    CERT_ISSUER_KEY
};

static u16 pairlist[] = { METHOD_RSA_WITH_RC4_128_MD5, METHOD_RSA_WITH_RC4_128_SHA };

static char *object[OID_COUNT] = {
    "\xff\xff\xff",
    "\x2a\x86\x48\x86\xf7\x0d\x01\x01\x01",
    "\x55\x08\x01\x01",
    "\x2a\x86\x48\x86\xf7\x0d\x01\x01\x04",
    "\x2a\x86\x48\x86\xf7\x0d\x01\x01\x05",
    "\x55\x04\x03",
};

static u32 ssl_handshake_priority = 0xffffffff;

static CPSSslSession session[MAX_SESSIONS];
static u8 pool[SHA1_SIZE];
static u8 pool_initialized;

static const u8 no_certificate_alert[] = {
    RECORD_ALERT, SSL_VERSION_MAJOR, SSL_VERSION_MINOR, 0, 2, ALERT_WARNING, ALERT_NO_CERTIFICATE
};

SDK_WEAK_SYMBOL char ssl_id_string[] = SDK_MIDDLEWARE_STRING("UBIQUITOUS", "SSL");

static void find_session_from_id(CPSSslConnection *conn)
{
    int i;
    OSIntrMode enabled;
    CPSSslSession *s;

    enabled = OS_DisableInterrupts();

    conn->session_cached = 0;
    for (i = 0, s = session; i < MAX_SESSIONS; i++, s++) {
        if (s->valid && s->ip == 0 && s->port == 0 && memcmp(s->sessionID, conn->common1.sessionID, SESSION_ID_SIZE) == 0) {
            MI_CpuCopy8(s->master_secret, conn->master_secret, MASTER_SECRET_SIZE);
            conn->session_cached = 1;
            break;
        }
    }
    OS_RestoreInterrupts(enabled);
}

static void find_session_from_IP(CPSSslConnection *conn, CPSInAddr ip, u16 port)
{
    OSIntrMode enabled = OS_DisableInterrupts();
    CPSSslSession *s;
    int i;

    conn->session_cached = 0;
    for (i = 0, s = session; i < MAX_SESSIONS; i++, s++) {
        if (s->valid && s->ip == ip && s->port == port) {
            MI_CpuCopy8(s->sessionID, conn->common1.sessionID, SESSION_ID_SIZE);
            MI_CpuCopy8(s->master_secret, conn->master_secret, MASTER_SECRET_SIZE);
            s->when = CPSi_GetTick();
            conn->session_cached = 1;
            break;
        }
    }
    OS_RestoreInterrupts(enabled);
}

static void cache_session(CPSSslConnection *conn, CPSInAddr ip, u16 port)
{
    u32 now;
    CPSSslSession *target;
    int i;
    u32 oldest;
    OSIntrMode enabled;
    CPSSslSession *s;

    enabled = OS_DisableInterrupts();
    now = CPSi_GetTick();
    target = session;
    oldest = 0;

    for (i = 0, s = session; i < MAX_SESSIONS; i++, s++) {
        if (s->valid && ip != 0 && ip == s->ip && port != 0 && port == s->port) {
            target = s;
            break;
        }
        if (oldest != 0xffffffff) {
            if (!s->valid) {
                oldest = 0xffffffff;
                target = s;
            } else if (now - s->when > oldest) {
                oldest = now - s->when;
                target = s;
            }
        }
    }

    MI_CpuCopy8(conn->common1.sessionID, target->sessionID, SESSION_ID_SIZE);
    MI_CpuCopy8(conn->master_secret, target->master_secret, MASTER_SECRET_SIZE);
    target->when = now;
    target->valid = 1;
    target->ip = ip;
    target->port = port;
    OS_RestoreInterrupts(enabled);
}

static void purge_session(CPSSslConnection *conn)
{
    int i;
    OSIntrMode enabled;
    CPSSslSession *s;

    enabled = OS_DisableInterrupts();

    for (i = 0, s = session; i < MAX_SESSIONS; i++, s++) {
        if (s->valid && memcmp(s->sessionID, conn->common1.sessionID, SESSION_ID_SIZE) == 0) {
            s->valid = 0;
            break;
        }
    }
    OS_RestoreInterrupts(enabled);
}

static u32 date2sec(void)
{
    RTCDate date;
    RTCTime time;

    RTC_GetDate(&date);
    RTC_GetTime(&time);
    return (u32)RTC_ConvertDateTimeToSecond(&date, &time) + UNIX_TIME_2000;
}

u32 CPS_GetSslHandshakePriority(void)
{
    return ssl_handshake_priority;
}

void CPS_SetSslHandshakePriority(u32 priority)
{
    ssl_handshake_priority = priority;
}

static u32 enter_computebound(void)
{
    OSThread *thread;
    u32 priority;

    if (ssl_handshake_priority >= OS_THREAD_PRIORITY_MAX + 1) {
        return 0xffffffff;
    }
    thread = OS_GetCurrentThread();
    priority = OS_GetThreadPriority(thread);
    OS_SetThreadPriority(thread, ssl_handshake_priority);
    return priority;
}

static void exit_computebound(u32 priority)
{
    if (priority < OS_THREAD_PRIORITY_MAX + 1) {
        OS_SetThreadPriority(OS_GetCurrentThread(), priority);
    }
}

void CPS_SetRootCa(CPSCaInfo **ca_info, int ca_builtins)
{
    CPSSoc *soc = CPS_CURSOC;
    CPSSslConnection *conn;

    if (soc != NULL && (conn = soc->con) != NULL) {
        conn->ca_info = ca_info;
        conn->ca_builtins = ca_builtins;
    }
}

static CPSCaInfo *get_rootCA(CPSSslConnection *conn, char *dn)
{
    int i;

    for (i = 0; i < conn->ca_builtins; i++) {
        if (strcmp(conn->ca_info[i]->dn, dn) == 0) {
            return conn->ca_info[i];
        }
    }
    return NULL;
}

static int cert_item_len(u8 **buf)
{
    u8 *p = *buf;
    int len = *p++;
    int n;

    if (len & 0x80) {
        n = len & 0x7f;
        len = 0;
        while (n-- != 0) {
            if (len & 0xff000000) {
                return -1;
            }
            len = (len << 8) + *p++;
        }
    }
    *buf = p;
    return len;
}

static void make_dn(char *dn, char *s, int len)
{
    char *start = dn;

    if (*dn != '\0') {
        do {
            dn++;
        } while (*dn != '\0');
        if (dn - start >= CPS_MAX_DN_LEN) {
            return;
        }
        *dn++ = ',';
        *dn++ = ' ';
    }
    while (len-- != 0 && dn - start < CPS_MAX_DN_LEN) {
        *dn++ = *s++;
    }
    *dn = '\0';
}

#define GET_DECIMAL(p) ((p)[0] * 10 + (p)[1] - '0' * 11)

static u32 parse_time(u8 *s, int tag)
{
    u32 year = GET_DECIMAL(s);

    s += 2;
    if (tag == TAG_UTC_TIME) {
        if (year < 50) {
            year += 2000;
        } else {
            year += 1900;
        }
    } else {
        year = year * 100 + GET_DECIMAL(s);
        s += 2;
    }
    return (year << 16) + (GET_DECIMAL(s) << 8) + GET_DECIMAL(s + 2);
}

static int cert_item(CPSSslConnection *conn, u8 **buf, int depth, int index, int mode)
{
    u8 *p = *buf;
    u8 tag = *p++;
    int len = cert_item_len(&p);
    u8 *end;
    u32 date;
    int i;

    if (len < 0 || len > 2000) {
        return 1;
    }

    switch (tag & TAG_NUMBER_MASK) {
        case TAG_INTEGER:
            if (conn->seen_pub_algorithm) {
                if (index == 0) {
                    while (*p == 0) {
                        p++;
                        len--;
                    }
                    switch (mode) {
                        case CERT_PEER:
                            if (len <= CPS_MAX_RSA_LEN) {
                                MI_CpuCopy8(p, conn->modulus, len);
                                conn->modulus_len = len;
                            }
                            break;
                        case CERT_ISSUER_KEY:
                            conn->midca_info.modulus_len = len;
                            conn->midca_info.modulus = p;
                            break;
                    }
                } else if (index == 1) {
                    while (*p == 0) {
                        p++;
                        len--;
                    }
                    switch (mode) {
                        case CERT_PEER:
                            if (len <= CPS_MAX_RSA_PUBLICEXPONENT_LEN) {
                                MI_CpuCopy8(p, conn->exponent, len);
                                conn->exponent_len = len;
                            }
                            break;
                        case CERT_ISSUER_KEY:
                            conn->midca_info.exponent_len = len;
                            conn->midca_info.exponent = p;
                            break;
                    }
                }
            }
            p += len;
            break;

        case TAG_BIT_STRING:
            if (depth == 1 && mode != CERT_ISSUER_KEY) {
                conn->signature = p + 1;
                conn->signature_len = len - 1;
            }
            if (conn->seen_pub_algorithm) {
                p++;
                if (cert_item(conn, &p, depth, 0, mode)) {
                    return 1;
                }
                conn->seen_pub_algorithm = 0;
            } else {
                p += len;
            }
            break;

        case TAG_OBJECT_IDENTIFIER:
            for (i = 0; i < OID_COUNT; i++) {
                if (memcmp(p, object[i], strlen(object[i])) == 0) {
                    switch (i) {
                        case OID_NONE:
                            break;
                        case OID_RSA_ENCRYPTION:
                        case OID_RSA:
                            if (mode == CERT_PEER) {
                                conn->pub_algorithm = i;
                            }
                            conn->seen_pub_algorithm = i;
                            break;
                        case OID_MD5_WITH_RSA:
                        case OID_SHA1_WITH_RSA:
                            if (mode != CERT_ISSUER_KEY) {
                                conn->sig_algorithm = i;
                            }
                            break;
                        case OID_COMMON_NAME:
                            if (mode != CERT_ISSUER_KEY) {
                                conn->seen_attr = i;
                            }
                            break;
                    }
                    break;
                }
            }
            p += len;
            break;

        case TAG_UTF8_STRING:
        case TAG_PRINTABLE_STRING:
        case TAG_TELETEX_STRING:
        case TAG_IA5_STRING:
            if (mode != CERT_ISSUER_KEY) {
                if (conn->seen_validity) {
                    make_dn(conn->subject, (char *)p, len);
                    if (conn->seen_attr == OID_COMMON_NAME && len <= CPS_MAX_CN_LEN) {
                        MI_CpuCopy8(p, conn->cn, len);
                        conn->cn[len] = '\0';
                    }
                } else {
                    make_dn(conn->issuer, (char *)p, len);
                }
            }
            conn->seen_attr = 0;
            p += len;
            break;

        case TAG_UTC_TIME:
        case TAG_GENERALIZED_TIME:
            if (mode != CERT_ISSUER_KEY) {
                date = parse_time(p, tag & TAG_NUMBER_MASK);
                if (index == 0) {
                    if (conn->cur_date >= date) {
                        conn->date_ok = 1;
                    }
                } else {
                    if (conn->cur_date > date) {
                        conn->date_ok = 0;
                    }
                }
            }
            p += len;
            conn->seen_validity = 1;
            break;

        case TAG_SEQUENCE:
            if (depth == 0 && index == 0 && mode != CERT_ISSUER_KEY) {
                conn->hash_start = p;
            }
            end = p + len;
            i = 0;
            while (p < end) {
                if (cert_item(conn, &p, depth + 1, i++, mode)) {
                    return 1;
                }
            }
            if (depth == 1 && index == 0 && mode != CERT_ISSUER_KEY) {
                conn->hash_end = p;
            }
            break;

        case TAG_SET:
            end = p + len;
            while (p < end) {
                if (cert_item(conn, &p, depth + 1, 0, mode)) {
                    return 1;
                }
            }
            break;

        default:
            if (tag == TAG_VERSION) {
                end = p + len;
                while (p < end) {
                    if (cert_item(conn, &p, depth + 1, 0, mode)) {
                        return 1;
                    }
                }
            } else {
                p += len;
            }
            break;
    }

    *buf = p;
    return 0;
}

static int validate_signature(CPSSslConnection *conn, CPSCaInfo *ca)
{
    u16 *result;
    int n;
    u16 *signature;
    u16 *exponent;
    u16 *modulus;
    u8 *p;
    u32 priority;
    int error;
    int i;

    if (conn->signature == NULL || conn->signature_len == 0 || ca->exponent == NULL || ca->exponent_len == 0
        || ca->modulus == NULL || ca->modulus_len == 0) {
        return CPS_CERT_BADSIGNATURE;
    }

    n = ca->modulus_len * 2 / 2;
    result = CPSiAlloc(n * 8);
    if (result == NULL) {
        return CPS_CERT_BADSIGNATURE;
    }
    signature = result + n;
    exponent = signature + n;
    modulus = exponent + n;

    CPSi_big_from_char(signature, conn->signature, conn->signature_len, n);
    CPSi_big_from_char(exponent, ca->exponent, ca->exponent_len, n);
    CPSi_big_from_char(modulus, ca->modulus, ca->modulus_len, n);

    priority = enter_computebound();
    CPSi_big_power(result, signature, exponent, n, modulus);
    exit_computebound(priority);

    p = (u8 *)signature;
    CPSi_char_from_big(p, result, ca->modulus_len, n);

    error = 0;
    if (p[0] != 0 || p[1] != 1) {
        error = CPS_CERT_BADSIGNATURE;
    } else {
        for (i = 2; i < ca->modulus_len; i++) {
            if (p[i] != 0xff) {
                break;
            }
        }
        if (i + 1 >= ca->modulus_len || p[i] != 0 || p[i + 1] != (TAG_SEQUENCE | 0x20)
            || memcmp(conn->hash_val, p + ca->modulus_len - conn->hash_len, conn->hash_len) != 0) {
            error = CPS_CERT_BADSIGNATURE;
        }
    }

    CPSiFree(result);
    return error;
}

static int auth_cert(CPSSslConnection *conn)
{
    int result;
    CPSCaInfo *ca;

    result = conn->date_ok ? 0 : CPS_CERT_OUTOFDATE;

    if (conn->pub_algorithm == -1) {
        return result | CPS_CERT_UNKNOWN_PUBKEYALGORITHM;
    }

    switch (conn->sig_algorithm) {
        case OID_MD5_WITH_RSA:
            CPSi_md5_init(&conn->md5_hash_tmp);
            CPSi_md5_calc(&conn->md5_hash_tmp, conn->hash_start, conn->hash_end - conn->hash_start);
            CPSi_md5_result(&conn->md5_hash_tmp, conn->hash_val);
            conn->hash_len = MD5_SIZE;
            break;
        case OID_SHA1_WITH_RSA:
            CPSi_sha1_init(&conn->sha1_hash_tmp);
            CPSi_sha1_calc(&conn->sha1_hash_tmp, conn->hash_start, conn->hash_end - conn->hash_start);
            CPSi_sha1_result(&conn->sha1_hash_tmp, conn->hash_val);
            conn->hash_len = SHA1_SIZE;
            break;
        default:
            return result | CPS_CERT_UNKNOWN_SIGALGORITHM;
    }

    ca = get_rootCA(conn, conn->issuer);
    if (ca == NULL) {
        return result | CPS_CERT_NOROOTCA;
    }
    return result | validate_signature(conn, ca);
}

static int chars_till_end(char *s)
{
    char *start = s;

    while (*s != '.' && *s != '\0') {
        s++;
    }
    return s - start;
}

static int compare_fqdn(char *name, char *pattern)
{
    char c;
    char d;
    int name_len;
    int pattern_len;

    while (TRUE) {
        while ((d = *name++) == (c = *pattern++)) {
            if (d == '\0') {
                return 0;
            }
        }
        if (c != '*') {
            return 1;
        }
        name--;
        name_len = chars_till_end(name);
        pattern_len = chars_till_end(pattern);
        if (pattern_len > name_len) {
            return 1;
        }
        name += name_len - pattern_len;
    }
}

static void rcv_certificate(CPSSslConnection *conn, u8 *p)
{
    RTCDate date;
    u8 *issuer;
    int len;
    int error;
    int result;
    int total;
    int i;
    int mode;

    total = GET24(p);
    p += 3;

    conn->pub_algorithm = -1;
    RTC_GetDate(&date);
    conn->cur_date = ((date.year + 2000) << 16) + (date.month << 8) + date.day;
    conn->subject[0] = '\0';
    conn->exponent_len = 0;
    conn->modulus_len = 0;

    mode = CERT_PEER;
    for (i = 0;; mode = CERT_CHAIN) {
        len = GET24(p);
        p += 3;
        conn->sig_algorithm = -1;
        conn->seen_pub_algorithm = 0;
        conn->seen_validity = 0;
        conn->date_ok = 0;
        conn->subject[0] = '\0';
        conn->issuer[0] = '\0';
        conn->cn[0] = '\0';
        total -= len + 3;
        conn->cert = p;
        conn->certlen = len;

        if (cert_item(conn, &p, 0, 0, mode) || conn->modulus_len < 51 || conn->exponent_len == 0) {
            conn->state = STATE_ERROR;
            return;
        }

        result = auth_cert(conn);
        if (i == 0 && conn->server_name != NULL && compare_fqdn(conn->server_name, conn->cn)) {
            result |= CPS_CERT_BADSERVER;
        }

        error = result & CPS_CERT_ERRMASK;
        if (error == CPS_CERT_NOROOTCA && total != 0) {
            issuer = p + 3;
            conn->seen_pub_algorithm = 0;
            if (cert_item(conn, &issuer, 0, 0, CERT_ISSUER_KEY)) {
                conn->state = STATE_ERROR;
                return;
            }
            result = (result & ~CPS_CERT_ERRMASK) | validate_signature(conn, &conn->midca_info);
        }

        if (conn->auth_callback != NULL) {
            result = conn->auth_callback(result, conn, i);
        }
        i++;
        if (error == CPS_CERT_NOERROR || result != 0 || total == 0) {
            break;
        }
    }

    if (result == 0) {
        conn->state = STATE_CERTIFICATE;
    } else {
        conn->state = STATE_ERROR;
    }
}

static void rcv_server_hello(CPSSslConnection *conn, u8 *p)
{
    u8 cached;
    int len;

    MI_CpuCopy8(p + 2, conn->server_random, RANDOM_SIZE);
    p += 2 + RANDOM_SIZE;
    cached = conn->session_cached;
    len = *p++;

    if (cached && len == SESSION_ID_SIZE && memcmp(conn->common1.sessionID, p, SESSION_ID_SIZE) == 0) {
        conn->reuse_session = 1;
    } else {
        if (cached) {
            purge_session(conn);
        }
        if (len != 0) {
            MI_CpuCopy8(p, conn->common1.sessionID, SESSION_ID_SIZE);
            conn->session_cached = 1;
        } else {
            conn->session_cached = 0;
        }
        conn->reuse_session = 0;
    }

    p += len;
    conn->method = GET16(p);
    conn->state = STATE_SERVER_HELLO;
}

static int has_method(u8 *p, int n, int size, int method)
{
    int i;
    int m;

    for (i = 0; i < n; i++) {
        m = GET16(p);
        if (size == 3) {
            m = (m << 8) + p[2];
        }
        if (m == method) {
            return 1;
        }
        p += size;
    }
    return 0;
}

static int select_method(u8 *p, int n, int size)
{
    int i;

    for (i = 0; i < sizeof(pairlist) / sizeof(pairlist[0]); i++) {
        if (has_method(p, n, size, pairlist[i])) {
            return pairlist[i];
        }
    }
    return 0;
}

static int version_ok(u8 major, u8 minor)
{
    return major == SSL_VERSION_MAJOR;
}

static void client_hello_v2(CPSSslConnection *conn, u8 *p)
{
    int methods_len;
    int id_len;
    int offset;
    int challenge_len;
    u16 method;

    if (!version_ok(p[0], p[1])) {
        return;
    }

    methods_len = GET16(p + 2);
    method = select_method(p + 8, methods_len / 3, 3);
    if (method == 0) {
        return;
    }
    conn->method = method;

    id_len = GET16(p + 4);
    challenge_len = GET16(p + 6);
    conn->session_cached = 0;
    offset = methods_len + 8 + id_len;
    if (challenge_len >= RANDOM_SIZE) {
        MI_CpuCopy8(p + offset, conn->client_random, RANDOM_SIZE);
    } else {
        MI_CpuClear8(conn->client_random, RANDOM_SIZE - challenge_len);
        MI_CpuCopy8(p + offset, conn->client_random + RANDOM_SIZE - challenge_len, challenge_len);
    }
    conn->state = STATE_CLIENT_HELLO;
}

static void client_hello(CPSSslConnection *conn, u8 *p)
{
    int len;
    u16 method;

    if (!version_ok(p[0], p[1])) {
        return;
    }

    MI_CpuCopy8(p + 2, conn->client_random, RANDOM_SIZE);
    p += 2 + RANDOM_SIZE;
    len = *p++;
    if (len != SESSION_ID_SIZE) {
        conn->session_cached = 0;
    } else {
        MI_CpuCopy8(p, conn->common1.sessionID, SESSION_ID_SIZE);
        find_session_from_id(conn);
    }
    p += len;

    len = GET16(p);
    method = select_method(p + 2, len / 2, 2);
    conn->method = method;
    if (method != 0) {
        conn->state = STATE_CLIENT_HELLO;
    }
}

static void decrypt_premaster_secret(u8 *d, u8 *s, CPSPrivateKey *key)
{
    int n;
    u16 *buf;
    u16 *a;
    u16 *b;
    u16 *c;
    u16 *m1;
    u16 *m2;
    u16 *modulus;
    u16 *result;
    u16 *work;
    u32 priority;

    if (key == NULL || key->modulus_len == 0) {
        return;
    }

    n = key->modulus_len * 2 / 2 + 1;
    a = CPSiAlloc(n * 20);
    if (a == NULL) {
        return;
    }
    b = a + n;
    c = b + n;
    m1 = c + n;
    m2 = m1 + n;
    modulus = m2 + n;
    result = modulus + n;
    work = result + n;

    CPSi_big_from_char(a, s, key->modulus_len, n);
    CPSi_big_from_char(b, key->exponent1, key->exponent1_len, n);
    CPSi_big_from_char(modulus, key->prime1, key->prime1_len, n);
    priority = enter_computebound();
    CPSi_big_montpower(m1, a, b, n, modulus);
    CPSi_big_from_char(b, key->exponent2, key->exponent2_len, n);
    CPSi_big_from_char(modulus, key->prime2, key->prime2_len, n);
    CPSi_big_montpower(m2, a, b, n, modulus);
    exit_computebound(priority);

    CPSi_big_sub(a, m1, m2, n);
    CPSi_big_from_char(b, key->coefficient, key->coefficient_len, n);
    CPSi_big_mult(c, a, b, n);
    CPSi_big_from_char(b, key->prime2, key->prime2_len, n);
    CPSi_big_mult(a, c, b, n);
    CPSi_big_add(c, a, m2, n);
    CPSi_big_from_char(b, key->modulus, key->modulus_len, n);
    if (CPSi_big_sign(c, n) < 0) {
        CPSi_big_negate(c, n);
        CPSi_big_div(NULL, c, b, result, n, work);
        CPSi_big_sub(result, b, result, n);
    } else {
        CPSi_big_div(NULL, c, b, result, n, work);
    }
    CPSi_char_from_big(d, result, MASTER_SECRET_SIZE, n);

    CPSiFree(a);
}

static void create_ms_sub(u8 *d, char *label, CPSSslConnection *conn)
{
    u8 digest[SHA1_SIZE];

    CPSi_sha1_init(&conn->sha1_hash_tmp);
    CPSi_sha1_calc(&conn->sha1_hash_tmp, label, strlen(label));
    CPSi_sha1_calc(&conn->sha1_hash_tmp, conn->master_secret, MASTER_SECRET_SIZE);
    CPSi_sha1_calc(&conn->sha1_hash_tmp, conn->client_random, RANDOM_SIZE * 2);
    CPSi_sha1_result(&conn->sha1_hash_tmp, digest);

    CPSi_md5_init(&conn->md5_hash_tmp);
    CPSi_md5_calc(&conn->md5_hash_tmp, conn->master_secret, MASTER_SECRET_SIZE);
    CPSi_md5_calc(&conn->md5_hash_tmp, digest, SHA1_SIZE);
    CPSi_md5_result(&conn->md5_hash_tmp, d);
}

static void create_master_secret(CPSSslConnection *conn)
{
    u8 secret[MASTER_SECRET_SIZE];

    create_ms_sub(secret, "A", conn);
    create_ms_sub(secret + MD5_SIZE, "BB", conn);
    create_ms_sub(secret + MD5_SIZE * 2, "CCC", conn);
    MI_CpuCopy8(secret, conn->master_secret, MASTER_SECRET_SIZE);
}

static void create_key_block(CPSSslConnection *conn)
{
    u8 label;
    u8 digest[SHA1_SIZE];
    int mac_size;
    int key_size;
    int iv_size;
    int total;
    CPSSha1Ctx *sha1 = &conn->sha1_hash_tmp;
    CPSMd5Ctx *md5 = &conn->md5_hash_tmp;
    int i;
    int j;

    switch (conn->method) {
        case METHOD_RSA_WITH_RC4_128_MD5:
            mac_size = MD5_SIZE;
            key_size = RC4_KEY_SIZE;
            iv_size = 0;
            break;
        case METHOD_RSA_WITH_RC4_128_SHA:
            mac_size = SHA1_SIZE;
            key_size = RC4_KEY_SIZE;
            iv_size = 0;
            break;
    }
    total = (mac_size + key_size + iv_size) * 2;

    for (i = 0; i * MD5_SIZE < total; i++) {
        CPSi_sha1_init(sha1);
        label = 'A' + i;
        for (j = 0; j < i + 1; j++) {
            CPSi_sha1_calc(sha1, &label, 1);
        }
        CPSi_sha1_calc(sha1, conn->master_secret, MASTER_SECRET_SIZE);
        CPSi_sha1_calc(sha1, conn->server_random, RANDOM_SIZE);
        CPSi_sha1_calc(sha1, conn->client_random, RANDOM_SIZE);
        CPSi_sha1_result(sha1, digest);

        CPSi_md5_init(md5);
        CPSi_md5_calc(md5, conn->master_secret, MASTER_SECRET_SIZE);
        CPSi_md5_calc(md5, digest, SHA1_SIZE);
        CPSi_md5_result(md5, conn->common1.key_block + i * MD5_SIZE);
    }

    if (conn->server) {
        conn->rcv_mac = conn->common1.key_block;
        conn->rcv_key = conn->common1.key_block + mac_size * 2;
        conn->send_mac = conn->common1.key_block + mac_size;
        conn->send_key = conn->send_mac + mac_size + key_size;
    } else {
        conn->send_mac = conn->common1.key_block;
        conn->send_key = conn->common1.key_block + mac_size * 2;
        conn->rcv_mac = conn->common1.key_block + mac_size;
        conn->rcv_key = conn->rcv_mac + mac_size + key_size;
    }
    CPSi_rc4_init(&conn->rcv_cipher.rc4_ctx, conn->rcv_key, RC4_KEY_SIZE);
    CPSi_rc4_init(&conn->send_cipher.rc4_ctx, conn->send_key, RC4_KEY_SIZE);
}

static void rcv_client_key_exchange(CPSSslConnection *conn, u8 *p)
{
    decrypt_premaster_secret(conn->master_secret, p, conn->my_key);
    create_master_secret(conn);
    cache_session(conn, 0, 0);
    create_key_block(conn);
    conn->state = STATE_CLIENT_KEY_EXCHANGE;
}

static void finished_md5(CPSSslConnection *conn, u8 *digest, int received)
{
    u8 pad[MD5_PAD_SIZE];

    if (conn->server ^ received) {
        CPSi_md5_calc(&conn->md5_hash, "SRVR", 4);
    } else {
        CPSi_md5_calc(&conn->md5_hash, "CLNT", 4);
    }
    CPSi_md5_calc(&conn->md5_hash, conn->master_secret, MASTER_SECRET_SIZE);
    MI_CpuFill8(pad, PAD1, sizeof(pad));
    CPSi_md5_calc(&conn->md5_hash, pad, sizeof(pad));
    CPSi_md5_result(&conn->md5_hash, digest);

    CPSi_md5_init(&conn->md5_hash);
    CPSi_md5_calc(&conn->md5_hash, conn->master_secret, MASTER_SECRET_SIZE);
    MI_CpuFill8(pad, PAD2, sizeof(pad));
    CPSi_md5_calc(&conn->md5_hash, pad, sizeof(pad));
    CPSi_md5_calc(&conn->md5_hash, digest, MD5_SIZE);
    CPSi_md5_result(&conn->md5_hash, digest);
}

static void finished_sha1(CPSSslConnection *conn, u8 *digest, int received)
{
    u8 pad[SHA1_PAD_SIZE];

    if (conn->server ^ received) {
        CPSi_sha1_calc(&conn->sha1_hash, "SRVR", 4);
    } else {
        CPSi_sha1_calc(&conn->sha1_hash, "CLNT", 4);
    }
    CPSi_sha1_calc(&conn->sha1_hash, conn->master_secret, MASTER_SECRET_SIZE);
    MI_CpuFill8(pad, PAD1, sizeof(pad));
    CPSi_sha1_calc(&conn->sha1_hash, pad, sizeof(pad));
    CPSi_sha1_result(&conn->sha1_hash, digest);

    CPSi_sha1_init(&conn->sha1_hash);
    CPSi_sha1_calc(&conn->sha1_hash, conn->master_secret, MASTER_SECRET_SIZE);
    MI_CpuFill8(pad, PAD2, sizeof(pad));
    CPSi_sha1_calc(&conn->sha1_hash, pad, sizeof(pad));
    CPSi_sha1_calc(&conn->sha1_hash, digest, SHA1_SIZE);
    CPSi_sha1_result(&conn->sha1_hash, digest);
}

static void rcv_finished(CPSSslConnection *conn, u8 *p)
{
    u8 digest[SHA1_SIZE];

    MI_CpuCopy8(&conn->md5_hash, &conn->md5_hash_tmp, sizeof(conn->md5_hash));
    finished_md5(conn, digest, 1);
    MI_CpuCopy8(&conn->md5_hash_tmp, &conn->md5_hash, sizeof(conn->md5_hash));
    if (memcmp(p, digest, MD5_SIZE) != 0) {
        conn->state = STATE_ERROR;
        return;
    }

    MI_CpuCopy8(&conn->sha1_hash, &conn->sha1_hash_tmp, sizeof(conn->sha1_hash));
    finished_sha1(conn, digest, 1);
    MI_CpuCopy8(&conn->sha1_hash_tmp, &conn->sha1_hash, sizeof(conn->sha1_hash));
    if (memcmp(p + MD5_SIZE, digest, SHA1_SIZE) != 0) {
        conn->state = STATE_ERROR;
    } else {
        conn->state = STATE_FINISHED;
    }
}

static void add1_be8(u8 *end)
{
    int i;
    u8 x;

    for (i = 8; i != 0; i--) {
        x = *--end + 1;
        *end = x;
        if (x != 0) {
            return;
        }
    }
}

static int decrypt(CPSSslConnection *conn, u8 *p, int len)
{
    CPSi_rc4_crypt(&conn->rcv_cipher.rc4_ctx, p, len);
    return len;
}

static u32 make_plaintext(CPSSslConnection *conn, u8 *record)
{
    u8 digest[SHA1_SIZE];
    u8 pad[MD5_PAD_SIZE];
    int len;
    int mac_size;

    len = decrypt(conn, record + RECORD_HEADER_SIZE, GET16(record + 3));

    switch (conn->method) {
        case METHOD_RSA_WITH_RC4_128_MD5:
            len -= MD5_SIZE;
            record[3] = len >> 8;
            record[4] = len;

            CPSi_md5_init(&conn->md5_hash_tmp);
            CPSi_md5_calc(&conn->md5_hash_tmp, conn->rcv_mac, MD5_SIZE);
            MI_CpuFill8(pad, PAD1, MD5_PAD_SIZE);
            CPSi_md5_calc(&conn->md5_hash_tmp, pad, MD5_PAD_SIZE);
            CPSi_md5_calc(&conn->md5_hash_tmp, conn->rcv_seq, sizeof(conn->rcv_seq));
            CPSi_md5_calc(&conn->md5_hash_tmp, record, 1);
            CPSi_md5_calc(&conn->md5_hash_tmp, record + 3, len + 2);
            CPSi_md5_result(&conn->md5_hash_tmp, digest);

            CPSi_md5_init(&conn->md5_hash_tmp);
            CPSi_md5_calc(&conn->md5_hash_tmp, conn->rcv_mac, MD5_SIZE);
            MI_CpuFill8(pad, PAD2, MD5_PAD_SIZE);
            CPSi_md5_calc(&conn->md5_hash_tmp, pad, MD5_PAD_SIZE);
            CPSi_md5_calc(&conn->md5_hash_tmp, digest, MD5_SIZE);
            CPSi_md5_result(&conn->md5_hash_tmp, digest);
            mac_size = MD5_SIZE;
            break;

        case METHOD_RSA_WITH_RC4_128_SHA:
            len -= SHA1_SIZE;
            record[3] = len >> 8;
            record[4] = len;

            CPSi_sha1_init(&conn->sha1_hash_tmp);
            CPSi_sha1_calc(&conn->sha1_hash_tmp, conn->rcv_mac, SHA1_SIZE);
            MI_CpuFill8(pad, PAD1, SHA1_PAD_SIZE);
            CPSi_sha1_calc(&conn->sha1_hash_tmp, pad, SHA1_PAD_SIZE);
            CPSi_sha1_calc(&conn->sha1_hash_tmp, conn->rcv_seq, sizeof(conn->rcv_seq));
            CPSi_sha1_calc(&conn->sha1_hash_tmp, record, 1);
            CPSi_sha1_calc(&conn->sha1_hash_tmp, record + 3, len + 2);
            CPSi_sha1_result(&conn->sha1_hash_tmp, digest);

            CPSi_sha1_init(&conn->sha1_hash_tmp);
            CPSi_sha1_calc(&conn->sha1_hash_tmp, conn->rcv_mac, SHA1_SIZE);
            MI_CpuFill8(pad, PAD2, SHA1_PAD_SIZE);
            CPSi_sha1_calc(&conn->sha1_hash_tmp, pad, SHA1_PAD_SIZE);
            CPSi_sha1_calc(&conn->sha1_hash_tmp, digest, SHA1_SIZE);
            CPSi_sha1_result(&conn->sha1_hash_tmp, digest);
            mac_size = SHA1_SIZE;
            break;
    }

    if (memcmp(record + RECORD_HEADER_SIZE + len, digest, mac_size) != 0) {
        conn->state = STATE_ERROR;
    }
    add1_be8(conn->rcv_seq + sizeof(conn->rcv_seq));
    return len + RECORD_HEADER_SIZE;
}

static u32 make_ciphertext(CPSSslConnection *conn, u8 *record)
{
    u8 pad[MD5_PAD_SIZE];
    u8 *p;
    int len;

    p = record + RECORD_HEADER_SIZE;
    len = GET16(record + 3);

    switch (conn->method) {
        case METHOD_RSA_WITH_RC4_128_MD5:
            CPSi_md5_init(&conn->md5_hash_tmp);
            CPSi_md5_calc(&conn->md5_hash_tmp, conn->send_mac, MD5_SIZE);
            MI_CpuFill8(pad, PAD1, MD5_PAD_SIZE);
            CPSi_md5_calc(&conn->md5_hash_tmp, pad, MD5_PAD_SIZE);
            CPSi_md5_calc(&conn->md5_hash_tmp, conn->send_seq, sizeof(conn->send_seq));
            CPSi_md5_calc(&conn->md5_hash_tmp, record, 1);
            CPSi_md5_calc(&conn->md5_hash_tmp, record + 3, len + 2);
            CPSi_md5_result(&conn->md5_hash_tmp, p + len);

            CPSi_md5_init(&conn->md5_hash_tmp);
            CPSi_md5_calc(&conn->md5_hash_tmp, conn->send_mac, MD5_SIZE);
            MI_CpuFill8(pad, PAD2, MD5_PAD_SIZE);
            CPSi_md5_calc(&conn->md5_hash_tmp, pad, MD5_PAD_SIZE);
            CPSi_md5_calc(&conn->md5_hash_tmp, p + len, MD5_SIZE);
            CPSi_md5_result(&conn->md5_hash_tmp, p + len);
            len += MD5_SIZE;
            break;

        case METHOD_RSA_WITH_RC4_128_SHA:
            CPSi_sha1_init(&conn->sha1_hash_tmp);
            CPSi_sha1_calc(&conn->sha1_hash_tmp, conn->send_mac, SHA1_SIZE);
            MI_CpuFill8(pad, PAD1, SHA1_PAD_SIZE);
            CPSi_sha1_calc(&conn->sha1_hash_tmp, pad, SHA1_PAD_SIZE);
            CPSi_sha1_calc(&conn->sha1_hash_tmp, conn->send_seq, sizeof(conn->send_seq));
            CPSi_sha1_calc(&conn->sha1_hash_tmp, record, 1);
            CPSi_sha1_calc(&conn->sha1_hash_tmp, record + 3, len + 2);
            CPSi_sha1_result(&conn->sha1_hash_tmp, p + len);

            CPSi_sha1_init(&conn->sha1_hash_tmp);
            CPSi_sha1_calc(&conn->sha1_hash_tmp, conn->send_mac, SHA1_SIZE);
            MI_CpuFill8(pad, PAD2, SHA1_PAD_SIZE);
            CPSi_sha1_calc(&conn->sha1_hash_tmp, pad, SHA1_PAD_SIZE);
            CPSi_sha1_calc(&conn->sha1_hash_tmp, p + len, SHA1_SIZE);
            CPSi_sha1_result(&conn->sha1_hash_tmp, p + len);
            len += SHA1_SIZE;
            break;
    }

    record[3] = len >> 8;
    record[4] = len;
    CPSi_rc4_crypt(&conn->send_cipher.rc4_ctx, record + RECORD_HEADER_SIZE, len);
    add1_be8(conn->send_seq + sizeof(conn->send_seq));
    return len + RECORD_HEADER_SIZE;
}

static int tcp_read_raw_nbytes(u8 *d, int n, CPSSoc *soc)
{
    u32 len;
    u8 *s;

    do {
        s = CPSi_TcpReadRaw(&len, soc);
        if (len == 0) {
            return -1;
        }
        if (len > n) {
            len = n;
        }
        MI_CpuCopy8(s, d, len);
        CPSi_SocConsumeRaw(len, soc);
        d += len;
        n -= len;
    } while (n > 0);
    return 0;
}

static void update_digest(CPSSslConnection *conn, u8 *p, int len)
{
    CPSi_sha1_calc(&conn->sha1_hash, p, len);
    CPSi_md5_calc(&conn->md5_hash, p, len);
}

static void parse_record_in_buf(CPSSslConnection *conn, u8 *record)
{
    u8 type;
    u8 *p;
    u32 len;
    int message_len;

    if (conn->state == STATE_ERROR) {
        CPSiFree(record);
        return;
    }

    len = GET16(record + 3) + RECORD_HEADER_SIZE;
    type = record[0];
    if (((conn->state == STATE_CHANGE_CIPHER_SPEC || conn->state == STATE_ESTABLISHED) && type != RECORD_ALERT)
        || (type == RECORD_ALERT && len > RECORD_HEADER_SIZE + 2)) {
        len = make_plaintext(conn, record);
        if (conn->state == STATE_ERROR) {
            CPSiFree(record);
            return;
        }
    }
    p = record + RECORD_HEADER_SIZE;
    len -= RECORD_HEADER_SIZE;

    switch (type) {
        case RECORD_CHANGE_CIPHER_SPEC:
            if (conn->rcv_mac == NULL) {
                conn->state = STATE_ERROR;
            } else {
                MI_CpuClear8(conn->rcv_seq, sizeof(conn->rcv_seq));
                conn->state = STATE_CHANGE_CIPHER_SPEC;
            }
            break;

        case RECORD_ALERT:
            if (p[0] == ALERT_FATAL) {
                conn->state = STATE_ERROR;
            }
            break;

        case RECORD_HANDSHAKE:
            do {
                type = p[0];
                message_len = (p[1] << 16) + (p[2] << 8) + p[3];
                p += HANDSHAKE_HEADER_SIZE;
                switch (type) {
                    case HANDSHAKE_CLIENT_HELLO:
                        if (conn->server && conn->state == STATE_START) {
                            client_hello(conn, p);
                        }
                        break;
                    case HANDSHAKE_CLIENT_KEY_EXCHANGE:
                        rcv_client_key_exchange(conn, p);
                        break;
                    case HANDSHAKE_SERVER_HELLO:
                        rcv_server_hello(conn, p);
                        break;
                    case HANDSHAKE_CERTIFICATE:
                        rcv_certificate(conn, p);
                        conn->seen_validity = 0;
                        break;
                    case HANDSHAKE_CERTIFICATE_REQUEST:
                        conn->seen_validity = 1;
                        break;
                    case HANDSHAKE_SERVER_HELLO_DONE:
                        conn->state = STATE_SERVER_HELLO_DONE;
                        break;
                    case HANDSHAKE_FINISHED:
                        rcv_finished(conn, p);
                        break;
                    default:
                        conn->state = STATE_ERROR;
                        break;
                }
                update_digest(conn, p - HANDSHAKE_HEADER_SIZE, message_len + HANDSHAKE_HEADER_SIZE);
                p += message_len;
                len -= message_len + HANDSHAKE_HEADER_SIZE;
            } while (len != 0 && conn->state != STATE_ERROR);
            break;

        case RECORD_APPLICATION_DATA:
            conn->inbuf = record;
            conn->inbuf_pnt = RECORD_HEADER_SIZE;
            conn->inbuf_len = len + RECORD_HEADER_SIZE;
            conn->inbuf_decrypted = 1;
            return;

        default:
            conn->state = STATE_ERROR;
            break;
    }

    CPSiFree(record);
}

static int parse_record(CPSSoc *soc)
{
    CPSSslConnection *conn = soc->con;
    u32 len;
    u8 *p;

    do {
        p = CPSi_TcpReadRaw(&len, soc);
        if (len == 0) {
            return conn->state = STATE_ERROR;
        }
    } while (len < RECORD_HEADER_SIZE);

    if (p[0] == RECORD_V2) {
        if (conn->server && conn->state == STATE_START) {
            len = p[1];
            CPSi_SocConsumeRaw(2, soc);
            p = CPSiAlloc(len);
            if (p == NULL) {
                return conn->state = STATE_ERROR;
            }
            if (tcp_read_raw_nbytes(p, len, soc) != 0 || p[0] != HANDSHAKE_CLIENT_HELLO) {
                conn->state = STATE_ERROR;
            } else {
                client_hello_v2(conn, p + 1);
            }
            update_digest(conn, p, len);
            CPSiFree(p);
        } else {
            conn->state = STATE_ERROR;
        }
    } else {
        len = GET16(p + 3) + RECORD_HEADER_SIZE;
        if (len > RECORD_MAX_SIZE) {
            return conn->state = STATE_ERROR;
        }
        p = CPSiAlloc(len);
        if (p == NULL) {
            return conn->state = STATE_ERROR;
        }
        if (tcp_read_raw_nbytes(p, len, soc) != 0) {
            CPSiFree(p);
            return conn->state = STATE_ERROR;
        }
        parse_record_in_buf(conn, p);
    }
    return conn->state;
}

// Fills a buffer with random bytes other than zero
static void set_random(u8 *d, int n)
{
    CPSSha1Ctx context;
    u8 digest[SHA1_SIZE];
    int k;
    int i;
    int j;
    u32 x;
    u32 carry;
    OSIntrMode enabled;

    if (!pool_initialized) {
        x = MATH_Rand32(&CPSiRand32ctx, 0);
        CPS_SslAddRandomSeed(&x, sizeof(x));
    }

    k = SHA1_SIZE;
    i = 0;
    while (i < n) {
        if (k == SHA1_SIZE) {
            CPSi_sha1_init(&context);
            enabled = OS_DisableInterrupts();
            CPSi_sha1_calc(&context, pool, SHA1_SIZE);
            CPSi_sha1_result_prng(&context, digest);
            carry = 1;
            for (j = SHA1_SIZE - 1; j >= 0; j--) {
                x = pool[j] + digest[j] + carry;
                pool[j] = x;
                carry = x >> 8;
            }
            OS_RestoreInterrupts(enabled);
            k = 0;
        }
        if (digest[k] != 0) {
            d[i++] = digest[k];
        }
        k++;
    }
}

void CPS_SslAddRandomSeed(void *seed, u32 len)
{
    CPSSha1Ctx context;
    OSIntrMode enabled;

    CPSi_sha1_init(&context);
    enabled = OS_DisableInterrupts();
    CPSi_sha1_calc(&context, pool, SHA1_SIZE);
    CPSi_sha1_calc(&context, seed, len);
    CPSi_sha1_result(&context, pool);
    OS_RestoreInterrupts(enabled);
    pool_initialized = 1;
}

static int send_server_hello(CPSSoc *soc)
{
    static u32 session_count;
    CPSSslConnection *conn = soc->con;
    CPSCertificate *certificate = conn->my_certificate;
    int certificate_len = certificate != NULL ? certificate->certificate_len : 0;
    u32 now;
    u8 *buf;
    u8 *p;
    int len;

    now = date2sec();
    conn->server_random[0] = now >> 24;
    conn->server_random[1] = now >> 16;
    conn->server_random[2] = now >> 8;
    conn->server_random[3] = now;
    set_random(conn->server_random + 4, RANDOM_SIZE - 4);

    buf = CPSiAlloc(certificate_len + 157);
    if (buf == NULL) {
        conn->state = STATE_ERROR;
        return 1;
    }

    p = buf + RECORD_HEADER_SIZE;
    p[0] = HANDSHAKE_SERVER_HELLO;
    p[1] = 0;
    p[2] = 0;
    p[3] = 2 + RANDOM_SIZE + 1 + SESSION_ID_SIZE + 3;
    p[4] = SSL_VERSION_MAJOR;
    p[5] = SSL_VERSION_MINOR;
    MI_CpuCopy8(conn->server_random, p + 6, RANDOM_SIZE);
    p[38] = SESSION_ID_SIZE;
    if (conn->session_cached) {
        MI_CpuCopy8(conn->common1.sessionID, p + 39, SESSION_ID_SIZE);
        conn->reuse_session = 1;
        p += 39 + SESSION_ID_SIZE;
    } else {
        set_random(p + 39, SESSION_ID_SIZE - 4);
        p[67] = session_count >> 24;
        p[68] = session_count >> 16;
        p[69] = session_count >> 8;
        p[70] = session_count;
        p += 39 + SESSION_ID_SIZE;
        MI_CpuCopy8(p - SESSION_ID_SIZE, conn->common1.sessionID, SESSION_ID_SIZE);
        session_count++;
        conn->reuse_session = 0;
    }
    p[0] = conn->method >> 8;
    p[1] = conn->method;
    p[2] = 0;
    p += 3;

    if (!conn->reuse_session) {
        if (certificate_len != 0) {
            p[0] = HANDSHAKE_CERTIFICATE;
            p[1] = (certificate_len + 6) >> 16;
            p[2] = (certificate_len + 6) >> 8;
            p[3] = certificate_len + 6;
            p[4] = (certificate_len + 3) >> 16;
            p[5] = (certificate_len + 3) >> 8;
            p[6] = certificate_len + 3;
            p[7] = certificate_len >> 16;
            p[8] = certificate_len >> 8;
            p[9] = certificate_len;
            p += 10;
            MI_CpuCopy8(certificate->certificate, p, certificate_len);
            p += certificate_len;
        }
        p[0] = HANDSHAKE_SERVER_HELLO_DONE;
        p[1] = 0;
        p[2] = 0;
        p[3] = 0;
        p += HANDSHAKE_HEADER_SIZE;
    }

    len = p - buf - RECORD_HEADER_SIZE;
    buf[0] = RECORD_HANDSHAKE;
    buf[1] = SSL_VERSION_MAJOR;
    buf[2] = SSL_VERSION_MINOR;
    buf[3] = len >> 8;
    buf[4] = len;
    update_digest(conn, buf + RECORD_HEADER_SIZE, len);
    CPSi_TcpWrite2Raw(buf, len + RECORD_HEADER_SIZE, NULL, 0, soc);
    CPSiFree(buf);
    return conn->reuse_session;
}

static void send_change_cipher_spec_and_finished(CPSSoc *soc)
{
    CPSSslConnection *conn = soc->con;
    u8 *buf = CPSiAlloc(131);
    u32 len;

    if (buf == NULL) {
        conn->state = STATE_ERROR;
        return;
    }

    buf[0] = RECORD_CHANGE_CIPHER_SPEC;
    buf[1] = SSL_VERSION_MAJOR;
    buf[2] = SSL_VERSION_MINOR;
    buf[3] = 0;
    buf[4] = 1;
    buf[5] = 1;
    MI_CpuClear8(conn->send_seq, sizeof(conn->send_seq));

    buf[6] = RECORD_HANDSHAKE;
    buf[7] = SSL_VERSION_MAJOR;
    buf[8] = SSL_VERSION_MINOR;
    buf[9] = 0;
    buf[10] = HANDSHAKE_HEADER_SIZE + MD5_SIZE + SHA1_SIZE;
    buf[11] = HANDSHAKE_FINISHED;
    buf[12] = 0;
    buf[13] = 0;
    buf[14] = MD5_SIZE + SHA1_SIZE;
    MI_CpuCopy8(&conn->md5_hash, &conn->md5_hash_tmp, sizeof(conn->md5_hash));
    finished_md5(conn, buf + 15, 0);
    MI_CpuCopy8(&conn->md5_hash_tmp, &conn->md5_hash, sizeof(conn->md5_hash));
    MI_CpuCopy8(&conn->sha1_hash, &conn->sha1_hash_tmp, sizeof(conn->sha1_hash));
    finished_sha1(conn, buf + 15 + MD5_SIZE, 0);
    MI_CpuCopy8(&conn->sha1_hash_tmp, &conn->sha1_hash, sizeof(conn->sha1_hash));
    update_digest(conn, buf + 11, HANDSHAKE_HEADER_SIZE + MD5_SIZE + SHA1_SIZE);

    len = make_ciphertext(conn, buf + 6);
    CPSi_TcpWrite2Raw(buf, len + 6, NULL, 0, soc);
    CPSiFree(buf);
}

static void send_client_hello(CPSSoc *soc)
{
    CPSSslConnection *conn = soc->con;
    u8 *buf = CPSiAlloc(152);
    u8 *p;
    u32 now;
    int len;
    int message_len;
    int i;

    if (buf == NULL) {
        conn->state = STATE_ERROR;
        return;
    }

    buf[9] = SSL_VERSION_MAJOR;
    buf[10] = SSL_VERSION_MINOR;
    now = date2sec();
    conn->client_random[0] = now >> 24;
    conn->client_random[1] = now >> 16;
    conn->client_random[2] = now >> 8;
    conn->client_random[3] = now;
    set_random(conn->client_random + 4, RANDOM_SIZE - 4);
    MI_CpuCopy8(conn->client_random, buf + 11, RANDOM_SIZE);

    find_session_from_IP(conn, soc->remote_ip, soc->remote_port);
    if (conn->session_cached) {
        buf[43] = SESSION_ID_SIZE;
        MI_CpuCopy8(conn->common1.sessionID, buf + 44, SESSION_ID_SIZE);
        p = buf + 44 + SESSION_ID_SIZE;
    } else {
        buf[43] = 0;
        p = buf + 44;
    }

    *p++ = 0;
    *p++ = sizeof(pairlist);
    for (i = 0; i < sizeof(pairlist) / sizeof(pairlist[0]); i++) {
        *p++ = pairlist[i] >> 8;
        *p++ = pairlist[i];
    }
    *p++ = 1;
    *p++ = 0;

    len = p - buf - RECORD_HEADER_SIZE;
    message_len = len - HANDSHAKE_HEADER_SIZE;
    buf[0] = RECORD_HANDSHAKE;
    buf[1] = SSL_VERSION_MAJOR;
    buf[2] = SSL_VERSION_MINOR;
    buf[3] = len >> 8;
    buf[4] = len;
    buf[5] = HANDSHAKE_CLIENT_HELLO;
    buf[6] = message_len >> 16;
    buf[7] = message_len >> 8;
    buf[8] = message_len;
    CPSi_TcpWrite2Raw(buf, len + RECORD_HEADER_SIZE, NULL, 0, soc);
    update_digest(conn, buf + RECORD_HEADER_SIZE, len);
    CPSiFree(buf);
}

static void send_client_key_exchange(CPSSoc *soc)
{
    CPSSslConnection *conn = soc->con;
    u16 *result;
    u16 *modulus;
    u32 priority;
    u8 *buf;
    int n;
    u8 *block;
    int len;
    u16 *exponent;
    u16 *base;
    u8 *p;
    int i;

    if (conn->seen_validity) {
        CPSi_TcpWrite2Raw((u8 *)no_certificate_alert, sizeof(no_certificate_alert), NULL, 0, soc);
    }

    conn->master_secret[0] = SSL_VERSION_MAJOR;
    conn->master_secret[1] = SSL_VERSION_MINOR;
    set_random(conn->master_secret + 2, MASTER_SECRET_SIZE - 2);

    len = conn->modulus_len;
    n = len * 2 / 2;
    block = CPSiAlloc(len);
    if (block == NULL) {
        conn->state = STATE_ERROR;
        return;
    }
    block[0] = 0;
    block[1] = 2;
    set_random(block + 2, len - MASTER_SECRET_SIZE - 3);
    block[len - MASTER_SECRET_SIZE - 1] = 0;
    MI_CpuCopy8(conn->master_secret, block + len - MASTER_SECRET_SIZE, MASTER_SECRET_SIZE);

    result = CPSiAlloc(n * 8);
    if (result == NULL) {
        CPSiFree(block);
        conn->state = STATE_ERROR;
        return;
    }
    base = result + n;
    exponent = base + n;
    modulus = exponent + n;
    CPSi_big_from_char(base, block, len, n);
    CPSi_big_from_char(exponent, conn->exponent, conn->exponent_len, n);
    CPSi_big_from_char(modulus, conn->modulus, len, n);
    priority = enter_computebound();
    CPSi_big_power(result, base, exponent, n, modulus);
    exit_computebound(priority);

    buf = CPSiAlloc(len + 73);
    if (buf == NULL) {
        CPSiFree(block);
        CPSiFree(result);
        conn->state = STATE_ERROR;
        return;
    }
    buf[0] = RECORD_HANDSHAKE;
    buf[1] = SSL_VERSION_MAJOR;
    buf[2] = SSL_VERSION_MINOR;
    buf[3] = (len + HANDSHAKE_HEADER_SIZE) >> 8;
    buf[4] = len + HANDSHAKE_HEADER_SIZE;
    buf[5] = HANDSHAKE_CLIENT_KEY_EXCHANGE;
    buf[6] = len >> 16;
    buf[7] = len >> 8;
    buf[8] = len;
    p = buf + RECORD_HEADER_SIZE + HANDSHAKE_HEADER_SIZE;
    if (len & 1) {
        *p++ = result[len / 2];
    }
    for (i = len / 2 - 1; i >= 0; i--) {
        *p++ = result[i] >> 8;
        *p++ = result[i];
    }
    CPSi_TcpWrite2Raw(buf, len + RECORD_HEADER_SIZE + HANDSHAKE_HEADER_SIZE, NULL, 0, soc);
    update_digest(conn, buf + RECORD_HEADER_SIZE, len + HANDSHAKE_HEADER_SIZE);

    CPSiFree(buf);
    CPSiFree(result);
    CPSiFree(block);
}

static int mustget_change_cipher_spec_and_finished(CPSSoc *soc)
{
    if (parse_record(soc) != STATE_CHANGE_CIPHER_SPEC) {
        return 1;
    }
    return parse_record(soc) != STATE_FINISHED;
}

static int ssl_listen_try(CPSSoc *soc)
{
    if (parse_record(soc) != STATE_CLIENT_HELLO) {
        return 1;
    }

    if (send_server_hello(soc)) {
        create_key_block(soc->con);
        send_change_cipher_spec_and_finished(soc);
        if (mustget_change_cipher_spec_and_finished(soc)) {
            return 1;
        }
    } else {
        if (parse_record(soc) != STATE_CLIENT_KEY_EXCHANGE) {
            return 1;
        }
        if (mustget_change_cipher_spec_and_finished(soc)) {
            return 1;
        }
        send_change_cipher_spec_and_finished(soc);
    }
    return 0;
}

void CPSi_SslListen(CPSSoc *soc)
{
    CPSSslConnection *conn = soc->con;

    while (TRUE) {
        CPSi_TcpListenRaw(soc);
        conn->state = STATE_START;
        conn->rcv_mac = NULL;
        conn->server = 1;
        CPSi_sha1_init(&conn->sha1_hash);
        CPSi_md5_init(&conn->md5_hash);
        if (ssl_listen_try(soc) == 0) {
            conn->state = STATE_ESTABLISHED;
            return;
        }
        CPSi_TcpShutdownRaw(soc);
        soc->remote_port = soc->remote_port_bound;
        soc->remote_ip = soc->remote_ip_bound;
    }
}

static u32 ssl_connect_try(CPSSoc *soc)
{
    CPSSslConnection *conn = soc->con;
    int state;

    send_client_hello(soc);
    do {
        state = parse_record(soc);
        if (state == STATE_ERROR) {
            return 1;
        }
    } while (state != STATE_SERVER_HELLO_DONE && !conn->reuse_session);

    if (conn->reuse_session) {
        create_key_block(conn);
        if (mustget_change_cipher_spec_and_finished(soc)) {
            return 1;
        }
        send_change_cipher_spec_and_finished(soc);
    } else {
        send_client_key_exchange(soc);
        create_master_secret(conn);
        if (conn->session_cached) {
            cache_session(conn, soc->remote_ip, soc->remote_port);
        }
        create_key_block(conn);
        send_change_cipher_spec_and_finished(soc);
        if (mustget_change_cipher_spec_and_finished(soc)) {
            return 1;
        }
    }
    conn->state = STATE_ESTABLISHED;
    return 0;
}

u32 CPSi_SslConnect(CPSSoc *soc)
{
    CPSSslConnection *conn = soc->con;

    if (soc->state != CPS_STT_ESTABLISHED && CPSi_TcpConnectRaw(soc)) {
        return 1;
    }

    conn->state = STATE_START;
    conn->rcv_mac = NULL;
    conn->server = 0;
    CPSi_sha1_init(&conn->sha1_hash);
    CPSi_md5_init(&conn->md5_hash);
    return ssl_connect_try(soc);
}

u8 *CPSi_SslRead(u32 *len, CPSSoc *soc)
{
    CPSSslConnection *conn = soc->con;

    if (conn->inbuf != NULL && !conn->inbuf_decrypted) {
        if (tcp_read_raw_nbytes(conn->inbuf + conn->inbuf_pnt, conn->inbuf_len - conn->inbuf_pnt, soc) != 0) {
            CPSiFree(conn->inbuf);
            conn->inbuf = NULL;
            *len = 0;
            return NULL;
        }
        parse_record_in_buf(conn, conn->inbuf);
        if (!conn->inbuf_decrypted) {
            conn->inbuf = NULL;
        }
    }

    while (conn->inbuf == NULL) {
        if (parse_record(soc) == STATE_ERROR) {
            *len = 0;
            return NULL;
        }
    }

    *len = conn->inbuf_len - conn->inbuf_pnt;
    return conn->inbuf + conn->inbuf_pnt;
}

void CPSi_SslConsume(u32 len, CPSSoc *soc)
{
    CPSSslConnection *conn = soc->con;

    if (len >= conn->inbuf_len - conn->inbuf_pnt) {
        if (conn->inbuf != NULL) {
            CPSiFree(conn->inbuf);
        }
        conn->inbuf = NULL;
    } else {
        conn->inbuf_pnt += len;
    }
}

static void try_fill_record(CPSSoc *soc)
{
    CPSSslConnection *conn = soc->con;
    u32 len;
    u8 *p;
    int complete;

    if (conn->inbuf == NULL) {
        if (soc->rcvbufp < RECORD_HEADER_SIZE) {
            return;
        }
        p = CPSi_TcpReadRaw(&len, soc);
        len = GET16(p + 3) + RECORD_HEADER_SIZE;
        if (len > RECORD_MAX_SIZE) {
            conn->state = STATE_ERROR;
            return;
        }
        conn->inbuf = CPSiAlloc(len);
        if (conn->inbuf == NULL) {
            conn->state = STATE_ERROR;
            return;
        }
        conn->inbuf_len = len;
        conn->inbuf_pnt = 0;
        conn->inbuf_decrypted = 0;
    } else if (soc->rcvbufp == 0) {
        return;
    }

    p = CPSi_TcpReadRaw(&len, soc);
    if (len >= conn->inbuf_len - conn->inbuf_pnt) {
        len = conn->inbuf_len - conn->inbuf_pnt;
        complete = TRUE;
    } else {
        complete = FALSE;
    }
    MI_CpuCopy8(p, conn->inbuf + conn->inbuf_pnt, len);
    CPSi_SocConsumeRaw(len, soc);
    if (complete) {
        parse_record_in_buf(conn, conn->inbuf);
        if (!conn->inbuf_decrypted) {
            conn->inbuf = NULL;
        }
    } else {
        conn->inbuf_pnt += len;
    }
}

s32 CPSi_SslGetLength(CPSSoc *soc)
{
    CPSSslConnection *conn = soc->con;

    if (conn->inbuf == NULL || !conn->inbuf_decrypted) {
        try_fill_record(soc);
    }
    if (conn->inbuf != NULL && conn->inbuf_decrypted) {
        return conn->inbuf_len - conn->inbuf_pnt;
    }
    if (conn->inbuf == NULL && (soc->state != CPS_STT_ESTABLISHED || conn->state == STATE_ERROR)) {
        return -1;
    }
    return 0;
}

u32 CPSi_SslWrite2(u8 *buf, u32 len, u8 *buf2, u32 len2, CPSSoc *soc)
{
    CPSSslConnection *conn = soc->con;
    u8 *record;
    int total = len + len2;
    int sent = 0;
    int n;
    int n1;
    int n2;
    u32 record_len;

    do {
        n = total > WRITE_MAX_SIZE ? WRITE_MAX_SIZE : total;
        record = CPSiAlloc(n + RECORD_HEADER_SIZE + RECORD_MAX_MAC_SIZE);
        if (record == NULL) {
            break;
        }

        n1 = len >= n ? n : len;
        n2 = n - n1;
        MI_CpuCopy8(buf, record + RECORD_HEADER_SIZE, n1);
        buf += n1;
        len -= n1;
        MI_CpuCopy8(buf2, record + RECORD_HEADER_SIZE + n1, n2);
        buf2 += n2;

        record[0] = RECORD_APPLICATION_DATA;
        record[1] = SSL_VERSION_MAJOR;
        record[2] = SSL_VERSION_MINOR;
        record[3] = n >> 8;
        record[4] = n;
        record_len = make_ciphertext(conn, record);
        if (CPSi_TcpWrite2Raw(record, record_len, NULL, 0, soc) < record_len) {
            n = 0;
        }
        CPSiFree(record);
        sent += n;
        total -= n;
    } while (total != 0 && n != 0);
    return sent;
}

void CPSi_SslShutdown(CPSSoc *soc)
{
    CPSSslConnection *conn = soc->con;
    u8 record[RECORD_HEADER_SIZE + 2 + RECORD_MAX_MAC_SIZE];
    u32 len;

    if (conn->state == STATE_ESTABLISHED) {
        record[0] = RECORD_ALERT;
        record[1] = SSL_VERSION_MAJOR;
        record[2] = SSL_VERSION_MINOR;
        record[3] = 0;
        record[4] = 2;
        record[5] = ALERT_WARNING;
        record[6] = ALERT_CLOSE_NOTIFY;
        len = make_ciphertext(conn, record);
        CPSi_TcpWrite2Raw(record, len, NULL, 0, soc);
    }
    conn->state = STATE_START;
}

void CPSi_SslClose(CPSSoc *soc)
{
    CPSSslConnection *conn = soc->con;

    conn->state = STATE_START;
    if (conn->inbuf != NULL) {
        CPSiFree(conn->inbuf);
    }
    conn->inbuf = NULL;
}

void CPS_SetSsl(int enable)
{
    CPSSoc *soc;

    SDK_USING_MIDDLEWARE(ssl_id_string);
    soc = CPS_CURSOC;
    if (soc != NULL) {
        soc->ssl = enable;
    }
}

void CPSi_SslPeriodical(u32 now)
{
    OSIntrMode enabled;
    OSThread *thread;
    CPSSoc *soc;
    int i;
    CPSSslSession *s;

    enabled = OS_DisableInterrupts();

    for (i = 0, s = session; i < MAX_SESSIONS; i++, s++) {
        if (s->valid && (int)(now - s->when) > SESSION_LIFETIME) {
            s->valid = 0;
        }
    }
    OS_RestoreInterrupts(enabled);

    for (thread = OS_GetThreadList(); thread != NULL; thread = thread->next) {
        soc = (CPSSoc *)OSi_GetSpecificData(thread, OSi_SPECIFIC_CPS);
        if (soc != NULL && soc->thread != NULL && soc->ssl && soc->state == CPS_STT_ESTABLISHED
            && ((CPSSslConnection *)soc->con)->state < STATE_ESTABLISHED && (int)(now - soc->when) > CONNECT_TIMEOUT
            && soc->block_type == CPS_BLOCK_TCPREAD) {
            soc->state = CPS_STT_CLOSED;
            soc->block_type = CPS_BLOCK_NONE;
            OS_WakeupThreadDirect(soc->thread);
        }
    }
}

void CPSi_SslCleanup(void)
{
    MI_CpuClear8(session, sizeof(session));
}
