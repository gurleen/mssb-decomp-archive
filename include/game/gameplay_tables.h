#ifndef __GAME_GAMEPLAY_TABLES_H_
#define __GAME_GAMEPLAY_TABLES_H_

#include "game/play_types.h"

// Field positions and fielding
extern VecXZ lbl_3_data_4290[7][2];
extern VecXZ lbl_3_data_4300[9];
extern f32 lbl_3_data_4348[7][2];
extern u8 lbl_3_data_4380[8];

typedef struct {
    /* 0x00 */ f32 _00;
    /* 0x04 */ f32 _04;
    /* 0x08 */ f32 _08;
    /* 0x0C */ f32 _0C;
    /* 0x10 */ f32 _10;
} Rep540Friction; // size: 0x14

extern Rep540Friction lbl_3_data_4388[7];
extern Rep540Friction lbl_3_data_4414;
extern f32 lbl_3_data_4428[7];
extern VecXZ g_BaseCoords[5];
extern f32 lbl_3_data_446C[2];
extern f32 lbl_3_data_4474[4];
extern VecXZ lbl_3_data_4484[6];
extern VecXZ lbl_3_data_44B4[11];
extern VecXZ lbl_3_data_450C[9];
extern VecXZ lbl_3_data_4554[4][3];
extern VecXZ lbl_3_data_45B4[4];
extern VecXZ lbl_3_data_45D4[4];
extern f32 lbl_3_data_45F4[2];
extern f32 lbl_3_data_45FC;
extern u8 lbl_3_data_4600;
extern f32 lbl_3_data_4604;
extern u8 lbl_3_data_4608;
extern s16 lbl_3_data_460C[6];

typedef struct {
    /* 0x00 */ f32 chemBobbleMults[2];
    /* 0x08 */ f32 chemMult[3];
    /* 0x14 */ f32 chemBattingMult[3];
} ChemistryEffects;

extern ChemistryEffects lbl_3_data_4618;
extern s16 lbl_3_data_4638[4];
extern f32 lbl_3_data_4640[2][22];
extern f32 lbl_3_data_46F0;
extern f32 lbl_3_data_46F4;
extern u8 lbl_3_data_46F8[2][9];
extern u8 lbl_3_data_470C[2];
extern u8 lbl_3_data_4710[2];
extern u8 lbl_3_data_4714[2][4][6];
extern u8 lbl_3_data_4744[24];
extern u8 lbl_3_data_475C;
extern f32 lbl_3_data_4760[3];
extern f32 lbl_3_data_476C[5];
extern f32 lbl_3_data_4780[5];
extern f32 lbl_3_data_4794[10];
extern f32 lbl_3_data_47BC[5];

typedef struct {
    /* 0x00 */ f32 _00;
    /* 0x04 */ f32 _04;
    /* 0x08 */ f32 _08;
    /* 0x0C */ f32 _0C;
    /* 0x10 */ f32 _10;
} FielderReachParams; // size: 0x14

extern FielderReachParams lbl_3_data_47D0[6];
extern f32 lbl_3_data_4848;
extern s16 lbl_3_data_484C[10];
extern s16 lbl_3_data_4860[4][3];
extern f32 lbl_3_data_4878[2];
extern s16 lbl_3_data_4880;

typedef struct {
    /* 0x0 */ f32 _0;
    /* 0x4 */ f32 _4;
    /* 0x8 */ f32 _8;
    /* 0xC */ f32 _C;
} FielderDiveParams; // size: 0x10

extern FielderDiveParams lbl_3_data_4884[2];
extern s16 lbl_3_data_48A4[3][5];
extern f32 lbl_3_data_48C4;
extern s16 lbl_3_data_48C8[2][12];
extern u8 lbl_3_data_48F8[8];
extern u8 lbl_3_data_4900[2][3];
extern u8 lbl_3_data_4908[2];
extern f32 lbl_3_data_490C[2][3];
extern s16 lbl_3_data_4924[2][3];
extern f32 lbl_3_data_4930[43];

