#include "Menu/MenuMotion.hpp"
#include "System/cTaskManager.hpp"
#include <stdlib.h>

#pragma thumb on

MenuMotion::MenuMotion() {
    this->Clear();
}

MenuMotion::~MenuMotion() {}

void MenuMotion::Clear() {
    for (s32 i = 0; i < 40; ++i) {
        this->ClearSlot(i);
    }
}

void MenuMotion::ClearSlot(s16 slot) {
    Slot *motion      = &mSlots[slot];
    motion->x         = 0;
    motion->y         = 0;
    motion->targetX   = 0;
    motion->targetY   = 0;
    motion->stepX     = 0;
    motion->stepY     = 0;
    motion->frames    = 0;
    motion->type      = 0;
    motion->autoClear = 0;
}

s16 MenuMotion::MoveFor(s16 type, s16 x, s16 y, s16 stepX, s16 stepY, s16 frames, s16 slot, bool autoClear) {
    s16 index = slot;
    if (index == 255) {
        for (s32 i = 0; i < 40; ++i) {
            if (!mSlots[i].type) {
                index = i;
                break;
            }
        }
        if (index == 255) {
            return index;
        }
    }
    mSlots[index].x         = x;
    mSlots[index].y         = y;
    mSlots[index].targetX   = 1024;
    mSlots[index].targetY   = 1024;
    mSlots[index].stepX     = stepX;
    mSlots[index].stepY     = stepY;
    mSlots[index].frames    = frames;
    mSlots[index].type      = type;
    mSlots[index].autoClear = autoClear;
    return index;
}

s16 MenuMotion::MoveXFor(s16 type, s16 x, s16 step, s16 frames, s16 slot, bool autoClear) {
    return this->MoveFor(type, x, 0, step, 0, frames, slot, autoClear);
}

static inline s16 CountFrames(s16 start, s16 target, s16 step) {
    s16 count = 0;
    s16 speed;
    s16 distance = abs(start + target);
    speed        = abs(step);
    while (distance != 1024 && distance > 0) {
        distance -= speed;
        s16 deceleration = speed >= 3 ? speed : (speed == 0 ? 0 : 3);
        speed -= deceleration / 3;
        ++count;
        if (speed == 0) {
            break;
        }
    }
    return count;
}

s16 MenuMotion::Move(s16 type, s16 x, s16 y, s16 stepX, s16 stepY, s16 targetX, s16 targetY, s16 slot, bool autoClear) {
    s16 index = slot;
    if (index == 255) {
        for (s32 i = 0; i < 40; ++i) {
            if (!mSlots[i].type) {
                index = i;
                break;
            }
        }
        if (index == 255) {
            return index;
        }
    }
    s16 framesX, framesY;
    if (type == 4) {
        framesX = (s16) (x + targetX) / stepX;
        framesY = (s16) (y + targetY) / stepY;
    } else {
        framesX = CountFrames(x, targetX, stepX);
        framesY = CountFrames(y, targetY, stepY);
    }
    mSlots[index].x         = x;
    mSlots[index].y         = y;
    mSlots[index].targetX   = targetX;
    mSlots[index].targetY   = targetY;
    mSlots[index].stepX     = stepX;
    mSlots[index].stepY     = stepY;
    mSlots[index].frames    = framesX >= framesY ? framesX : framesY;
    mSlots[index].type      = type;
    mSlots[index].autoClear = autoClear;
    return index;
}

s16 MenuMotion::MoveX(s16 type, s16 x, s16 step, s16 target, s16 slot, bool autoClear) {
    return this->Move(type, x, 0, step, 0, target, 1024, slot, autoClear);
}

s16 MenuMotion::MoveY(s16 type, s16 y, s16 step, s16 target, s16 slot, bool autoClear) {
    return this->Move(type, 0, y, 0, step, 1024, target, slot, autoClear);
}

void MenuMotion::Update(fx32) {
    for (s32 i = 0; i < 40; ++i) {
        Slot *motion = &mSlots[i];
        if (motion->type == 0) {
            continue;
        }
        if (motion->type == 1 && motion->autoClear) {
            this->ClearSlot(i);
            continue;
        }
        s16 steps = cTaskManager::GetInstance()->mHalfFrameRate ? 2 : 1;
        motion->x += steps * motion->stepX;
        motion->y += steps * motion->stepY;
        if ((motion->targetX != 1024 || motion->targetY != 1024) && this->CheckTargets(i)) {
            motion->type = 1;
            continue;
        }
        if (motion->type == 2) {
            motion->stepX += motion->stepX / 3;
            motion->stepY += motion->stepY / 3;
        }
        if (motion->type == 3) {
            s16 x = motion->stepX == 1 ? 3 : motion->stepX;
            s16 y = motion->stepY == 1 ? 3 : motion->stepY;
            motion->stepX -= x / 3;
            motion->stepY -= y / 3;
        }
        if (motion->frames < 255) {
            --motion->frames;
        }
        if (motion->frames <= 0) {
            motion->type = 1;
        }
    }
}

bool MenuMotion::CheckTargets(s16 slot) {
    bool doneX = true;
    bool doneY = true;
    if (mSlots[slot].targetX != 1024) {
        if ((mSlots[slot].stepX > 0 && mSlots[slot].x >= mSlots[slot].targetX) ||
            (mSlots[slot].stepX < 0 && mSlots[slot].x <= mSlots[slot].targetX)) {
            mSlots[slot].x = mSlots[slot].targetX;
        } else {
            doneX = false;
        }
    }
    if (mSlots[slot].targetY != 1024) {
        if ((mSlots[slot].stepY > 0 && mSlots[slot].y >= mSlots[slot].targetY) ||
            (mSlots[slot].stepY < 0 && mSlots[slot].y <= mSlots[slot].targetY)) {
            mSlots[slot].y = mSlots[slot].targetY;
        } else {
            doneY = false;
        }
    }
    return doneX && doneY;
}
