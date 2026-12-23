#include "menus/cursors.h"
#include "static/menu_flags.h"
#include "static/message_box.h"
#include "static/team_setup.h"
#include "static/menu_screen.h"
#include "static/scene.h"
#include "static/heap.h"
#include "menus/random.h"
#include "menus/mode_select.h"
#include "menus/team_select_models.h"
#include "menus/scene.h"
#include "menus/selection.h"
#include "menus/yd_step.h"
#include "header_rep_data.h"
#include "static/UnknownHomes_Static.h"
#include "musyx/musyx.h"
#include "Dolphin/pad.h"
#include "string.h"
#include "menus/captain_select.h"
#include "menus/pregame_panels.h"
#include "static/screen_fade.h"
#include "static/mb_subfunc.h"
#include "static/static_80062578.h"
#include "static/sound_bank.h"
#include "static/load_queue.h"
#include "static/mcard_tasks.h"
#include "static/sound_system.h"
#include "static/spani_default.h"

extern struct {
    /* 0x00 */ u8 _00[0x10];
    /* 0x10 */ s16 _10;
}* gCurrentTask;

extern struct {
    /* 0x00 */ u8 _00[0xDE];
    /* 0xDE */ u8 _DE[6];
} lbl_80361B20;

extern u8 gSfxVolumes[0x10];


typedef struct AramEntry0278 {
    /* 0x0 */ u32 _0[4];
} AramEntry0278; // size: 0x10


static char lbl_2_data_180[2][0x20] = { "BAT FIRST", "BAT LAST" };
static char lbl_2_data_1C0[2][0x20] = { "FL", "PC" };
static char lbl_2_data_200[4][4] = { "RR", "RL", "LR", "LL" };
static char lbl_2_data_210[2][0x20] = { "OFF", "ON" };
static char lbl_2_data_250[5][0x20] = {
    "SELECT DEBUG MENU", "HIDE CHARA SET", "STAR PLAYER SET", "KOOPA STA FLAG SET", "CHALLE LEVEL FREE SET",
};
static char lbl_2_data_2F0[8][0x20] = {
    "1P >", "COM1>", "2P >", "COM2>", "3P >", "COM3>", "4P >", "COM4>",
};
static u32 lbl_2_data_3F0[8] = { 0xFF0F, 0x880F, 0x0FFF, 0x088F, 0xF0FF, 0x808F, 0xF00F, 0x800F };
static s16 lbl_2_data_410[12] = { 0, 4, 10, 6, 2, 9, 1, 5, 11, 17, 3, 19 };
static u8 lbl_2_data_428[2][13] = {
    { 0, 2, 6, 8, 4, 10, 1, 3, 7, 5, 9, 11 },
    { 0, 6, 2, 8, 4, 10, 5, 11, 3, 9, 1, 7 },
};
static AramEntry0278 lbl_2_data_444[1] = {
    { 0x0000040B, 0x4037CF5C, 0x18B3A800, 0x00208AF0 },
};
static AramEntry0278 lbl_2_data_454[1] = {
    { 0x0000040B, 0x400ADFFC, 0x18AEE800, 0x0004BAB0 },
};
static AramEntry0278 lbl_2_data_464[1] = {
    { 0x0000040B, 0x400193E8, 0x191B8800, 0x000089D8 },
};
static AramEntry0278 lbl_2_data_474[13] = {
    { 0x0000040B, 0x4010E5A0, 0x0E97A800, 0x0009BCAC },
    { 0x0000040B, 0x40016980, 0x0EA16800, 0x0000D6C4 },
    { 0x0000040B, 0x40016980, 0x0EA24000, 0x0000C944 },
    { 0x0000040B, 0x40016980, 0x0EA31000, 0x0000E700 },
    { 0x0000040B, 0x40016980, 0x0EA3F800, 0x0000D64C },
    { 0x0000040B, 0x40016980, 0x0EA4D000, 0x0000C900 },
    { 0x0000040B, 0x40016980, 0x0EA5A000, 0x0000CFFC },
    { 0x0000040B, 0x40016980, 0x0EA67000, 0x0000D720 },
    { 0x0000040B, 0x40016980, 0x0EA74800, 0x0000D6CC },
    { 0x0000040B, 0x40016980, 0x0EA82000, 0x0000D21C },
    { 0x0000040B, 0x40016980, 0x0EA8F800, 0x0000D0BC },
    { 0x0000040B, 0x40016980, 0x0EA9D000, 0x0000B544 },
    { 0x0000040B, 0x40016980, 0x0EAA8800, 0x0000C4F8 },
};
static char lbl_2_data_544[7][0x20] = {
    "EXHIBITION", "CHALLENGE", "TOY FIELD", "MINI GAME", "TRAINING", "RECORD", "GAME OPTION",
};

