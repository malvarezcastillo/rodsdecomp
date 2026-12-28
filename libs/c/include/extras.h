#ifndef _C_EXTRAS_H
#define _C_EXTRAS_H

#include <stddef.h>
#include <time.h>

#ifdef __cplusplus
extern "C" {
#endif

int stricmp(const char *str1, const char *str2);
int strcasecmp(const char *str1, const char *str2);
int strncasecmp(const char *str1, const char *str2, size_t num);

#ifdef __cplusplus
} // extern "C"
#endif

#endif
