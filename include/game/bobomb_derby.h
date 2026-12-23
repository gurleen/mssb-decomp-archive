#ifndef __GAME_BOBOMB_DERBY_H_
#define __GAME_BOBOMB_DERBY_H_

#include "mssbTypes.h"

void MinigameAiPickSwingFrame(void);
void BobombDerbyClearAiPads(void);
int MinigameGetPitchTravelFrames(void);
void BobombDerbyBallFxUpdate(void);
void BobombDerbyRecordSwing(void);
void BobombDerbyAimBatterRunner(void);
void BobombDerbyEndPlay(void);
void BobombDerbyScoreHit(void);
void BobombDerbyLiveBall(void);
void MinigamePitcherAutoPitch(void);
void BobombDerbyStartTransition(void);
void BobombDerbyCheckTurnEnd(void);
void BobombDerbyAtBat(void);
void BobombDerbyTurnFade(void);
void BobombDerbyFinish(void);
void BobombDerbyCheckRoundsDone(void);
void BobombDerbyEndTurn(void);
void BobombDerbyResetField(void);
void BobombDerbyPlayInit(void);
void BobombDerbyNextBatter(void);
void BobombDerbyStartRound(void);
void BobombDerbyIntro(void);
void BobombDerbyLoad(void);
void BobombDerbyFrameStub(void);
void BobombDerbyResultFx(void);
void BobombDerbyTick(void);

#endif // !__GAME_BOBOMB_DERBY_H_
