#ifndef __GAME_REPLAY_H_
#define __GAME_REPLAY_H_

#include "mssbTypes.h"

void ReplayRestoreState(BOOL arg0);
void ReplayRecordedFrame(void);
void ReplaySaveState(void);
void ReplayBeginPlayback(BOOL keepCopies);
void ReplayRecordPlayResult(void);
void ReplaySnapshotPlay(void);
void ReplayRecordPads(void);
void ReplayRecordPadsDuplicate(void);
void ReplayTick(void);
void ReplayClearFlags(void);

#endif // !__GAME_REPLAY_H_
