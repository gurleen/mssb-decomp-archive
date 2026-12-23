#ifndef __GAME_rep_34B0_H_
#define __GAME_rep_34B0_H_

#include "mssbTypes.h"

struct UnkBarrelCell34B0;

void BarrelBatterAiClearFlags(void);
void BarrelBatterFillAiPad(void);
BOOL BarrelBatterAllSlotsReady(void);
void BarrelBatterAiScoreBarrels(void);
int BarrelBatterAiCompareKeys(const void* a, const void* b);
void BarrelBatterAiEvalBoard(s8* hits, s16* points, u8 lookahead);
u8 BarrelBatterAiFloodCount(struct UnkBarrelCell34B0* cells, s8 idx, u8 colour);
void BarrelBatterClearAiPads(void);
void BarrelBatterScoreCombo(void);
void BarrelBatterRefillSlots(void);
void BarrelBatterCompactSlots(void);
u8 fn_3_12ED80(void);
void fn_3_12EE68(int idx);
void fn_3_12EFA4(int idx);
void fn_3_12F28C(int idx);
void BarrelBatterSpreadHit(int idx, int delay, BOOL all);
void BarrelBatterScoreHit(void);
void BarrelBatterSlotDrop(int idx);
void BarrelBatterSlotsUpdate(void);
void BarrelBatterSlotsSavePos(void);
void BarrelBatterInitBarrels(void);
void BarrelBatterCompactAndRefill(void);
void BarrelBatterEndPlayCheck(void);
void BarrelBatterLiveBall(void);
void BarrelBatterEndPlay(void);
void BarrelBatterAtBatEndCheck(void);
void BarrelBatterAtBat(void);
void BarrelBatterResetField(void);
void BarrelBatterTurnFade(void);
void BarrelBatterCheckRoundsDone(void);
void BarrelBatterResetBoard(void);
void BarrelBatterEndTurn(void);
void fn_3_131C88(void);
void BarrelBatterNextBatter(void);
void BarrelBatterStartRound(void);
void BarrelBatterIntro(void);
void BarrelBatterLoad(void);
void BarrelBatterSlotsBounce(void);
void BarrelBatterTick(void);

#endif // !__GAME_rep_34B0_H_
