#ifndef __CHALLENGE_STAGE_TEST_H_
#define __CHALLENGE_STAGE_TEST_H_

#include "mssbTypes.h"
#include "Dolphin/mtx.h"
#include "Dolphin/gx.h"

struct DObj0138;
void DrawModelNormals(struct DObj0138* obj, MtxPtr camera);
void StageTestTransformLights(MtxPtr view);
void fn_1_5540(void);
void IndBumpEnvHook(GXTevStageID stage, GXIndTexStageID indStage, GXIndTexMtxID mtx, GXTexCoordID coord, GXTexMapID map);
void DrawIndTexOverlay(void);
s32 TexelTileOffset(s32 width, s32 x, s32 y, s32 bpp, s32 arg4);
void BuildNormalMap(u16* image, s32 width, s32 height, f32 scale);
void BuildNormalMapToward(u16* image, s32 width, s32 height, f32 scale);
void BuildNormalMapMips(GXTexObj* obj, u16* image, s32 width, s32 height);
void StageTestEnter(void);
void StageTestLoad(void);
void StageTestFrame(void);
struct File0138;

void StageTestRelocate(struct File0138* file);
void StageTestDraw(void);
void StageTestDrawScene(void* arg0, u8 count, ...);
void StageTestDrawLit(void* arg0);
void StageTestPerfEnd(void);
void StageTestPerfBegin(void);
void StageTestDrawSetup(void);
void StageTestCamera(void);
void StageTestSetZoom(f32 zoom);
void StageTestPerfPage(void);
void StageTestTagPage(void);
void DebugPickNode(void);
void StageTestStepNode(void);

#endif // !__CHALLENGE_STAGE_TEST_H_
