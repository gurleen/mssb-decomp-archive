#include "menus/cursors.h"
#include "static/menu_flags.h"
#include "menus/message_state.h"
#include "static/team_setup.h"
#include "static/roster_copy.h"
#include "static/menu_screen.h"
#include "static/mission_state.h"
#include "static/save_state.h"
#include "static/lineup.h"
#include "static/scene.h"
#include "static/static_800ACF14.h"
#include "menus/rep_0A08.h"
#include "menus/scene.h"
#include "header_rep_data.h"
#include "static/UnknownHomes_Static.h"
#include "string.h"
#include "musyx/musyx.h"
#include "menus/rep_08E8.h"
#include "menus/rep_0C50.h"
#include "menus/rep_0F10.h"
#include "static/static_8001FE00.h"
#include "static/static_8004C9FC.h"
#include "static/mb_subfunc.h"
#include "static/static_80062578.h"
#include "static/sound_bank.h"
#include "static/selection_state.h"

extern u8 lbl_800EFBA4[0x10];

typedef struct MenuTask0A08 {
    /* 0x00 */ u8 _00[0x10];
    /* 0x10 */ s16 _10;
} MenuTask0A08;

extern void* fn_800B0A5C_insertQueue(void (*)(void), s32);
extern void SaveApplyToGame(s32 arg0, u8 arg1);
extern void PopSoundGroupsToBase(void);
extern void MessageWindowRequestClose(void);
extern void McardTaskStart(int, int, int, int, int, int, int, u8, int);
extern void* lbl_803CC1B8;
extern void fn_800B0A14_removeQueue(void);
extern void ScreenBannerTaskInit(void);

#define SET_SCREEN(id)                                                                                                 \
    lbl_8034E978._00 = (id);                                                                                           \
    lbl_8034E978._09 = lbl_8034E978._08;                                                                               \
    lbl_8034E978._08 = lbl_800FEF70[(id)].frame

typedef struct AramEntry0A08 {
    /* 0x0 */ u32 _0[4];
} AramEntry0A08; // size: 0x10

extern int SpaniLoad(AramEntry0A08* entry, int count);
extern void SpaniFree(int arg);
extern void MenuSetState(s32 arg);

// Debug menu tables nothing here reads; rep_0F10 has the same copy and uses it.
char lbl_2_data_1F4D8[4][32] = { "BAT FIRST", "BAT LAST", "FL", "PC" };
char lbl_2_data_1F558[4][4] = { "RR", "RL", "LR", "LL" };
char lbl_2_data_1F568[2][32] = { "OFF", "ON" };
char lbl_2_data_1F5A8[5][32] = {
    "SELECT DEBUG MENU",
    "HIDE CHARA SET",
    "STAR PLAYER SET",
    "KOOPA STA FLAG SET",
    "CHALLE LEVEL FREE SET",
};
char lbl_2_data_1F648[8][32] = {
    "1P >",
    "COM1>",
    "2P >",
    "COM2>",
    "3P >",
    "COM3>",
    "4P >",
    "COM4>",
};
u32 lbl_2_data_1F748[8] = { 0xFF0F, 0x880F, 0x0FFF, 0x088F, 0xF0FF, 0x808F, 0xF00F, 0x800F };
s16 lbl_2_data_1F768[12] = { 0, 4, 10, 6, 2, 9, 1, 5, 11, 17, 3, 19 };
u8 lbl_2_data_1F780[0x44] = {
    0x00, 0x02, 0x06, 0x08, 0x04, 0x0A, 0x01, 0x03, 0x07, 0x05, 0x09, 0x0B, 0x00, 0x00, 0x06, 0x02,
    0x08, 0x04, 0x0A, 0x05, 0x0B, 0x03, 0x09, 0x01, 0x07, 0x00, 0x00, 0x00, 0x02, 0x05, 0x04, 0x03,
    0x08, 0x03, 0x04, 0x05, 0x02, 0x06, 0x00, 0x01, 0x08, 0x06, 0x07, 0x01, 0x02, 0x00, 0x07, 0x04,
    0x04, 0x03, 0x01, 0x02, 0x05, 0x01, 0x02, 0x04, 0x06, 0x08, 0x07, 0x06, 0x08, 0x05, 0x03, 0x03,
    0x05, 0x07, 0x04, 0x06,
};
char lbl_2_data_1F7C4[6][32] = {
    "FIRST",
    "CONTINUE",
    "STRONG FIRST",
    "COPY",
    "DELETE",
    "CANCEL",
};

