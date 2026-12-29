#include <exception>
#include <MWException.h>
#include "exception_tables.h"

// Actions of an exception table. Each one is followed by compressed numbers and by unaligned addresses.
enum {
    EXACTION_ENDOFLIST = 0,
    EXACTION_BRANCH = 1,
    EXACTION_DESTROYLOCAL = 2,
    EXACTION_DESTROYLOCALCOND = 3,
    EXACTION_DESTROYLOCALPOINTER = 4,
    EXACTION_DESTROYLOCALARRAY = 5,
    EXACTION_DESTROYBASE = 6,
    EXACTION_DESTROYMEMBER = 7,
    EXACTION_DESTROYMEMBERCOND = 8,
    EXACTION_DESTROYMEMBERARRAY = 9,
    EXACTION_DELETEPOINTER = 10,
    EXACTION_DELETEPOINTERCOND = 11,
    EXACTION_CATCHBLOCK = 12,
    EXACTION_ACTIVECATCHBLOCK = 13,
    EXACTION_TERMINATE = 14,
    EXACTION_SPECIFICATION = 15,
    EXACTION_DESTROYVTTBASE = 16,         // Base class whose destructor gets an address in a VTT
    EXACTION_DESTROYVTTBASEPOINTER = 17,  // The same, with the VTT of the object
    EXACTION_DESTROYLOCALVLA = 18,        // Array whose size is only known at run time
    EXACTION_19 = 19,

    EXACTION_MASK = 0x1f,
    EXACTION_REGISTER = 0x20,      // The pointer is in a register instead of on the stack
    EXACTION_REGISTERCOND = 0x40,  // The condition is in a register
    EXACTION_ENDBIT = 0x80,

    EXACTION_NONE = 0xff
};

typedef struct ActionIterator {
    ExceptionInfo info;
    ThrowContext context;
} ActionIterator;

typedef struct ex_catchblock {
    char *catch_type;
    unsigned long catch_pcoffset;
    long cinfo_ref;
} ex_catchblock;

typedef struct ex_specification {
    unsigned long specs;
    unsigned long pcoffset;
    long cinfo_ref;
    char *spec;
} ex_specification;

typedef void (*DeleteFunc)(void *);
typedef void (*VTTDestructorFunc)(void *, void *);

#define READ_ADDRESS(p) ((void *)((p)[0] | ((p)[1] << 8) | ((p)[2] << 16) | ((p)[3] << 24)))

inline char *DecodeAddress(char *p, void **address)
{
    *address = READ_ADDRESS(p);
    return p + 4;
}

#define READ_ADDRESS_TO(address, p) (*(unsigned long *)&(address) = (p)[0] | ((p)[1] << 8) | ((p)[2] << 16) | ((p)[3] << 24))

#define LOCAL(context, type, offset)    (*(type *)((context)->FP + (offset)))
#define REGISTER(context, type, number) ((type)(context)->frame.GPR[number])

static ExceptionTableIndex *BinarySearch(ExceptionTableIndex *table, unsigned long count, char *address)
{
    long low = 0;
    long high = count - 1;

    while (low <= high) {
        long middle = (low + high) >> 1;
        ExceptionTableIndex *entry = &table[middle];

        if (address < entry->function) {
            high = middle - 1;
        } else if (address > entry->function + (entry->size & ~1)) {
            low = middle + 1;
        } else {
            return entry;
        }
    }
    return 0;
}

static void FindExceptionRecord(char *returnaddr, ExceptionInfo *info)
{
    ExceptionTableIndex *entry;
    unsigned long returnoffset, offset;
    unsigned long start, size, action;
    char *p;

    info->exception_record = 0;
    info->action_pointer = 0;

    if (!__FindExceptionTable(info, returnaddr)) {
        return;
    }
    entry = BinarySearch(info->table_start, info->table_end - info->table_start, returnaddr);
    if (entry == 0) {
        return;
    }
    info->exception_record = (entry->size & 1) ? (char *)&entry->exceptions : entry->exceptions;
    info->current_function = entry->function;

    returnoffset = returnaddr - entry->function;
    p = __SkipUnwindInfo(info->exception_record);
    offset = 0;
    for (;;) {
        p = __DecodeUnsignedNumber(p, &start);
        if (start == 0) {
            return;
        }
        p = __DecodeUnsignedNumber(p, &size);
        p = __DecodeUnsignedNumber(p, &action);
        offset += start;
        if (returnoffset < offset) {
            return;
        }
        offset += size;
        if (returnoffset <= offset) {
            break;
        }
    }
    info->action_pointer = info->exception_record + action;
}

