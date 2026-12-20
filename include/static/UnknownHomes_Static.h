#ifndef __UNKNOWN_HOMES_STATIC_H_
#define __UNKNOWN_HOMES_STATIC_H_

#include "mssbtypes.h"
#include "Dolphin/mtx.h"

typedef struct _GameInitVariables {
    /*0x00*/ u32 _00; // bit per scene choice in calledWhenStartingMatch
    /*0x04*/ u16 FrameCountWhileNotAtMainMenu;
    /*0x06*/ u8 _06; // 1 Menu,2 InGame/Minigame/Practice/etc
    /*0x07*/ E(u8, GAME_TYPE) GameModeSelected;
    /*0x08*/ bool exhibitionMatchInd;
    /*0x09*/ E(u8, STADIUM_ID) StadiumID;
    /*0x0A*/ u8 miniGameStadiumIndicator;
    /*0x0B*/ u8 _0B;
    /*0x0C*/ u8 maybeHomeAway;
    /*0x0D*/ u8 maybeHomeAway2;
    /*0x0E*/ u8 home_AwaySetting;
    artificial_padding(0x0e, 0x10, u8);
    /*0x10*/ u8 _10;
    /*0x11*/ bool minigamesEnabled;
    /*0x12*/ u8 _12;
    union {
        struct {
            /*0x13*/ u8 _13;
            /*0x14*/ u8 minigameLevels[6]; // IDs 1 through 6
        };
        /*0x13*/ u8 _13_arr[7]; // indexed by MINI_GAME_ID in fn_3_10F1D4
    };
    /*0x1A*/ u8 characterSetUnlocked[6];
    /*0x20*/ s16 _20[4][2];
    /*0x30*/ s16 challengeMinigame_baseCoinsEarned;
    /*0x32*/ u8 bJMatchRelated;
    /*0x33*/ u8 _33;
    /*0x34*/ u8 humanTeamNumber;
    /*0x35*/ u8 _35;
    /*0x36*/ u8 _36;
    /*0x37*/ u8 challengeDifficulty; // unsure
    /*0x38*/ u8 _38;
    /*0x39*/ u8 bJMatchInd;
    /*0x3A*/ u8 _3A;
    /*0x3B*/ u8 someChallengeModeFlag;
    /*0x3C*/ s8 challengeCaptainStarBought[18];
    /*0x4E*/ u8 _4E;
    /*0x4F*/ s8 _4F;
    /*0x50*/ u8 PlayerPorts[2];
    /*0x52*/ u8 _52;
    /*0x53*/ u8 _53;
    /*0x54*/ E(u8, STADIUM_ID) _54;
    /*0x55*/ u8 _55;
    /*0x56*/ u8 _56;
    /*0x57*/ u8 _57;
} GameInitVariables; // size: 0x58

extern GameInitVariables g_d_GameSettings;

typedef struct {
    /*0x00*/ Mtx44 proj;
    /*0x40*/ Mtx view;
    /*0x70*/ Vec eye;
    /*0x7C*/ Vec target;
    /*0x88*/ Vec Up;
    artificial_padding(0x88, 0xa4, Vec);
    /*0xA4*/ f32 zoom; // unsure
} camera_803c639c_s; // size: 0xA8

typedef void (*fn_800528AC_parameter)(camera_803c639c_s*);

extern void fn_800528AC(fn_800528AC_parameter);
extern camera_803c639c_s* fn_80052768_getCamera(int);
extern int fn_8001C67C_animation(int, int);
extern f32 LinearInterpolateToNewRange(f32 value, f32 prevMin, f32 prevMax, f32 nextMin, f32 nextMax);

// Pad state, one element per controller port
typedef struct {
    /* 0x00 */ u16 _00; // buttons held
    /* 0x02 */ u16 _02; // buttons newly pressed
    /* 0x04 */ u16 _04; // newly pressed, or held with key repeat
    /* 0x06 */ u8 _06[0x08 - 0x06];
    /* 0x08 */ s8 _08; // -1 when no controller is connected
    /* 0x09 */ u8 _09[0x0C - 0x09];
    /* 0x0C */ s8 _0C;
    /* 0x0D */ u8 _0D[0x10 - 0x0D];
    /* 0x10 */ s8 _10;
    /* 0x11 */ s8 _11;
    /* 0x12 */ s8 _12;
    /* 0x13 */ s8 _13;
    /* 0x14 */ u8 _14;
    /* 0x15 */ u8 _15;
    /* 0x16 */ u8 _16[0x20 - 0x16];
} lbl_803C77B8_s; // size: 0x20
extern lbl_803C77B8_s lbl_803C77B8[4];

#endif // !__UNKNOWN_HOMES_STATIC_H_
