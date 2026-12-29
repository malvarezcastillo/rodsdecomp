#include "Character/cAction.hpp"
#include <typeinfo>

// Emit the shared RTTI until cCharacter.cpp supplies it. The linker drops this accessor.
const std::type_info &GetCell3DCharacterType() {
    return typeid(cCell3DCharacter);
}
