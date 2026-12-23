#include "menus/return_from_game.h"
#include "menus/team_select_models.h"
#include "menus/yd_step.h"
#include "header_rep_data.h"
#include "static/UnknownHomes_Static.h"
#include "Dolphin/gx.h"
#include "musyx/musyx.h"
#include "static/screen_fade.h"
#include "mssbTypes.h"


typedef struct MenuTask05F0 {
    /* 0x00 */ u8 _00[0x10];
    /* 0x10 */ s16 _10;
} MenuTask05F0;

extern MenuTask05F0* gCurrentTask;

// Debug menu labels and tables that no code in the module reads
char lbl_2_data_2B78[2][0x20] = { "BAT FIRST", "BAT LAST" };
char lbl_2_data_2BB8[2][0x20] = { "FL", "PC" };
char lbl_2_data_2BF8[4][4] = { "RR", "RL", "LR", "LL" };
char lbl_2_data_2C08[2][0x20] = { "OFF", "ON" };
char lbl_2_data_2C48[5][0x20] = {
    "SELECT DEBUG MENU", "HIDE CHARA SET", "STAR PLAYER SET", "KOOPA STA FLAG SET", "CHALLE LEVEL FREE SET",
};
char lbl_2_data_2CE8[8][0x20] = {
    "1P >", "COM1>", "2P >", "COM2>", "3P >", "COM3>", "4P >", "COM4>",
};
u32 lbl_2_data_2DE8[8] = { 0xFF0F, 0x880F, 0x0FFF, 0x088F, 0xF0FF, 0x808F, 0xF00F, 0x800F };
s16 lbl_2_data_2E08[12] = { 0, 4, 10, 6, 2, 9, 1, 5, 11, 17, 3, 19 };
u8 lbl_2_data_2E20[2][13] = {
    { 0, 2, 6, 8, 4, 10, 1, 3, 7, 5, 9, 11 },
    { 0, 6, 2, 8, 4, 10, 5, 11, 3, 9, 1, 7 },
};
GXColor lbl_2_data_2E3C = { 0 };

s32 lbl_2_bss_1598;

// .text:0x0001A1B4 size:0xF8
void ReturnFromGameStep(void) {
    MenuTask05F0* task = gCurrentTask;

    switch (lbl_2_bss_1598) {
    case 0:
        MenuResetModelSystem();
        task->_10 = 0;
        GXSetCopyClear(lbl_2_data_2E3C, 0xFFFFFF);
        lbl_2_bss_1598 = 1;
        break;
    case 1:
        sndVolume(127, 10, 255);
        lbl_2_bss_1598 = 4;
        break;
    case 2:
        lbl_2_bss_1598 = 4;
        break;
    case 4:
        changeScene(3, 6);
        if (g_d_GameSettings.GameModeSelected != GAME_TYPE_CHALLENGE) {
            MenuSetState_menus(5);
        } else {
            MenuSetState_menus(16);
        }
        break;
    }
}
