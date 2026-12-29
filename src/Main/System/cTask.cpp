#include "System/cTaskList.hpp"

cTask::~cTask() {
    this->Unlink();
}

bool cTask::IsLinked() const {
    return mList != NULL;
}

void cTask::Unlink() {
    if (this->IsLinked()) {
        mList->Remove(this);
    }
}

bool cTaskList::Update() {
    cTask *task = mHead;
    while (task) {
        cTask *current = task;
        task           = task->mNext;
        if (!current->Update()) {
            this->Remove(current);
        }
    }
    return mHead != NULL;
}

void cTaskList::Append(cTask *task) {
    *mTailLink      = task;
    task->mPrevLink = mTailLink;
    mTailLink       = &task->mNext;
    task->mList     = this;
}

void cTaskList::Remove(cTask *task) {
    if (task->mList != this) {
        return;
    }
    *task->mPrevLink = task->mNext;
    if (task->mNext) {
        task->mNext->mPrevLink = task->mPrevLink;
    } else {
        mTailLink = task->mPrevLink;
    }
    task->mList     = NULL;
    task->mPrevLink = NULL;
    task->mNext     = NULL;
}