static unsigned char CurrentAction(const ActionIterator *iter)
{
    return iter->info.action_pointer != 0 ? *iter->info.action_pointer & EXACTION_MASK : EXACTION_ENDOFLIST;
}

static unsigned char NextAction(ActionIterator *iter)
{
    char *p;
    unsigned char action;

    for (;;) {
        if (iter->info.action_pointer == 0 || (*iter->info.action_pointer & EXACTION_ENDBIT)) {
            FindExceptionRecord(__PopStackFrame(&iter->context, &iter->info), &iter->info);
            if (iter->info.exception_record == 0) {
                return EXACTION_NONE;
            }
            __SetupFrameInfo(&iter->context, &iter->info);
            if (iter->info.action_pointer == 0) {
                continue;
            }
        } else {
            p = iter->info.action_pointer;
            switch (*p & EXACTION_MASK) {
            case EXACTION_DESTROYLOCAL: {
                long local;
                p = __DecodeSignedNumber(p + 1, &local);
                iter->info.action_pointer = p + 4;
                break;
            }
            case EXACTION_DESTROYLOCALCOND: {
                long local, cond;
                p = __DecodeSignedNumber(p + 1, &cond);
                p = __DecodeSignedNumber(p, &local);
                iter->info.action_pointer = p + 4;
                break;
            }
            case EXACTION_DESTROYLOCALPOINTER: {
                long pointer;
                p = __DecodeSignedNumber(p + 1, &pointer);
                iter->info.action_pointer = p + 4;
                break;
            }
            case EXACTION_DESTROYLOCALARRAY: {
                unsigned long size, elements;
                long local;
                p = __DecodeSignedNumber(p + 1, &local);
                p = __DecodeUnsignedNumber(p, &elements);
                p = __DecodeUnsignedNumber(p, &size);
                iter->info.action_pointer = p + 4;
                break;
            }
            case EXACTION_DESTROYBASE: {
                long offset, pointer;
                p = __DecodeSignedNumber(p + 1, &pointer);
                p = __DecodeSignedNumber(p, &offset);
                iter->info.action_pointer = p + 4;
                break;
            }
            case EXACTION_DESTROYMEMBER: {
                long offset, pointer;
                p = __DecodeSignedNumber(p + 1, &pointer);
                p = __DecodeSignedNumber(p, &offset);
                iter->info.action_pointer = p + 4;
                break;
            }
            case EXACTION_DESTROYMEMBERCOND: {
                long offset, pointer, cond;
                p = __DecodeSignedNumber(p + 1, &cond);
                p = __DecodeSignedNumber(p, &pointer);
                p = __DecodeSignedNumber(p, &offset);
                iter->info.action_pointer = p + 4;
                break;
            }
            case EXACTION_DESTROYMEMBERARRAY: {
                unsigned long size, elements;
                long offset, pointer;
                p = __DecodeSignedNumber(p + 1, &pointer);
                p = __DecodeSignedNumber(p, &offset);
                p = __DecodeUnsignedNumber(p, &elements);
                p = __DecodeUnsignedNumber(p, &size);
                iter->info.action_pointer = p + 4;
                break;
            }
            case EXACTION_DELETEPOINTER: {
                long pointer;
                p = __DecodeSignedNumber(p + 1, &pointer);
                iter->info.action_pointer = p + 4;
                break;
            }
            case EXACTION_DELETEPOINTERCOND: {
                long pointer, cond;
                p = __DecodeSignedNumber(p + 1, &cond);
                p = __DecodeSignedNumber(p, &pointer);
                iter->info.action_pointer = p + 4;
                break;
            }
            case EXACTION_CATCHBLOCK: {
                long cinfo_ref;
                unsigned long pcoffset;
                p = __DecodeUnsignedNumber(p + 5, &pcoffset);
                p = __DecodeSignedNumber(p, &cinfo_ref);
                iter->info.action_pointer = p;
                break;
            }
            case EXACTION_ACTIVECATCHBLOCK: {
                long cinfo_ref;
                p = __DecodeSignedNumber(p + 1, &cinfo_ref);
                iter->info.action_pointer = p;
                break;
            }
            case EXACTION_SPECIFICATION: {
                long cinfo_ref;
                unsigned long pcoffset, specs;
                p = __DecodeUnsignedNumber(p + 1, &specs);
                p = __DecodeUnsignedNumber(p, &pcoffset);
                p = __DecodeSignedNumber(p, &cinfo_ref);
                iter->info.action_pointer = p + specs * 4;
                break;
            }
            case EXACTION_DESTROYVTTBASE: {
                char *vtt;
                long vtt_offset, offset, pointer;
                p = __DecodeSignedNumber(p + 1, &pointer);
                p = __DecodeSignedNumber(p, &offset);
                READ_ADDRESS_TO(vtt, p);
                p = __DecodeSignedNumber(p + 4, &vtt_offset);
                iter->info.action_pointer = p + 4;
                break;
            }
            case EXACTION_DESTROYVTTBASEPOINTER: {
                long offset2, offset, pointer2, pointer;
                p = __DecodeSignedNumber(p + 1, &pointer);
                p = __DecodeSignedNumber(p, &offset);
                p = __DecodeSignedNumber(p + 1, &pointer2);
                p = __DecodeSignedNumber(p, &offset2);
                iter->info.action_pointer = p + 4;
                break;
            }
            case EXACTION_DESTROYLOCALVLA: {
                unsigned long size;
                long pointer2, pointer;
                p = __DecodeSignedNumber(p + 1, &pointer);
                p = __DecodeSignedNumber(p + 1, &pointer2);
                p = __DecodeUnsignedNumber(p, &size);
                iter->info.action_pointer = p + 4;
                break;
            }
            case EXACTION_19: {
                long number;
                p = __DecodeSignedNumber(p + 1, &number);
                iter->info.action_pointer = p;
                break;
            }
            default:
                return EXACTION_NONE;
            }
        }

        action = *iter->info.action_pointer & EXACTION_MASK;
        while (action == EXACTION_BRANCH) {
            long target;
            __DecodeSignedNumber(iter->info.action_pointer + 1, &target);
            iter->info.action_pointer += target;
            action = *iter->info.action_pointer & EXACTION_MASK;
        }
        return action;
    }
}

