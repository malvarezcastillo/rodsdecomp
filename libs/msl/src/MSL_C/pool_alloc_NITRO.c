#include <ansi_params.h>
#include <nitro/os/common/arena.h>
#include <nitro/os/common/alloc.h>
#include <pool_alloc.h>
#include <stdlib.h>

void * _MSL_CDECL __sys_alloc (size_t size)
{
    return (OS_AllocFromHeap(OS_ARENA_MAIN, OS_CURRENT_HEAP_HANDLE, size));
}

void _MSL_CDECL __sys_free (void * ptr)
{
    OS_FreeToHeap(OS_ARENA_MAIN, OS_CURRENT_HEAP_HANDLE, ptr);
}
