// Construction and destruction of arrays

#include <cxxabi.h>
#include <exception>

namespace __cxxabiv1 {

// Destroys the elements from first up to last, starting with the last one
static void __destroy_elements(char *first, char *last, size_t size, __cxa_cdtor dtor)
{
    try {
        while (last > first) {
            last -= size;
            dtor(last);
        }
    } catch (...) {
        std::terminate();
    }
}

void *__cxa_vec_newinit(void *block, size_t count, size_t size, size_t padding, __cxa_cdtor ctor, __cxa_cdtor dtor)
{
    if (padding != 0) {
        size_t *array = (size_t *)((char *)block + padding);

        array[-1] = count;
        if (padding >= 2 * sizeof(size_t)) {
            array[-2] = size;
        }
    }
    if (ctor != 0) {
        char *p = (char *)block + padding;

        if (dtor != 0) {
            try {
                for (; count > 0; count--) {
                    ctor(p);
                    p += size;
                }
            } catch (...) {
                __destroy_elements((char *)block + padding, p, size, dtor);
                throw;
            }
        } else {
            for (; count > 0; count--) {
                ctor(p);
                p += size;
            }
        }
    }
    return (char *)block + padding;
}

void __cxa_vec_ctor(void *array, size_t count, size_t size, __cxa_cdtor ctor, __cxa_cdtor dtor)
{
    if (ctor != 0) {
        if (dtor != 0) {
            char *p = (char *)array;

            try {
                for (; count > 0; count--) {
                    ctor(p);
                    p += size;
                }
            } catch (...) {
                __destroy_elements((char *)array, p, size, dtor);
                throw;
            }
        } else {
            char *p = (char *)array;

            for (; count > 0; count--) {
                ctor(p);
                p += size;
            }
        }
    }
}

void __cxa_vec_dtor(void *array, size_t count, size_t size, __cxa_cdtor dtor)
{
    if (dtor != 0) {
        char *p = (char *)array + count * size;

        try {
            for (; count > 0; count--) {
                p -= size;
                dtor(p);
            }
        } catch (...) {
            try {
                while (--count > 0) {
                    p -= size;
                    dtor(p);
                }
            } catch (...) {
                std::terminate();
            }
            throw;
        }
    }
}

void __cxa_vec_cleanup(void *array, size_t count, size_t size, __cxa_cdtor dtor)
{
    if (dtor != 0) {
        char *p = (char *)array + count * size;

        try {
            for (; count > 0; count--) {
                p -= size;
                dtor(p);
            }
        } catch (...) {
            std::terminate();
        }
    }
}

void __cxa_vec_delete(void *array, size_t size, size_t padding, __cxa_cdtor dtor)
{
    if (array != 0) {
        if (dtor != 0) {
            __cxa_vec_dtor(array, ((size_t *)array)[-1], size, dtor);
        }
        ::operator delete[]((char *)array - padding);
    }
}

} // namespace __cxxabiv1