AramEntry0A08 lbl_2_data_1F884 = { 0x0000040B, 0x400B2CB8, 0x18E3F000, 0x00053454 };
AramEntry0A08 lbl_2_data_1F894 = { 0x0000040B, 0x4037CF5C, 0x18B3A800, 0x00208AF0 };

u16 lbl_2_bss_9E08;

// .text:0x00053408 size:0x1A8
void ChallengeSaveStep(void) {
    switch (lbl_2_bss_33FBCC._00) {
    case 0:
        if (SpaniLoad(&lbl_2_data_1F884, 8) != 0) {
            lbl_2_bss_33FBCC._0D = 0;
            if (lbl_803CBBCC->previousStep == 0x10) {
                lbl_2_bss_33FBCC._00 = 1;
                lbl_8034E9A0._4756 = 1;
            } else {
                lbl_2_bss_33FBCC._00 = 2;
            }
            if (lbl_800E877C._30 == 10 && lbl_803C50E8._47 != 0) {
                changeScene(6, 6);
                changeScene(3, 6);
                SpaniFree(8);
                lbl_800E877C._30 = 9;
                lbl_800E877C._32 = 0;
                MenuSetState(5);
                lbl_2_bss_33FBCC._00 = 0;
                lbl_2_bss_F410._50 = 0;
                lbl_2_bss_9E08 = 0;
                lbl_803C50E8._52 = 0;
            }
        }
        break;
    case 1:
        if (SpaniLoad(&lbl_2_data_1F894, 6) != 0) {
            lbl_2_bss_33FBCC._00 = 2;
        }
        break;
    case 2:
        ChallengeSaveSpawnTask(0x2000);
        lbl_2_bss_33FBCC._00++;
        break;
    case 3:
        break;
    }
}

