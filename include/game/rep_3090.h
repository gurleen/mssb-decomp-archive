#ifndef __GAME_rep_3090_H_
#define __GAME_rep_3090_H_

#include "mssbTypes.h"
#include "Dolphin/mtx.h"

struct Unk3090Track;
struct Unk3090View;
struct Unk3090Pose;

void fn_3_FBD58(void);
void fn_3_FBD70(void);
void fn_3_FBDAC(int id);
void fn_3_FBE24(void);
Vec fn_3_FC2FC(Vec pos, Vec anchor, Vec target, f32 scale, f32 stiffness, f32 damping, f32 length);
void fn_3_FC448(void);
void fn_3_FC938(void);
int fn_3_FCE38(int i, f32 time);
int fn_3_FCEB0(f32 time);
struct lbl_3_common_bss_DE94_s2* fn_3_FCF24(void);
void fn_3_FD408(u32 idx, Vec* pos, f32* angles);
void fn_3_FD4DC(void);
void fn_3_FD51C(int idx);
void fn_3_FD5A8(void);
void fn_3_FD670(void);
BOOL fn_3_FD9FC(void);
void fn_3_FDA1C(void);
BOOL fn_3_FDB30(void);
BOOL fn_3_100018(void);
void fn_3_100038(void);
BOOL fn_3_10007C(void);
void fn_3_1000D8(void);
void fn_3_101CC4(void);
void fn_3_103C30(Vec* pos);
void fn_3_103E7C(f32* angles);
void fn_3_1040D8(void);
void fn_3_104338(void);
void fn_3_1045A8(void);
void fn_3_104740(void);
void fn_3_1048E0(struct Unk3090Track* track, u32 time, s16 channel, u8 depth, struct Unk3090Pose* pose);
void fn_3_104A3C(Vec dir, Mtx44 mtx);
void fn_3_104A88(Vec dir, Mtx44 mtx);
void fn_3_104AD4(Vec* out, Mtx44 mtx);
void fn_3_104B20(Vec* __restrict out, Mtx44 mtx);
void fn_3_104B3C(struct Unk3090Track* track, u32 time, s16 channel, u8 depth, struct Unk3090View* view);
void fn_3_1054CC(void);
void fn_3_1054D0(struct Unk3090Track* track, u32 time, s16 channel);
void fn_3_105A10(Vec* out, Vec* from, Vec* to, f32 t);
void fn_3_105ACC(Quaternion* q, Mtx out);
void fn_3_105BD8(struct Unk3090View* view);
u32 fn_3_105C28(struct Unk3090Track* track, u32 time);
void fn_3_105C84(struct Unk3090Track* track);
void fn_3_105CDC(void);
void fn_3_105E00(s16 x, s16 y, s16 w, s16 h);
void fn_3_106014(f32 x, f32 y, f32 z);
void fn_3_1060D8(void);
BOOL fn_3_10617C(int player, int bone, Vec* out);
void fn_3_106270(Vec* out);
int fn_3_10698C(void** list);
void* fn_3_1069B0(void* base, int index);
void fn_3_1069C0(void);
void fn_3_106BA0(void);

#endif // !__GAME_rep_3090_H_
