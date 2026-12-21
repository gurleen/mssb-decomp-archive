#ifndef __GAME_PLAYER_PARAMETERS_H_
#define __GAME_PLAYER_PARAMETERS_H_

#include "mssbTypes.h"

typedef struct _BatterReachStruct {
    /*0x000*/ f32 HorizontalRangeNear;
    /*0x004*/ f32 HorizontalRangeFar;
    /*0x008*/ f32 VerticalRangeFront;
    /*0x00C*/ f32 VerticalRangeBack;
    /*0x010*/ f32 batOffsetFromBatterX;
    /*0x014*/ f32 batOffsetFromBatterZ;
    /*0x018*/ f32 BoxMoveSpeed;
    /*0x01C*/ f32 PitchingHeight;
    /*0x020*/ f32 TrimmedBat;
} BatterReachStruct; // size: 0x24

typedef struct {
    /* 0x000 */ s16 sizes[NUM_CHOOSABLE_CHARACTERS][8];
    /* 0x360 */ s16 mins[8];
} FielderReachTable; // size: 0x370

// Batter reach, bat offsets, movement speed, pitch height and trim by character.
extern BatterReachStruct BatterHitbox[NUM_CHOOSABLE_CHARACTERS];
// Frames for full charge and the start of charge decay.
extern u8 lbl_3_data_7690[NUM_CHOOSABLE_CHARACTERS][2];
// Hit-by-pitch bounds by character set in centimeters (forward, positive X, negative X).
extern u8 lbl_3_data_76FC[32][3];
// Delay before a runner starts moving.
extern u8 lbl_3_data_775C;
// Runner action lengths in frames.
extern u8 lbl_3_data_7760[NUM_CHOOSABLE_CHARACTERS][5];
// Direction change, lead-off and return timing.
extern s16 lbl_3_data_7870[NUM_CHOOSABLE_CHARACTERS][3];

extern FielderReachTable lbl_3_data_79B4;
// Frame limits for the five animation steps.
extern u8 lbl_3_data_7D24[NUM_CHOOSABLE_CHARACTERS][5];
// Fielding animation and release timing.
extern u8 lbl_3_data_7E34[NUM_CHOOSABLE_CHARACTERS][4];
// Frame count for fielding animation 0x26.
extern u8 lbl_3_data_7F0C;
// Reach in centimeters.
extern s16 lbl_3_data_7F10[NUM_CHOOSABLE_CHARACTERS];

typedef struct {
    /* 0x000 */ s16 bySet[32][4];
    /* 0x100 */ u8 padding[4];
} BatterTimingTable; // size: 0x104

extern BatterTimingTable lbl_3_data_7F7C;

#endif // !__GAME_PLAYER_PARAMETERS_H_
