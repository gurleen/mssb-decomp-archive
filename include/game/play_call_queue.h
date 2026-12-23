#ifndef __GAME_PLAY_CALL_QUEUE_H_
#define __GAME_PLAY_CALL_QUEUE_H_

#include "mssbTypes.h"

void QueuePlayCall(int, int);
void ResetPlayCallQueue(void);
void ToyFieldCharLoadCallback(void* file, void* dst, void* user);
BOOL ToyFieldLoadQueuePump(void);
void ToyFieldQueueCharLoads(void);
BOOL GameWaitForModelLoad(s32 arg0);

#endif // !__GAME_PLAY_CALL_QUEUE_H_
