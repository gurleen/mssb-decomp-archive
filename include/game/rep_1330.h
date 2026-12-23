#ifndef __GAME_rep_1330_H_
#define __GAME_rep_1330_H_

#include "mssbTypes.h"

void ReplayRestoreState(BOOL arg0);
void ReplayRecordedFrame(void);
void ReplaySaveState(void);
void ReplayBeginPlayback(BOOL keepCopies);
void ReplayRecordPlayResult(void);
void ReplaySnapshotPlay(void);
void ReplayRecordPads(void);
void fn_3_7D39C(void);
void ReplayTick(void);
void ReplayClearFlags(void);

#endif // !__GAME_rep_1330_H_
