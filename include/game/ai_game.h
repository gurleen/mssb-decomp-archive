#ifndef __GAME_AI_GAME_H_
#define __GAME_AI_GAME_H_

#include "mssbTypes.h"

BOOL AiPickReliefPitcher(void);
BOOL AiTryPitchingChange(void);
void AiCheckPitchingChange(void);
void AiRecordPitch(void);
void AiSetScoreSituation(void);
void AiResetForNewPlay(void);
void AiResetPitcherAndBatter(void);
void AiSnapshotHalfInningLineup(void);
void AiInitForMatch(void);

#endif // !__GAME_AI_GAME_H_
