#include "Scene/cBase3DScene.hpp"
#include <typeinfo>

// Emit the shared RTTI in main until cBase3DScene.cpp supplies it. The linker drops this accessor.
const std::type_info &GetBase3DSceneType() {
    return typeid(cBase3DScene);
}
