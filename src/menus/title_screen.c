#include "menus/title_screen.h"
#include "menus/scene_storage.h"
#include "static/message_box.h"
#include "static/game_options.h"
#include "static/scene.h"
#include "menus/scene.h"
#include "menus/yd_step.h"
#include "menus/team_roster_select.h"
#include "header_rep_data.h"
#include "static/UnknownHomes_Static.h"
#include "Dolphin/os.h"
#include "static/screen_fade.h"
#include "static/sound_system.h"
#include "static/static_80062578.h"
#include "static/selection_state.h"
#include "static/match_options_menu.h"
#include "static/mcard_tasks.h"
#include "mssbTypes.h"

typedef struct BootScreensTask0FD8 {
    /* 0x00 */ u8 _00[0x3B];
    /* 0x3B */ u8 _3B;
} BootScreensTask0FD8;

extern BootScreensTask0FD8* BootScreensStart(void);

extern struct {
    /* 0x00 */ u8 _00[0x10];
    /* 0x10 */ s16 _10;
}* gCurrentTask;

u8 lbl_2_bss_B2C4[0x37C];
BootScreensTask0FD8* lbl_2_bss_B2C0;

// .text:0x0008EEC8 size:0x22C
void TitleScreenStep(void) {
    MenuCardState* state = &lbl_2_bss_340234;

    switch (state->_10) {
    case 0:
        if (gMenuState->previousStep != 5) {
            LoadMenuSoundFile(gCurrentTask);
        }
        lbl_2_bss_B2C0 = BootScreensStart();
        state->_10 = 1;
        break;
    case 1:
        switch (lbl_2_bss_B2C0->_3B) {
        case 1:
            break;
        case 2:
            lbl_2_bss_B2C0->_3B = 0;
            state->_10 = 2;
            break;
        case 3:
            lbl_2_bss_B2C0->_3B = 0;
            state->_10 = 3;
            break;
        }
        break;
    case 2:
        TitleLoadSaveStep();
        break;
    case 3:
        TitleSetupDemoGame();
        changeScene(4, 6);
        MenuSetState_menus(4);
        break;
    }
}

// .text:0x0008EDC4 size:0x104
void TitleLoadSaveStep(void) {
    MenuCardState* state = &lbl_2_bss_340234;
    s16 mode;

    switch (state->_18) {
    case 0:
        if (gSaveState._00 == 0) {
            gSystem.rumble = 1;
            McardStartLoadFlow();
            state->_18++;
            break;
        }
    case 1:
        if (gSaveState._00 == 0) {
            mode = gCurrentTask->_10;
            if (mode == 1 || mode == 11) {
                if (mode != 1) {
                    SetSoundOutputMode(OSGetSoundMode());
                }
                gSaveState._00 = 1;
                state->_18++;
            }
            break;
        }
    case 2:
        state->_18 = 0;
        lbl_2_bss_340234._10 = 0;
        MenuSetState_menus(5);
        break;
    }
}

// .text:0x0008ED4C size:0x78
void TitleSetupDemoGame(void) {
    g_d_GameSettings._10 = 2;
    g_d_GameSettings.home_AwaySetting = 0;
    GameRostersFinalize(9, 0, 1);
    ResetMatchOptions();
    lbl_803C5F04.option[3] = 0;
    ResetMatchOptions();
    gameInitOptions.inningSetting = 3;
    g_d_GameSettings.GameModeSelected = GAME_TYPE_DEMO;
}
