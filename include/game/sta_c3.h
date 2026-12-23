#ifndef __GAME_STA_C3_H_
#define __GAME_STA_C3_H_

#include "mssbTypes.h"
#include "Dolphin/mtx.h"

struct _CollisionStruct;
struct StadiumObject1D58;
struct Rep2998Mesh;
struct StadiumObjectCollision;

void StaC3ShadowTevSetup(void);
void StaC3DrawObjShadows(void);
void StaC3AmbientSoundUpdate(void);
void StaC3LoopAnimUpdate(struct StadiumObject1D58* obj);
void StaC3ObjFaceContactPoint(struct StadiumObject1D58* obj);
void StaC3PlantGrabBall(s32 object, int type, struct _CollisionStruct* collision);
void StaC3PlantUpdateTexture(struct StadiumObject1D58* obj);
void StaC3PlantBiteFielder(struct StadiumObject1D58* obj);
void StaC3PlantSetAnim(struct StadiumObject1D58* obj, u32 anim);
void StaC3PlantAnimStep(struct StadiumObject1D58* obj);
u8 StaC3PlantLungeAtRestingBall(struct StadiumObject1D58* obj);
u8 StaC3PlantLungeAtBall(struct StadiumObject1D58* obj);
u8 StaC3PlantBallInReach(struct StadiumObject1D58* obj);
void StaC3PlantSink(struct StadiumObject1D58* obj);
void StaC3PlantSpitStar(struct StadiumObject1D58* obj);
void StaC3PlantSpitBall(struct StadiumObject1D58* obj);
u8 StaC3PlantTryCatch(struct StadiumObject1D58* obj);
void StaC3PlantFaceBall(struct StadiumObject1D58* obj);
void StaC3PlantRise(struct StadiumObject1D58* obj);
void StaC3PlantWatchBall(struct StadiumObject1D58* obj);
void StaC3PlantUpdate(struct StadiumObject1D58* obj);
void StaC3PlantSetIdleAnim(struct StadiumObject1D58* obj);
void StaC3PlantResetScale(struct StadiumObject1D58* obj);
void StaC3PlantResetRotation(struct StadiumObject1D58* obj);
void StaC3PlantResetTransform(struct StadiumObject1D58* obj);
void StaC3PlantFullReset(struct StadiumObject1D58* obj);
void StaC3PlantReset(struct StadiumObject1D58* obj);
void StaC3BallInModelBounds(MtxPtr mtx, struct Rep2998Mesh* mesh);
struct StadiumObjectCollision* BuildControlMatrix(s32 idx, Mtx mtx);
void StaC3ObjsBuildBounds(s32* count, s32* objIdx);
void StaC3ObjsAllocBounds(void);
void StaC3Setup(void** files);

#endif // !__GAME_STA_C3_H_
