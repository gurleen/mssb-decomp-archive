#ifndef __GAME_STAR_DASH_H_
#define __GAME_STAR_DASH_H_

#include "mssbTypes.h"
#include "Dolphin/mtx.h"
#include "Dolphin/gx.h"
#include "static/UnknownHomes_Static.h"

struct _VecSrcDst;

struct StarDashBlock;
struct StarDashRollObj;
struct StarDashHazardWall;
struct StarDashAiStar;

void StarDashHazardTevHook(void* arg0, GXTevStageID* stage, GXTexCoordID* coord, GXTexMapID* map, u8* arg4, u8* arg5);
void StarDashHazardTexAnimate(void);
void StarDashHazardTexInit(void);
void StarDashAiClearFlags(void);
void StarDashAiUpdate(void);
BOOL StarDashAiAngleBetween(u32 a, u32 b);
s16 StarDashAiSmoothAngle(s16 angle, s16 target, int speed);
void StarDashAiNearestPlayers(u32 self, f32* x, f32* z, u32* quadrant);
int StarDashAiCompareDist(const void* a, const void* b);
int CompareFloat(const void* a, const void* b);
int StarDashAiDetourAroundCentre(u32 player, f32* x, f32* z, u32 depth);
u32 StarDashAiRayBlocked(u32 player, u32 quadrant, u32 target, f32 x, f32 z);
u32 CircleRayIntersect(f32 cx, f32 cz, f32 radius, f32 px, f32 pz, f32 qx, f32 qz);
struct StarDashAiStar* StarDashAiRankStars(u32 player, u32 quadrant, u32 count, struct StarDashAiStar* coins);
BOOL StarDashAiNearBlock(u32 i, f32 x, f32 z);
u32 StarDashAiCheckRayProximity(f32 x, f32 z, f32 r);
void StarDashAiToLocal(f32* outX, f32* outZ, f32 x, f32 z);
int StarDashAiQuadrant(f32 x, f32 z);
int StarDashAiCompareStars(const void* a, const void* b);
void StarDashInitAi(void);
void StarDashCentreEdgePoint(Vec* pos, Vec* dir);
void StarDashPushOutOfCentre(Vec* pos);
void StarDashClearCentreStars(void);
void StarDashSweepHit(void);
void StarDashRaysUpdate(void);
void StarDashRaysHoldStep(void);
void StarDashRaysShrinkStep(void);
void StarDashRaysGrowStep(void);
void StarDashRaysIdleStep(void);
void StarDashRaysRotate(void);
void StarDashDropStars(int player);
void StarDashPlayerCollide(void);
void StarDashRollObjHitCheck(struct StarDashRollObj* box);
void ObjRollTimerStep(struct StarDashRollObj* box);
void SharedRollStep(void);
void StarDashCameraShakeHook(CameraView* camera);
void StarDashCameraShakeStart(void);
void StarDashBlockPushStars(Vec* center);
u8 StarDashSegmentVsBlocks(struct _VecSrcDst* seg, Vec* vel, struct _VecSrcDst* out, f32 radius);
u8 StarDashFielderBlockedByObject(int fielderIdx);
u8 StarDashBlockHitPlayers(struct StarDashBlock* obj);
void StarDashBlockRiseStep(struct StarDashBlock* obj);
void StarDashBlockKnockedStep(struct StarDashBlock* obj);
void StarDashBlockGroundStep(struct StarDashBlock* obj);
void StarDashBlockDropStep(struct StarDashBlock* obj);
void StarDashBlockHoverStep(struct StarDashBlock* obj);
void StarDashBlockWaitStep(struct StarDashBlock* obj);
void StarDashBlockAimAtStars(struct StarDashBlock* obj);
void StarDashBlockStatesUpdate(void);
void StarDashBigObjUpdate(void);
void StarDashBigObjTick(void);
void StarDashDroppedStarsUpdate(void);
void StarDashStarsUpdate(void);
void StarDashSpawnStars(void);
void StarDashStarsTick(void);
void StarDashStealStars(s32 to, s32 from);
void StarDashHazardUpdate(void);
void StarDashHazardStartArc(void);
void StarDashHazardTrySpawn(void);
void StarDashHazardTick(void);
void StarDashHazardReflect(struct StarDashHazardWall* line);
void VecReflect(Vec* out, Vec* v, Vec* n);
void StarDashEndRound(void);
void StarDashTimeUpStep(void);
void StarDashUpdate(void);
void StarDashFinish(void);
void StarDashPlayInit(void);
void StarDashStartBannerStep(void);
void StarDashLoad(void);
void StarDashFrameStub(void);
void StarDashTick(void);

#endif // !__GAME_STAR_DASH_H_
