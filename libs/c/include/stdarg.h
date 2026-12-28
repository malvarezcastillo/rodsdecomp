#ifndef _C_STDARG_H
#define _C_STDARG_H

typedef char *va_list;

#define __va_size(type)   ((sizeof(type) + 3) & ~3)
#define va_start(ap, parm) ((ap) = (va_list) (((unsigned int) &(parm) & ~3) + __va_size(parm)))
#define va_arg(ap, type)   (*(type *) ((ap += __va_size(type)) - __va_size(type)))
#define va_end(ap)         ((void) 0)

#endif