// .text:0x00052690 size:0xD78
void ChallengeSaveTask(void) {
    s16 result;

    switch (lbl_2_bss_9E08) {
    case 0:
        changeScene(1, 6);
        lbl_2_bss_33FBCC._0F = -1;
        lbl_2_bss_33FBCC._1A = 0;
        lbl_2_bss_F410._54 = 0;
        lbl_2_bss_F410._50 = 0;
        lbl_2_bss_9E08 = 1;
        break;
    case 1:
        ChallengeSaveBannerInit();
        lbl_803C5EA4._36 = 1;
        lbl_803C5EA4._37 = lbl_803C5EA4._38;
        lbl_803C5EA4._38 = 0;
        lbl_2_bss_33FBCC._17 = 0x49;
        if (lbl_8034E9A0._4756 == 1) {
            if (lbl_803C50E8._47 != 0) {
                lbl_2_bss_9E08 = 15;
                break;
            }
            lbl_2_bss_9E08 = 2;
        } else {
            lbl_2_bss_9E08 = 5;
        }
        lbl_2_bss_F410._54 = lbl_80361B20[0xF6];
        break;
    case 2:
        if (lbl_800E877C._30 == 8 || lbl_800E877C._30 == 9) {
            if (lbl_800E877C._30 == 9) {
                lbl_803C50E8._52 = 3;
            } else {
                lbl_803C50E8._52 = 1;
            }
            McardTaskStart(0, 0, 0, 0, 1, 1, 2, lbl_80361B20[0xF6], 0);
            ((MenuTask0A08*)lbl_803CC1B8)->_10 = 0;
            lbl_2_bss_9E08 = 9;
        } else {
            OpenMessageBox(&lbl_803C50E8, 0, 0x34, 0, 0);
            lbl_803C50E8._52 = 2;
            lbl_2_bss_9E08 = 3;
        }
        break;
    case 3:
        switch (lbl_803C50E8.result) {
        case 2:
            if (lbl_800E877C._30 == 9) {
                lbl_803C5EA4._39 = 1;
            } else if (lbl_800E877C._30 == 10) {
                starMissionCompletionTracker._43BC = 0;
            }
            McardTaskStart(0, 0, 0, 0, 1, 1, 2, lbl_80361B20[0xF6], 0);
            ((MenuTask0A08*)lbl_803CC1B8)->_10 = 0;
            lbl_2_bss_9E08 = 9;
            break;
        case 3:
        case 4:
            if (lbl_800E877C._30 == 10) {
                OpenMessageBox(&lbl_803C50E8, 0, 0x35, 0, 0);
                lbl_2_bss_9E08 = 4;
            } else {
                lbl_2_bss_33FBCC._17 = 0x4A;
                lbl_2_bss_33FBCC._0F = -1;
                lbl_2_bss_9E08 = 14;
            }
            break;
        }
        break;
    case 4:
        switch (lbl_803C50E8.result) {
        case 2:
            lbl_2_bss_33FBCC._17 = 0x4A;
            lbl_2_bss_33FBCC._0F = -1;
            lbl_2_bss_9E08 = 10;
            break;
        case 3:
        case 4:
            lbl_2_bss_9E08 = 2;
            break;
        }
        break;
    case 5:
        if (lbl_2_bss_33FBCC._17 != 0x49 && lbl_2_bss_33FBCC._21 == 0 && lbl_2_bss_33FBCC._19 == 0) {
            ChallengeSaveSlotPadInput();
        }
        break;
    case 6:
        ChallengeSaveFileMenuTask();
        break;
    case 7:
        lbl_2_bss_9E08 = 8;
        break;
    case 8:
        switch (MessageWindowPollYesNo(lbl_8034E9A0.pads[0].pressed)) {
        case 0:
            break;
        case 1:
            MessageWindowRequestClose();
            break;
        case 3:
            if (lbl_2_bss_33FBCC._0F != -1) {
                McardTaskStart(0, 0, 0, 0, 1, 1, 2, lbl_8034E9A0._4754, 2);
            } else {
                McardTaskStart(0, 0, 0, 0, 1, 1, 2, lbl_8034E9A0._4754, 0);
            }
            ((MenuTask0A08*)lbl_803CC1B8)->_10 = 0;
            lbl_2_bss_9E08 = 9;
            break;
        case 2:
            MessageWindowRequestClose();
            break;
        case 4:
            lbl_2_bss_33FBCC._17 = 0x4E;
            lbl_2_bss_33FBCC._10 = lbl_2_bss_33FBCC._0F;
            lbl_2_bss_33FBCC._0F = -1;
            lbl_2_bss_9E08 = 5;
            break;
        }
        break;
    case 9:
        result = ((MenuTask0A08*)lbl_803CC1B8)->_10;
        if (result != 0) {
            if (lbl_8034E9A0._4756 == 1) {
                switch (result) {
                case 1:
                    if (lbl_2_bss_33FBCC._0F != -1) {
                        lbl_2_bss_33FBCC._17 = 0x4E;
                        lbl_2_bss_33FBCC._22 = 0x52;
                        lbl_2_bss_33FBCC._10 = lbl_2_bss_33FBCC._0F;
                        lbl_2_bss_33FBCC._0F = -1;
                        lbl_2_bss_9E08 = 5;
                    } else {
                        lbl_2_bss_33FBCC._17 = 0x4B;
                        lbl_2_bss_33FBCC._22 = 0x52;
                        lbl_2_bss_33FBCC._16 = 100;
                        lbl_2_bss_9E08 = 15;
                    }
                    break;
                case 11:
                    if (lbl_2_bss_33FBCC._0F != -1) {
                        lbl_2_bss_33FBCC._22 = 0x52;
                        lbl_2_bss_9E08 = 5;
                    } else {
                        if (lbl_800E877C._30 == 9) {
                            OpenMessageBox(&lbl_803C50E8, 0, 0x24, 0, 0);
                        } else if (lbl_800E877C._30 == 10) {
                            lbl_2_bss_33FBCC._17 = 0x4A;
                            lbl_2_bss_9E08 = 15;
                            break;
                        } else {
                            OpenMessageBox(&lbl_803C50E8, 0, 0x1C, 0, 0);
                        }
                        lbl_2_bss_9E08 = 17;
                    }
                    break;
                default:
                    if (lbl_803C50E8._52 == 2) {
                        lbl_2_bss_9E08 = 2;
                    } else if (lbl_803C50E8._52 == 4) {
                        lbl_2_bss_33FBCC._0E = 1;
                        lbl_2_bss_9E08 = 5;
                    } else if (lbl_803C50E8._52 == 1 || lbl_803C50E8._52 == 3) {
                        lbl_2_bss_33FBCC._17 = 0x4B;
                        lbl_2_bss_33FBCC._16 = 100;
                        lbl_2_bss_9E08 = 15;
                    } else {
                        lbl_2_bss_9E08 = 5;
                    }
                    lbl_2_bss_33FBCC._22 = 0x52;
                    break;
                }
            } else {
                switch (result) {
                case 1:
                    if (lbl_2_bss_33FBCC._0F != -1) {
                        if (lbl_2_bss_33FBCC._15 == 4) {
                            lbl_2_bss_33FBCC._22 = 0x52;
                            lbl_2_bss_33FBCC._0E = 1;
                        } else {
                            lbl_2_bss_33FBCC._17 = 0x4F;
                            lbl_2_bss_33FBCC._22 = 0x52;
                        }
                        lbl_2_bss_33FBCC._10 = lbl_2_bss_33FBCC._0F;
                        lbl_2_bss_33FBCC._0F = -1;
                        lbl_2_bss_9E08 = 5;
                    } else if (lbl_2_bss_33FBCC._06 == 1) {
                        lbl_2_bss_33FBCC._17 = 0x4A;
                        lbl_2_bss_33FBCC._22 = 0x52;
                        lbl_8034E978._26 = 1;
                        lbl_2_bss_33FBCC._0E = 1;
                        lbl_2_bss_9E08 = 10;
                    } else {
                        lbl_2_bss_33FBCC._17 = 0x4A;
                        lbl_2_bss_33FBCC._22 = 0x52;
                        lbl_2_bss_33FBCC._0E = 1;
                        lbl_2_bss_9E08 = 10;
                        lbl_2_bss_33FBCC._02 = 0;
                    }
                    break;
                default:
                    lbl_2_bss_33FBCC._22 = 0x52;
                    if (lbl_2_bss_33FBCC._0F != -1) {
                        lbl_2_bss_33FBCC._17 = 0x4E;
                        lbl_2_bss_33FBCC._10 = lbl_2_bss_33FBCC._0F;
                        lbl_2_bss_33FBCC._0F = -1;
                    }
                    lbl_2_bss_33FBCC._0E = 1;
                    lbl_2_bss_9E08 = 5;
                    break;
                }
            }
        }
        break;
    case 10:
        if (lbl_2_bss_33FBCC._19 != 1 && lbl_8037169C._13 != 0) {
            lbl_2_bss_9E08 = 11;
        }
        break;
    case 11:
        if (lbl_8034E9A0._4756 == 0) {
            SpaniFree(8);
            switch (lbl_2_bss_33FBCC._06) {
            case 0:
                MenuSetState(12);
                break;
            case 1:
                LoopSound0Stop();
                SpaniFree(15);
                SpaniFree(18);
                SpaniFree(9);
                SpaniFree(6);
                HeapSetBounds(lbl_8034E9A0._46F0, lbl_8034E9A0._46F4);
                PopSoundGroupsToBase();
                HeapFreeLow(lbl_800EF808.groups[0x25]);
                MenuSetState(16);
                break;
            case 2:
                break;
            }
            lbl_2_bss_33FBCC._06 = 0;
            lbl_800E877C._30 = 1;
            lbl_800E877C._32 = 0;
        } else {
            SpaniFree(6);
            SpaniFree(8);
            if (lbl_800E877C._30 == 8) {
                MenuSetState(16);
            } else {
                MenuSetState(5);
            }
            lbl_8034E978._26 = 1;
        }
        lbl_2_bss_33FBCC._00 = 0;
        lbl_2_bss_F410._50 = 0;
        lbl_2_bss_9E08 = 0;
        lbl_803C50E8._52 = 0;
        fn_800B0A14_removeQueue();
        break;
    case 14:
        if (lbl_2_bss_33FBCC._19 != 1 && lbl_8037169C._13 != 0) {
            lbl_2_bss_9E08 = 13;
        }
        break;
    case 13:
        lbl_8034E978._26 = 1;
        lbl_8034E9A0._48AF = 1;
        if (lbl_8034E9A0._4756 == 0) {
            SpaniFree(8);
            MenuSetState(5);
            lbl_800E877C._30 = 1;
            lbl_800E877C._32 = 0;
        } else {
            SpaniFree(6);
            SpaniFree(8);
            if (lbl_800E877C._30 != 10) {
                lbl_800E877C._30 = 8;
                lbl_800E877C._32 = 0;
                MenuSetState(16);
            } else {
                lbl_800E877C._30 = 9;
                lbl_800E877C._32 = 0;
                MenuSetState(5);
            }
        }
        lbl_2_bss_33FBCC._00 = 0;
        lbl_2_bss_F410._50 = 0;
        lbl_2_bss_9E08 = 0;
        lbl_803C50E8._52 = 0;
        fn_800B0A14_removeQueue();
        break;
    case 12:
        if (lbl_803C50E8.result != 0) {
            switch (lbl_803C50E8.result) {
            case 2:
            case 3:
                lbl_2_bss_9E08 = 5;
                break;
            }
        }
        break;
    case 15:
        if (lbl_2_bss_33FBCC._19 != 1) {
            if (lbl_2_bss_33FBCC._16 > 0) {
                lbl_2_bss_33FBCC._16--;
            } else {
                lbl_2_bss_33FBCC._16 = 0;
                lbl_2_bss_33FBCC._17 = 0x4A;
                lbl_2_bss_9E08 = 10;
            }
        }
        break;
    case 16:
        switch (lbl_803C50E8.result) {
        case 1:
        case 2:
            SaveApplyToGame(2, lbl_8034E9A0._4754);
            lbl_2_bss_33FBCC._17 = 0x4A;
            lbl_2_bss_33FBCC._22 = 0x52;
            lbl_2_bss_33FBCC._0E = 1;
            lbl_2_bss_9E08 = 10;
            break;
        }
        break;
    case 17:
        switch (lbl_803C50E8.result) {
        case 2:
            lbl_2_bss_33FBCC._17 = 0x4A;
            lbl_2_bss_9E08 = 15;
            break;
        case 3:
        case 4:
            McardTaskStart(0, 0, 0, 0, 1, 1, 2, lbl_80361B20[0xF6], 0);
            ((MenuTask0A08*)lbl_803CC1B8)->_10 = 0;
            lbl_2_bss_9E08 = 9;
            break;
        }
        break;
    }
}

