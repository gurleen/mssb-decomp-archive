#ifndef __CHALLENGE_MODEL_TEST_H_
#define __CHALLENGE_MODEL_TEST_H_

#include "mssbTypes.h"
#include "Dolphin/mtx.h"

struct Sort74A0;
struct Model74A0;
struct ModelTable74A0;
struct Shape74A0;
struct Particle74A0;
struct Camera74A0;
struct Emitter74A0;

s32 CompareKeyDescending(struct Sort74A0* a, struct Sort74A0* b);
struct Particle74A0* ChallengeSortListByKey(struct Particle74A0* list, s32 count);
void SetupDirectTexDraw3D(void);
void SetupDirectColorBlend(void);
void DrawTwoSidedCtrlQuad(struct Particle74A0* p);
BOOL PanelTask(struct Emitter74A0* e);
void PanelVelocityFromAngle(struct Particle74A0* p, f32 angle);
void RespawnPanel(struct Particle74A0* p);
void ScatterPanels(struct Emitter74A0* e);
void SpawnPanelTaskB(void);
void SpawnPanelTaskA(void);
s32 GeoComponentSize(u8 fmt);
void ModelTestDrawGeo(struct Shape74A0* shape, Mtx mtx);
void ModelTestDrawEntry(struct Model74A0* model, Mtx mtx);
void ModelTestDrawEntries(struct ModelTable74A0* table, Mtx mtx);
void DrawTexturedModelQuad(void);
void ModelTestDrawBoneMarkers(void);
void DrawAxisMarker(Mtx m, struct Camera74A0* cam, u8 r, u8 g, u8 b, u8 a);
void DrawFloorGrid49(void);
void ModelTestResetLights(void);
void ModelTestInitLights(void);
void ModelTestPadMoveObject(void);
void ModelTestCamera(void);
void ModelTestInitCamera(void);
void ModelTestMenu(void);
void ModelTestFrame(void);
void ModelTestBuildActors(void);
void ModelTestLoadStep(void);
void ModelTestApplyLight(struct Model74A0* model);
void fn_1_1D10C(void);
void ModelTestDrawModels(void);
void ModelTestLoadTask(void);
void ModelTestReset(void);
void ModelTestEnter(void);

#endif // !__CHALLENGE_MODEL_TEST_H_