// Nothing in the unit reads this.
static u8 lbl_2_bss_24[0x37C];
static u8 lbl_2_bss_20;

// .text:0x000027E0 size:0x3D8
void ModeSelectScreenStep(void) {
    switch (lbl_2_bss_20) {
    case 0:
        MenuResetModelSystem();
        switch (gMenuState->previousStep) {
        case 8:
            lbl_2_bss_20 = 3;
            return;
        case 6:
        case 9:
        case 12:
            lbl_2_bss_20 = 12;
            return;
        case 15:
            if (gGameSetup._4756 == 0) {
                lbl_2_bss_20 = 12;
                return;
            }
        default:
            LoopSound0Reset();
            ModeSelectResetSetup();
            gGameSetup.setupFlags[0] = 0;
            gGameSetup.setupFlags[1] = 0;
            gGameSetup.setupFlags[2] = 0;
            gGameSetup.setupFlags[3] = 0;
            gGameSetup.setupFlags[4] = 0;
            gGameSetup.setupFlags[5] = 0;
            gGameSetup.setupFlags[6] = 0;
            gGameSetup.setupFlags[7] = 0;
            gGameSetup.setupFlags[0] = 1;
            if (gMenuState->previousStep != 1) {
                LoadMenuSoundFile(gCurrentTask);
            }
            lbl_2_bss_20++;
            break;
        }
        break;
    case 1:
        lbl_2_bss_20++;
    case 2:
        if (LoadQueuePump() != 0) {
            lbl_2_bss_20++;
        }
        break;
    case 3:
        ModeSelectSaveHeapBounds();
        lbl_2_bss_20++;
        break;
    case 4:
        if (TextLoadMenuTableStep() == 0) {
            lbl_2_bss_20++;
        }
        break;
    case 5:
        if (SpaniLoad(lbl_2_data_444, 6) != 0) {
            lbl_2_bss_20++;
        }
        break;
    case 6:
        if (SpaniLoad(lbl_2_data_454, 9) != 0) {
            lbl_2_bss_20++;
        }
        break;
    case 7:
        if (SpaniLoad(lbl_2_data_464, 18) != 0) {
            lbl_2_bss_20++;
        }
        break;
    case 8:
        if (SpaniLoad(lbl_2_data_474, 15) != 0) {
            if (gMenuState->previousStep == 1) {
                lbl_2_bss_20 = 11;
            } else {
                lbl_2_bss_20++;
            }
        }
        break;
    case 9:
        if (gGameSetup._48B4 != 0) {
            if (lbl_803CBCE0 == 0) {
                McardStartLoadFlow();
            }
            lbl_2_bss_20++;
        } else {
            lbl_2_bss_20 = 11;
        }
        break;
    case 10:
        if (lbl_803CBCE0 == 0) {
            if (gCurrentTask->_10 == 1 || gCurrentTask->_10 == 11) {
                lbl_803CBCE0 = 1;
                lbl_80361B20._DE[0] = 1;
                lbl_80361B20._DE[1] = 1;
                lbl_80361B20._DE[2] = 1;
                lbl_80361B20._DE[3] = 1;
                lbl_80361B20._DE[4] = 1;
                lbl_80361B20._DE[5] = 1;
                lbl_2_bss_20++;
            }
        } else {
            lbl_2_bss_20++;
        }
        break;
    case 11:
        if (gMenuState->previousStep != 6 && gLoopSounds.playing == 0) {
            InsertQueue(LoopSound0Task, 0x1000);
        }
        gMenuState->substep = 0;
        lbl_2_bss_20++;
        break;
    case 12:
        ModeSelectMenuStep();
        break;
    }
}

