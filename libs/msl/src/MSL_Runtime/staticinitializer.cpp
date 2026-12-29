#include <MWException.h>

typedef void (*StaticInitializer)(void);

// Defined by the linker: list of the static initializers of all files, which ends with a null pointer
extern "C" StaticInitializer ARM9_CTOR_START[];

DestructorChain *__global_destructor_chain;

void __call_static_initializers(void)
{
    StaticInitializer *p = ARM9_CTOR_START;

    while (p != 0 && *p != 0) {
        (*p)();
        p++;
    }
}

void __destroy_global_chain(void)
{
    DestructorChain *iter;

    while ((iter = __global_destructor_chain) != 0) {
        __global_destructor_chain = iter->next;
        DTORCALL_COMPLETE(iter->destructor, iter->object);
    }
}