static void UnwindStack(ThrowContext *context, ExceptionInfo *info, char *catcher)
{
    unsigned char action;
    char *p;

#pragma exception_terminate

    for (;;) {
        if (info->action_pointer == 0) {
            FindExceptionRecord(__PopStackFrame(context, info), info);
            if (info->exception_record == 0) {
                std::terminate();
            }
            __SetupFrameInfo(context, info);
            if (info->action_pointer == 0) {
                continue;
            }
        }

        p = info->action_pointer;
        action = *p;
        switch (action & EXACTION_MASK) {
        case EXACTION_BRANCH: {
            long target;
            __DecodeSignedNumber(p + 1, &target);
            info->action_pointer += target;
            break;
        }
        case EXACTION_DESTROYLOCAL: {
            long local;
            void *dtor;
            p = __DecodeSignedNumber(p + 1, &local);
            dtor = READ_ADDRESS(p);
            DTORCALL_COMPLETE(dtor, context->FP + local);
            info->action_pointer = p + 4;
            break;
        }
        case EXACTION_DESTROYLOCALCOND: {
            int cond_in_register = *info->action_pointer & EXACTION_REGISTERCOND;
            long local, cond;
            void *dtor;
            p = __DecodeSignedNumber(p + 1, &cond);
            p = __DecodeSignedNumber(p, &local);
            p = DecodeAddress(p, &dtor);
            if (cond_in_register ? REGISTER(context, unsigned char, cond) : LOCAL(context, unsigned char, cond)) {
                DTORCALL_COMPLETE(dtor, context->FP + local);
            }
            info->action_pointer = p;
            break;
        }
        case EXACTION_DESTROYLOCALPOINTER: {
            int in_register = *info->action_pointer & EXACTION_REGISTER;
            long pointer;
            void *dtor;
            p = __DecodeSignedNumber(p + 1, &pointer);
            p = DecodeAddress(p, &dtor);
            DTORCALL_COMPLETE(dtor, in_register ? REGISTER(context, void *, pointer) : LOCAL(context, void *, pointer));
            info->action_pointer = p;
            break;
        }
        case EXACTION_DESTROYLOCALARRAY: {
            unsigned long size, elements;
            long local;
            char *object;
            void *dtor;
            unsigned long n;
            p = __DecodeSignedNumber(p + 1, &local);
            p = __DecodeUnsignedNumber(p, &elements);
            p = __DecodeUnsignedNumber(p, &size);
            p = DecodeAddress(p, &dtor);
            object = context->FP + local;
            n = elements;
            for (object += n * size; n > 0; n--) {
                object -= size;
                DTORCALL_COMPLETE(dtor, object);
            }
            info->action_pointer = p;
            break;
        }
        case EXACTION_DESTROYBASE: {
            int in_register = *info->action_pointer & EXACTION_REGISTER;
            long offset, pointer;
            char *object;
            void *dtor;
            p = __DecodeSignedNumber(p + 1, &pointer);
            p = __DecodeSignedNumber(p, &offset);
            p = DecodeAddress(p, &dtor);
            object = in_register ? REGISTER(context, char *, pointer) : LOCAL(context, char *, pointer);
            DTORCALL_PARTIAL(dtor, object + offset);
            info->action_pointer = p;
            break;
        }
        case EXACTION_DESTROYMEMBER: {
            int in_register = *info->action_pointer & EXACTION_REGISTER;
            long offset, pointer;
            char *object;
            void *dtor;
            p = __DecodeSignedNumber(p + 1, &pointer);
            p = __DecodeSignedNumber(p, &offset);
            p = DecodeAddress(p, &dtor);
            object = in_register ? REGISTER(context, char *, pointer) : LOCAL(context, char *, pointer);
            DTORCALL_COMPLETE(dtor, object + offset);
            info->action_pointer = p;
            break;
        }
        case EXACTION_DESTROYMEMBERCOND: {
            int in_register = *info->action_pointer & EXACTION_REGISTER;
            long offset, pointer, cond;
            void *dtor;
            p = __DecodeSignedNumber(p + 1, &cond);
            p = __DecodeSignedNumber(p, &pointer);
            p = __DecodeSignedNumber(p, &offset);
            p = DecodeAddress(p, &dtor);
            if ((action & EXACTION_REGISTERCOND) ? REGISTER(context, short, cond) : LOCAL(context, short, cond)) {
                char *object = in_register ? REGISTER(context, char *, pointer) : LOCAL(context, char *, pointer);
                DTORCALL_COMPLETE(dtor, object + offset);
            }
            info->action_pointer = p;
            break;
        }
        case EXACTION_DESTROYMEMBERARRAY: {
            int in_register = *info->action_pointer & EXACTION_REGISTER;
            unsigned long size, elements;
            long offset, pointer;
            char *object;
            void *dtor;
            unsigned long n;
            p = __DecodeSignedNumber(p + 1, &pointer);
            p = __DecodeSignedNumber(p, &offset);
            p = __DecodeUnsignedNumber(p, &elements);
            p = __DecodeUnsignedNumber(p, &size);
            p = DecodeAddress(p, &dtor);
            if (in_register) {
                object = REGISTER(context, char *, pointer) + offset;
            } else {
                object = LOCAL(context, char *, pointer) + offset;
            }
            n = elements;
            for (object += n * size; n > 0; n--) {
                object -= size;
                DTORCALL_COMPLETE(dtor, object);
            }
            info->action_pointer = p;
            break;
        }
        case EXACTION_DELETEPOINTER: {
            int in_register = *info->action_pointer & EXACTION_REGISTER;
            long pointer;
            void *deletefunc;
            p = __DecodeSignedNumber(p + 1, &pointer);
            p = DecodeAddress(p, &deletefunc);
            ((DeleteFunc)deletefunc)(in_register ? REGISTER(context, void *, pointer) : LOCAL(context, void *, pointer));
            info->action_pointer = p;
            break;
        }
        case EXACTION_DELETEPOINTERCOND: {
            int in_register = *info->action_pointer & EXACTION_REGISTER;
            long pointer, cond;
            void *deletefunc;
            p = __DecodeSignedNumber(p + 1, &cond);
            p = __DecodeSignedNumber(p, &pointer);
            p = DecodeAddress(p, &deletefunc);
            if ((action & EXACTION_REGISTERCOND) ? REGISTER(context, unsigned char, cond) : LOCAL(context, unsigned char, cond)) {
                ((DeleteFunc)deletefunc)(in_register ? REGISTER(context, void *, pointer) : LOCAL(context, void *, pointer));
            }
            info->action_pointer = p;
            break;
        }
        case EXACTION_CATCHBLOCK: {
            long cinfo_ref;
            unsigned long pcoffset;
            if (catcher == p) {
                return;
            }
            p = __DecodeUnsignedNumber(p + 5, &pcoffset);
            p = __DecodeSignedNumber(p, &cinfo_ref);
            info->action_pointer = p;
            break;
        }
        case EXACTION_ACTIVECATCHBLOCK: {
            long cinfo_ref;
            CatchInfo *catchinfo;
            p = __DecodeSignedNumber(p + 1, &cinfo_ref);
            catchinfo = (CatchInfo *)(context->FP + cinfo_ref);
            if (catchinfo->dtor != 0) {
                if (context->location == catchinfo->location) {
                    context->dtor = catchinfo->dtor;
                } else {
                    DTORCALL_COMPLETE(catchinfo->dtor, catchinfo->location);
                }
            }
            info->action_pointer = p;
            break;
        }
        case EXACTION_SPECIFICATION: {
            long cinfo_ref;
            unsigned long pcoffset, specs;
            if (catcher == p) {
                return;
            }
            p = __DecodeUnsignedNumber(p + 1, &specs);
            p = __DecodeUnsignedNumber(p, &pcoffset);
            p = __DecodeSignedNumber(p, &cinfo_ref);
            info->action_pointer = p + specs * 4;
            break;
        }
        case EXACTION_DESTROYVTTBASE: {
            int in_register = *info->action_pointer & EXACTION_REGISTER;
            char *vtt;
            long vtt_offset, offset, pointer;
            char *object;
            void *dtor;
            p = __DecodeSignedNumber(p + 1, &pointer);
            p = __DecodeSignedNumber(p, &offset);
            READ_ADDRESS_TO(vtt, p);
            p = __DecodeSignedNumber(p + 4, &vtt_offset);
            p = DecodeAddress(p, &dtor);
            object = in_register ? REGISTER(context, char *, pointer) : LOCAL(context, char *, pointer);
            ((VTTDestructorFunc)dtor)(object + offset, vtt + vtt_offset);
            info->action_pointer = p;
            break;
        }
        case EXACTION_DESTROYVTTBASEPOINTER: {
            int vtt_in_register;
            int in_register = *info->action_pointer & EXACTION_REGISTER;
            long vtt_offset, offset, vtt_pointer, pointer;
            char *object;
            void *dtor;
            char *vtt;
            p = __DecodeSignedNumber(p + 1, &pointer);
            p = __DecodeSignedNumber(p, &offset);
            vtt_in_register = *p++ & EXACTION_REGISTER;
            p = __DecodeSignedNumber(p, &vtt_pointer);
            p = __DecodeSignedNumber(p, &vtt_offset);
            p = DecodeAddress(p, &dtor);
            object = in_register ? REGISTER(context, char *, pointer) : LOCAL(context, char *, pointer);
            vtt = vtt_in_register ? REGISTER(context, char *, vtt_pointer) : LOCAL(context, char *, vtt_pointer);
            ((VTTDestructorFunc)dtor)(object + offset, vtt + vtt_offset);
            info->action_pointer = p;
            break;
        }
        case EXACTION_DESTROYLOCALVLA: {
            int in_register = *info->action_pointer & EXACTION_REGISTER;
            unsigned long element_size;
            long size_pointer, pointer;
            int size_in_register;
            char *object;
            void *dtor;
            unsigned long size, n;
            p = __DecodeSignedNumber(p + 1, &pointer);
            size_in_register = *p++ & EXACTION_REGISTER;
            p = __DecodeSignedNumber(p, &size_pointer);
            p = __DecodeUnsignedNumber(p, &element_size);
            p = DecodeAddress(p, &dtor);
            if (in_register) {
                object = REGISTER(context, char *, pointer);
            } else {
                object = LOCAL(context, char *, pointer);
            }
            size = size_in_register ? REGISTER(context, unsigned long, size_pointer) : LOCAL(context, unsigned long, size_pointer);
            object += size;
            for (n = size / element_size; n > 0; n--) {
                object -= element_size;
                DTORCALL_COMPLETE(dtor, object);
            }
            info->action_pointer = p;
            break;
        }
        case EXACTION_19: {
            long number;
            info->action_pointer = __DecodeSignedNumber(p + 1, &number);
            break;
        }
        default:
            std::terminate();
            break;
        }

        if (action & EXACTION_ENDBIT) {
            info->action_pointer = 0;
        }
    }
}