// .text:0x0005268C size:0x4
void fn_2_5268C(void) {
}

// .text:0x00052648 size:0x44
void ChallengeSaveSpawnTask(s32 priority) {
    fn_800B0A5C_insertQueue(ChallengeSaveTask, priority);
    lbl_8034E9A0._472B = g_d_GameSettings._06;
}

// .text:0x00052260 size:0x3E8
void ChallengeSaveSlotPadInput(void) {
    s32 sel;
    u16 buttons[3];

    sel = lbl_2_bss_F410._50;
    memset(buttons, 0, sizeof(buttons));
    buttons[0] = lbl_8034E9A0.pads[0].held;
    buttons[1] = lbl_8034E9A0.pads[0].pressed;
    buttons[2] = lbl_8034E9A0.pads[0].repeat;
    if (buttons[1] & 8) {
        if (--sel < 0) {
            sel = 2;
        }
        if (lbl_2_bss_33FBCC._0F != -1 && sel == lbl_8034E9A0._4754) {
            if (--sel < 0) {
                sel = 2;
            }
        }
        lbl_2_bss_33FBCC._17 = 0x4C;
        sndFXStartEx(0x1B7, lbl_800EFBA4[0], 0x3F, 0);
    } else if (buttons[1] & 4) {
        if (++sel == 3) {
            sel = 0;
        }
        if (lbl_2_bss_33FBCC._0F != -1 && sel == lbl_8034E9A0._4754) {
            if (++sel == 3) {
                sel = 0;
            }
        }
        lbl_2_bss_33FBCC._17 = 0x4C;
        sndFXStartEx(0x1B7, lbl_800EFBA4[0], 0x3F, 0);
    } else if (buttons[1] & 0x100) {
        lbl_8034E9A0._4754 = sel;
        lbl_80361B20[0xF6] = sel;
        if (lbl_8034E9A0._4756 == 0 && lbl_2_bss_33FBCC._0F == -1) {
            lbl_2_bss_33FBCC._02 = 0;
            lbl_2_bss_F410._54 = 0;
            lbl_2_bss_9E08 = 6;
            sndFXStartEx(0x1B8, lbl_800EFBA4[1], 0x3F, 0);
        } else if (lbl_8034E9A0._4756 == 1 || lbl_2_bss_33FBCC._0F != -1) {
            if (lbl_2_bss_33FBCC._0F != -1) {
                if (lbl_80354768.occupied[sel] != 0) {
                    OpenMessageBox(&lbl_2_bss_33FB4C, 0, 0x29, 0, 0);
                    sndFXStartEx(0x1B8, lbl_800EFBA4[1], 0x3F, 0);
                    lbl_2_bss_9E08 = 7;
                } else {
                    McardTaskStart(0, 0, 0, 0, 1, 1, 2, sel, 2);
                    sndFXStartEx(0x1B8, lbl_800EFBA4[1], 0x3F, 0);
                    ((MenuTask0A08*)lbl_803CC1B8)->_10 = 0;
                    lbl_2_bss_9E08 = 9;
                }
            } else {
                OpenMessageBox(&lbl_2_bss_33FB4C, 0, 0x1B, 0, 0);
                sndFXStartEx(0x1B8, lbl_800EFBA4[1], 0x3F, 0);
                lbl_2_bss_9E08 = 7;
            }
        }
    } else if (buttons[1] & 0x200) {
        if (lbl_2_bss_33FBCC._0F != -1) {
            lbl_2_bss_33FBCC._10 = lbl_2_bss_33FBCC._0F;
            lbl_2_bss_33FBCC._0F = -1;
            lbl_2_bss_9E08 = 6;
            lbl_2_bss_33FBCC._17 = 0x4E;
            lbl_803C50E8._52 = 0;
            sndFXStartEx(0x1B9, lbl_800EFBA4[2], 0x3F, 0);
        } else {
            lbl_2_bss_33FBCC._17 = 0x4A;
            sndFXStartEx(0x1B9, lbl_800EFBA4[2], 0x3F, 0);
            lbl_2_bss_33FBCC._0F = -1;
            lbl_2_bss_9E08 = 14;
        }
    }
    lbl_2_bss_F410._50 = sel;
}

