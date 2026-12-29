#include "053_FieldMenu/cFieldMenu.hpp"
#include <typeinfo>

// MenuManager uses this type in main before the overlays do. The linker drops this accessor.
const std::type_info &GetFieldMenuType() {
    return typeid(cFieldMenu);
}
