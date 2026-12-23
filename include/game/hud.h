#ifndef __GAME_HUD_H_
#define __GAME_HUD_H_

#include "mssbTypes.h"
#include "game/pause_state.h"
#include "game/hud_state.h"
#include "static/menu_screen.h"
#include "static/spani_work.h"

typedef struct UnkTask1770 {
    union {
        /* 0x00 */ void (*update)(void);
        /* 0x00 */ SpaniTask sprites;
    };
    /* 0x18 */ u16 _18;
    /* 0x1A */ u16 _1A;
    /* 0x1C */ u16 _1C[4];
} UnkTask1770;

typedef struct {
    /* 0x0 */ u16 _0;
    /* 0x2 */ u16 _2;
    /* 0x4 */ u16 _4[8];
} PauseLayout; // size: 0x14

typedef struct {
    /* 0x0 */ u16 count;
    /* 0x2 */ u16 frame;
    /* 0x4 */ u16 icons[7];
} PauseOptions; // size: 0x12

extern void* gCurrentTask;

extern SpaniDesc lbl_3_data_D648[11];
extern SpaniDesc lbl_3_data_D7A8[2];
extern PauseLayout lbl_3_data_D7E8[6];
extern PauseOptions lbl_3_data_D860[19];
extern u8 lbl_3_data_D9B8[6][7];
extern SpaniDesc lbl_3_data_D9E4[3];
extern u16 lbl_3_data_DA44[2][3];
extern SpaniDesc lbl_3_data_DA50[52];
extern u16 lbl_3_data_E0D0[8];

#endif // !__GAME_HUD_H_
