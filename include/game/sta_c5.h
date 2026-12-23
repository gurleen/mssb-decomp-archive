#ifndef __GAME_sta_c5_H_
#define __GAME_sta_c5_H_

#include "mssbTypes.h"
#include "Dolphin/mtx.h"

struct StaC5Draw;
struct StadiumSort1D58;
struct StaC5Shape;
struct StaC5Emitter;
struct StadiumObjectCollision;
struct StaC5Launcher;

void StadiumSoundUpdate(void);
s32 VertexComponentSize(u8 format);
void StaC5ScreenWarpModelTev(struct StaC5Shape* shape, MtxPtr view);
void StaC5ScreenWarpDrift(void);
void StaC5ScreenWarpDrawModel(struct StaC5Shape* shape, MtxPtr view);
void StaC5ScreenWarpSetupTev(Vec* pos);
void StaC5NoiseTextureUpdate(void);
void StaC5BuildNoiseTexture(void);
void StaC5ScreenWarpDraw(void);
void StaC5ScreenWarpTask(void);
void StaC5SetZModeNoWrite(void);
void fn_3_EEFD0(void);
void StaC5PropBallHit(s32 idx);
void fn_3_EF218(void);
void StaC5RollingObjDustFx(struct StaC5Draw* draw);
void StaC5RollingObjSetBank(struct StaC5Draw* draw, u8 idx);
void StaC5RollingObjFaceHome(struct StaC5Draw* draw);
u8 StaC5PointInQuad(Vec pos, u8 block);
BOOL StaC5PointInQuadByValue(Vec pos, u8 block);
void StaC5RollingObjBlinkOut(struct StaC5Draw* draw);
void StaC5RollingObjSquash(struct StaC5Draw* draw);
void StaC5RollingObjUpdate(struct StaC5Draw* draw);
void StaC5RollingObjAttachToFielder(struct StaC5Draw* draw);
void StaC5RollingObjAttachTask(void);
void StaC5RollingObjFollowFielder(struct StaC5Draw* draw);
void StaC5RollingObjFindFielder(struct StaC5Draw* draw);
void StaC5RollingObjTick(void* arg);
void StaC5ClearBoneCtrlFlags(struct StaC5Draw* draw);
void StaC5RollingObjInitPose(struct StaC5Draw* draw);
void StaC5RollingObjReset(struct StaC5Draw* draw);
void StaC5PropTakeBall(void);
void StaC5BezierObjFinishAnim(struct StaC5Draw* draw);
void StaC5BezierObjStartWallHitAnim(struct StaC5Draw* draw);
void StaC5BezierObjUpdate(struct StaC5Draw* draw);
void StaC5BezierObjGroundFx(struct StaC5Draw* draw);
void StaC5KnockFielder(struct StaC5Draw* draw, s8 idx);
s32 StaC5BezierObjFindHitFielder(struct StaC5Draw* draw);
void StaC5BezierObjSquashRollingObj(struct StaC5Draw* draw, struct StaC5Draw* target);
void MoveBallAlongBezier(struct StaC5Draw* draw);
void LayoutPathControlPoints(struct StaC5Draw* draw, f32 x, f32 z);
void StaC5BezierObjStartPath(struct StaC5Draw* draw, f32 x, f32 z);
u32 StaC5Binomial(u32 n, u32 k);
void StaC5BinomialTableInit(void);
void StaC5IterateBonesStub(struct StaC5Draw* draw);
void StaC5ObjSetPose(struct StaC5Draw* draw, f32 x, f32 y, f32 z, f32 rotY);
void StaC5BezierObjInitPose(struct StaC5Draw* draw);
void StaC5BezierObjReset(struct StaC5Draw* draw);
BOOL StaC5PathFxUpdate(struct StaC5Emitter* emitter);
void StaC5PathFxFillNodes(struct StaC5Emitter* emitter);
void StaC5PathFxCreate(void);
void StaC5BallPathChanged(void);
void StaC5LauncherDrawStub(void);
void StaC5LauncherInningTransitionTick(void* arg);
void StaC5LauncherEaseHome(struct StaC5Launcher* obj);
void StaC5LauncherSetRecoilVelocity(struct StaC5Launcher* obj);
void StaC5LauncherEaseHomeCopy(struct StaC5Launcher* obj);
void StaC5PickObjForBall(void);
void StaC5LauncherAimAtBall(struct StaC5Launcher* obj);
void StaC5LauncherTick(void* arg);
void StaC5LauncherStop(struct StaC5Launcher* obj);
s32 StaC5FindObjByKey(u8 id);
s32 StaC5CompareU32(const void* a, const void* b);
s32 StaC5DepthCompare(const void* a, const void* b);
void FadeSlotEntriesByDepth(MtxPtr mtx);
void BuildSlotEntryList(MtxPtr view, struct StadiumSort1D58* sort);
struct StadiumObjectCollision* StaC5HazardMatrix(s32 idx, MtxPtr mtx);
void StaC5AddObjBoundsGroup(s32* n);
void AddSlotGroups(s32* n);
void AddPlacedSlotGroups(s32* n);
void AddOffsetSlotGroup(s32* n);
void RebuildSlotGroups(void);
void StaC5OnFree(void);
void StaC5Setup(void** files);

#endif // !__GAME_sta_c5_H_