// .text:0x00001F30 size:0x8B0
void ModeSelectMenuStep(void) {
    switch (gMenuState->substep) {
    case 0:
        if (gMenuState->previousStep < 5) {
            GameSetupListConnectedPads();
        }
        MenuInputStateClear();
        memset(gGameSetup._4712, 0, sizeof(gGameSetup._4712));
        lbl_2_bss_F410._00 = gGameSetup._4712[0];
        lbl_2_bss_F410._04 = gGameSetup._4712[1];
        g_d_GameSettings._10 = 0;
        gPadStep.mode = 0;
        memset(gPadStep.rows[0].port, 0, sizeof(gPadStep.rows[0].port));
        gGameSetup._472A = 0xFF;
        ModeSelectPanelShow();
        RequestMovie(0, 0x54);
        gMenuState->substep++;
        break;
    case 1:
        gMenuState->substep++;
        break;
    case 2:
        ModeSelectHandlePad();
        break;
    case 5:
        if (gPadStep.active[0] == 0) {
            gGameSetup._4712[0] = lbl_2_bss_F410._00;
            gGameSetup._4712[1] = lbl_2_bss_F410._04;
            switch (gGameSetup._4708) {
            case 0:
                fn_80021AC8();
                PreGamePanelsShow();
                changeScene(3, 6);
                gMenuState->substep = 3;
                break;
            case 2:
            case 3:
            case 4:
                gMenuState->substep = 4;
                break;
            case 6:
                gGameSetup._48AF = 1;
                gGameSetup._48B1 = 1;
                changeScene(3, 6);
                gMenuState->substep = 8;
                break;
            case 5:
                gGameSetup._48AF = 1;
                gGameSetup._48B1 = 1;
                changeScene(3, 6);
                gMenuState->substep = 10;
                break;
            case 1:
                gGameSetup._4756 = 0;
                gGameSetup._48AF = 1;
                gGameSetup._48B1 = 1;
                changeScene(3, 6);
                gMenuState->substep = 3;
                break;
            }
            gGameSetup._472A = 0;
        }
        break;
    case 6:
        gGameSetup._48B4 = 0;
        lbl_803CBCE0 = 0;
        LoopSound0Stop();
        SpaniFree(15);
        SpaniFree(18);
        SpaniFree(9);
        SpaniFree(6);
        HeapSetBounds(gGameSetup._46F0, gGameSetup._46F4);
        MenuSetState_menus(1);
        lbl_2_bss_20 = 0;
        break;
    case 7:
        gGameSetup._472A = 0;
        MenuSetState_menus(1);
        gGameSetup._48B4 = 0;
        lbl_803CBCE0 = 0;
        break;
    case 3:
        gGameSetup._4728 = g_d_GameSettings.GameModeSelected;
        gGameSetup._4729 = g_d_GameSettings._10;
        g_d_GameSettings.exhibitionMatchInd = 1;
        if (g_d_GameSettings.GameModeSelected == GAME_TYPE_EXHIBITION_GAME) {
            MenuSetState_menus(9);
        } else if (g_d_GameSettings.GameModeSelected == GAME_TYPE_CHALLENGE) {
            if (gSaveState._47) {
                g_d_GameSettings._10 = 0;
                MenuSetState_menus(12);
            } else {
                MenuSetState_menus(15);
            }
        } else {
            LoopSound0Stop();
            SpaniFree(15);
            SpaniFree(18);
            SpaniFree(9);
            SpaniFree(6);
            HeapSetBounds(gGameSetup._46F0, gGameSetup._46F4);
            PopSoundGroupsToBase();
            HeapFreeLow(gSoundSystem.groups[0x25]);
            MenuSetState_menus(4);
        }
        lbl_2_bss_20 = 0;
        break;
    case 4:
        gGameSetup._48AF = 1;
        gGameSetup._48B1 = 1;
        gMenuState->substep = 3;
        break;
    case 8:
        MenuSetState_menus(6);
        lbl_2_bss_20 = 0;
        break;
    case 9:
        LoopSound0Stop();
        SpaniFree(15);
        SpaniFree(18);
        SpaniFree(9);
        SpaniFree(6);
        HeapSetBounds(gGameSetup._46F0, gGameSetup._46F4);
        PopSoundGroupsToBase();
        HeapFreeLow(gSoundSystem.groups[0x25]);
        MenuSetState_menus(7);
        lbl_2_bss_20 = 0;
        break;
    case 10:
        SpaniFree(15);
        SpaniFree(18);
        SpaniFree(9);
        SpaniFree(6);
        HeapSetBounds(gGameSetup._46F0, gGameSetup._46F4);
        MenuSetState_menus(8);
        lbl_2_bss_20 = 0;
        break;
    }
}