// Running and sliding
extern s16 lbl_3_data_49DC[44];
extern VecXZ lbl_3_data_4A34[4];
extern VecXZ lbl_3_data_4A54[2][13];
extern f32 lbl_3_data_4B24;
extern VecXZ lbl_3_data_4B28[3];
extern s16 lbl_3_data_4B40[2];
extern f32 lbl_3_data_4B44;
extern s16 lbl_3_data_4B48[4];
extern f32 lbl_3_data_4B50;
extern s16 lbl_3_data_4B54;
extern VecXYZ lbl_3_data_4B58[4];
extern f32 lbl_3_data_4B88[2];
extern s16 lbl_3_data_4B90[4];
extern f32 lbl_3_data_4B98;
extern s16 lbl_3_data_4B9C[6];
extern u8 bodyCheckProbabiliities[5][5];
extern f32 lbl_3_data_4BC4[10];
extern f32 runnerVelocityLookup[22];
extern f32 lbl_3_data_4C44[4];
extern s16 lbl_3_data_4C54[12];

// Bat contact and launch angles
#define FRAME_COUNT_HIT_WINDOW 15

extern VecXYZ maybeInitialBatPos;

typedef struct _BatNearFarReach {
    f32 near, far;
} BatNearFarReach;

extern BatNearFarReach batContactRange[2];
extern f32 lbl_3_data_4C88[3];
extern u8 ballContactArray[2][5][2][2][4];
extern f32 ContactPerfectThresholds[3][3];
extern s16 hittableFrameInd[2][FRAME_COUNT_HIT_WINDOW];
extern s16 BattingAngleRanges[3][2][15][2];
extern s16 BarrelBatterBattingAngleRanges[3][2][15][2];
extern s16 ToyFieldBattingAngleRanges[3][2][15][2];
extern s16 HitVertTrajRanges[2][5][5][2];
extern s16 toyFieldHitVertTraj[2][5][5][2];
extern s16 CaptainStarSwingBattingVerticalAngleRanges[12][5][2];
extern s16 NonCaptainStarSwingBattingVerticalAngleRanges[3][5][2];
extern s16 bODHitVertTraj[5][5][2];
extern s16 bB_launchAngles[2][3];
extern s16 lbl_3_data_54F8[2][2];

typedef struct {
    u8  bottom, low, mid, high, top;
} trajZones;

extern trajZones BattingVerticalAngleRangeProbabilities[3][2][2][5];
extern trajZones ToyFieldBattingVerticalAngleRanges[3][2][2][5];
extern trajZones bODTrajProbabilities[5];

// Power, bunts and hit trajectories

typedef struct {
    s16 powerLower;
    s16 powerUpper;
    s16 addedGravity;
} hitball_power_range;

extern hitball_power_range lbl_3_data_5774[2][5];
extern hitball_power_range lbl_3_data_57B0[4][5];
extern hitball_power_range lbl_3_data_5828[2][5];
extern hitball_power_range lbl_3_data_5864[2][5];
extern hitball_power_range lbl_3_data_58A0[12][5];
extern hitball_power_range lbl_3_data_5A08[3][5];
extern sAng lbl_3_data_5A64[5][2][2];
extern s16 buntVerticalAngles[5][2][2][2];
extern u8 buntPower[5][2];
extern u8 swingSoundFrame[2][4];
extern f32 lbl_3_data_5AF0[2];
extern f32 lbl_3_data_5AF8[3][5];

// Per hit type. _0[0..1] are power percentages and _0[2..3] are trajectory
// flags. Each pair is indexed [0] with easy batting and [1] without. The code
// indexes _0 as one array (e.g. _0[3 - easyBatting]), and converts the power
// values to float as signed ints.
typedef struct {
    /* 0x00 */ s32 _0[4];
    /* 0x10 */ u32 _10;
} trajOptions_s;

extern trajOptions_s hitTrajOptions[19];
extern VecXYZ s_ballCurveData[2];
extern s16 lbl_3_data_5CD4[4];
extern f32 lbl_3_data_5CDC[11];
extern f32 lbl_3_data_5D08[5];

