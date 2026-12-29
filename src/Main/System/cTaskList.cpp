#include "System/cTaskList.hpp"

// An array deletion makes the compiler emit the complete destructor before cBuffer.
// The vtable in cTask.cpp keeps the destructor and the linker discards this wrapper.
void DeleteTaskLists(cTaskList *lists) {
    delete[] lists;
}
