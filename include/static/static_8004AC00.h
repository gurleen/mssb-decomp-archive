#ifndef __STATIC_STATIC_8004AC00_H_
#define __STATIC_STATIC_8004AC00_H_

#include "mssbTypes.h"

extern s16 lbl_800FB798[54];
extern s16 lbl_800FB804[54];
extern s16 lbl_800FB870[54];
extern s16 lbl_800FB8DC[54];
extern s16 lbl_800FB948[54];
extern s16 lbl_800FB9B4[54];
extern s16 lbl_800FBA20[54];
extern s16 lbl_800FBA8C[54];
extern s16 lbl_800FBAF8[54];
extern s16 lbl_800FBB64[54];
extern s16 lbl_800FBBD0[54];
extern s16 lbl_800FBC3C[54];
extern s16 lbl_800FBCA8[54];
extern s16 lbl_800FBD14[54];
extern s16 lbl_800FBD80[54];
extern s32 lbl_803CBD0C;

typedef void (*EffectHandler)(void* actor, s32 a, s32 b, f32 t);

void Set_803cb848(int enabled);
s32 fn_8004ABE0(void);
s32 fn_8004ABE8(s32 clear);
void fn_8004AC00(void* actor, s32 a, s32 b, f32 t);
s32 fn_8004ACC4(s32 clear);
s32 fn_8004ACDC(s32 clear);
void fn_8004ACF4(void* actor, s32 a, s32 b, f32 t);
s32 StadiumImpactFxKind(s32 stadium, s32 flags);
void SpawnPlayerDust(s32 player);
void fn_8004AFA8(s32 player);
void EffectSetTexFile(s32 v);
void ModelRunEventHandler(s32 kind, void* actor, s32 a, s32 b, f32 t);
void ModelDispatchEvent(void* actor, s32 action, s32 b, f32 t);
void EffectsReset(void);

// Handlers in units not set up yet
void fn_80062C60(void* actor, s32 a, s32 b, f32 t);
void fn_80062E6C(void* actor, s32 a, s32 b, f32 t);
void fn_8006C3F8(void* actor, s32 a, s32 b, f32 t);
void fn_8006C444(void* actor, s32 a, s32 b, f32 t);

#endif
