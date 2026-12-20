#include "game/rep_10E8.h"
#include "static/scene.h"
// Must precede header_rep_data.h: its extern inline dolsqrtf2 puts weak constants first
#include "game/UnknownHomes_Game.h"
#include "header_rep_data.h"
#include "game/rep_1838.h"
#include "static/UnknownHomes_Static.h"
#include "static/static_800A94C4.h"

extern u8 lbl_3_data_60E4[][2];

// .text:0x0006D4A0 size:0xC4 mapped:0x806AC534
void fn_3_6D4A0(void) {
    int i;

    for (i = 0; i < PAD_MAX_CONTROLLERS; i++) {
        g_Controls[i].controlStickAngle = 0;
        g_Controls[i].controlStickMagnitude = 0;
        g_Controls[i].buttonInput = 0;
        g_Controls[i].newButtonInput = 0;
        g_Controls[i].repeatButtonInput = 0;
        g_Controls[i].right_left = 0;
        g_Controls[i].up_down = 0;
        g_Controls[i].rightTriggerDistance = 0;
        g_Controls[i].leftTriggerDistance = 0;
    }
    fn_800A97D0(16, 30);
}

// .text:0x0006D304 size:0x19C mapped:0x806AC398
void fn_3_6D304(void) {
    int i;
    u16 buttons;

    for (i = 0; i < PAD_MAX_CONTROLLERS; i++) {
        g_Controls[i]._0E = 0;
        buttons = g_Controls[i].buttonInput;
        g_Controls[i].buttonInput = lbl_803C77B8[i].held;
        g_Controls[i].newButtonInput = lbl_803C77B8[i].pressed;
        g_Controls[i].repeatButtonInput = lbl_803C77B8[i].repeat;
        g_Controls[i].right_left = lbl_803C77B8[i].sticks.stickX;
        g_Controls[i].up_down = lbl_803C77B8[i].sticks.stickY;
        g_Controls[i].leftTriggerDistance = lbl_803C77B8[i].analog.triggerLeft;
        g_Controls[i].rightTriggerDistance = lbl_803C77B8[i].analog.triggerRight;
        if ((g_Controls[i].newButtonInput & INPUT_TRIGGER_L) && (buttons & INPUT_TRIGGER_L)) {
            g_Controls[i].newButtonInput &= 0xFFBF;
        }
        if (g_Controls[i].leftTriggerDistance >= 120.0f) {
            if (!(buttons & INPUT_TRIGGER_L)) {
                g_Controls[i].newButtonInput |= INPUT_TRIGGER_L;
            }
            g_Controls[i].buttonInput |= INPUT_TRIGGER_L;
        }
        if ((g_Controls[i].newButtonInput & INPUT_TRIGGER_R) && (buttons & INPUT_TRIGGER_R)) {
            g_Controls[i].newButtonInput &= 0xFFDF;
        }
        if (g_Controls[i].rightTriggerDistance >= 120.0f) {
            if (!(buttons & INPUT_TRIGGER_R)) {
                g_Controls[i].newButtonInput |= INPUT_TRIGGER_R;
            }
            g_Controls[i].buttonInput |= INPUT_TRIGGER_R;
        }
        fn_3_6CD88(i);
    }
}

