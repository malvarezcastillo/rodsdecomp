#include <nitro.h>
#include <nitroWiFi.h>
#include <stdlib.h>
#include <string.h>
#include <auth/dwc_http.h>

#define LOWRECVBUF_LEN 2920
#define LOWSENDBUF_LEN 1514
#define DEFAULT_TIMEOUT 60000

#define ALLOC(func, name, size) func((unsigned long)("ALLOC " name), size)
#define FREE(func, name, ptr) func((unsigned long)("FREE " name), ptr, 0)

extern CPSCaInfo gCaVeriSignClass3G3;
extern CPSCaInfo gCaVeriSignClass3G2;
extern CPSCaInfo gCaVeriSignClass3;
extern CPSCaInfo gCaRsaSecureServer;
extern CPSCaInfo gCaGlobalSign;
extern CPSCaInfo gCaGteCyberTrustGlobal;
extern CPSCaInfo gCaGteCyberTrust;
extern CPSCaInfo gCaBaltimoreCyberTrust;
extern CPSCaInfo gCaThawteServer;
extern CPSCaInfo gCaThawtePremiumServer;
extern CPSCaInfo gCaGlobalSignR2;
extern CPSCaInfo gCaNintendo;

static BOOL DWCi_Http_SleepUnlessAborted(DWCHttp *http);
static void DWCi_Http_RegisterSoc(DWCHttp *http);
static u32 DWCi_Http_ResolveHost(DWCHttp *http);
static BOOL DWCi_Http_ParseContentLength(DWCHttp *http);
static void DWCi_Http_ThreadMain(void *arg);
static DWCHttpError DWCi_Http_CreateRequest(DWCHttp *http);
static int DWCi_Http_SslAuthCallback(int result, CPSSslConnection *con, int level);
static BOOL DWCi_Http_AllocBuffer(DWCHttp *http, DWCHttpBuffer *buf, unsigned long length);
static void DWCi_Http_FreeBuffer(DWCHttp *http, DWCHttpBuffer *buf);
static BOOL DWCi_Http_GrowBuffer(DWCHttp *http, DWCHttpBuffer *buf, int length);
static BOOL DWCi_Http_ParseUrl(DWCHttp *http, const char *url);
static BOOL DWCi_Http_AddResult(DWCHttp *http, DWCHttpParseResult *result, const char *label, const char *value);
static void DWCi_Http_FreeResults(DWCHttp *http, DWCHttpLabelValue *entry, int len);

static CPSCaInfo *sHttpRootCaList[] = {
    &gCaVeriSignClass3G3, &gCaVeriSignClass3G2,    &gCaVeriSignClass3, &gCaRsaSecureServer,
    &gCaGlobalSign,       &gCaGteCyberTrustGlobal, &gCaGteCyberTrust,  &gCaBaltimoreCyberTrust,
    &gCaThawteServer,     &gCaThawtePremiumServer, &gCaGlobalSignR2,   &gCaNintendo,
};

static BOOL sHttpIgnoreCa;

DWCHttpError DWC_Http_Create(DWCHttp *http, DWCHttpParam *param) {
    DWCAuthAlloc alloc = param->alloc;

    MI_CpuClear8(http, sizeof(DWCHttp));
    http->content_len = -1;
    http->receivedbody_len = -1;
    http->param = *param;

    http->lowrecvbuf = ALLOC(alloc, "http->lowrecvbuf", LOWRECVBUF_LEN);
    if (http->lowrecvbuf == NULL) {
        http->error = DWCHTTP_E_MEMERR;
        return DWCHTTP_E_MEMERR;
    }

    http->lowsendbuf = ALLOC(alloc, "http->lowsendbuf", LOWSENDBUF_LEN);
    if (http->lowsendbuf == NULL) {
        http->error = DWCHTTP_E_MEMERR;
        return DWCHTTP_E_MEMERR;
    }

    if (!DWCi_Http_AllocBuffer(http, &http->rep, http->param.len_recvbuf)) {
        http->error = DWCHTTP_E_MEMERR;
        return DWCHTTP_E_MEMERR;
    }

    if (!DWCi_Http_ParseUrl(http, param->url)) {
        http->error = DWCHTTP_E_MEMERR;
        return DWCHTTP_E_MEMERR;
    }

    http->error = DWCi_Http_CreateRequest(http);
    if (http->error == DWCHTTP_E_NOERR) {
        http->initflag = 0xff;
    }

    return http->error;
}

