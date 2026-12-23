#ifndef __STATIC_TEAM_SETUP_H_
#define __STATIC_TEAM_SETUP_H_

#include "mssbTypes.h"
#include "static/character_stats.h"
#include "static/pad_buttons.h"

typedef struct TeamSetup {
    union {
        /* 0x0000 */ CharacterStats chars[12][PLAYERS_PER_TEAM];
        /* 0x0000 */ CharacterStats characters[54]; // by character ID, first six rows
    };
    /* 0x4380 */ u8 lineups[12][4][18];
    /* 0x46E0 */ s32 captains[2];
    /* 0x46E8 */ void* _46E8;
    /* 0x46EC */ void* _46EC;
    /* 0x46F0 */ void* _46F0;
    /* 0x46F4 */ void* _46F4;
    /* 0x46F8 */ s8 ports[4];
    /* 0x46FC */ s8 _46FC[4];
    /* 0x4700 */ u8 setupFlags[8];
    /* 0x4708 */ u8 _4708;
    /* 0x4709 */ u8 captainSlots[2];
    /* 0x470B */ u8 _470B[2];
    /* 0x470D */ u8 logos[2];
    /* 0x470F */ u8 stars[2];
    /* 0x4711 */ u8 _4711;
    /* 0x4712 */ u8 _4712[2];
    /* 0x4714 */ u8 _4714[0x4720 - 0x4714];
    /* 0x4720 */ s32 _4720[2];
    /* 0x4728 */ u8 _4728;
    /* 0x4729 */ u8 _4729;
    /* 0x472A */ u8 _472A;
    /* 0x472B */ u8 _472B;
    /* 0x472C */ PadButtons pads[4];
    /* 0x4744 */ u8 _4744[0x4748 - 0x4744];
    /* 0x4748 */ struct SlotTask0C50* _4748;
    /* 0x474C */ struct SlotTask0C50* _474C;
    /* 0x4750 */ u8 _4750;
    /* 0x4751 */ u8 _4751;
    /* 0x4752 */ u8 _4752;
    /* 0x4753 */ u8 _4753;
    /* 0x4754 */ u8 _4754;
    /* 0x4755 */ u8 _4755;
    union {
        // IDs -1 and 54 select the bytes on either side of the 54 character flags.
        /* 0x4756 */ u8 availabilityWithSentinels[56];
        struct {
            /* 0x4756 */ u8 _4756;
            /* 0x4757 */ u8 _4757[54];
            /* 0x478D */ u8 _478D[2][54];
            /* 0x47F9 */ s8 _47F9[2][9][9];
            /* 0x489B */ u8 _489B[2][9];
            /* 0x48AD */ u8 _48AD;
        };
        struct {
            /* 0x4756 */ u8 _4756_pad[0x4760 - 0x4756];
            /* 0x4760 */ u16 _4760; // cleared as a halfword on the order screen
        };
    };
    /* 0x48AE */ u8 _48AE;
    /* 0x48AF */ u8 _48AF;
    /* 0x48B0 */ u8 _48B0;
    /* 0x48B1 */ u8 _48B1;
    /* 0x48B2 */ u8 _48B2;
    /* 0x48B3 */ u8 _48B3;
    /* 0x48B4 */ u8 _48B4;
    /* 0x48B5 */ u8 _48B5[0x48C0 - 0x48B5];
} TeamSetup; // size: 0x48C0

extern TeamSetup gGameSetup;

#endif // !__STATIC_TEAM_SETUP_H_
