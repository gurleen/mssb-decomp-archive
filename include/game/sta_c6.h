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
void fn_3_E5A84(struct StaC6Draw* draw);
void StaC6ObjBlendColor(struct StaC6Draw* draw, f32 t);
s32 fn_3_E5E14(struct StaC6Shape* shape);
void StaC6DecodeTexel(GXColor* dst, u8 format, void* src);
void fn_3_E5FEC(struct StaC6Draw* draw);
void fn_3_E6410(struct StaC6Draw* draw);
GXColor* fn_3_E64A8(void);
void fn_3_E6528(struct StaC6Draw* draw);
void fn_3_E6578(struct StaC6Draw* draw);
void fn_3_E6638(void* arg);
void fn_3_E6684(void* arg);
void fn_3_E671C(void* arg);
void fn_3_E6798(void* arg);
void StaC6ResetSlotAnims(void);
void fn_3_E68A8(void* arg);
void fn_3_E698C(void* arg);
void fn_3_E6A48(void* arg);
void fn_3_E6D90(void* arg);
void fn_3_E7350(void);
void fn_3_E7364(s32 idx);
void fn_3_E7388(Mtx view, struct StadiumSort1D58* sort);
void fn_3_E7424(void);
struct StadiumObjectCollision* StaC6HazardMatrix(s32 idx, Mtx m);
void StaC6ObjsBuildBounds(void);
void StaC6ObjInstallCallbacks(void* arg);
u8 StaC6BuildObjs(void** files, s32* indices);
u8 StaC6RebuildObjs(void);
void StaC6Setup(void** files);

#endif // !__GAME_sta_c6_H_