// .text:0x00052198 size:0xC8
void ChallengeSaveBannerInit(void) {
    s32 id;

    if (lbl_803CBBCC->previousStep == 5 || lbl_803CBBCC->previousStep == 0x10) {
        fn_800B0A5C_insertQueue(ScreenBannerTaskInit, 0);
        fn_800B0A5C_insertQueue(MenuStepHeaderTaskInit, 0x3000);
    }
    if (lbl_8034E9A0._4756 == 0) {
        id = 11;
    } else {
        lbl_8034E978._03 = lbl_8034E9A0._4711;
        id = 16;
    }
    SET_SCREEN(id);
    fn_800B0A5C_insertQueue(ChallengeSaveSlotPanelCreate, 0x3000);
}

// .text:0x000520A4 size:0xF4
void ChallengeSaveFileMenuTask(void) {
    switch (lbl_2_bss_33FBCC._02) {
    case 0:
        ChallengeSaveFileMenuSetOptions();
        fn_800B0A5C_insertQueue(ChallengeSaveFilePanelCreate, 0x3000);
        lbl_2_bss_33FBCC._22 = 0x51;
        lbl_2_bss_33FBCC._02 = 1;
        break;
    case 1:
        if (lbl_2_bss_33FBCC._22 != 0x51) {
            ChallengeSaveFileMenuInput();
        }
        break;
    case 2:
        lbl_2_bss_33FBCC._22 = 0x52;
        lbl_2_bss_33FBCC._0E = 1;
        lbl_2_bss_33FBCC._02 = 0;
        lbl_2_bss_9E08 = 10;
        break;
    case 3:
        lbl_2_bss_33FBCC._22 = 0x52;
        lbl_2_bss_9E08 = 5;
        lbl_2_bss_33FBCC._0E = 1;
        lbl_2_bss_33FBCC._02 = 0;
        break;
    case 4:
        ChallengeSaveDeleteConfirm();
        break;
    }
}