DWCHttpError DWC_Http_FinishHeader(DWCHttp *http) {
    char buf[8];
    int len;

    if (DWC_Http_Add_HeaderItem(http, "Connection", "close") != DWCHTTP_E_NOERR) {
        return DWCHTTP_E_MEMERR;
    }

    len = strlen(strstr(http->req.buffer, "\r\n\r\n") + 4);
    if (len != 0) {
        OS_SNPrintf(buf, sizeof(buf) - 1, "%d", len);

        if (DWC_Http_Add_HeaderItem(http, "Content-Length", buf) != DWCHTTP_E_NOERR) {
            return DWCHTTP_E_MEMERR;
        }
    }

    return DWCHTTP_E_NOERR;
}

void DWC_Http_StartThread(DWCHttp *http, u32 prio) {
    http->abort = FALSE;
    OS_InitMutex(&http->mutex);
    OS_InitMutex(&http->content_len_mutex);

    if (http->param.ignoreca == TRUE) {
        sHttpIgnoreCa = TRUE;
    } else {
        sHttpIgnoreCa = FALSE;
    }

    if (http->thread.id == 0 || OS_IsThreadTerminated(&http->thread)) {
        OS_CreateThread(&http->thread, DWCi_Http_ThreadMain, http, http->stack + DWCHTTP_STACKSIZE, DWCHTTP_STACKSIZE,
                        prio);
        OS_WakeupThreadDirect(&http->thread);
    }
}

void DWC_Http_Abort(DWCHttp *http) {
    if (http->initflag != 0xff) {
        return;
    }

    OS_LockMutex(&http->mutex);
    http->abort = TRUE;
    OS_UnlockMutex(&http->mutex);

    if (http->thread.id != 0) {
        OS_JoinThread(&http->thread);
    }
}

static BOOL DWCi_Http_SleepUnlessAborted(DWCHttp *http) {
    if (http->ssl_enabled == TRUE) {
        OS_GetLowEntropyData(http->lowentropydata);
        CPS_SslAddRandomSeed(http->lowentropydata, sizeof(http->lowentropydata));
    }

    OS_LockMutex(&http->mutex);
    if (http->abort == TRUE) {
        OS_UnlockMutex(&http->mutex);
        return FALSE;
    }
    OS_UnlockMutex(&http->mutex);

    OS_Sleep(10);
    return TRUE;
}

static void DWCi_Http_RegisterSoc(DWCHttp *http) {
    MI_CpuClear8(&http->soc, sizeof(CPSSoc));
    http->soc.rcvbuf.size = LOWRECVBUF_LEN;
    http->soc.rcvbuf.data = http->lowrecvbuf;
    http->soc.sndbuf.size = LOWSENDBUF_LEN;
    http->soc.sndbuf.data = http->lowsendbuf;
    CPS_SocRegister(&http->soc);
}

static u32 DWCi_Http_ResolveHost(DWCHttp *http) {
    return CPS_Resolve(http->hostname);
}

static BOOL DWCi_Http_ParseContentLength(DWCHttp *http) {
    DWCHttpBuffer *rep = &http->rep;
    char *header = http->rep.buffer;
    char *body;
    char *value;
    char *end;
    char c;
    int len;

    if (strstr(header, "\r\n\r\n") == NULL) {
        return FALSE;
    }

    body = strstr(header, "\r\n\r\n") + 4;

    OS_LockMutex(&http->content_len_mutex);
    http->receivedbody_len = rep->write_index - body;
    OS_UnlockMutex(&http->content_len_mutex);

    value = strstr(rep->buffer, "Content-Length: ");
    if (value == NULL) {
        return TRUE;
    }

    len = strlen("Content-Length: ");
    end = strstr(value + len, "\r\n");
    c = *end;
    *end = '\0';

    OS_LockMutex(&http->content_len_mutex);
    http->content_len = atoi(value + len);
    OS_UnlockMutex(&http->content_len_mutex);

    *end = c;
    return TRUE;
}

