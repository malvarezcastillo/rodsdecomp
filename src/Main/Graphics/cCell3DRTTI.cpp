#include "Graphics/cCell3D.hpp"
#include <typeinfo>

// Emit the shared RTTI in main until cCell3D.cpp owns it. The linker drops this table.
extern const std::type_info *const gCellTypes[] = {
    &typeid(cCell3D),
    &typeid(cBuffer),
};
