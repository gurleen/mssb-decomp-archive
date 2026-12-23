#include "menus/rep_0FD8.h"
#include "menus/scene_storage.h"
#include "static/static_8004A1BC.h"
#include "static/game_options.h"
#include "static/scene.h"
#include "menus/scene.h"
#include "menus/rep_0200.h"
#include "menus/rep_0318.h"
#include "header_rep_data.h"
#include "static/UnknownHomes_Static.h"
#include "Dolphin/os.h"
#include "static/static_8001FE00.h"
#include "static/static_80021188.h"
#include "static/static_80062578.h"
#include "static/selection_state.h"

extern void fn_8004A0FC(void);
extern void McardStartLoadFlow(void);

typedef struct Unk0FD8 {
    /* 0x00 */ u8 _00[0x3B];
    /* 0x3B */ u8 _3B;
} Unk0FD8;

extern Unk0FD8* BootScreensStart(void);

extern struct {
    /* 0x00 */ u8 _00[0x10];
    /* 0x10 */ s16 _10;
}* lbl_803CC1B8;

u8 lbl_2_bss_B2C4[0x37C];
Unk0FD8* lbl_2_bss_B2C0;

// .text:0x0008EEC8 size:0x22C
void TitleScreenStep(void) {
    MenuCardState* state = &lbl_2_bss_340234;

    switch (state->_10) {
    case 0:
        if (lbl_803CBBCC->previousStep != 5) {
            LoadMenuSoundFile(lbl_803CC1B8);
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
        fn_2_8ED4C();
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
        if (lbl_803C50E8._00 == 0) {
            lbl_80366158.rumble = 1;
            McardStartLoadFlow();
            state->_18++;
            break;
        }
    case 1:
        if (lbl_803C50E8._00 == 0) {
            mode = lbl_803CC1B8->_10;
            if (mode == 1 || mode == 11) {
                if (mode != 1) {
                    SetSoundOutputMode(OSGetSoundMode());
                }
                lbl_803C50E8._00 = 1;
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
void fn_2_8ED4C(void) {
    g_d_GameSettings._10 = 2;
    g_d_GameSettings.home_AwaySetting = 0;
    GameRostersFinalize(9, 0, 1);
    fn_8004A0FC();
    lbl_803C5F04.option[3] = 0;
    fn_8004A0FC();
    gameInitOptions.inningSetting = 3;
    g_d_GameSettings.GameModeSelected = 4;
}
