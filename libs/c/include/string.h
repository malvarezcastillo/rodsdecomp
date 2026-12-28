#ifndef _C_STRING_H
#define _C_STRING_H

#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

void *memcpy(void *dest, const void *src, size_t count);
void *memmove(void *dest, const void *src, size_t count);
void *memset(void *dest, int ch, size_t count);
void *memchr(const void *ptr, int ch, size_t count);
int memcmp(const void *ptr1, const void *ptr2, size_t count);

size_t strlen(const char *str);
char *strcpy(char *dest, const char *src);
char *strncpy(char *dest, const char *src, size_t num);
char *strcat(char *dest, const char *src);
char *strncat(char *dest, const char *src, size_t num);
int strcmp(const char *str1, const char *str2);
int strncmp(const char *str1, const char *str2, size_t num);
int strcoll(const char *str1, const char *str2);
char *strchr(const char *str, int ch);
size_t strcspn(const char *str, const char *reject);
char *strstr(const char *str1, const char *str2);
char *strerror(int error);

#ifdef __cplusplus
} // extern "C"
#endif

#endif
