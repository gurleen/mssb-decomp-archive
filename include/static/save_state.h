#ifndef __STATIC_SAVE_STATE_H_
#define __STATIC_SAVE_STATE_H_

#include "mssbTypes.h"
#include "static/minigame_records.h"
#include "static/save_flags.h"

typedef struct MissionSaveSlot {
    /* 0x0000 */ u8 _0000[0xAF8];
    /* 0x0AF8 */ union {
        /* 0x0AF8 */ u8 _0AF8[0xB10];
        struct {
            /* 0x0AF8 */ u8 _0AF8_pad[0x1606 - 0xAF8];
            /* 0x1606 */ s8 _1606;
        };
    };
    /* 0x1608 */ u8 _1608[0x441B - 0x1608];
    /* 0x441B */ u8 _441B;
    /* 0x441C */ u8 _441C[0x4508 - 0x441C];
} MissionSaveSlot; // size: 0x4508

// The game's copy of the saved data
typedef struct SaveData {
    union {
        /* 0x0000 */ u8 blocks[3][0x4508];
        /* 0x0000 */ MissionSaveSlot slots[3];
    };
    /* 0xCF18 */ u8 _CF18[0x36];
    /* 0xCF4E */ u8 _CF4E[0x10];
    /* 0xCF5E */ u8 occupied[3];
    /* 0xCF61 */ u8 _CF61[0xCF64 - 0xCF61];
} SaveData; // size: 0xCF64

extern SaveData lbl_80354768;

#endif // !__STATIC_SAVE_STATE_H_
