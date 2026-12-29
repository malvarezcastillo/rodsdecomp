#include "Character/cAction.hpp"
#include <typeinfo>

// The first copy of cAction's RTTI belongs to cCharacterManager.cpp.
const std::type_info &GetActionType() {
    return typeid(cAction);
}
