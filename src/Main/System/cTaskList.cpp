#include "System/cTaskList.hpp"

// Fake match: a direct call inlines the complete destructor. Array deletion emits it before cBuffer.
// The vtable in cTask.cpp keeps the destructor and the linker discards this wrapper.
void DeleteTaskLists(cTaskList *lists) {
    delete[] lists;
}