// .text:0x00001DC8 size:0x168
void ModeSelectApplyChoice(void) {
    switch (lbl_2_bss_F410._00) {
    case 0:
        gGameSetup._4708 = 0;
        g_d_GameSettings.GameModeSelected = GAME_TYPE_EXHIBITION_GAME;
        break;
    case 1:
        gGameSetup._4708 = 1;
        g_d_GameSettings.GameModeSelected = GAME_TYPE_CHALLENGE;
        break;
    case 3:
        gGameSetup._4708 = 3;
        g_d_GameSettings.GameModeSelected = GAME_TYPE_MINIGAMES;
        changeScene(4, 6);
        break;
    case 2:
        gGameSetup._4708 = 2;
        g_d_GameSettings.GameModeSelected = GAME_TYPE_TOY_FIELD;
        changeScene(4, 6);
        break;
    case 4:
        gGameSetup._4708 = 4;
        g_d_GameSettings.GameModeSelected = GAME_TYPE_PRACTICE;
        g_d_GameSettings.StadiumID = STADIUM_ID_MARIO_STADIUM;
        g_d_GameSettings.miniGameStadiumIndicator = 2;
        changeScene(4, 6);
        break;
    case 6:
        gGameSetup._4708 = 6;
        break;
    case 5:
        gGameSetup._4708 = 5;
        break;
    }
    gMenuState->substep = 5;
    RequestMovie(0, 0x58);
}

// .text:0x00001DC4 size:0x4
void fn_2_1DC4(void) {}

// .text:0x00001D54 size:0x70
void MenuStepIndexByFlags(s32* cursor, u8 port, s32 count) {
    u16 buttons = gGameSetup.pads[port].repeat;

    if (buttons & 8) {
        (*cursor)--;
        if (*cursor < 0) {
            *cursor = count - 1;
        }
    } else if (buttons & 4) {
        (*cursor)++;
        if (*cursor == count) {
            *cursor = 0;
        }
    }
}

// .text:0x00001D28 size:0x2C
void ModeSelectResetSetup(void) {
    gGameSetup._472A = 0xFF;
    gGameSetup._4756 = 0;
    gGameSetup._4754 = 0;
    gGameSetup._4755 = 3;
    gGameSetup._48B3 = 0;
}

