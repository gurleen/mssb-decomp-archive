#ifndef __GAME_PLAY_RESULT_H_
#define __GAME_PLAY_RESULT_H_

#include "mssbTypes.h"

void SetHomeRunAndSacFlyCodes(void);
void SetOutResult(void);
void SetBuntResult(void);
void SetMultiOutResult(void);
BOOL SetBaseHitResult(void);
void SetFoulBallResult(void);
void SetHomeRunResult(void);
void SetStrikeoutOrWalkResult(void);
void UpdatePlayResult(void);
void ResetPlayResult(void);
void ResetScoringMilestones(void);

#endif // !__GAME_PLAY_RESULT_H_
