#pragma once

#include <stddef.h>

class cTaskList;

class cTask {
public:
    /* 00 (vtable) */
    /* 04 */ cTaskList *mList;
    /* 08 */ cTask **mPrevLink;
    /* 0C */ cTask *mNext;
    /* 10 */

    cTask() :
        mList(NULL),
        mPrevLink(NULL),
        mNext(NULL) {}

    // The list removes tasks whose update returns false.
    virtual bool Update() = 0;
    virtual ~cTask();

    bool IsLinked() const;
    void Unlink();
};
