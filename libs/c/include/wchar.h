#ifndef _C_WCHAR_H
#define _C_WCHAR_H

#include <stddef.h>
#include <wchar_t.h>

#ifdef __cplusplus
extern "C" {
#endif

wchar_t *wcscpy(wchar_t *dest, const wchar_t *src);
size_t wcslen(const wchar_t *str);

#ifdef __cplusplus
} // extern "C"
#endif

#endif
