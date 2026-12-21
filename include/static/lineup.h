#ifndef __STATIC_LINEUP_H_
#define __STATIC_LINEUP_H_

#include "mssbTypes.h"

// Indexed by team and roster entry. Game setup uses position zero for the pitcher.
typedef struct LineupEntry {
    /* 0x0 */ s8 rosterIndex;
    /* 0x1 */ s8 battingSlot;
    /* 0x2 */ s8 position;
    /* 0x3 */ s8 present;
} LineupEntry; // size: 0x4

extern LineupEntry lbl_80353B98[2][9];
extern LineupEntry lbl_80354720[2][9];

#endif // !__STATIC_LINEUP_H_
