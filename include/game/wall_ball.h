#ifndef __GAME_WALL_BALL_H_
#define __GAME_WALL_BALL_H_

#include "mssbTypes.h"

void WallBallAiClearFlags(void);
void WallBallFillAiPad(void);
void WallBallAiPickObj(void);
void WallBallClearAiPads(void);
void WallBallDebrisUpdate(void);
void WallBallSetPitchPower(void);
void WallBallObjsShake(void);
void WallBallBounceBall(void);
void WallBallHitObjs(void);
void WallBallMoveObjs(void);
void WallBallPlaceObjs(void);
int WallBallCompareObjs(const void* a, const void* b);
void WallBallObjsTick(void);
void WallBallPlaceFielders(BOOL instant);
void WallBallAdvanceTurn(void);
void WallBallFadeOutStep(void);
void WallBallFinishPlay(void);
void WallBallAtBat(void);
void WallBallTurnFade(void);
void WallBallFinish(void);
void WallBallCheckRoundsDone(void);
void WallBallResetField(void);
void WallBallPlayInit(void);
void WallBallNextPitcher(void);
void WallBallStartRound(void);
void WallBallIntro(void);
void WallBallLoad(void);
void WallBallFrameStub(void);
void WallBallTick(void);

#endif // !__GAME_WALL_BALL_H_
