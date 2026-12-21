#ifndef __STATIC_GAME_OPTIONS_H_
#define __STATIC_GAME_OPTIONS_H_

#include "mssbTypes.h"

typedef struct _GameControlOptions {
    /* 0x0 */ u8 _0;
    /* 0x1 */ u8 _1;
    /* 0x2 */ bool autoRunning;
    /* 0x3 */ bool autoFielding;
    /* 0x4 */ bool dropSpot;
    /* 0x5 */ bool _5;
    /* 0x6 */ bool easyBatting;
} GameControlOptions; // size: 0x7

typedef struct _GameInitOptions {
    /* 0x00 */ u8 inningSetting;
    /* 0x01 */ u8 _1;
    /* 0x02 */ u8 _2;
    /* 0x03 */ u8 _3;
    /* 0x04 */ u8 starSkillsSetting;
    /* 0x05 */ u8 runsNeededForMercy;
    /* 0x06 */ u8 _6;
    /* 0x07 */ GameControlOptions controlOptions[4];
    /* 0x23 */ u8 _23;
    /* 0x24 */ u8 outputMode;
    /* 0x25 */ u8 rumble;
    /* 0x26 */ u8 _26;
    /* 0x27 */ u8 _27;
} GameInitOptions; // size: 0x28

extern GameInitOptions gameInitOptions;

#endif // !__STATIC_GAME_OPTIONS_H_
