#include <ansi_params.h>
#include <ansi_files.h>
#include <buffer_io.h>
#include <ctype.h>
#include <file_io.h>
#include <stdio.h>
#include <stdlib.h>

int _MSL_CDECL fflush (FILE * file)
{
    fpos_t position;

    if (file == NULL) {
        return (__flush_all());
    }

    if (file->state.error || file->mode.file_kind == __closed_file) {
        return (EOF);
    }

    if (file->mode.io_mode == __read) {
        return (0);
    }

    if (file->state.io_state >= __rereading) {
        file->state.io_state = __reading;
    }

    if (file->state.io_state == __reading) {
        file->buffer_len = 0;
    }

    if (file->state.io_state != __writing) {
        file->state.io_state = __neutral;
        return (0);
    }

    position = 0;

    if (__flush_buffer(file, NULL)) {
        set_error(file);
        return (EOF);
    }

    file->state.io_state = __neutral;
    file->position = position;
    file->buffer_len = 0;

    return (0);
}

int _MSL_CDECL __msl_strnicmp (const char * s1, const char * s2, int n)
{
    int i;
    char c1, c2;

    for (i = 0; i < n; i++) {
        c1 = tolower(*s1++);
        c2 = tolower(*s2++);

        if (c1 < c2) {
            return (-1);
        }

        if (c1 > c2) {
            return (1);
        }

        if (c1 == '\0') {
            return (0);
        }
    }

    return (0);
}