// Finds the exception that a "throw;" without an operand throws again
static CatchInfo *FindMostRecentException(ThrowContext *context, ExceptionInfo *info)
{
    ActionIterator iter;
    unsigned char action;
    long cinfo_ref;
    CatchInfo *catchinfo;

    iter.info = *info;
    iter.context = *context;

    for (action = CurrentAction(&iter);; action = NextAction(&iter)) {
        switch (action) {
        case EXACTION_ACTIVECATCHBLOCK:
            break;
        case EXACTION_ENDOFLIST:
        case EXACTION_DESTROYLOCAL:
        case EXACTION_DESTROYLOCALCOND:
        case EXACTION_DESTROYLOCALPOINTER:
        case EXACTION_DESTROYLOCALARRAY:
        case EXACTION_DESTROYBASE:
        case EXACTION_DESTROYMEMBER:
        case EXACTION_DESTROYMEMBERCOND:
        case EXACTION_DESTROYMEMBERARRAY:
        case EXACTION_DELETEPOINTER:
        case EXACTION_DELETEPOINTERCOND:
        case EXACTION_CATCHBLOCK:
        case EXACTION_SPECIFICATION:
        case EXACTION_DESTROYVTTBASE:
        case EXACTION_DESTROYVTTBASEPOINTER:
        case EXACTION_DESTROYLOCALVLA:
            continue;
        default:
            return 0;
        }
        break;
    }

    __DecodeSignedNumber(iter.info.action_pointer + 1, &cinfo_ref);
    catchinfo = (CatchInfo *)(iter.context.FP + cinfo_ref);
    context->throwtype = (char *)catchinfo->typeinfo;
    context->location = catchinfo->location;
    context->dtor = 0;
    context->catchinfo = catchinfo;
    return catchinfo;
}

