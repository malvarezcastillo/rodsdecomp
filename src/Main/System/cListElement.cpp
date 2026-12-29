#include "System/cListElement.hpp"

#include <stddef.h>

cListElement::cListElement() :
    mPrev(NULL),
    mNext(NULL) {}

cListElement::~cListElement() {
    this->Unlink();
}

void cListElement::Unlink() {
    if (mPrev) {
        mPrev->mNext = mNext;
    }
    if (mNext) {
        mNext->mPrev = mPrev;
    }
    mPrev = NULL;
    mNext = NULL;
}

void cListElement::InsertBefore(cListElement *element) {
    if (mPrev) {
        mPrev->mNext = element;
    }
    element->mPrev = mPrev;
    element->mNext = this;
    mPrev          = element;
}

void cListElement::InsertAfter(cListElement *element) {
    if (mNext) {
        mNext->mPrev = element;
    }
    element->mPrev = this;
    element->mNext = mNext;
    mNext          = element;
}
