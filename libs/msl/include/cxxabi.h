#ifndef _CXXABI_H
#define _CXXABI_H

#include <stddef.h>
#include <typeinfo>

namespace __cxxabiv1 {

class __class_type_info : public std::type_info {
public:
    virtual ~__class_type_info();
};

class __si_class_type_info : public __class_type_info {
public:
    virtual ~__si_class_type_info();

    const __class_type_info *__base_type;
};

struct __base_class_type_info {
    const __class_type_info *__base_type;
    long __offset_flags;

    enum { __virtual_mask = 1, __public_mask = 2, __offset_shift = 8 };
};

class __vmi_class_type_info : public __class_type_info {
public:
    virtual ~__vmi_class_type_info();

    int __flags;
    int __base_count;
    __base_class_type_info __base_info[1];
};

extern "C" {

typedef void (*__cxa_cdtor)(void *);

void __cxa_bad_typeid();
void *__dynamic_cast(const void *object, const std::type_info *src, const std::type_info *dst, long hint);
void *__cxa_vec_newinit(void *block, size_t count, size_t size, size_t padding, __cxa_cdtor ctor, __cxa_cdtor dtor);
void __cxa_vec_ctor(void *array, size_t count, size_t size, __cxa_cdtor ctor, __cxa_cdtor dtor);
void __cxa_vec_dtor(void *array, size_t count, size_t size, __cxa_cdtor dtor);
void __cxa_vec_cleanup(void *array, size_t count, size_t size, __cxa_cdtor dtor);
void __cxa_vec_delete(void *array, size_t size, size_t padding, __cxa_cdtor dtor);

}

} // namespace __cxxabiv1

#endif
