#ifndef __GAME_OVERHEAD_EFFECTS_H_
#define __GAME_OVERHEAD_EFFECTS_H_

#include "mssbTypes.h"

struct OverheadEffectDraw;
struct Player3F60;

void DrawLoopingOverheadEffect(struct OverheadEffectDraw* draw);
void LoopingOverheadEffectTask(void);
void StartLoopingOverheadEffectOnAnimEvent(struct Player3F60* player, u16 arg1, s32 arg2, f32 frame);
void DrawOverheadEffect(struct OverheadEffectDraw* draw);
void SpawnOverheadEffectOnAnimEvent(struct Player3F60* player, u16 arg1, s32 arg2, f32 frame);
void OverheadEffectTask(void);
void SpawnThrowChemistryEffect(s32 idx, BOOL arg1);
void ResetOverheadEffectFrameFlags(void);
void QueueOverheadEffectFrameReset(void);

#endif // !__GAME_OVERHEAD_EFFECTS_H_
