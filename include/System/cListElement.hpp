#pragma once

class cListElement {
public:
    /* 00 (vtable) */
    /* 04 */ cListElement *mPrev;
    /* 08 */ cListElement *mNext;
    /* 0C */

    cListElement();
    virtual ~cListElement();

    void Unlink();
    void InsertBefore(cListElement *element);
    void InsertAfter(cListElement *element);
};
