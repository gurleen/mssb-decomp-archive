#ifndef _DOLPHIN_CP_CONTROL_H_
#define _DOLPHIN_CP_CONTROL_H_

#include "Dolphin/mtx.h"

// bitflags
#define CTRL_SCALE       (1 << 0) // 0x1
#define CTRL_ROT_EULER   (1 << 1) // 0x2
#define CTRL_ROT_QUAT    (1 << 2) // 0x4
#define CTRL_TRANS       (1 << 3) // 0x8
#define CTRL_MTX         (1 << 4) // 0x10
#define CTRL_SCALE_QUAT  (1 << 5) // 0x20

typedef struct Srt {
    /* 0x00 */ Vec s;
    /* 0x0C */ union {
        Quaternion r;
        f32 euler[3];
    };
    /* 0x1C */ Vec t;
} Srt;

typedef union ControlParams {
    struct{
    /* 0x00 */ Srt srt;
        Quaternion q;
    };
    /* 0x00 */ struct {
        /* 0x00 */ Mtx m;
    };
} ControlParams;

// This game's Control is 0x44 bytes: ACTSetBoneTrack passes two of a bone's Controls,
// at 0x1C and 0x60, to the CTRL functions, and the stadium code copies 0x44 bytes of one.
typedef struct Control {
    /* 0x00 */ u8 type;
    /* 0x01 */ u8 pad8;
    /* 0x02 */ u16 pad16;
    /* 0x04 */ ControlParams controlParams;
    /* 0x3C */ u8 _3C[0x44 - 0x3C];
} Control; // size: 0x44

extern s32 lbl_803CC1E8;

// control.c
void CTRLSetScale(Control *control, f32 x, f32 y, f32 z);
void CTRLSetRotation(Control *control, f32 x, f32 y, f32 z);
void CTRLSetQuat(Control *control, f32 x, f32 y, f32 z, f32 w);
void CTRLSetTranslation(Control *control, f32 x, f32 y, f32 z);
void CTRLSetMatrix(Control *control, MtxPtr m);
void CTRLGetScale(Control *control, f32 *x, f32 *y, f32 *z);
void CTRLGetRotation(Control *control, f32 *x, f32 *y, f32 *z);
void CTRLGetQuat(Control *control, f32 *x, f32 *y, f32 *z, f32 *w);
void CTRLGetTranslation(Control *control, f32 *x, f32 *y, f32 *z);
void CTRLBuildMatrix(Control *control, Mtx m);
void CTRLBuildMatrix_FlipY(Control *control, Mtx m);
void CTRLBuildMatrix_FlipX(Control *control, Mtx m);
void CTRLBuildMatrix_Flip(Control *control, Mtx m, u32 flip);
void CTRLBuildInverseMatrix(Control *control, Mtx m);
void CTRLInterpolate(Control *dst, Control *from, Control *to, f32 t);
void CTRL_SetQuatUnk(Control *control, f32 x, f32 y, f32 z, f32 w);
void CTRL_GetQuatUnk(const Control *control, f32 *x, f32 *y, f32 *z, f32 *w);

#endif // _DOLPHIN_CP_CONTROL_H_
