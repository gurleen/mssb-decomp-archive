#ifndef __STATIC_STATIC_80048C14_H_
#define __STATIC_STATIC_80048C14_H_

#include "mssbTypes.h"

void PerfMeterEnable(u32 enable);
void PerfMeterDraw(void);
void PerfMeterEndFrame(void);
void PerfMeterBeginFrame(void);
s32 PerfMeterSelectCounter(s32 which, s32 value);
s32 PerfMeterGetCounter(s32 which);

#endif // !__STATIC_STATIC_80048C14_H_
