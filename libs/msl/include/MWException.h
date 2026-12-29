#ifndef _MWEXCEPTION_H
#define _MWEXCEPTION_H

// Destructors get a second argument that says which parts of the object they destroy
#define DTORCALL_COMPLETE(dtor, object) (((void (*)(void *, int))(dtor))((object), -1))
#define DTORCALL_PARTIAL(dtor, object)  (((void (*)(void *, int))(dtor))((object), 0))

typedef struct CatchInfo {
    void *location;
    void *typeinfo;
    void *dtor;
    void *sublocation;
    long pointercopy;
    void *stacktop;
} CatchInfo;

typedef struct DestructorChain {
    struct DestructorChain *next;
    void *destructor;
    void *object;
} DestructorChain;

#ifdef __cplusplus
extern "C" {
#endif

extern DestructorChain *__global_destructor_chain;

void __call_static_initializers(void);
void __destroy_global_chain(void);
void *__register_global_object(void *object, void *destructor, void *regmem);

void __throw(const char *throwtype, void *location, void *dtor);
void __rethrow(void);
void __end__catch(CatchInfo *catchinfo);
char __throw_catch_compare(const char *throwtype, const char *catchtype, long *offset_result);

#ifdef __cplusplus
}
#endif

#endif
