#pragma once

#include "System/cTask.hpp"

class cTaskList : public cTask {
public:
    /* 10 */ cTask *mHead;
    /* 14 */ cTask **mTailLink;
    /* 18 */

    cTaskList() :
        mHead(NULL),
        mTailLink(&mHead) {}

    virtual bool Update();
    void Append(cTask *task);
    void Remove(cTask *task);
};
