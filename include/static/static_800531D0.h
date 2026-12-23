#ifndef __STATIC_STATIC_800531D0_H_
#define __STATIC_STATIC_800531D0_H_

#include "mssbTypes.h"

void ScreenBannerUpdateLines(struct SpaniTask* task);
void ScreenBannerTaskUpdate(void);
void ScreenBannerTaskInit(void);
void fn_800542C4(u8 row, u8 cur, struct SpaniTask* task);
void fn_80054910(void* task, s32 port);
void fn_80054B00(struct SpaniTask* task, s32 port);
void fn_80055374(struct SpaniTask* task, s32 port);
void fn_80055798(struct SpaniTask* task, s32 port);
void fn_800559EC(void);
void fn_80056120(void);
void fn_800569C8(void);

#endif // !__STATIC_STATIC_800531D0_H_
