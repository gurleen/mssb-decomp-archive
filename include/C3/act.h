#ifndef _C3_ACT_H_
#define _C3_ACT_H_

#include "C3/charPipeline.h"

struct ActorDraw;

void ACTSetLayoutShadowTexture(ActorLayout *layout);
void ACTSetAnimBlendRate(Actor *actor, f32 value);
void ACTSetBoneFlags(Actor *actor, u16 boneIndex, u8 value);
void ACTSetBoneMirrorTable(Actor *actor, u16 *value);
void ACTAppendBoneToDrawList(Actor *actor, u16 boneIndex);
struct DODisplayObj *ACTSetBoneGeo(Actor *actor, u16 boneIndex, Actor *src, u16 srcIndex);
void ACTResetBoneGeo(Actor *actor, u16 boneIndex);
void ACTSetBoneRange(Actor *actor, u16 a, u16 b);
void ACTSetCullBone(Actor *actor, u16 value);
void ACTTransformByBoneMtx(Actor *actor, u16 boneIndex, Vec *v);
void ACTGetBonePosition(Actor *actor, u16 boneIndex, Vec *v);
void ACTGetBoneMtx(Actor *actor, u16 boneIndex, Mtx m);
void ACTApplySkin(Actor *actor);
void ACTBuildBoneMatrices(Actor *actor, sBone *bone);
void ACTBuildMatrices(Actor *actor);
void ACTBuildBoneMatricesFrom(Actor *actor, sBone *bone, MtxPtr parentMtx);
void f_BuildBoneSkinOrientationMatrix(sBone *bone, MtxPtr parent);
void ACTRender(Actor *actor, MtxPtr camera, u8 numLights, ...);
u8 ACTCullTest(s32 arg, Actor *actor, Mtx camera);
void ACTBuildBoneRange(Actor *actor);
BOOL ACTGetFromLayout(Actor **actor, ActorLayout *layout, u16 actorID);
void CreateBone(sBone *parent, ActorBone *layoutBone, Actor *actor, u16 *index, sBone *boneMem);
void ACTFreeActor(Actor *actor);
Actor *CreateActor(ActorLayout *layout);
void ACTSetSkinFile(Actor *actor, sHdr *skHeader);
void ACTDrawLayoutScene(struct ActorDraw *draw);
void haveActLayoutPointToGeoHeader(ActorLayout *layout, char *geoPalette);
void LoadActorLayout(ActorLayout *layout);
void ActorLayoutRelocate(ActorLayout *layout);

#endif // _C3_ACT_H_
