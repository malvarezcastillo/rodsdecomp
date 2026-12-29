#pragma once

#include "types.h"

extern volatile u16 gPadPressed;
extern volatile u16 gPadRepeat;
extern volatile u16 gPadHeld;

void InitPad();
void UpdatePad();
