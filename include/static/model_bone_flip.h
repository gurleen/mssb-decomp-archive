#ifndef __STATIC_MODEL_BONE_FLIP_H_
#define __STATIC_MODEL_BONE_FLIP_H_

#include "mssbTypes.h"
#include "C3/actor.h"

void CTRLBuildMatrixFlipTrans(struct Control* ctrl, Mtx m, s32 flip);
void CTRLBuildMatrixFlipFixed(struct Control* ctrl, Mtx m, s32 flip);
BOOL ParatroopaFlipBoneCallback(sBone* bone, sBone* other, MtxPtr m, f32 weight);
s32 BoneInstallFlipCallback(void* arg0, Actor** owner);
s32 BoneCallbackNone(void* arg0, Actor** owner);
BOOL DKFlipBoneCallback(sBone* bone, sBone* other, MtxPtr m, f32 weight);
s32 InstallBoneCallback(void* arg0, Actor** owner);

#endif // !__STATIC_MODEL_BONE_FLIP_H_
