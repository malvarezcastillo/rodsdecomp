#ifndef _C_STDLIB_H
#define _C_STDLIB_H

#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

#define EXIT_FAILURE 1
#define EXIT_SUCCESS 0

int abs(int n);
void exit(int status);
void *malloc(size_t size);
void *realloc(void *ptr, size_t size);
void free(void *ptr);
void qsort(void *base, size_t count, size_t size, int (*compare)(const void *, const void *));
int rand(void);
void srand(unsigned int seed);
int atoi(const char *str);
long atol(const char *str);
double atof(const char *str);
double strtod(const char *str, char **end);
long strtol(const char *str, char **end, int base);
unsigned long strtoul(const char *str, char **end, int base);

#ifdef __cplusplus
} // extern "C"
#endif

#endif
