#include "Scene/cBaseScene.hpp"
#include <typeinfo>

// Emit the shared RTTI in main until cBaseScene.cpp supplies it. The linker drops this accessor.
const std::type_info &GetBaseSceneType() {
    return typeid(cBaseScene);
}