static int IsInSpecification(char *extype, ex_specification *spec)
{
    char *type;
    long offset;
    char *p = spec->spec;
    unsigned long i;

    for (i = 0; i < spec->specs; i++) {
        READ_ADDRESS_TO(type, p);
        if (__throw_catch_compare(extype, type, &offset)) {
            return true;
        }
        p += 4;
    }
    return false;
}

static void HandleUnexpected(ThrowContext *context, ExceptionInfo *info, ex_specification *unexp, char *catcher)
{
    CatchInfo *catchinfo;

#pragma exception_terminate

    UnwindStack(context, info, catcher);

    catchinfo = (CatchInfo *)(context->FP + unexp->cinfo_ref);
    catchinfo->location = context->location;
    catchinfo->typeinfo = context->throwtype;
    catchinfo->dtor = context->dtor;
    catchinfo->stacktop = catcher;
    __TransferControl(context, info, info->current_function + unexp->pcoffset);
}

static char *FindExceptionHandler(ThrowContext *context, ExceptionInfo *info, long *offset)
{
    ActionIterator iter;
    unsigned char action;
    ex_catchblock catchblock;
    ex_specification specification;
    char *p;

    iter.info = *info;
    iter.context = *context;

    for (action = CurrentAction(&iter);; action = NextAction(&iter)) {
        switch (action) {
        case EXACTION_CATCHBLOCK:
            p = iter.info.action_pointer;
            catchblock.catch_type = (char *)READ_ADDRESS(p + 1);
            p = __DecodeUnsignedNumber(p + 5, &catchblock.catch_pcoffset);
            __DecodeSignedNumber(p, &catchblock.cinfo_ref);
            if (!__throw_catch_compare(context->throwtype, catchblock.catch_type, offset)) {
                continue;
            }
            break;
        case EXACTION_SPECIFICATION:
            p = __DecodeUnsignedNumber(iter.info.action_pointer + 1, &specification.specs);
            p = __DecodeUnsignedNumber(p, &specification.pcoffset);
            specification.spec = __DecodeSignedNumber(p, &specification.cinfo_ref);
            if (!IsInSpecification(context->throwtype, &specification)) {
                HandleUnexpected(context, info, &specification, iter.info.action_pointer);
            }
            continue;
        case EXACTION_ENDOFLIST:
        case EXACTION_DESTROYLOCAL:
        case EXACTION_DESTROYLOCALCOND:
        case EXACTION_DESTROYLOCALPOINTER:
        case EXACTION_DESTROYLOCALARRAY:
        case EXACTION_DESTROYBASE:
        case EXACTION_DESTROYMEMBER:
        case EXACTION_DESTROYMEMBERCOND:
        case EXACTION_DESTROYMEMBERARRAY:
        case EXACTION_DELETEPOINTER:
        case EXACTION_DELETEPOINTERCOND:
        case EXACTION_ACTIVECATCHBLOCK:
        case EXACTION_DESTROYVTTBASE:
        case EXACTION_DESTROYVTTBASEPOINTER:
        case EXACTION_DESTROYLOCALVLA:
        case EXACTION_19:
            continue;
        case EXACTION_TERMINATE:
        default:
            std::terminate();
            break;
        }
        break;
    }
    return iter.info.action_pointer;
}