typedef struct _HitFloats {
    /*0x00*/ f32 minStarHitVelo;
    /*0x04*/ f32 DKStarAngleDelta;
    /*0x08*/ f32 DKStarHangtimePercentStart;
    /*0x0C*/ f32 DKStarHangtimePercentEnd;
    /*0x10*/ f32 eggVeloMaintainedOnBounce;
    /*0x14*/ f32 bulletStarEnergyMultiplier;
    /*0x18*/ f32 garlicSpreadLower;
    /*0x1C*/ f32 garlicSpreadUpper;
    /*0x20*/ f32 overChargeLerpBtwnSlapAndChargePower;
    /*0x24*/ f32 regularBoxSpeedMult;
    /*0x28*/ f32 centeringBoxSpeedMult;
    /*0x2C*/ f32 moonshotMult;
} HitFloats;

extern HitFloats g_hitFloats;

typedef struct _HitShorts {
    /*0x00*/ s16 frameChargeDownEnds;
    /*0x02*/ s16 framesUntilChargeIsEnabled;
    /*0x04*/ s16 _04;
    /*0x06*/ s16 framesOnGroundBeforeCheckingMinStarVelo;
    /*0x08*/ s16 fireballStunFrames;
    /*0x0A*/ s16 unused_alternateFireballStunFrames;
    /*0x0C*/ s16 NEggBounces;
    /*0x0E*/ s16 _0C;
    /*0x10*/ s16 framesBeforeGroundWhenGarlicSplits;
    /*0x12*/ s16 invisibleBallStartFrame[2]; // star swings 11 and 12
    /*0x16*/ s16 invisibleBallEndFrame[2];
    /*0x1A*/ s16 regularHitGamePause;
    /*0x1C*/ s16 captainStarHitGamePause;
    /*0x1E*/ s16 moonshotGamePause;
} HitShorts;

extern HitShorts g_hitShorts;

// Pitching and player modifiers
extern s16 lbl_3_data_5D6C[19][7];
extern f32 lbl_3_data_5E78[2];
extern f32 lbl_3_data_5E80[3][2];
extern f32 lbl_3_data_5E98[6];
extern f32 lbl_3_data_5EB0[2];
extern f32 lbl_3_data_5EB8[3];
extern f32 lbl_3_data_5EC4[3];
extern f32 lbl_3_data_5ED0[3];
extern s16 lbl_3_data_5EDC[22];
extern f32 lbl_3_data_5F08[13];
extern s16 lbl_3_data_5F3C[4];
extern u8 lbl_3_data_5F44[12];
extern u8 lbl_3_data_5F50[2][5];
extern f32 lbl_3_data_5F5C[8];
extern s16 lbl_3_data_5F7C[10];
extern f32 lbl_3_data_5F90[12];
extern s16 lbl_3_data_5FC0[2];
extern f32 lbl_3_data_5FC4[12];

// Challenge starts, rewards and scoring

typedef struct {
    /* 0x0 */ s16 scoreDifference;
    /* 0x2 */ s16 outs;
    /* 0x4 */ s16 occupiedBases; // 0x1, 0x10 and 0x100 for first, second and third
    /* 0x6 */ s16 batter;
} ChallengeStartDB8; // size 0x8

extern ChallengeStartDB8 lbl_3_data_5FF4[2][4][2];
extern s16 lbl_3_data_6074[4];
extern s16 lbl_3_data_607C[16];
extern u8 lbl_3_data_609C[12][6];
extern u8 lbl_3_data_60E4[6][2];
extern u8 lbl_3_data_60F0;

typedef struct {
    /* 0x0 */ u8 moonShotCost;
    /* 0x1 */ u8 captainStarCost;
    /* 0x2 */ u8 nonCaptain_CaptainStarCost;
    /* 0x3 */ u8 regularStarCost;
} StarPowerCosts;

extern StarPowerCosts starPowerCosts;
extern u8 lbl_3_data_60F8[12];
extern u8 lbl_3_data_6104[8];
extern f32 lbl_3_data_610C[6];
extern f32 lbl_3_data_6124[3];

#endif // !__GAME_GAMEPLAY_TABLES_H_
