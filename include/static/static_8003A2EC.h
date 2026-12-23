#ifndef __STATIC_STATIC_8003A2EC_H_
#define __STATIC_STATIC_8003A2EC_H_

#include "mssbTypes.h"
#include "Dolphin/mtx.h"
#include "Dolphin/gx.h"

void ScreenCaptureReset(void);
void ShadowTevStageHook(MtxPtr mtx, GXTevStageID* stage, GXTexCoordID* coord, GXTexMapID* map, u8* count, u8* mtxIdx);
void ShadowCaptureToUITexture(void);
s32 GetShadowsOff(void);
void SetShadowsOff(s32 value);
void fn_8003A548(void (*value)(void));
void AddDecal(s32 tex, Vec* pos, Vec* dir, u8 arg3);
void SetDecalSize(s32 i, f32 width, f32 height);
void SetDecalTexture(s32 i, struct TextureDesc* tex, f32 width, f32 height);
void fn_8003A848(u8 r, u8 g, u8 b);
void InitDecals(u8 enabled);
void DrawDecalModel(struct Model* model, MtxPtr view, s32 arg2);
void DecalSetupGX(void);
void DecalInitTexture(struct TextureEntry* entry);
u8 DecalGetShadowLevel(void);
void DecalSetShadowLevel(u8 value);
void fn_8003AE64(u32 request);
u8 SaveGetOption(s32 kind);
void fn_8003AECC(void);
void McardSpaceCheckTask(void);
void McardFormatTask(void);
void McardTaskStart(u8 arg0, u8 arg1, u8 slot, u8 arg3, u8 arg4, u8 arg5, u8 arg6, u8 arg7, u8 arg8);
void McardSaveFlowTask(void);
void fn_8003E8D8(void);
void McardStartLoadFlow(void);
void McardLoadFlowTask(void);
void McardFindFileTask(void);
void McardLoadFileTask(void);
s32 SaveComputeChecksums(void* buf, u32 size, s32 mask);
s32 SaveVerifyChecksums(void* buf, u32 size, s32 mask);
void SaveApplyToGame(u8 mask, u8 slot);
u8 fn_80041348(void);
void fn_8004153C(void);

#endif // !__STATIC_STATIC_8003A2EC_H_
