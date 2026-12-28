#ifndef _C_CTYPE_H
#define _C_CTYPE_H

#ifdef __cplusplus
extern "C" {
#endif

extern const unsigned short __ctype_mapC[];

static inline int isalnum(int c) {
    return (c < 0 || c >= 0x80) ? 0 : (int) (__ctype_mapC[c] & 0x9);
}

static inline int isalpha(int c) {
    return (c < 0 || c >= 0x80) ? 0 : (int) (__ctype_mapC[c] & 0x1);
}

static inline int iscntrl(int c) {
    return (c < 0 || c >= 0x80) ? 0 : (int) (__ctype_mapC[c] & 0x4);
}

static inline int isdigit(int c) {
    return (c < 0 || c >= 0x80) ? 0 : (int) (__ctype_mapC[c] & 0x8);
}

static inline int isspace(int c) {
    return (c < 0 || c >= 0x80) ? 0 : (int) (__ctype_mapC[c] & 0x100);
}

#ifdef __cplusplus
} // extern "C"
#endif

#endif