// .text:0x00051C58 size:0x44C
void ChallengeSaveFileMenuInput(void) {
    s32 cursor;
    s32 sel;
    u16 buttons[3];

    cursor = lbl_2_bss_F410._54;
    sel = lbl_2_bss_F410._50;
    memset(buttons, 0, sizeof(buttons));
    buttons[0] = lbl_8034E9A0.pads[0].held;
    buttons[1] = lbl_8034E9A0.pads[0].pressed;
    buttons[2] = lbl_8034E9A0.pads[0].repeat;
    if (lbl_2_bss_33FBCC._21 != 0) {
        buttons[2] = 0;
        buttons[1] = 0;
        buttons[0] = 0;
    }
    if (buttons[1] & 0x100) {
        switch (cursor) {
        case 0:
            lbl_2_bss_33FBCC._17 = 0x4A;
            memset(lbl_80354768.slots[lbl_8034E9A0._4754]._0AF8, 0, sizeof(lbl_80354768.slots[0]._0AF8));
            memcpy(&starMissionCompletionTracker, &lbl_80354768.slots[lbl_8034E9A0._4754], sizeof(MissionSaveSlot));
            lbl_80361B20[0xF6] = sel;
            lbl_2_bss_33FBCC._06 = 0;
            lbl_2_bss_33FBCC._02 = 2;
            break;
        case 1:
            SaveApplyToGame(2, lbl_8034E9A0._4754);
            lbl_2_bss_33FBCC._17 = 0x4A;
            lbl_2_bss_33FBCC._22 = 0x52;
            lbl_8034E978._26 = 1;
            ChallengeLoadTeamFromSave();
            lbl_80361B20[0xF6] = sel;
            lbl_2_bss_33FBCC._06 = 1;
            lbl_2_bss_33FBCC._0E = 1;
            lbl_2_bss_9E08 = 10;
            break;
        case 2:
            if (lbl_80354768.slots[lbl_8034E9A0._4754]._441B != 0) {
                OpenMessageBox(&lbl_803C50E8, 0, 0x38, 0, 0);
            } else {
                OpenMessageBox(&lbl_803C50E8, 0, 0x37, 0, 0);
            }
            lbl_80361B20[0xF6] = sel;
            lbl_2_bss_33FBCC._06 = 0;
            lbl_2_bss_9E08 = 16;
            break;
        case 3:
            lbl_2_bss_33FBCC._0F = lbl_8034E9A0._4754;
            lbl_2_bss_33FBCC._15 = 3;
            memcpy(&starMissionCompletionTracker, &lbl_80354768.slots[lbl_2_bss_33FBCC._0F], sizeof(MissionSaveSlot));
            lbl_803C50E8._52 = 5;
            lbl_2_bss_F410._50++;
            if (lbl_2_bss_F410._50 == 3) {
                lbl_2_bss_F410._50 = 0;
            }
            lbl_2_bss_33FBCC._0D = lbl_2_bss_F410._50;
            lbl_2_bss_33FBCC._17 = 0x4D;
            lbl_2_bss_33FBCC._02 = 3;
            break;
        case 4:
            lbl_2_bss_33FBCC._0F = lbl_8034E9A0._4754;
            lbl_2_bss_33FBCC._15 = 4;
            lbl_2_bss_33FBCC._02 = 4;
            break;
        case 5:
            lbl_2_bss_33FBCC._02 = 3;
            break;
        }
        sndFXStartEx(0x1B8, lbl_800EFBA4[1], 0x3F, 0);
    } else if (buttons[1] & 0x200) {
        sndFXStartEx(0x1B9, lbl_800EFBA4[2], 0x3F, 0);
        lbl_2_bss_33FBCC._02 = 3;
    } else if (buttons[2] & 8) {
        lbl_2_bss_33FBCC._1C = cursor;
        do {
            if (--cursor < 0) {
                cursor = 5;
            }
        } while (lbl_2_bss_33FBCC._07[cursor] == 0);
        lbl_2_bss_33FBCC._22 = 0x53;
        sndFXStartEx(0x1B7, lbl_800EFBA4[0], 0x3F, 0);
    } else if (buttons[2] & 4) {
        lbl_2_bss_33FBCC._1C = cursor;
        do {
            if (++cursor == 6) {
                cursor = 0;
            }
        } while (lbl_2_bss_33FBCC._07[cursor] == 0);
        lbl_2_bss_33FBCC._22 = 0x53;
        sndFXStartEx(0x1B7, lbl_800EFBA4[0], 0x3F, 0);
    }
    lbl_2_bss_F410._54 = cursor;
}

