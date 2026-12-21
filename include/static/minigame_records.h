#ifndef __STATIC_MINIGAME_RECORDS_H_
#define __STATIC_MINIGAME_RECORDS_H_

#include "mssbTypes.h"

// A player's stat block: six ratings, the order they are shown in, and two bonuses
typedef struct StatBlock {
    /* 0x00 */ s16 ratings[6];
    /* 0x0C */ u8 order[6];
    /* 0x12 */ u8 rank;
    /* 0x13 */ u8 _13;
    /* 0x14 */ u8 charId;
    /* 0x15 */ u8 _15;
} StatBlock; // size: 0x16

typedef struct StatTotals {
    /* 0x00 */ s16 stats[6];
    /* 0x0C */ s16 rankBonus;
    /* 0x0E */ s16 bonus;
} StatTotals; // size: 0x10

// The initial scores use three 32-bit fields before the save copy narrows the last two.
typedef struct MinigameRecordDefault {
    /* 0x0 */ s32 score;
    /* 0x4 */ s32 tieBreak;
    /* 0x8 */ s32 charId;
} MinigameRecordDefault; // size: 0xC

extern MinigameRecordDefault lbl_800E88C4[6][5];
extern MinigameRecordDefault lbl_800E8A2C[5];
extern MinigameRecordDefault lbl_800E8A68[5];

// The five highest scores for each mode are stored in descending order.
typedef struct MinigameRecord {
    /* 0x0 */ s32 score;
    /* 0x4 */ s16 tieBreak;
    /* 0x6 */ s16 charId;
} MinigameRecord; // size: 0x8

typedef struct MinigameRecords {
    union {
        struct {
            /* 0x000 */ MinigameRecord first[5];
            /* 0x028 */ MinigameRecord rows[6][5];
            /* 0x118 */ MinigameRecord overall[5];
        };
        /* 0x000 */ MinigameRecord byMode[8][5];
    };
    /* 0x140 */ StatBlock slots[32];
    /* 0x400 */ s8 medals[32];
    /* 0x420 */ u8 _420[0x454 - 0x420];
} MinigameRecords; // size: 0x454

extern MinigameRecords lbl_803616CC;

#endif // !__STATIC_MINIGAME_RECORDS_H_
