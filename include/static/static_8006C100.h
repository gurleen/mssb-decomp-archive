#ifndef __STATIC_STATIC_8006C100_H_
#define __STATIC_STATIC_8006C100_H_

#include "mssbTypes.h"
#include "Dolphin/mtx.h"
#include "static/minigame_records.h"

u8 FindThresholdIndex(s16 value);
s16 ComputeRecordTotal(struct StatBlock* block);
s16 StatsTotal(struct StatTotals* totals);
void ComputeRecordScores(struct StatTotals* out, struct StatBlock* block);
void RankingRowReset(struct StatBlock* block);
void fn_8006C3F0(void (*callback)(void* arg0, void* arg1, void* arg2));
void fn_8006C3F8(void* arg0, void* arg1, void* arg2);
void fn_8006C43C(void (*callback)(void* arg0, void* arg1, void* arg2));
void fn_8006C444(void* arg0, void* arg1, void* arg2);
void fn_8006C488(void);

#endif // !__STATIC_STATIC_8006C100_H_