static void SetupCatchInfo(ThrowContext *context, long cinfo_ref, long offset)
{
    CatchInfo *catchinfo = (CatchInfo *)(context->FP + cinfo_ref);

    catchinfo->location = context->location;
    catchinfo->typeinfo = context->throwtype;
    catchinfo->dtor = context->dtor;
    if (*context->throwtype == '*') {
        catchinfo->sublocation = &catchinfo->pointercopy;
        catchinfo->pointercopy = *(long *)context->location + offset;
    } else {
        catchinfo->sublocation = (char *)context->location + offset;
    }
}

void __ThrowHandler(ThrowContext *context)
{
    ExceptionInfo info;
    ex_catchblock catchblock;
    long offset;
    char *handler;
    char *p;

    FindExceptionRecord(context->returnaddr, &info);
    if (info.exception_record == 0) {
        std::terminate();
    }
    __SetupFrameInfo(context, &info);

    if (context->throwtype != 0) {
        context->catchinfo = 0;
    } else {
        context->catchinfo = FindMostRecentException(context, &info);
        if (context->catchinfo == 0) {
            std::terminate();
        }
    }

    handler = FindExceptionHandler(context, &info, &offset);
    catchblock.catch_type = (char *)READ_ADDRESS(handler + 1);
    p = __DecodeUnsignedNumber(handler + 5, &catchblock.catch_pcoffset);
    __DecodeSignedNumber(p, &catchblock.cinfo_ref);

    UnwindStack(context, &info, handler);
    SetupCatchInfo(context, catchblock.cinfo_ref, offset);
    __TransferControl(context, &info, info.current_function + catchblock.catch_pcoffset);
}

void __end__catch(CatchInfo *catchinfo)
{
    if (catchinfo->location != 0 && catchinfo->dtor != 0) {
        DTORCALL_COMPLETE(catchinfo->dtor, catchinfo->location);
    }
}
