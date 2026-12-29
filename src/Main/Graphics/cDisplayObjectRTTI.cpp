#include "Graphics/cDisplayCellAnim.hpp"
#include "Graphics/cDisplayRenderObj.hpp"
#include <typeinfo>

// Emit the shared display RTTI in main until cDisplayObject.cpp supplies it. The linker drops this table.
extern const std::type_info *const gDisplayTypes[] = {
    &typeid(cDisplayDirect),
    &typeid(cDisplayRenderObj),
    &typeid(cDisplayCellAnim),
};
