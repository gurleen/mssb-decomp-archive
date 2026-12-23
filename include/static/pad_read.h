#ifndef __STATIC_PAD_READ_H_
#define __STATIC_PAD_READ_H_

#include "mssbTypes.h"

void PadRecalibrateConnected(void);
void PadRead(void);
void PadSetStickThreshold(s8 shift, s8 threshold);
void PadStartRumble(s32 chan, u32 time, u8 cmd);
void InitControllers(void);

#endif // !__STATIC_PAD_READ_H_
