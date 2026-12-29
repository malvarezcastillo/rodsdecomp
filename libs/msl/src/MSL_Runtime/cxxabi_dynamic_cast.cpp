#include <cxxabi.h>
#include <string.h>

namespace __cxxabiv1 {

struct __vtable_prefix {
    long offset_to_top;
    const std::type_info *type;
};

extern "C" __vtable_prefix _ZTVN10__cxxabiv121__vmi_class_type_infoE;
extern "C" __vtable_prefix _ZTVN10__cxxabiv120__si_class_type_infoE;

struct __dynamic_cast_info {
    const void *src_object;
    const std::type_info *src;
    const std::type_info *dst;
    const char *other_dst;        // An object of the target type, not necessarily one that contains the source
    bool other_dst_is_public;
    bool other_dst_is_ambiguous;
    bool src_is_public;
    const char *containing_dst;   // The object of the target type that contains the source
    bool containing_dst_is_public;
    bool containing_dst_is_ambiguous;
    const char *current_dst;      // State of the search: object of the target type that is being searched
    bool public_from_dst;
    bool public_from_whole;
};

static inline const __vtable_prefix *__get_vtable_prefix(const void *object)
{
    return *(const __vtable_prefix *const *)object - 1;
}

static inline bool __is_same_vtable(const __vtable_prefix *a, const __vtable_prefix *b)
{
    if (a == b) {
        return true;
    }
    if (a != 0) {
        const std::type_info *a_type = a->type;
        const std::type_info *b_type = b->type;

        if (a_type != 0) {
            return strcmp(a_type->name(), b_type->name()) == 0;
        }
    }
    return false;
}

static void __search_base_classes(const char *object, const std::type_info *type, __dynamic_cast_info *info)
{
    const char *current_dst;
    bool public_from_dst;
    bool public_from_whole;

    if (info->src_object == object && *info->src == *type) {
        if (info->public_from_whole) {
            info->src_is_public = true;
        }
        if (info->current_dst != 0) {
            if (info->containing_dst == 0) {
                info->containing_dst = info->current_dst;
            } else if (info->containing_dst != info->current_dst) {
                info->containing_dst_is_ambiguous = true;
            }
            if (info->public_from_dst) {
                info->containing_dst_is_public = true;
            }
        }
        return;
    }

    current_dst = info->current_dst;
    public_from_dst = info->public_from_dst;
    public_from_whole = info->public_from_whole;

    if (*info->dst == *type) {
        if (info->other_dst == 0) {
            info->other_dst = object;
        } else if (info->other_dst != object) {
            info->other_dst_is_ambiguous = true;
        }
        if (info->public_from_whole) {
            info->other_dst_is_public = true;
        }
        info->current_dst = object;
        info->public_from_dst = true;
    }

    const __vtable_prefix *prefix = __get_vtable_prefix(type);

    if (__is_same_vtable(prefix, &_ZTVN10__cxxabiv121__vmi_class_type_infoE)) {
        const __vmi_class_type_info *vmi = (const __vmi_class_type_info *)type;
        int i;
        int count = vmi->__base_count;
        bool dst_public = info->public_from_dst;
        bool whole_public = info->public_from_whole;

        for (i = 0; i < count; i++) {
            const __base_class_type_info *base = &vmi->__base_info[i];
            const char *subobject;

            if (!(base->__offset_flags & __base_class_type_info::__public_mask)) {
                info->public_from_dst = false;
                info->public_from_whole = false;
            }
            if (base->__offset_flags & __base_class_type_info::__virtual_mask) {
                subobject = object + *(const long *)(*(const char *const *)object + (base->__offset_flags >> __base_class_type_info::__offset_shift));
            } else {
                subobject = object + (base->__offset_flags >> __base_class_type_info::__offset_shift);
            }
            __search_base_classes(subobject, base->__base_type, info);
            info->public_from_dst = dst_public;
            info->public_from_whole = whole_public;
        }
    } else if (__is_same_vtable(prefix, &_ZTVN10__cxxabiv120__si_class_type_infoE)) {
        __search_base_classes(object, ((const __si_class_type_info *)type)->__base_type, info);
    }

    info->current_dst = current_dst;
    info->public_from_dst = public_from_dst;
    info->public_from_whole = public_from_whole;
}

void *__dynamic_cast(const void *object, const std::type_info *src, const std::type_info *dst, long hint)
{
    const __vtable_prefix *prefix = __get_vtable_prefix(object);
    __dynamic_cast_info info;

    if (prefix->type == 0) {
        return 0;
    }

    info.src_object = object;
    info.src = src;
    info.dst = dst;
    info.other_dst = 0;
    info.other_dst_is_public = false;
    info.other_dst_is_ambiguous = false;
    info.src_is_public = false;
    info.containing_dst = 0;
    info.containing_dst_is_public = false;
    info.containing_dst_is_ambiguous = false;
    info.current_dst = 0;
    info.public_from_dst = false;
    info.public_from_whole = true;

    __search_base_classes((const char *)object + prefix->offset_to_top, prefix->type, &info);

    if (info.containing_dst != 0 && info.containing_dst_is_public && !info.containing_dst_is_ambiguous) {
        return (void *)info.containing_dst;
    }
    if (info.other_dst != 0 && info.other_dst_is_public && info.src_is_public && !info.other_dst_is_ambiguous) {
        return (void *)info.other_dst;
    }
    return 0;
}

} // namespace __cxxabiv1
