#ifndef __GAME_SCOREBOARD_H_
#define __GAME_SCOREBOARD_H_

#include "game/stat_types.h"

typedef struct {
    /* 0x0 */ u8 team : 5;
    /* 0x0 */ u8 _0b : 3;
    /* 0x1 */ u8 _1a : 2;
    /* 0x1 */ u8 order : 4;
    /* 0x1 */ u8 _1c : 2;
    /* 0x2 */ u8 _2 : 4;
    /* 0x2 */ u8 inning : 4;
    /* 0x3 */ u8 position : 4;
    /* 0x3 */ u8 _3b : 4;
} Unk12D0Slot; // size: 0x4

typedef struct {
    /* 0x0 */ u16 _0 : 5;
    /* 0x0 */ u16 _0b : 4;
    /* 0x1 */ u16 _1 : 4;
    /* 0x1 */ u16 _1b : 3;
    /* 0x2 */ s8 _2;
    /* 0x3 */ u8 _3;
} Unk12D0Play; // size: 0x4

typedef struct GameScoreboard {
    /* 0x00 */ u8 _00[8];
    // Column 0 holds totals. The menu initializes all four rows together.
    union {
        struct {
            /* 0x08 */ u16 runs[2][19];
            /* 0x54 */ s16 _54[2][19];
        };
        /* 0x08 */ u16 rows[4][19];
    };
    // The batter log scans 50 slots, overlapping the first team's pitcher list.
    union {
        /* 0xA0 */ s8 _A0[50];
        struct {
            /* 0xA0 */ u8 _A0_pad[0xBE - 0xA0];
            /* 0xBE */ s8 pitchers[2][10][2]; // roster index and first inning
        };
    };
    /* 0xE6 */ s8 catchers[2][5];
    /* 0xF0 */ u8 _F0[2];
    /* 0xF2 */ u8 winner; // 2 for a tie
    /* 0xF3 */ s8 winningPitcher;
    /* 0xF4 */ s8 _F4;
    /* 0xF5 */ s8 _F5;
    /* 0xF6 */ u8 _F6;
    /* 0xF7 */ u8 _F7;
    /* 0xF8 */ s8 _F8[2];
    /* 0xFA */ s8 _FA;
    /* 0xFB */ s8 _FB;
    /* 0xFC */ s8 _FC;
    /* 0xFD */ s8 _FD;
    /* 0xFE */ s8 _FE;
    /* 0xFF */ s8 _FF;
    /* 0x100 */ s8 _100;
    /* 0x101 */ s8 mvpRosterID[2];
    /* 0x103 */ s8 mvpCharID;
    /* 0x104 */ u8 _104;
    /* 0x105 */ u8 _105[3];
} GameScoreboard; // size: 0x108

extern Unk12D0Slot lbl_80353260[2][9];
extern Unk12D0Play lbl_803532A8[2][100];
extern Unk12D0PitcherStats lbl_803535C8[2][9];
extern Unk12D0PlayerStats lbl_803537E4[2][9];
extern GameScoreboard lbl_80353A90;

#endif // !__GAME_SCOREBOARD_H_
