#ifndef __CHALLENGE_DEBUG_TEST_SCREENS_H_
#define __CHALLENGE_DEBUG_TEST_SCREENS_H_

#include "mssbTypes.h"
#include "Dolphin/mtx.h"
#include "Dolphin/gx.h"

struct PhysNode7730;

struct Actor7730;
struct RopeParams7730;
struct Tex7730;
struct GameTask7730;
struct SprTask7730;
struct RopeNode7730;

struct DrawEntry7730;

void TileImageBuild(void* src, struct Tex7730* tex, u8* map, s32 tileW, s32 tileH);
void TileAnimDraw(struct DrawEntry7730* entry);
void TileAnimFrame(void);
void TileAnimInit(void);
void TileAnimLoad(void);
f32 StepClampedValue(u16 buttons, s32 negate, f32 value, f32 step, f32 normal, f32 fast, f32 min, f32 max);
void RodTestPushBody(void);
void RodTestSetPushZ(f32 v);
void RodTestSetPushY(f32 v);
void RodTestSetPushX(f32 v);
void RodTestSetPushScale(f32 v);
f32 RodTestGetPushZ(void);
f32 RodTestGetPushY(void);
f32 RodTestGetPushX(void);
f32 RodTestGetPushScale(void);
void RodTestDrawForcePage(s16 arg0);
s16 RodTestForcePage(s16 sel, u16 held, u16 pressed, u16 repeat);
void fn_1_1E28C(void);
s16 RodTestAngVelPage(s16 sel, u16 held, u16 pressed, u16 repeat);
void DrawRodTestBody(struct Actor7730* actor);
void RodTestDrawExtraPage(s32 arg0);
s16 RodTestParamPage(s16 value, u16 held, u16 pressed, u16 repeat);
void RodTestDraw(void);
void RodTestFrame(void);
void RodTestRebuild(struct Actor7730* actor);
void RodTestInit(void);
void TexFillTestStackedPage(struct GameTask7730* task);
void TexFillTestDrawStacked(struct GameTask7730* task);
void TexFillTestDrawTiled(struct GameTask7730* task);
void TexFillTestTiledPage(struct GameTask7730* task);
void TexFillTestLoad(void);
void TexFillTestFrame(void);
void TexFillTestInit(void);
GXBool InitTexObjFromDesc(struct Tex7730* tex, GXTexObj* obj, GXTlutObj* tlutObj, GXTlut tlutName);
void TexFillTestSetupTev(struct GameTask7730* task, u32* ids);
void TexFillTestSetupVtx(void);
void TexFillTestInitMatrices(void);
void ChainTestDrawLinks(struct RopeNode7730* nodes, s32 count, Mtx mtx);
void ChainModelLoadStep(void);
void ChainModelStartLoad(void);
void ChainModelBuild(struct SprTask7730* task);
void ChainModelReadTask(void);
void DrawFloorGrid11(void);
void ChainTestRestart(struct RopeParams7730* params);
void ChainTestDrawLines(struct RopeParams7730* params);
void SpringChainCameraScreen(void);
void SpringChainDebugScreen(void);
void ChainTestLoad(void);
void ChainTestInit(void);
s32 ChainTestParamInput(struct RopeParams7730* params);
void ChainTestDefaults(struct RopeParams7730* params);
void WaveEquationStep(s32 rows, s32 cols, f32* out, f32* cur, f32* prev);
s32 WaveProjectGrid(Mtx44 proj, Mtx view, s32 rows, s32 cols, f32 near, f32 far);
void WaveDrawGrid(s32 arg0, s32 arg1, s32 rows, s32 cols, f32 arg4, f32 arg5);
void SimCamDefaults(Mtx44 m, Vec* eye, Vec* at);
void WaveDebugScreen(void);
void WaveScreenInit(void);
void SimTestMenu(void);
void SimTestEnter(void);
void SpringChainStep(void);
void DrawSpringChain(s32 count);
void SpringChainInitParams(void);
void SpriteViewerHolderTask(void);
void SpriteViewerPick(void);
void SprSetupFlatColorDraw(void);
void SpringChainAccumulateForces(struct PhysNode7730* nodes, s32 count, Vec* external, f32 k, f32 damping, f32 rest, f32 drag);
void SpringChainTuner(void);
void SpringChainScreenInit(void);
void SpriteViewerFrame(void);
void SpriteViewerLoad(void);
void SpriteViewerEnter(void);

#endif // !__CHALLENGE_DEBUG_TEST_SCREENS_H_
