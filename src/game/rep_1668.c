#include "game/rep_1668.h"
#include "header_rep_data.h"
#include "game/UnknownHomes_Game.h"
#include "game/rep_1610.h"
#include "game/rep_16B8.h"
#include "game/rep_2BF8.h"
#include "static/UnknownHomes_Static.h"
#include "static/static_80021188.h"

extern struct {
    /* 0x00 */ u8 _00[0x97];
    /* 0x97 */ u8 _97;
    /* 0x98 */ u8 _98;
    /* 0x99 */ u8 _99;
} lbl_3_common_bss_32724;

// .text:0x0009143C size:0xE4 mapped:0x806D04D0
void fn_3_9143C(void) {
    if (g_GameLogic.gameStatus == GAME_STATUS_LIVE_BALL && lbl_3_common_bss_32724._97 == 0) {
        lbl_3_common_bss_32724._97 = 1;
        if (g_d_GameSettings.GameModeSelected != GAME_TYPE_TOY_FIELD) {
            fn_800B0A5C_insertQueue(fn_3_912B4, 2);
        }
        if (g_d_GameSettings.GameModeSelected == GAME_TYPE_TOY_FIELD) {
            fn_800B0A5C_insertQueue(fn_3_EA340, 2);
        }
    }
    if (g_d_GameSettings.GameModeSelected != GAME_TYPE_PRACTICE && lbl_3_common_bss_32724._99 != 0) {
        if (lbl_3_common_bss_32724._98 == 0) {
            fn_800B0A5C_insertQueue(fn_3_93D5C, 2);
        } else {
            lbl_3_common_bss_32724._98 = 2;
        }
    }
}
