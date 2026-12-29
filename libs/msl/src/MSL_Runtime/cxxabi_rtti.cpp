#include <cxxabi.h>
#include <exception>
#include <string.h>

namespace std {

class bad_typeid : public exception {
public:
    bad_typeid() {}
    virtual ~bad_typeid() {}
    virtual const char *what() const { return "bad_typeid"; }
};

} // namespace std

std::type_info::~type_info()
{
}

bool std::type_info::operator==(const type_info &other) const
{
    return this == &other || strcmp(__name, other.__name) == 0;
}

namespace __cxxabiv1 {

__class_type_info::~__class_type_info()
{
}

__si_class_type_info::~__si_class_type_info()
{
}

__vmi_class_type_info::~__vmi_class_type_info()
{
}

void __cxa_bad_typeid()
{
    throw std::bad_typeid();
}

} // namespace __cxxabiv1