// .text:0x00001C34 size:0xF4
void MenuPlayButtonSE(u16 buttons) {
    switch (buttons) {
    case 0x100:
        sndFXStartEx(0x1B8, gSfxVolumes[1], 0x3F, 0);
        break;
    case 0x200:
        sndFXStartEx(0x1B9, gSfxVolumes[2], 0x3F, 0);
        break;
    case 1:
    case 2:
    case 4:
    case 8:
        sndFXStartEx(0x1B7, gSfxVolumes[0], 0x3F, 0);
        break;
    case 3:
    case 0x20:
    case 0x40:
    case 0x400:
    case 0x800:
        break;
    }
}

// .text:0x00001BAC size:0x88
void MenuInputStateClear(void) {
    memset(gPadStep.rows, 0, sizeof(gPadStep.rows));
    gPadStep.active[1] = 0;
    gPadStep.active[0] = 0;
    memset(&lbl_803C5EA4, 0, sizeof(lbl_803C5EA4));
    memset(gGameSetup._489B, 0, sizeof(gGameSetup._489B));
    memset(&gScreenBanner, 0, sizeof(gScreenBanner));
}

// .text:0x00001A88 size:0x124
void GameSetupListConnectedPads(void) {
    s32 i;
    s32 n;

    gGameSetup.ports[0] = 0;
    n = 1;
    for (i = 1; i < 4; i++) {
        if (gPadStates[i].err != -1) {
            gGameSetup.ports[n++] = i;
        }
    }
    while (n < 4) {
        gGameSetup.ports[n++] = -1;
    }
}

// .text:0x00001800 size:0x288
void ModeSelectHandlePadDuplicate(void) {
    PadButtons pad;

    memset(&pad, 0, sizeof(pad));
    pad.held = gGameSetup.pads[0].held;
    pad.pressed = gGameSetup.pads[0].pressed;
    pad.repeat = gGameSetup.pads[0].repeat;
    if (gPadStep.active[0] != 0) {
        return;
    }
    if (pad.pressed & PAD_BUTTON_A) {
        ModeSelectApplyChoice();
        gSystem._27 = 0;
        sndFXStartEx(0x1B8, gSfxVolumes[1], 0x3F, 0);
    } else if (pad.pressed & PAD_BUTTON_B) {
        gSystem._29 = 2;
        gGameSetup._472A = 0;
        gMenuState->substep = 6;
        sndFXStartEx(0x1B9, gSfxVolumes[2], 0x3F, 0);
    } else if ((pad.repeat & PAD_BUTTON_UP) || (pad.repeat & PAD_BUTTON_DOWN)) {
        lbl_2_bss_F410._04 = lbl_2_bss_F410._00;
        MenuStepIndexByFlags(&lbl_2_bss_F410._00, 0, 7);
        RequestMovie(0, 0x56);
        sndFXStartEx(0x1B7, gSfxVolumes[0], 0x3F, 0);
    }
}

// .text:0x00001578 size:0x288
void ModeSelectHandlePad(void) {
    PadButtons pad;

    memset(&pad, 0, sizeof(pad));
    pad.held = gGameSetup.pads[0].held;
    pad.pressed = gGameSetup.pads[0].pressed;
    pad.repeat = gGameSetup.pads[0].repeat;
    if (gPadStep.active[0] != 0) {
        return;
    }
    if (pad.pressed & PAD_BUTTON_A) {
        ModeSelectApplyChoice();
        gSystem._27 = 0;
        sndFXStartEx(0x1B8, gSfxVolumes[1], 0x3F, 0);
    } else if (pad.pressed & PAD_BUTTON_B) {
        gSystem._29 = 2;
        gGameSetup._472A = 0;
        gMenuState->substep = 6;
        sndFXStartEx(0x1B9, gSfxVolumes[2], 0x3F, 0);
    } else if ((pad.repeat & PAD_BUTTON_UP) || (pad.repeat & PAD_BUTTON_DOWN)) {
        lbl_2_bss_F410._04 = lbl_2_bss_F410._00;
        MenuStepIndexByFlags(&lbl_2_bss_F410._00, 0, 7);
        RequestMovie(0, 0x56);
        sndFXStartEx(0x1B7, gSfxVolumes[0], 0x3F, 0);
    }
}

