#ifndef __GAME_CHAIN_CHOMP_SPRINT_H_
#define __GAME_CHAIN_CHOMP_SPRINT_H_

#include "mssbTypes.h"
#include "static/UnknownHomes_Static.h"

struct ChainChompSprintMushroom;

void ChainChompSprintAiClearFlags(void);
void ChainChompSprintAiPickTargets(void);
bool ChainChompSprintPlayerIsBehind(s8 player);
int ChainChompSprintCompareMargins(const void* a, const void* b);
f32 ShortestAngleMargin(s8 runner, f32 target, u8* dir);
int AngleMarginCompare(const void* a, const void* b);
f32 ChainChompSprintShortestGap(s8 runner, f32 target, u8* dir);
void ChainChompSprintRunnerGaps(s8 runner, f32 target, f32* forward, f32* backward);
f32 ChainChompSprintPathGap(u8 dir, f32 from, f32 to);
void ChainChompSprintInitAi(void);
void CameraShakeTask(CameraView* camera);
void ChainChompSprintCameraShakeStart(u8 strength);
void ChainChompSprintCollectMushroom(struct ChainChompSprintMushroom* chomp);
void ChainChompSprintTrySpawnMushroom(struct ChainChompSprintMushroom* chomp);
void ChainChompSprintMushroomUpdate(void);
void ChainChompSprintScatteredItemsUpdate(void);
void ChainChompSprintScatterItems(int player);
void ChainChompSprintCollectItems(void);
void ChainChompSprintSpawnItems(int slot);
void ChainChompSprintItemsTick(void);
void ChainChompSprintBallsUpdate(void);
void ChainChompSprintCountRunFrames(void);
void ChainChompSprintChompReturn(void);
void ChainChompSprintChompAttack(void);
void ChainChompSprintChompPickVictims(void);
void ChainChompSprintChompLand(void);
void ChainChompSprintChompPickAction(void);
void ChainChompSprintChompStep(void);
void ChainChompSprintEndRound(void);
void ChainChompSprintCheckTimeUp(void);
void ChainChompSprintUpdate(void);
void ChainChompSprintFinish(void);
void ChainChompSprintPlayInit(void);
void ChainChompSprintIntro(void);
void ChainChompSprintSetup(void);
void ChainChompSprintFrameStub(void);
void ChainChompSprintTick(void);

#endif // !__GAME_CHAIN_CHOMP_SPRINT_H_