static void DWCi_Http_ThreadMain(void *arg) {
    DWCHttp *http = arg;
    CPSSoc *soc = &http->soc;
    CPSSslConnection *con = &http->con;
    DWCHttpBuffer *rep = &http->rep;
    int timeout = http->param.timeout;
    BOOL header = FALSE;
    char *req;
    u8 *data;
    int len;
    int size;
    u32 ip;
    OSTick tick;

    if (timeout <= 0) {
        timeout = DEFAULT_TIMEOUT;
    }

    DWCi_Http_RegisterSoc(http);

    ip = DWCi_Http_ResolveHost(http);
    if (ip == 0) {
        http->error = DWCHTTP_E_DNSERR;
        return;
    }
    http->hostip = ip;

    CPS_SocUse();

    if (http->ssl_enabled == TRUE) {
        MI_CpuClear8(con, sizeof(CPSSslConnection));
        con->auth_callback = DWCi_Http_SslAuthCallback;
        con->server_name = http->hostname;
        soc->con = con;
        CPS_SetRootCa(sHttpRootCaList, sizeof(sHttpRootCaList) / sizeof(sHttpRootCaList[0]));
        CPS_SetSsl(TRUE);
    }

    CPS_SocBind(0, http->port, ip);
    if (CPS_TcpConnect() != 0) {
        http->error = DWCHTTP_E_CONERR;
        CPS_SocRelease();
        CPS_SocUnRegister();
        return;
    }

    req = http->req.buffer;
    len = CPS_SocWrite((u8 *)req, strlen(req));
    if (len <= 0) {
        http->error = DWCHTTP_E_SENDERR;
        goto error;
    }
    CPS_SocFlush();

    if (!DWCi_Http_SleepUnlessAborted(http)) {
        http->error = DWCHTTP_E_ABORT;
        goto error;
    }

    rep->write_index = rep->buffer;
    rep->buffer_tail = rep->buffer + rep->length;
    tick = OS_GetTick();

    while (TRUE) {
        if (CPSMyIp == 0) {
            http->error = DWCHTTP_E_SENDERR;
            goto error;
        }

        len = CPS_SocGetLength();
        if (len < 0) {
            break;
        }

        if (len > 0) {
            tick = OS_GetTick();
            data = CPS_SocRead((u32 *)&len);
            if (data == NULL) {
                break;
            }

            size = rep->buffer_tail - 1 - rep->write_index;
            size = len < size ? len : size;
            MI_CpuCopy8(data, rep->write_index, size);
            rep->write_index += size;
            *rep->write_index = '\0';

            if (header == TRUE) {
                OS_LockMutex(&http->content_len_mutex);
                http->receivedbody_len += size;
                OS_UnlockMutex(&http->content_len_mutex);
            } else {
                header = DWCi_Http_ParseContentLength(http);
            }

            if ((u32)len > size) {
                CPS_SocConsume(len);
                break;
            }
            CPS_SocConsume(size);
        }

        if (http->content_len >= 0 && http->receivedbody_len >= http->content_len) {
            break;
        }

        if (OS_TicksToMilliSeconds(OS_GetTick() - tick) > timeout) {
            http->error = DWCHTTP_E_RECVTOUT;
            goto error;
        }

        if (!DWCi_Http_SleepUnlessAborted(http)) {
            http->error = DWCHTTP_E_ABORT;
            goto error;
        }
    }

    CPS_TcpShutdown();
    CPS_TcpClose();
    CPS_SocRelease();
    CPS_SocUnRegister();
    http->error = DWCHTTP_E_FINISH;
    return;

error:
    CPS_TcpShutdown();
    CPS_TcpClose();
    CPS_SocRelease();
    CPS_SocUnRegister();
}

void DWC_Http_Destroy(DWCHttp *http) {
    DWCAuthFree free = http->param.free;

    if (http == NULL) {
        return;
    }

    DWCi_Http_FreeResults(http, http->labelvalue, DWCHTTP_MAX_LABELVALUE);
    DWCi_Http_FreeBuffer(http, &http->rep);
    DWCi_Http_FreeBuffer(http, &http->req);

    if (http->lowrecvbuf != NULL) {
        FREE(free, "http->lowrecvbuf", http->lowrecvbuf);
        http->lowrecvbuf = NULL;
    }

    if (http->lowsendbuf != NULL) {
        FREE(free, "http->lowsendbuf", http->lowsendbuf);
        http->lowsendbuf = NULL;
    }

    MI_CpuClear8(http, sizeof(DWCHttp));
}