// .text:0x00001554 size:0x24
u32 MenuRandNext(void) {
    return AdvanceMenuRandom();
}

// .text:0x000014F8 size:0x5C
s32 MenuRandRange(s32 min, s32 max) {
    s32 lo;
    s32 r;

    if (min == max) {
        return min;
    }
    if (min <= max) {
        lo = min;
    } else {
        lo = max;
        max = min;
    }
    r = (MenuRandNext() & 0xFFFF0000) >> 16;
    max = max - lo + 1;
    r %= max;
    return r + lo;
}

// .text:0x0000148C size:0x6C
s32 MenuTextWidth(const u16* text) {
    s32 width = 0;

    for (;;) {
        s32 code = *text;

        text++;
        if (code & 0x4000) {
            switch (code & 0x3FFF) {
            case 2:
                width += 11;
                break;
            case 3:
                width += 22;
                break;
            case 0:
                goto done;
            }
        } else if (code & 0x8000) {
            width += 22;
        } else {
            width += 11;
        }
    }
done:
    return width;
}

// .text:0x0000145C size:0x30
BOOL MenuTextEqual(const u16* a, const u16* b) {
    u32 code;
    u32 other;

    do {
        code = *a;
        other = *b;
        a++;
        b++;
        if (code != other) {
            return FALSE;
        }
    } while (code != 0x4000);
    return TRUE;
}

// .text:0x00001354 size:0x108
void MenuInsertionSortByKey(MenuSortEntry* entries, s32 count, s32 descending) {
    u32 i, j;

    if (count < 2) {
        return;
    }
    if (!descending) {
        for (i = 0; i < count; i++) {
            for (j = i; j >= 1 && entries[j - 1].key > entries[j].key; j--) {
                MenuSortEntry temp = entries[j - 1];
                entries[j - 1] = entries[j];
                entries[j] = temp;
            }
        }
    } else {
        for (i = 0; i < count; i++) {
            for (j = i; j >= 1 && entries[j - 1].key < entries[j].key; j--) {
                MenuSortEntry temp = entries[j - 1];
                entries[j - 1] = entries[j];
                entries[j] = temp;
            }
        }
    }
}

// .text:0x00001328 size:0x2C
void SaturatingAddS32(u32* value, u16 amount) {
    if (*value + amount > 0x7FFFFFFF) {
        *value = 0x7FFFFFFF;
    } else {
        *value += amount;
    }
}

// .text:0x000012F8 size:0x30
void SaturatingAddU16(u16* value, u16 amount) {
    if (*value + amount > 0xFFFF) {
        *value = 0xFFFF;
    } else {
        *value += amount;
    }
}

// .text:0x000012CC size:0x2C
void SaturatingAddU8(u8* value, u16 amount) {
    if (*value + amount > 0xFF) {
        *value = 0xFF;
    } else {
        *value += amount;
    }
}

// .text:0x000012A0 size:0x2C
void SaturatingAddS16(s16* value, s16 amount) {
    if (*value < 0x7FFF - amount) {
        *value += amount;
    } else {
        *value = 0x7FFF;
    }
}

// .text:0x00001258 size:0x48
u32 MenuReadSizedValue(const void* data, u32 offset, s32 size) {
    u32 value = 0;

    switch (size) {
    case 1:
        value = ((const u8*)data)[offset];
        break;
    case 2:
        value = *(const u16*)((const u8*)data + offset);
        break;
    case 3:
        break;
    case 4:
        value = *(const u32*)((const u8*)data + offset);
        break;
    }
    return value;
}

// .text:0x00001254 size:0x4
void fn_2_1254(void) {
}
