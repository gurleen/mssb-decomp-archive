#ifndef __STATIC_STATIC_80063028_H_
#define __STATIC_STATIC_80063028_H_

#include "mssbTypes.h"
#include "C3/actor.h"

void CTRLBuildMatrixFlipTrans(struct Control* ctrl, Mtx m, s32 flip);
void CTRLBuildMatrixFlipFixed(struct Control* ctrl, Mtx m, s32 flip);
BOOL fn_80063718(sBone* bone, sBone* other, MtxPtr m, f32 weight);
s32 BoneInstallFlipCallback(void* arg0, Actor** owner);
s32 BoneCallbackNone(void);
BOOL fn_800637DC(sBone* bone, sBone* other, MtxPtr m, f32 weight);
s32 InstallBoneCallback(void* arg0, Actor** owner);

#endif // !__STATIC_STATIC_80063028_H_