static DWCHttpError DWCi_Http_CreateRequest(DWCHttp *http) {
    DWCHttpBuffer *req = &http->req;
    const char *format;
    int len;

    if (http->param.action == DWCHTTP_POST) {
        format = "POST /%s HTTP/1.0\r\nContent-type: application/x-www-form-urlencoded\r\nHost: %s\r\n\r\n";
    } else {
        format = "GET /%s HTTP/1.0\r\nHost: %s\r\n\r\n";
    }

    len = strlen(http->hostname);
    len += strlen(format) - 4 + strlen(http->filepath);

    if (DWCi_Http_AllocBuffer(http, &http->req, len + 0x400) != TRUE) {
        return DWCHTTP_E_MEMERR;
    }

    req->write_index += OS_SNPrintf(req->write_index, req->length, format, http->filepath, http->hostname);
    return DWCHTTP_E_NOERR;
}

DWCHttpError DWC_Http_Add_HeaderItem(DWCHttp *http, char *label, char *data) {
    DWCHttpBuffer *req = &http->req;
    char c;
    char *body;
    int len;
    int space;

    len = strlen(data);
    len += strlen("%s: %s\r\n") - 4 + strlen(label);
    space = req->buffer_tail - req->write_index;

    if (len + 1 > space) {
        if (!DWCi_Http_GrowBuffer(http, req, len - space + 1)) {
            return DWCHTTP_E_MEMERR;
        }
    }

    body = strstr(req->buffer, "\r\n\r\n") + 2;
    c = *body;
    memmove(body + len, body, strlen(body) + 1);
    body[OS_SNPrintf(body, len + 1, "%s: %s\r\n", label, data)] = c;
    req->write_index += len;

    return DWCHTTP_E_NOERR;
}

DWCHttpError DWC_Http_Add_PostBase64Item(DWCHttp *http, const char *label, const char *data, unsigned long data_len) {
    int encoded_len;
    DWCHttpBuffer *req = &http->req;
    const char *format;
    int len;
    int space;

    if (http->num_postitem == 0) {
        format = "%s=";
    } else {
        format = "&%s=";
    }
    http->num_postitem++;

    encoded_len = DWC_Auth_Base64Encode(data, data_len, NULL, 0);
    len = encoded_len + (strlen(format) - 2 + strlen(label));
    space = req->buffer_tail - req->write_index;

    if (len > space) {
        if (!DWCi_Http_GrowBuffer(http, req, len - space + 1)) {
            return DWCHTTP_E_MEMERR;
        }
        space = req->buffer_tail - req->write_index;
    }

    req->write_index += OS_SNPrintf(req->write_index, space, format, label);

    if (DWC_Auth_Base64Encode(data, data_len, req->write_index, req->buffer_tail - req->write_index - 1) < 0) {
        return DWCHTTP_E_MEMERR;
    }

    req->write_index += encoded_len;
    *req->write_index = '\0';

    return DWCHTTP_E_NOERR;
}

DWCHttpError DWC_Http_Add_Body(DWCHttp *http, const char *data) {
    int len;
    int space;
    int written;
    DWCHttpBuffer *req = &http->req;

    len = strlen(data);
    space = req->buffer_tail - req->write_index;

    if (len > space) {
        if (!DWCi_Http_GrowBuffer(http, req, len - space + 1)) {
            return DWCHTTP_E_MEMERR;
        }
        space = req->buffer_tail - req->write_index;
    }

    written = OS_SNPrintf(req->write_index, space, "%s", data);
    if (written != len) {
        return DWCHTTP_E_MEMERR;
    }
    req->write_index += written;

    return DWCHTTP_E_NOERR;
}

static int DWCi_Http_SslAuthCallback(int result, CPSSslConnection *con, int level) {
#pragma unused(con, level)
    if (result & 0x8000) {
        result &= ~0x8000;
    }

    return result;
}

