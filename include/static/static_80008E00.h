#ifndef __STATIC_STATIC_80008E00_H_
#define __STATIC_STATIC_80008E00_H_

#include "mssbTypes.h"

void SetBlackoutCallback(void (*func)(s32));
BOOL ShouldReset(void);
void PostRetraceCallback(u32 retraceCount);
void EnableResetCombo(void);
struct MainSave* SetActiveMovie(struct MainSave* save);
u8 CheckDvdError(void);
void SpaniDrawTask(void);
void CheckDvdErrorTask(void);
void StartRootTasks(void);
void main(void);

#endif // !__STATIC_STATIC_80008E00_H_
