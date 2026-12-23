#ifndef __GAME_rep_1FD8_H_
#define __GAME_rep_1FD8_H_

#include "mssbTypes.h"
#include "Dolphin/mtx.h"
#include "static/UnknownHomes_Static.h"

struct StadiumObjectCollision;
struct StadiumModel1D58;
struct Rep1FD8Particle;
struct Rep1FD8Spawner;
struct Rep1FD8Draw;
struct Rep1FD8CameraSlot;

void TextureScrollTaskStop(void);
void StartTextureScrollTask(u8* stadium);
void TimedLightEventStart(void);
void TimedLightLayersDraw(struct Rep1FD8CameraSlot* slot);
void TimedLightDrawTask(void);
void StaC1DrawDecalSkin(struct StadiumModel1D58* model, Mtx view);
void StaC1DrawObjShadows(void);
void TimedLightFadeTask(void);
void TimedLightShake(void);
void StaC1OnFree(void);
void SmokeEmitterStartTask(void);
u8 IsRectOnScreen(Vec* __restrict pos, f32 width, f32 height);
void SmokeParticleInit(struct Rep1FD8Particle* p, struct Rep1FD8Spawner* spawner);
void StepSmokeParticle(struct Rep1FD8Particle* p);
BOOL SmokeEmitterDraw(struct Rep1FD8Spawner* spawner);
void SmokeEmitterInit(struct Rep1FD8Spawner* spawner, u8 idx);
void SpawnSmokeEmitters(void);
void StaC1CameraShakeHook(camera_803c639c_s* camera);
void StaC1ScreenMarkersTask(void);
void StaC1MarkerSetScreenPos(Vec* pos, s32 i);
void fn_3_C3F70(struct Rep1FD8Draw* draw);
void fn_3_C4068(struct Rep1FD8Draw* draw);
void fn_3_C40EC(struct Rep1FD8Draw* draw);
void StaC1PropBallHit(s32 idx);
void StaC1BuildPropBounds(u32* n, s32* count);
void SparkEmitterInitFromOwner(struct Rep1FD8Spawner* spawner, struct Rep1FD8Draw* draw);
BOOL SparkEmitterDraw(struct Rep1FD8Spawner* spawner);
void SparkEmitterInitAt(struct Rep1FD8Spawner* spawner, Vec pos);
void fn_3_C4B80(void);
void StaC1LaunchFlameDrawKind(struct Rep1FD8Spawner* spawner, u8 layer);
BOOL StaC1LaunchFlameDraw(struct Rep1FD8Spawner* spawner);
void StaC1LaunchFlameInit(struct Rep1FD8Spawner* spawner, struct Rep1FD8Draw* draw);
void StaC1LaunchObjFlameDraw(struct Rep1FD8Draw* draw);
void fn_3_C56E8(struct Rep1FD8Draw* draw);
void StartSparkBurst(s32 idx);
u8 SparkHitFielders(struct Rep1FD8Draw* draw);
void SparkRangeUpdate(void);
u8 StaC1LaunchObjBallInRange(struct Rep1FD8Draw* draw);
void StaC1LaunchObjUpdate(struct Rep1FD8Draw* draw);
void fn_3_C71CC(u32* n, s32* idx);
void fn_3_C7444(struct Rep1FD8Draw* draw);
void StaC1MarkerAtBall(void);
BOOL StaC1FallingBlockDustDraw(struct Rep1FD8Spawner* spawner);
void StaC1FallingBlockDustInit(struct Rep1FD8Spawner* spawner, struct Rep1FD8Draw* draw);
void StaC1FallingBlockUpdate(struct Rep1FD8Draw* draw);
void StaC1BuildGroupBounds(u32* n, s32* count);
struct StadiumObjectCollision* StaC1HazardMatrix(s32 idx, MtxPtr mtx);
void StaC1ObjsAllocBounds(void);
void StaC1Setup(void** files);

#endif // !__GAME_rep_1FD8_H_
