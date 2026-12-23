#ifndef __STATIC_MISSION_TABLES_H_
#define __STATIC_MISSION_TABLES_H_

#include "static/mission_state.h"

typedef struct ChallengeTeam {
    /* 0x0 */ u8 chance[8];
    /* 0x8 */ u8 _8;
    /* 0x9 */ s8 bonus[3];
    /* 0xC */ u8 _C;
    /* 0xD */ s8 _D;
    /* 0xE */ u8 _E;
} ChallengeTeam; // size: 0xF

typedef struct MissionGoal {
    /* 0x0 */ s16 type; // -1 for an unused mission
    /* 0x2 */ s16 target;
    /* 0x4 */ s16 flags;
    /* 0x6 */ s16 level;
    /* 0x8 */ s16 _8;
} MissionGoal; // size: 0xA

typedef struct MissionUnlock {
    /* 0x0 */ s16 textId;
    /* 0x2 */ s16 type;
    /* 0x4 */ s16 count;
    /* 0x6 */ s16 level;
    /* 0x8 */ s16 _8;
} MissionUnlock; // size: 0xA

typedef struct ChallengeInnings {
    /* 0x0 */ u8 regular;
    /* 0x1 */ u8 bowser;
    /* 0x2 */ u8 _2;
} ChallengeInnings; // size: 0x3

extern ChallengeTeam lbl_80109420[13];
extern ScoutFlagTable lbl_801094E4[55];
extern MissionGoal gStarMissionDefs[32][10];
extern MissionUnlock lbl_8010A768[32][10];
extern s16 lbl_8010B3E8[34];
extern s16 lbl_8010B42C[6];
extern s16 lbl_8010B438[6];
extern s16 lbl_8010B444[5][11];
extern f32 lbl_8010B4B4[5][11];
extern f32 lbl_8010B590[4][7];
extern ChallengeInnings lbl_8010B600[4];
extern u8 lbl_803CB8F0[8];

#endif // !__STATIC_MISSION_TABLES_H_
