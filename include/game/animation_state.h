#ifndef __GAME_ANIMATION_STATE_H_
#define __GAME_ANIMATION_STATE_H_

#include "game/play_types.h"

extern ThrowState g_UnkThrowing_31ACC[4];
extern FielderAnimationState g_UnkAnimation_31EAC[9];
extern RunnerAnimationState lbl_3_common_bss_321A0[4];
extern AnimationState32220 lbl_3_common_bss_32220;
extern AnimationState32230 lbl_3_common_bss_32230;
extern u8 lbl_3_common_bss_32234[6];

typedef struct {
    /* 0x0 */ f32 _0;
    /* 0x4 */ f32 _4; // heading calculated from the camera vectors
} CameraAngleState;

extern CameraAngleState lbl_3_common_bss_3223C;

#endif // !__GAME_ANIMATION_STATE_H_