static BOOL DWCi_Http_AllocBuffer(DWCHttp *http, DWCHttpBuffer *buf, unsigned long length) {
    DWCAuthAlloc alloc = http->param.alloc;

    if (length == 0) {
        return FALSE;
    }

    buf->buffer = ALLOC(alloc, "buf->buffer", length);
    if (buf->buffer == NULL) {
        return FALSE;
    }

    buf->write_index = buf->buffer;
    buf->length = length;
    buf->buffer_tail = buf->buffer + buf->length;

    return TRUE;
}

static void DWCi_Http_FreeBuffer(DWCHttp *http, DWCHttpBuffer *buf) {
    DWCAuthFree free = http->param.free;

    if (buf->buffer != NULL) {
        FREE(free, "buf->buffer", buf->buffer);
    }

    MI_CpuClear8(buf, sizeof(DWCHttpBuffer));
}

static BOOL DWCi_Http_GrowBuffer(DWCHttp *http, DWCHttpBuffer *buf, int length) {
    DWCAuthAlloc alloc = http->param.alloc;
    DWCAuthFree free = http->param.free;
    char *newptr;

    if (length <= 0) {
        return FALSE;
    }

    newptr = ALLOC(alloc, "newptr", buf->length + length);
    if (newptr == NULL) {
        return FALSE;
    }

    MI_CpuCopy8(buf->buffer, newptr, buf->length);
    FREE(free, "buf->buffer", buf->buffer);
    if (newptr == NULL) {
        return FALSE;
    }

    buf->write_index += newptr - buf->buffer;
    buf->length += length;
    buf->buffer = newptr;
    buf->buffer_tail = newptr + buf->length;

    return TRUE;
}

static BOOL DWCi_Http_ParseUrl(DWCHttp *http, const char *url) {
    char *port = NULL;
    char *str;

    if (strlen(url) >= DWCHTTP_MAXURL) {
        return FALSE;
    }

    strncpy(http->url, url, DWCHTTP_MAXURL);
    if (strlen(url) != strlen(http->url)) {
        return FALSE;
    }

    if (strstr(http->url, "http://") != NULL) {
        http->hostname = http->url + 7;
        http->ssl_enabled = FALSE;
        http->port = 80;
    } else {
        str = strstr(http->url, "https://");
        if (str == NULL) {
            return FALSE;
        }
        http->hostname = str + 8;
        http->ssl_enabled = TRUE;
        http->port = 443;
    }

    str = strstr(http->hostname, ":");
    if (str != NULL) {
        *str = '\0';
        port = str + 1;
    }

    str = strstr(http->hostname, "/");
    if (str == NULL) {
        http->filepath = NULL;
    } else {
        *str = '\0';
        http->filepath = str + 1;
    }

    if (port != NULL) {
        http->port = atoi(port);
    }

    return TRUE;
}

static BOOL DWCi_Http_AddResult(DWCHttp *http, DWCHttpParseResult *result, const char *label, const char *value) {
    DWCAuthAlloc alloc = http->param.alloc;
    DWCAuthFree free = http->param.free;

    if (result->index > result->len) {
        return FALSE;
    }

    result->entry[result->index].label = ALLOC(alloc, "result->entry[i].label", strlen(label) + 1);
    if (result->entry[result->index].label != NULL) {
        result->entry[result->index].value = ALLOC(alloc, "result->entry[i].value", strlen(value) + 1);
        if (result->entry[result->index].value != NULL) {
            strcpy(result->entry[result->index].label, label);
            strcpy(result->entry[result->index].value, value);
            result->index++;
            return TRUE;
        }
    }

    if (result->entry[result->index].label != NULL) {
        FREE(free, "result->entry[i].label", result->entry[result->index].label);
        result->entry[result->index].label = NULL;
    }

    if (result->entry[result->index].value != NULL) {
        FREE(free, "result->entry[i].value", result->entry[result->index].value);
        result->entry[result->index].value = NULL;
    }

    return FALSE;
}

