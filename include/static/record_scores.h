#ifndef __STATIC_RECORD_SCORES_H_
#define __STATIC_RECORD_SCORES_H_

#include "mssbTypes.h"
#include "Dolphin/mtx.h"
#include "static/minigame_records.h"

u8 FindThresholdIndex(s16 value);
s16 ComputeRecordTotal(struct StatBlock* block);
s16 StatsTotal(struct StatTotals* totals);
void ComputeRecordScores(struct StatTotals* out, struct StatBlock* block);
void RankingRowReset(struct StatBlock* block);
void SetEffectSlot8Hook(void (*callback)(void* arg0, void* arg1, void* arg2));
void RunEffectSlot8Hook(void* arg0, void* arg1, void* arg2);
void SetEffectSlot7Hook(void (*callback)(void* arg0, void* arg1, void* arg2));
void RunEffectSlot7Hook(void* arg0, void* arg1, void* arg2);
void fn_8006C488(void);

#endif // !__STATIC_RECORD_SCORES_H_