// .text:0x00051A1C size:0x23C
void ChallengeSaveDeleteConfirm(void) {
    switch (lbl_2_bss_33FBCC._12) {
    case 0:
        if (lbl_2_bss_33FBCC._14 == 0) {
            OpenMessageBox(&lbl_2_bss_33FB4C, 0, 0x2E, 0, 0);
        } else {
            OpenMessageBox(&lbl_2_bss_33FB4C, 0, 0x2F, 0, 0);
        }
        lbl_2_bss_33FBCC._12 = 1;
        break;
    case 1:
        lbl_2_bss_33FBCC._12 = 2;
        break;
    case 2:
        switch (MessageWindowPollYesNo(lbl_8034E9A0.pads[0].pressed)) {
        case 0:
            break;
        case 1:
            MessageWindowRequestClose();
            break;
        case 3:
            if (++lbl_2_bss_33FBCC._14 == 2) {
                fn_2_460EC(lbl_8034E9A0._4754);
                McardTaskStart(0, 0, 0, 0, 1, 5, 3, lbl_8034E9A0._4754, 3);
                lbl_803C50E8._52 = 4;
                ((MenuTask0A08*)lbl_803CC1B8)->_10 = 0;
                lbl_2_bss_33FBCC._14 = 0;
                lbl_2_bss_33FBCC._12 = 3;
            } else {
                lbl_2_bss_33FBCC._12 = 0;
            }
            break;
        case 2:
            MessageWindowRequestClose();
            break;
        case 4:
            lbl_2_bss_33FBCC._22 = 0x52;
            lbl_2_bss_33FBCC._0E = 1;
            lbl_2_bss_33FBCC._0F = -1;
            lbl_2_bss_33FBCC._12 = 0;
            lbl_2_bss_33FBCC._14 = 0;
            lbl_2_bss_9E08 = 5;
            break;
        }
        break;
    case 3:
        if (((MenuTask0A08*)lbl_803CC1B8)->_10 != 0) {
            lbl_2_bss_33FBCC._17 = 0x50;
            lbl_2_bss_33FBCC._22 = 0x52;
            lbl_2_bss_33FBCC._0E = 1;
            lbl_2_bss_33FBCC._0F = -1;
            lbl_2_bss_33FBCC._12 = 0;
            lbl_2_bss_33FBCC._14 = 0;
            lbl_2_bss_9E08 = 5;
        }
        break;
    }
}

