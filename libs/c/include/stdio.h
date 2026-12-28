#ifndef _C_STDIO_H
#define _C_STDIO_H

#include <stdarg.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

// Opaque placeholder. Only code that the linker strips uses it, so its real layout is unknown.
typedef struct _FILE {
    int unk_00[19];
} FILE;

extern FILE __files[];

#define stdin (&__files[0])
#define stdout (&__files[1])
#define stderr (&__files[2])

#define EOF (-1)
#define FILENAME_MAX 256
#define BUFSIZ 512

int sprintf(char *s, const char *format, ...);
int snprintf(char *s, size_t n, const char *format, ...);
int vsprintf(char *s, const char *format, va_list args);
int vsnprintf(char *s, size_t n, const char *format, va_list args);
int sscanf(const char *s, const char *format, ...);

FILE *fopen(const char *path, const char *mode);
FILE *freopen(const char *path, const char *mode, FILE *file);
int fclose(FILE *file);
size_t fread(void *dest, size_t size, size_t count, FILE *file);
int feof(FILE *file);
int ferror(FILE *file);
int getc(FILE *file);
int ungetc(int c, FILE *file);
int printf(const char *format, ...);
int fprintf(FILE *file, const char *format, ...);

#ifdef __cplusplus
} // extern "C"
#endif

#endif