BOOL DWC_Http_ParseResult(DWCHttp *http, BOOL noparsebody) {
    DWCHttpParseResult result;
    char *header;
    char sep_char;
    char end_char;
    char *equal;
    char *value;
    char status_char;
    char *line_end;
    char *status;
    char *label;
    char *tail;
    char *colon;
    char *body;
    char *str;

    result.entry = http->labelvalue;
    result.len = DWCHTTP_MAX_LABELVALUE;
    result.index = 0;
    MI_CpuClear8(http->labelvalue, sizeof(http->labelvalue));

    header = http->rep.buffer;
    body = strstr(header, "\r\n\r\n");
    if (body == NULL) {
        return FALSE;
    }
    tail = body + 4 + strlen(body + 4);

    status = strstr(header, " ");
    if (status == NULL) {
        return FALSE;
    }

    status_char = status[4];
    status[4] = '\0';
    if (DWCi_Http_AddResult(http, &result, "httpresult", status + 1) != TRUE) {
        status[4] = status_char;
        return FALSE;
    }
    status[4] = status_char;

    if (noparsebody == TRUE || strncmp(status + 1, "200", 3) != 0) {
        return TRUE;
    }

    label = strstr(status + 5, "\r\n");
    if (label == NULL) {
        return FALSE;
    }
    label += 2;

    while (label[0] != '\r' && label[1] != '\n') {
        colon = strstr(label, ": ");
        if (colon == NULL) {
            break;
        }
        sep_char = *colon;
        *colon = '\0';
        str = colon + 2;

        line_end = strstr(str, "\r\n");
        if (line_end == NULL) {
            *colon = sep_char;
            break;
        }
        end_char = *line_end;
        *line_end = '\0';

        if (DWCi_Http_AddResult(http, &result, label, str) != TRUE) {
            *colon = sep_char;
            *line_end = end_char;
            return FALSE;
        }

        label = str + strlen(str) + 2;
        *colon = sep_char;
        *line_end = end_char;
    }

    label = body + 4;
    while (label < tail) {
        equal = strstr(label, "=");
        if (equal == NULL) {
            break;
        }
        sep_char = *equal;
        *equal = '\0';
        value = equal + 1;

        str = strstr(value, "&");
        if (str == NULL) {
            str = strstr(value, "\r\n");
        }
        if (str != NULL) {
            end_char = *str;
            *str = '\0';
        }

        if (DWCi_Http_AddResult(http, &result, label, value) != TRUE) {
            *equal = sep_char;
            if (str != NULL) {
                *str = end_char;
            }
            return FALSE;
        }

        label = value + strlen(value) + 1;
        *equal = sep_char;
        if (str != NULL) {
            *str = end_char;
        }
    }

    return TRUE;
}

char *DWC_Http_GetResult(DWCHttp *http, char *label) {
    int i;

    for (i = 0; i < DWCHTTP_MAX_LABELVALUE; i++) {
        if (http->labelvalue[i].label == NULL) {
            break;
        }
        if (strcmp(label, http->labelvalue[i].label) == 0) {
            return http->labelvalue[i].value;
        }
    }

    return NULL;
}

int DWC_Http_GetBase64DecodedResult(DWCHttp *http, char *label, char *buffer, unsigned long buffer_len) {
    char *value = DWC_Http_GetResult(http, label);
    int len;

    if (value == NULL) {
        return 0;
    }

    len = DWC_Auth_Base64Decode(value, strlen(value), buffer, buffer_len);
    if (len == -1 || len >= buffer_len) {
        return len;
    }

    buffer[len] = '\0';
    return len;
}

BOOL DWC_Http_GetRawResult(DWCHttp *http, char *label, char *buffer, int buffer_len) {
    char *value = DWC_Http_GetResult(http, label);

    if (value == NULL) {
        return FALSE;
    }

    if ((int)strlen(value) >= buffer_len) {
        return FALSE;
    }

    strcpy(buffer, value);
    return TRUE;
}

static void DWCi_Http_FreeResults(DWCHttp *http, DWCHttpLabelValue *entry, int len) {
    DWCAuthFree free = http->param.free;
    int i;

    for (i = 0; i < len; i++) {
        if (entry[i].label != NULL) {
            FREE(free, "array_entry[i].label", entry[i].label);
            entry[i].label = NULL;
        }
        if (entry[i].value != NULL) {
            FREE(free, "array_entry[i].value", entry[i].value);
            entry[i].value = NULL;
        }
    }
}