// .text:0x000519F0 size:0x2C
void fn_2_519F0(void) {
    fn_800B0A5C_insertQueue(ChallengeSaveFilePanelCreate, 0x3000);
}

// .text:0x00051890 size:0x160
void ChallengeSaveFileMenuSetOptions(void) {
    if (lbl_80354768.slots[lbl_80361B20[0xF6]]._1606 != 0) {
        if (lbl_80354768.slots[lbl_8034E9A0._4754]._441B != 0) {
            lbl_2_bss_F410._54 = 1;
            lbl_2_bss_33FBCC._05 = 3;
            lbl_2_bss_33FBCC._07[0] = 0;
            lbl_2_bss_33FBCC._07[1] = 1;
            lbl_2_bss_33FBCC._07[2] = 1;
            lbl_2_bss_33FBCC._07[3] = 1;
            lbl_2_bss_33FBCC._07[4] = 1;
            lbl_2_bss_33FBCC._07[5] = 1;
        } else {
            lbl_2_bss_F410._54 = 2;
            lbl_2_bss_33FBCC._05 = 2;
            lbl_2_bss_33FBCC._07[0] = 0;
            lbl_2_bss_33FBCC._07[1] = 0;
            lbl_2_bss_33FBCC._07[2] = 1;
            lbl_2_bss_33FBCC._07[3] = 1;
            lbl_2_bss_33FBCC._07[4] = 1;
            lbl_2_bss_33FBCC._07[5] = 1;
        }
    } else if (lbl_80354768.slots[lbl_8034E9A0._4754]._441B != 0) {
        lbl_2_bss_F410._54 = 1;
        lbl_2_bss_33FBCC._05 = 1;
        lbl_2_bss_33FBCC._07[0] = 0;
        lbl_2_bss_33FBCC._07[1] = 1;
        lbl_2_bss_33FBCC._07[2] = 0;
        lbl_2_bss_33FBCC._07[3] = 1;
        lbl_2_bss_33FBCC._07[4] = 1;
        lbl_2_bss_33FBCC._07[5] = 1;
    } else {
        lbl_2_bss_F410._54 = 0;
        lbl_2_bss_33FBCC._05 = 0;
        lbl_2_bss_33FBCC._07[0] = 1;
        lbl_2_bss_33FBCC._07[1] = 0;
        lbl_2_bss_33FBCC._07[2] = 0;
        lbl_2_bss_33FBCC._07[3] = 0;
        lbl_2_bss_33FBCC._07[4] = 0;
        lbl_2_bss_33FBCC._07[5] = 1;
    }
}

// .text:0x0005163C size:0x254
void ChallengeLoadTeamFromSave(void) {
    CharacterStats* src;
    s32 i;
    CharacterStats* dst;

    lbl_8034E9A0.captains[0] = starMissionCompletionTracker._441D;
    for (i = 0; i < 9; i++) {
        lbl_803C6724.character[0][i] = starMissionCompletionTracker.slots[i].charId;
        src = &lbl_8034E9A0.chars[lbl_803C6724.character[0][i] / 9][lbl_803C6724.character[0][i] % 9];
        dst = &inMemRoster[0][i];
        copyRosterEntry(dst, src);
        lbl_80354720[0][i].battingSlot = i;
        lbl_80354720[0][i].rosterIndex = i;
        lbl_803C6724.position[0][i] = starMissionCompletionTracker.slots[i].position;
        lbl_80354720[0][i].position = starMissionCompletionTracker.slots[i].position;
    }
    TeamComputeNameIndex(0);
}