// .text:0x0006CD88 size:0x57C mapped:0x806ABE1C
void fn_3_6CD88(int i) {
    s16 angle = -1;
    int magnitude;
    int a;
    f32 x;
    f32 y;
    f32 m;
    f32 scale;

    x = g_Controls[i].right_left;
    y = g_Controls[i].up_down;
    m = dolsqrtf2(SQ(x) + SQ(y)) - 16.0f;
    if (m <= 0.0f) {
        if ((g_Controls[i].buttonInput & INPUT_BUTTON_UP) && (g_Controls[i].buttonInput & INPUT_BUTTON_RIGHT)) {
            g_Controls[i].controlStickAngle = 0x200;
            g_Controls[i].controlStickMagnitude = 0x40;
        } else if ((g_Controls[i].buttonInput & INPUT_BUTTON_UP) && (g_Controls[i].buttonInput & INPUT_BUTTON_LEFT)) {
            g_Controls[i].controlStickAngle = 0x600;
            g_Controls[i].controlStickMagnitude = 0x40;
        } else if ((g_Controls[i].buttonInput & INPUT_BUTTON_DOWN) && (g_Controls[i].buttonInput & INPUT_BUTTON_RIGHT)) {
            g_Controls[i].controlStickAngle = 0xE00;
            g_Controls[i].controlStickMagnitude = 0x40;
        } else if ((g_Controls[i].buttonInput & INPUT_BUTTON_DOWN) && (g_Controls[i].buttonInput & INPUT_BUTTON_LEFT)) {
            g_Controls[i].controlStickAngle = 0xA00;
            g_Controls[i].controlStickMagnitude = 0x40;
        } else if (g_Controls[i].buttonInput & INPUT_BUTTON_UP) {
            g_Controls[i].controlStickAngle = 0x400;
            g_Controls[i].controlStickMagnitude = 0x40;
        } else if (g_Controls[i].buttonInput & INPUT_BUTTON_RIGHT) {
            g_Controls[i].controlStickAngle = 0;
            g_Controls[i].controlStickMagnitude = 0x40;
        } else if (g_Controls[i].buttonInput & INPUT_BUTTON_DOWN) {
            g_Controls[i].controlStickAngle = 0xC00;
            g_Controls[i].controlStickMagnitude = 0x40;
        } else if (g_Controls[i].buttonInput & INPUT_BUTTON_LEFT) {
            g_Controls[i].controlStickAngle = 0x800;
            g_Controls[i].controlStickMagnitude = 0x40;
        } else {
            g_Controls[i].controlStickAngle = -1;
            g_Controls[i].controlStickMagnitude = 0;
        }
    } else {
        if (m > 56.0f) {
            m = 56.0f;
        }
        magnitude = (s16)(64.0f * m / 56.0f);
        if (magnitude != 0) {
            angle = radToShortAngle(atan2(y, x));
            a = angle % 0x400;
            if (a > 0x200) {
                a = 0x400 - a;
            }
            scale = scaleValue(a / 512.0f, 0.27208483f);
            x += x * scale;
            y += y * scale;
            g_Controls[i].right_left = x;
            g_Controls[i].up_down = y;
            m = dolsqrtf2(SQ(x) + SQ(y)) - 16.0f;
            if (m > 56.0f) {
                m = 56.0f;
            }
            magnitude = (s16)(64.0f * m / 56.0f);
        }
        g_Controls[i].controlStickAngle = angle;
        g_Controls[i].controlStickMagnitude = magnitude;
    }
}

// Input mode 0 tests held buttons, 1 tests new presses, and the others include repeat.
// .text:0x0006CC30 size:0x158 mapped:0x806ABCC4
BOOL fn_3_6CC30(int port, int mode, int buttons) {
    int i;

    if (g_d_GameSettings.minigamesEnabled) {
        for (i = 0; i < PAD_MAX_CONTROLLERS; i++) {
            if (!g_Minigame.minigameControlStruct.cpuControlled[i] &&
                g_Minigame.minigameControlStruct.characterIndex[i] == port) {
                goto checkButtons;
            }
        }
        return FALSE;
    } else {
        if (g_d_GameSettings._10 == 0 && port == 1) {
            return FALSE;
        }
        if (g_d_GameSettings._10 == 3 && port == 0) {
            return FALSE;
        }
    }

checkButtons:
    if (mode == 0) {
        if (buttons & g_Controls[port].buttonInput) {
            return TRUE;
        }
    } else if (mode == 1) {
        if (buttons & g_Controls[port].newButtonInput) {
            return TRUE;
        }
    } else if (buttons & g_Controls[port].repeatButtonInput) {
        return TRUE;
    }
    return FALSE;
}

// Return the first matching team or minigame port, one-based.
// .text:0x0006C938 size:0x2F8 mapped:0x806AB9CC
int fn_3_6C938(int mode, int buttons) {
    int i;

    if (g_d_GameSettings.GameModeSelected == GAME_TYPE_DEMO) {
        return 0;
    }
    if (g_d_GameSettings.minigamesEnabled) {
        for (i = 0; i < PAD_MAX_CONTROLLERS; i++) {
            if (fn_3_6CC30(i, mode, buttons)) {
                return i + 1;
            }
        }
    } else {
        for (i = 0; i < 2; i++) {
            if (fn_3_6CC30(g_GameLogic.teams[i], mode, buttons)) {
                return i + 1;
            }
        }
    }
    return 0;
}

// .text:0x0006C854 size:0xE4 mapped:0x806AB8E8
void fn_3_6C854(int player, int effect) {
    int i;

    if (!lbl_80366158.rumble) {
        return;
    }
    if (g_Stats.replayInd) {
        return;
    }
    if (g_d_GameSettings.minigamesEnabled) {
        for (i = 0; i < PAD_MAX_CONTROLLERS; i++) {
            if (g_Minigame.minigameControlStruct.characterIndex[i] == player) {
                if (g_Minigame.minigameControlStruct.cpuControlled[g_Minigame.minigameControlStruct.characterIndex[i]]) {
                    return;
                }
                break;
            }
        }
    } else {
        player = g_GameLogic.teams[player];
    }
    fn_800A97EC(player, lbl_3_data_60E4[effect][0], lbl_3_data_60E4[effect][1]);
}
