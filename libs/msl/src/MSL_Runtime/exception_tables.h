#ifndef _EXCEPTION_TABLES_H
#define _EXCEPTION_TABLES_H

#define EXCEPTION_FRAMEPTR 0x40 // Function has a frame pointer
#define EXCEPTION_VARARGS  0x20 // Function pushes r0-r3 first
#define EXCEPTION_THUMB    0x80 // Frame pointer is r7 instead of r11

typedef struct ExceptionTableIndex {
    char *function;
    unsigned long size;  // Lowest bit: the table is stored in exceptions
    char *exceptions;
} ExceptionTableIndex;

typedef struct ExceptionInfo {
    char *current_function;
    char *exception_record;
    char *action_pointer;
    ExceptionTableIndex *table_start;
    ExceptionTableIndex *table_end;
    long unk_14;
} ExceptionInfo;

typedef struct FrameInfo {
    long GPR[16];
    char *throwSP;
    unsigned long frame_size;
    unsigned long dynamic_size;
    unsigned short saved_registers;
    bool has_varargs;
    bool has_frame_pointer;
    bool is_thumb;
} FrameInfo;

typedef struct ThrowContext {
    char *throwtype;
    void *location;
    void *dtor;
    CatchInfo *catchinfo;
    char *returnaddr;
    char *SP;
    char *FP;
    FrameInfo frame;
} ThrowContext;

char *__DecodeSignedNumber(char *p, long *number);
char *__DecodeUnsignedNumber(char *p, unsigned long *number);

char *__PopStackFrame(ThrowContext *context, ExceptionInfo *info);
void __SetupFrameInfo(ThrowContext *context, ExceptionInfo *info);
char *__SkipUnwindInfo(char *p);
void __TransferControl(ThrowContext *context, ExceptionInfo *info, char *address);
void __ThrowHandler(ThrowContext *context);

extern "C" int __FindExceptionTable(ExceptionInfo *info, char *returnaddr);

#endif
