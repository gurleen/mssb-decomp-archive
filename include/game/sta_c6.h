#ifndef __GAME_sta_c6_H_
#define __GAME_sta_c6_H_

#include "mssbTypes.h"
#include "Dolphin/mtx.h"
#include "Dolphin/GX/GXTypes.h"

struct StaC6Draw;
struct StaC6Shape;
struct StadiumObjectCollision;
struct StadiumSort1D58;

int StaC6SingleFlaggedSlot(void);
BOOL StaC6AllSlotsFlagged(void);
void StaC6LoopAnimShort(void* arg);
void StaC6LoopAnimLong(void* arg);
void StaC6PanelUpdateMatrices(struct StaC6Draw* draw);
void StaC6ObjBlendColor(struct StaC6Draw* draw, f32 t);
s32 StaC6GetTexelSize(struct StaC6Shape* shape);
void StaC6DecodeTexel(GXColor* dst, u8 format, void* src);
void StaC6PanelApplyColors(struct StaC6Draw* draw);
void StaC6PickNextBlendColor(struct StaC6Draw* draw);
GXColor* StaC6GetRandomColor(void);
void StaC6PanelResetColor(struct StaC6Draw* draw);
void StaC6PanelSetTevMode(struct StaC6Draw* draw);
void StaC6BaseBoardRestoreParts(void* arg);
void StaC6BaseBoardShowRunners(void* arg);
void StaC6SlotBoardRestoreParts(void* arg);
void StaC6SlotBoardShowFlagged(void* arg);
void StaC6ResetSlotAnims(void);
void StaC6SlotDrawAttachment(void* arg);
void StaC6SlotAnimate(void* arg);
void StaC6PanelDrawNoRecolor(void* arg);
void StaC6PanelDraw(void* arg);
void StaC6LatchHitPanel(void);
void StaC6PanelOnHit(s32 idx);
void StaC6BuildObjSortList(Mtx view, struct StadiumSort1D58* sort);
void StaC6FrameUpdate(void);
struct StadiumObjectCollision* StaC6HazardMatrix(s32 idx, Mtx m);
void StaC6ObjsBuildBounds(void);
void StaC6ObjInstallCallbacks(void* arg);
u8 StaC6BuildObjs(void** files, s32* indices);
u8 StaC6RebuildObjs(void);
void StaC6Setup(void** files);

#endif // !__GAME_sta_c6_H_
