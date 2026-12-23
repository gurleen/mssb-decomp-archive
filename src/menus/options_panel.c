#include "menus/options_panel.h"
#include "static/menu_screen.h"
#include "menus/selection.h"
#include "header_rep_data.h"
#include "static/screen_fade.h"
#include "static/static_80062578.h"
#include "menus/lineup_labels.h"
#include "static/spani_work.h"
#include "static/spani_default.h"
#include "static/sound_system.h"
#include "static/game_rules_menu.h"
#include "static/orderchange.h"
#include "menus/menu_enums.h"
#include "static/spani_enums.h"

extern void* gCurrentTask;

// The first 0x3C4 bytes also appear in team_select_models. The last table matches
// the one at .data+0xE14 in team_roster_select.
typedef struct MenuLabels11C0 {
    /* 0x000 */ LineupMenuLabels labels;
    /* 0x2A8 */ u8 order[2][13];
    /* 0x2C2 */ u8 _2C2[2];
    /* 0x2C4 */ char options[3][32];
    /* 0x324 */ char sound[3][32];
    /* 0x384 */ char toggle[2][32];
    /* 0x3C4 */ u8 _3C4[40];
} MenuLabels11C0;

MenuLabels11C0 lbl_2_data_30918 = {
    LINEUP_MENU_LABELS,
    {
        { 0, 2, 6, 8, 4, 10, 1, 3, 7, 5, 9, 11 },
        { 0, 6, 2, 8, 4, 10, 5, 11, 3, 9, 1, 7 },
    },
    { 0, 0 },
    { "MUSIC", "SOUND", "VIBRATION" },
    { "MONAURAL", "STEREO", "SURROUND" },
    { "ON", "OFF" },
    {
        2, 5, 4, 3, 8, 3, 4, 5, 2, 6, 0, 1, 8, 6, 7, 1, 2, 0, 7, 4,
        4, 3, 1, 2, 5, 1, 2, 4, 6, 8, 7, 6, 8, 5, 3, 3, 5, 7, 4, 6,
    },
};

SpaniDesc lbl_2_data_30D04[39] = {
    // 0
    { 0, 0x0B, 0.0f, 0.0f, { 255, 255, 255, 255 }, 0, 20, 255, 18, { 0, 0, 0 }, 0.0f, 0, 1, 0 },
    { 0, 0x12, 0.0f, 0.0f, { 255, 255, 255, 255 }, 1, 20, 255, 18, { 0, 0, 0 }, 0.0f, 0, 1, 0 },
    { 0, 0x09, 0.0f, 0.0f, { 255, 255, 255, 255 }, 1, 19, 1, 18, { 0, 0, 0 }, 0.0f, 0, 1, 0 },
    { 0, 0x13, 0.0f, 0.0f, { 255, 255, 255, 255 }, 1, 19, 255, 18, { 0, 0, 0 }, 0.0f, 0, 1, 0 },
    { 0, 0x14, 0.0f, 0.0f, { 255, 255, 255, 255 }, 1, 19, 255, 18, { 0, 0, 0 }, 0.0f, 0, 1, 0 },
    { 0, 0x0A, 0.0f, 0.0f, { 255, 255, 255, 255 }, 1, 20, 0, 18, { 0, 0, 0 }, 0.0f, 0, 1, 1 },
    { 0, 0x0D, 0.0f, 0.0f, { 255, 255, 255, 255 }, 0, 20, 0, 18, { 0, 0, 0 }, 0.0f, 0, 1, 0 },
    { 0, 0x0D, 0.0f, 0.0f, { 255, 255, 255, 255 }, 0, 20, 0, 18, { 0, 0, 0 }, 0.0f, 0, 1, 0 },
    { 0, 0x0D, 0.0f, 0.0f, { 255, 255, 255, 255 }, 0, 20, 0, 18, { 0, 0, 0 }, 0.0f, 0, 1, 0 },
    { 0, 0x0C, 0.0f, 0.0f, { 255, 255, 255, 255 }, 1, 19, 6, 18, { 0, 0, 0 }, 0.0f, 0, 1, 2 },
    // 10
    { 0, 0x0C, 0.0f, 0.0f, { 255, 255, 255, 255 }, 1, 19, 7, 18, { 0, 0, 0 }, 0.0f, 0, 1, 1 },
    { 0, 0x0C, 0.0f, 0.0f, { 255, 255, 255, 255 }, 1, 19, 8, 18, { 0, 0, 0 }, 0.0f, 0, 1, 0 },
    { 0, 0x0F, 0.0f, 0.0f, { 255, 255, 255, 255 }, 1, 19, 9, 18, { 0, 0, 0 }, 0.0f, 0, 1, 0 },
    { 0, 0x0F, 0.0f, 0.0f, { 255, 255, 255, 255 }, 1, 19, 10, 18, { 0, 0, 0 }, 0.0f, 0, 1, 0 },
    { 0, 0x0F, 0.0f, 0.0f, { 255, 255, 255, 255 }, 1, 19, 11, 18, { 0, 0, 0 }, 0.0f, 0, 1, 0 },
    { 0, 0x0E, 0.0f, 0.0f, { 255, 255, 255, 255 }, 1, 18, 9, 18, { 0, 0, 0 }, 0.0f, 0, 1, 6 },
    { 0, 0x0E, 0.0f, 0.0f, { 255, 255, 255, 255 }, 1, 18, 10, 18, { 0, 0, 0 }, 0.0f, 0, 1, 6 },
    { 0, 0x0E, 0.0f, 0.0f, { 255, 255, 255, 255 }, 1, 18, 11, 18, { 0, 0, 0 }, 0.0f, 0, 1, 6 },
    { 0, 0x1A, 0.0f, 0.0f, { 255, 255, 255, 255 }, 1, 19, 9, 18, { 0, 0, 0 }, 0.0f, 0, 1, 5 },
    { 0, 0x1A, 0.0f, 0.0f, { 255, 255, 255, 255 }, 1, 19, 10, 18, { 0, 0, 0 }, 0.0f, 0, 1, 5 },
    // 20
    { 0, 0x1A, 0.0f, 0.0f, { 255, 255, 255, 255 }, 1, 19, 11, 18, { 0, 0, 0 }, 0.0f, 0, 1, 5 },
    { 0, 0x10, 0.0f, 0.0f, { 255, 255, 255, 255 }, 1, 19, 9, 18, { 0, 0, 0 }, 0.0f, 0, 1, 4 },
    { 0, 0x10, 0.0f, 0.0f, { 255, 255, 255, 255 }, 1, 19, 10, 18, { 0, 0, 0 }, 0.0f, 0, 1, 4 },
    { 0, 0x10, 0.0f, 0.0f, { 255, 255, 255, 255 }, 1, 19, 11, 18, { 0, 0, 0 }, 0.0f, 0, 1, 4 },
    { 0, 0x15, 0.0f, 0.0f, { 255, 255, 255, 255 }, 1, 19, 9, 18, { 0, 0, 0 }, 0.0f, 0, 1, 3 },
    { 0, 0x15, 0.0f, 0.0f, { 255, 255, 255, 255 }, 1, 19, 9, 18, { 0, 0, 0 }, 0.0f, 0, 1, 1 },
    { 0, 0x15, 0.0f, 0.0f, { 255, 255, 255, 255 }, 1, 19, 10, 18, { 0, 0, 0 }, 0.0f, 0, 1, 3 },
    { 0, 0x15, 0.0f, 0.0f, { 255, 255, 255, 255 }, 1, 19, 10, 18, { 0, 0, 0 }, 0.0f, 0, 1, 2 },
    { 0, 0x15, 0.0f, 0.0f, { 255, 255, 255, 255 }, 1, 19, 10, 18, { 0, 0, 0 }, 0.0f, 0, 1, 1 },
    { 0, 0x15, 0.0f, 0.0f, { 255, 255, 255, 255 }, 1, 19, 11, 18, { 0, 0, 0 }, 0.0f, 0, 1, 3 },
    // 30
    { 0, 0x15, 0.0f, 0.0f, { 255, 255, 255, 255 }, 1, 19, 11, 18, { 0, 0, 0 }, 0.0f, 0, 1, 1 },
    { 0, 0x1C, 0.0f, 0.0f, { 255, 255, 255, 0 }, 1, 7, 9, 18, { 0, 0, 0 }, 0.0f, 0, 1, 3 },
    { 0, 0x1C, 0.0f, 0.0f, { 255, 255, 255, 0 }, 1, 7, 9, 18, { 0, 0, 0 }, 0.0f, 0, 1, 1 },
    { 0, 0x1C, 0.0f, 0.0f, { 255, 255, 255, 0 }, 1, 19, 10, 18, { 0, 0, 0 }, 0.0f, 0, 1, 3 },
    { 0, 0x1C, 0.0f, 0.0f, { 255, 255, 255, 0 }, 1, 19, 10, 18, { 0, 0, 0 }, 0.0f, 0, 1, 2 },
    { 0, 0x1C, 0.0f, 0.0f, { 255, 255, 255, 0 }, 1, 19, 10, 18, { 0, 0, 0 }, 0.0f, 0, 1, 1 },
    { 0, 0x1C, 0.0f, 0.0f, { 255, 255, 255, 0 }, 1, 19, 11, 18, { 0, 0, 0 }, 0.0f, 0, 1, 3 },
    { 0, 0x1C, 0.0f, 0.0f, { 255, 255, 255, 0 }, 1, 19, 11, 18, { 0, 0, 0 }, 0.0f, 0, 1, 1 },
    { 3 },
};

SpaniDesc lbl_2_data_311E4[6] = {
    { 0, 0x12D, 0.0f, 0.0f, { 255, 255, 255, 255 }, 1, 22, 255, 1, { 0, 0, 0 }, 0.0f, 0, 1, 0 },
    { 0, 0x12D, 0.0f, 0.0f, { 255, 255, 255, 255 }, 0, 22, 255, 1, { 0, 0, 0 }, 0.0f, 0, 1, 0 },
    { 0, 0x12B, 0.0f, 0.0f, { 255, 255, 255, 255 }, 1, 22, 0, 1, { 0, 0, 0 }, 0.0f, 0, 1, 0 },
    { 0, 0x12B, 0.0f, 0.0f, { 255, 255, 255, 255 }, 0, 22, 1, 1, { 0, 0, 0 }, 0.0f, 0, 1, 0 },
    { 0, 0x12E, 0.0f, 0.0f, { 255, 255, 255, 255 }, 1, 21, 255, 1, { 0, 0, 0 }, 0.0f, 0, 1, 0 },
    { 3 },
};


static inline BOOL IsOptionsPanelState(u8 state) {
    return gPadStep.rows[13].port[0] == state ? TRUE : FALSE;
}

// .text:0x00096D20 size:0x74
void OptionsBannerShow(void) {
    InsertQueue(ScreenBannerTaskInit, 0x3000);
    gScreenBanner._00 = 0x5B;
    gScreenBanner._09 = gScreenBanner._08;
    gScreenBanner._08 = gScreenBannerTable[0x5B].frame;
    InsertQueue(OptionsBackdropTaskInit, 0x3000);
    InsertQueue(OptionsPanelTaskInit, 0x3000);
}

// .text:0x00096AD4 size:0x24C
void OptionsPanelTaskInit(void) {
    SpaniTask* task = gCurrentTask;
    s32 i;

    SlotTaskCreate(task, lbl_2_data_30D04);
    for (i = 0; i < 3; i++) {
        SlotObjSetLayerCell(task, i + 15, 1, 0, i);
        SlotObjSetLayerCell(task, i + 15, 2, 0, i);
        SlotObjSetLayerCell(task, i + 21, 1, 1, i);
        SlotObjSetLayerCell(task, i + 21, 2, 1, i);
        switch (i) {
        case 0:
            SlotObjSetLayerCell(task, 0x18, 1, 2, 0);
            SlotObjSetLayerCell(task, 0x19, 1, 2, 1);
            break;
        case 1:
            SlotObjSetLayerCell(task, 0x1A, 1, 2, 3);
            SlotObjSetLayerCell(task, 0x1B, 1, 2, 2);
            SlotObjSetLayerCell(task, 0x1C, 1, 2, 4);
            break;
        case 2:
            SlotObjSetLayerCell(task, 0x1D, 1, 2, 0);
            SlotObjSetLayerCell(task, 0x1E, 1, 2, 1);
            break;
        }
    }
    SlotObjSetLayerCell(task, 4, 1, 3, 0);
    SlotObjSetLayerCell(task, 3, 1, 4, 0);
    if (lbl_2_bss_1033C._6 == OPTIONS_SWITCH_OFF) {
        gSlotTable[task->_14 + 16 + i].obj->_5C = 0;
        gSlotTable[task->_14 + 16].obj->_68 = SPANI_PLAY_MODE_STOP;
        gSlotTable[task->_14 + 19].obj->_64 = 0x1B;
        gSlotTable[task->_14 + 22].obj->_64 = 0x11;
    }
    ((SpaniTask*)gCurrentTask)->fn = OptionsPanelTask;
}

// .text:0x00096698 size:0x43C
void OptionsPanelTask(void) {
    SpaniTask* task = gCurrentTask;

    switch (gPadStep.step[0]) {
    case OPTIONS_PANEL_STEP_OPEN:
        OptionsPanelOpenStart(task);
        OptionsPanelOpenWait(task);
        break;
    case OPTIONS_PANEL_STEP_CLOSE:
        OptionsPanelCloseStart(task);
        OptionsPanelCloseWait(task);
        break;
    case OPTIONS_PANEL_STEP_CHANGE:
        if (lbl_2_bss_1033C._B != 0) {
            OptionsValueChangeStart(task);
            OptionsValueChangeWait();
        } else {
            OptionsRowChangeStart(task);
            OptionsRowChangeWait();
        }
        break;
    case OPTIONS_PANEL_STEP_TOGGLE_EDIT:
        OptionsEditToggleStart(task);
        OptionsEditToggleWait(task);
        break;
    }
    if (lbl_2_bss_1033C._E != 0) {
        lbl_2_bss_1033C._E = 0;
        SlotTaskRelease(task);
        RemoveQueue();
    }
}

// .text:0x00096118 size:0x580
void OptionsPanelOpenStart(SpaniTask* task) {
    s32 i;
    s32 j;

    if (IsOptionsPanelState(0)) {
        gSlotTable[task->_14].obj->_68 = SPANI_PLAY_MODE_FORWARD;
        for (i = 0; i < 3; i++) {
            if (i == lbl_2_bss_1033C._2) {
                gSlotTable[task->_14 + 15 + i].obj->_5C = 0;
                gSlotTable[task->_14 + 15 + i].obj->_68 = SPANI_PLAY_MODE_FORWARD;
                gSlotTable[task->_14 + 18 + i].obj->_5C = 0;
                gSlotTable[task->_14 + 18 + i].obj->_68 = SPANI_PLAY_MODE_FORWARD;
            } else if (lbl_2_bss_1033C._6 != OPTIONS_SWITCH_OFF || i != OPTIONS_ROW_SOUND) {
                gSlotTable[task->_14 + 15 + i].obj->_5C = 0;
                gSlotTable[task->_14 + 15 + i].obj->_68 = SPANI_PLAY_MODE_STOP;
                gSlotTable[task->_14 + 18 + i].obj->_5C = 0;
                gSlotTable[task->_14 + 18 + i].obj->_68 = SPANI_PLAY_MODE_STOP;
                gSlotTable[task->_14 + 6 + i].obj->_5C = 0;
                gSlotTable[task->_14 + 6 + i].obj->_68 = SPANI_PLAY_MODE_FORWARD;
            }
            switch (i) {
            case 0:
                gSlotTable[task->_14 + 24].obj->_5C = 0;
                gSlotTable[task->_14 + 25].obj->_5C = 0;
                if (lbl_2_bss_1033C._6 != OPTIONS_SWITCH_OFF) {
                    gSlotTable[task->_14 + 24].obj->_64 = 0x18;
                    gSlotTable[task->_14 + 25].obj->_64 = 0x15;
                    gSlotTable[task->_14 + 24].obj->_68 = SPANI_PLAY_MODE_STOP;
                    gSlotTable[task->_14 + 25].obj->_68 = SPANI_PLAY_MODE_STOP;
                } else {
                    gSlotTable[task->_14 + 24].obj->_64 = 0x15;
                    gSlotTable[task->_14 + 25].obj->_64 = 0x18;
                    gSlotTable[task->_14 + 24].obj->_68 = SPANI_PLAY_MODE_STOP;
                    gSlotTable[task->_14 + 25].obj->_68 = SPANI_PLAY_MODE_STOP;
                }
                break;
            case 1:
                for (j = 0; j < 3; j++) {
                    gSlotTable[task->_14 + 26 + j].obj->_5C = 0;
                    if (lbl_2_bss_1033C._6 != OPTIONS_SWITCH_OFF) {
                        if (lbl_2_bss_1033C._7 == j) {
                            gSlotTable[task->_14 + 26 + j].obj->_64 = 0x18;
                            gSlotTable[task->_14 + 26 + j].obj->_68 = SPANI_PLAY_MODE_STOP;
                        } else {
                            gSlotTable[task->_14 + 26 + j].obj->_64 = 0x15;
                            gSlotTable[task->_14 + 26 + j].obj->_68 = SPANI_PLAY_MODE_STOP;
                        }
                    } else {
                        gSlotTable[task->_14 + 7].obj->_68 = SPANI_PLAY_MODE_FORWARD;
                        if (lbl_2_bss_1033C._7 == j) {
                            gSlotTable[task->_14 + 26 + j].obj->_64 = 0x19;
                        } else {
                            gSlotTable[task->_14 + 26 + j].obj->_64 = 0x17;
                        }
                        gSlotTable[task->_14 + 26 + j].obj->_68 = SPANI_PLAY_MODE_FORWARD;
                    }
                }
                break;
            case 2:
                gSlotTable[task->_14 + 29].obj->_5C = 0;
                gSlotTable[task->_14 + 30].obj->_5C = 0;
                if (lbl_2_bss_1033C._8 != OPTIONS_SWITCH_OFF) {
                    gSlotTable[task->_14 + 29].obj->_64 = 0x18;
                    gSlotTable[task->_14 + 30].obj->_64 = 0x15;
                    gSlotTable[task->_14 + 29].obj->_68 = SPANI_PLAY_MODE_STOP;
                    gSlotTable[task->_14 + 30].obj->_68 = SPANI_PLAY_MODE_STOP;
                } else {
                    gSlotTable[task->_14 + 29].obj->_64 = 0x15;
                    gSlotTable[task->_14 + 30].obj->_64 = 0x18;
                    gSlotTable[task->_14 + 29].obj->_68 = SPANI_PLAY_MODE_STOP;
                    gSlotTable[task->_14 + 30].obj->_68 = SPANI_PLAY_MODE_STOP;
                }
                break;
            }
            gSlotTable[task->_14 + 12 + i].obj->rgba &= ~0xFF;
            gSlotTable[task->_14 + 21 + i].obj->_5C = 0;
            gSlotTable[task->_14 + 21 + i].obj->_68 = SPANI_PLAY_MODE_STOP;
        }
        PadAddLock(0);
        gPadStep.rows[13].port[0] = 1;
    }
}

// .text:0x00095FE0 size:0x138
void OptionsPanelOpenWait(SpaniTask* task) {
    s32 done;
    s32 count;
    s32 i;

    if (IsOptionsPanelState(1)) {
        done = 0;
        count = 0;
        count++;
        done += SlotObjStopAtFrame(task, 0, 0xF) != 0;
        for (i = 0; i < 3; i++) {
            if (i != lbl_2_bss_1033C._2) {
                count++;
                done += SlotObjStopAtFrame(task, i + 6, 0xF) != 0;
            }
        }
        if (done == count) {
            changeScene(1, 6);
            for (i = 6; i < 9; i++) {
                gSlotTable[task->_14 + i].obj->rgba = (gSlotTable[task->_14 + i].obj->rgba & ~0xFF) | 0xFF;
            }
            PadUnlock(0);
            gPadStep.rows[13].port[0] = 2;
        }
    }
}

// .text:0x00095F3C size:0xA4
void OptionsPanelCloseStart(SpaniTask* task) {
    if (IsOptionsPanelState(0)) {
        gSlotTable[task->_14].obj->_68 = SPANI_PLAY_MODE_REVERSE;
        gSlotTable[task->_14 + 1].obj->_68 = SPANI_PLAY_MODE_REVERSE;
        gSlotTable[task->_14 + 3].obj->_68 = SPANI_PLAY_MODE_REVERSE;
        gSlotTable[task->_14 + 4].obj->_68 = SPANI_PLAY_MODE_REVERSE;
        PadAddLock(0);
        gPadStep.rows[13].port[0] = 1;
    }
}

// .text:0x00095E80 size:0xBC
void OptionsPanelCloseWait(SpaniTask* task) {
    s32 done;
    s32 count;

    if (IsOptionsPanelState(1)) {
        done = 0;
        count = 0;
        count++;
        done += SlotObjStopAtFrame(task, 0, 0) != 0;
        if ((gSlotTable[task->_14].obj->_5C >> 16) == 3) {
            changeScene(3, 6);
        }
        if (done == count) {
            lbl_2_bss_1033C._E = 1;
            PadUnlock(0);
            gPadStep.rows[13].port[0] = 2;
        }
    }
}

// .text:0x00095B78 size:0x308
void OptionsRowChangeStart(SpaniTask* task) {
    s32 i;

    if (IsOptionsPanelState(0)) {
        for (i = 0; i < 3; i++) {
            if (i == lbl_2_bss_1033C._2) {
                gSlotTable[task->_14 + 15 + i].obj->_5C = 0;
                gSlotTable[task->_14 + 15 + i].obj->_68 = SPANI_PLAY_MODE_FORWARD;
                gSlotTable[task->_14 + 18 + i].obj->_5C = 0;
                gSlotTable[task->_14 + 18 + i].obj->_68 = SPANI_PLAY_MODE_FORWARD;
                gSlotTable[task->_14 + 6 + i].obj->_68 = SPANI_PLAY_MODE_REVERSE;
            } else if (i == lbl_2_bss_1033C._4) {
                gSlotTable[task->_14 + 15 + i].obj->_5C = 0xA0000;
                gSlotTable[task->_14 + 15 + i].obj->_68 = SPANI_PLAY_MODE_REVERSE;
                gSlotTable[task->_14 + 18 + i].obj->_5C = 0xA0000;
                gSlotTable[task->_14 + 18 + i].obj->_68 = SPANI_PLAY_MODE_REVERSE;
                gSlotTable[task->_14 + 6 + i].obj->_68 = SPANI_PLAY_MODE_FORWARD;
            } else if (lbl_2_bss_1033C._6 != OPTIONS_SWITCH_OFF || i != OPTIONS_ROW_SOUND) {
                gSlotTable[task->_14 + 15 + i].obj->_5C = 0;
                gSlotTable[task->_14 + 15 + i].obj->_68 = SPANI_PLAY_MODE_STOP;
                gSlotTable[task->_14 + 18 + i].obj->_5C = 0;
                gSlotTable[task->_14 + 18 + i].obj->_68 = SPANI_PLAY_MODE_STOP;
                gSlotTable[task->_14 + 6 + i].obj->_5C = 0xF0000;
                gSlotTable[task->_14 + 6 + i].obj->_68 = SPANI_PLAY_MODE_STOP;
            }
        }
        gSlotTable[task->_14 + 3].obj->_5C = 0;
        SlotObjSetLayerCell(task, 3, 1, 4, lbl_2_bss_1033C._2);
        gSlotTable[task->_14 + 3].obj->_68 = SPANI_PLAY_MODE_FORWARD;
        gSlotTable[task->_14 + 4].obj->_5C = 0;
        SlotObjSetLayerCell(task, 4, 1, 3, lbl_2_bss_1033C._2);
        gSlotTable[task->_14 + 4].obj->_68 = SPANI_PLAY_MODE_FORWARD;
        PadAddLock(0);
        gPadStep.rows[13].port[0] = 1;
    }
}

// .text:0x00095B28 size:0x50
void OptionsRowChangeWait(void) {
    if (IsOptionsPanelState(1)) {
        PadUnlock(0);
        gPadStep.rows[13].port[0] = 2;
    }
}

// .text:0x00095654 size:0x4D4
void OptionsValueChangeStart(SpaniTask* task) {
    s32 i;

    if (IsOptionsPanelState(0)) {
        switch (lbl_2_bss_1033C._2) {
        case OPTIONS_ROW_MUSIC:
            gSlotTable[task->_14 + 24].obj->_64 = 0x15;
            gSlotTable[task->_14 + 25].obj->_64 = 0x15;
            if (lbl_2_bss_1033C._6 != OPTIONS_SWITCH_OFF) {
                gSlotTable[task->_14 + 24].obj->_5C = 0;
                gSlotTable[task->_14 + 25].obj->_5C = 0xF0000;
                gSlotTable[task->_14 + 24].obj->_68 = SPANI_PLAY_MODE_FORWARD;
                gSlotTable[task->_14 + 25].obj->_68 = SPANI_PLAY_MODE_REVERSE;
                gSlotTable[task->_14 + 31].obj->rgba = (gSlotTable[task->_14 + 31].obj->rgba & ~0xFF) | 0xFF;
                gSlotTable[task->_14 + 32].obj->rgba &= ~0xFF;
            } else {
                gSlotTable[task->_14 + 24].obj->_5C = 0xF0000;
                gSlotTable[task->_14 + 25].obj->_5C = 0;
                gSlotTable[task->_14 + 24].obj->_68 = SPANI_PLAY_MODE_REVERSE;
                gSlotTable[task->_14 + 25].obj->_68 = SPANI_PLAY_MODE_FORWARD;
                gSlotTable[task->_14 + 31].obj->rgba &= ~0xFF;
                gSlotTable[task->_14 + 32].obj->rgba = (gSlotTable[task->_14 + 32].obj->rgba & ~0xFF) | 0xFF;
            }
            break;
        case OPTIONS_ROW_SOUND:
            gSlotTable[task->_14 + 26].obj->_64 = 0x15;
            gSlotTable[task->_14 + 27].obj->_64 = 0x15;
            gSlotTable[task->_14 + 28].obj->_64 = 0x15;
            for (i = 0; i < 3; i++) {
                if (lbl_2_bss_1033C._6 != OPTIONS_SWITCH_OFF) {
                    if (lbl_2_bss_1033C._7 == i) {
                        gSlotTable[task->_14 + 26 + i].obj->_5C = 0;
                        gSlotTable[task->_14 + 26 + i].obj->_68 = SPANI_PLAY_MODE_FORWARD;
                        gSlotTable[task->_14 + 33 + i].obj->rgba = (gSlotTable[task->_14 + 33 + i].obj->rgba & ~0xFF) | 0xFF;
                    } else {
                        if (lbl_2_bss_1033C._9 == i) {
                            gSlotTable[task->_14 + 26 + i].obj->_5C = 0xF0000;
                            gSlotTable[task->_14 + 26 + i].obj->_68 = SPANI_PLAY_MODE_REVERSE;
                        } else {
                            gSlotTable[task->_14 + 26 + i].obj->_5C = 0;
                            gSlotTable[task->_14 + 26 + i].obj->_68 = SPANI_PLAY_MODE_STOP;
                        }
                        gSlotTable[task->_14 + 33 + i].obj->rgba &= ~0xFF;
                    }
                }
            }
            break;
        case OPTIONS_ROW_VIBRATION:
            gSlotTable[task->_14 + 29].obj->_64 = 0x15;
            gSlotTable[task->_14 + 30].obj->_64 = 0x15;
            if (lbl_2_bss_1033C._8 != OPTIONS_SWITCH_OFF) {
                gSlotTable[task->_14 + 29].obj->_5C = 0;
                gSlotTable[task->_14 + 30].obj->_5C = 0xF0000;
                gSlotTable[task->_14 + 29].obj->_68 = SPANI_PLAY_MODE_FORWARD;
                gSlotTable[task->_14 + 30].obj->_68 = SPANI_PLAY_MODE_REVERSE;
                gSlotTable[task->_14 + 36].obj->rgba = (gSlotTable[task->_14 + 36].obj->rgba & ~0xFF) | 0xFF;
                gSlotTable[task->_14 + 37].obj->rgba &= ~0xFF;
            } else {
                gSlotTable[task->_14 + 29].obj->_5C = 0xF0000;
                gSlotTable[task->_14 + 30].obj->_5C = 0;
                gSlotTable[task->_14 + 29].obj->_68 = SPANI_PLAY_MODE_REVERSE;
                gSlotTable[task->_14 + 30].obj->_68 = SPANI_PLAY_MODE_FORWARD;
                gSlotTable[task->_14 + 36].obj->rgba &= ~0xFF;
                gSlotTable[task->_14 + 37].obj->rgba = (gSlotTable[task->_14 + 37].obj->rgba & ~0xFF) | 0xFF;
            }
            break;
        }
        PadAddLock(0);
        gPadStep.rows[13].port[0] = 1;
    }
}

// .text:0x00095604 size:0x50
void OptionsValueChangeWait(void) {
    if (IsOptionsPanelState(1)) {
        PadUnlock(0);
        gPadStep.rows[13].port[0] = 2;
    }
}

// .text:0x00094A8C size:0xB78
void OptionsEditToggleStart(SpaniTask* task) {
    s32 i;

    if (IsOptionsPanelState(0)) {
        if (lbl_2_bss_1033C._B != 0) {
            switch (lbl_2_bss_1033C._2) {
            case OPTIONS_ROW_MUSIC:
                gSlotTable[task->_14 + 24].obj->_5C = 0;
                gSlotTable[task->_14 + 25].obj->_5C = 0;
                if (lbl_2_bss_1033C._6 != OPTIONS_SWITCH_OFF) {
                    gSlotTable[task->_14 + 24].obj->_64 = 0x18;
                    gSlotTable[task->_14 + 25].obj->_64 = 0x15;
                    gSlotTable[task->_14 + 24].obj->_68 = SPANI_PLAY_MODE_FORWARD;
                    gSlotTable[task->_14 + 25].obj->_68 = SPANI_PLAY_MODE_STOP;
                    gSlotTable[task->_14 + 31].obj->rgba = (gSlotTable[task->_14 + 31].obj->rgba & ~0xFF) | 0xFF;
                } else {
                    gSlotTable[task->_14 + 24].obj->_64 = 0x15;
                    gSlotTable[task->_14 + 25].obj->_64 = 0x18;
                    gSlotTable[task->_14 + 24].obj->_68 = SPANI_PLAY_MODE_STOP;
                    gSlotTable[task->_14 + 25].obj->_68 = SPANI_PLAY_MODE_FORWARD;
                    gSlotTable[task->_14 + 32].obj->rgba = (gSlotTable[task->_14 + 32].obj->rgba & ~0xFF) | 0xFF;
                }
                break;
            case OPTIONS_ROW_SOUND:
                for (i = 0; i < 3; i++) {
                    gSlotTable[task->_14 + 26 + i].obj->_5C = 0;
                    if (lbl_2_bss_1033C._7 == i) {
                        gSlotTable[task->_14 + 26 + i].obj->_64 = 0x18;
                        gSlotTable[task->_14 + 26 + i].obj->_68 = SPANI_PLAY_MODE_FORWARD;
                        gSlotTable[task->_14 + 33 + i].obj->rgba = (gSlotTable[task->_14 + 33 + i].obj->rgba & ~0xFF) | 0xFF;
                    } else {
                        gSlotTable[task->_14 + 26 + i].obj->_64 = 0x15;
                        gSlotTable[task->_14 + 26 + i].obj->_68 = SPANI_PLAY_MODE_STOP;
                    }
                }
                break;
            case OPTIONS_ROW_VIBRATION:
                gSlotTable[task->_14 + 29].obj->_5C = 0;
                gSlotTable[task->_14 + 30].obj->_5C = 0;
                if (lbl_2_bss_1033C._8 != OPTIONS_SWITCH_OFF) {
                    gSlotTable[task->_14 + 29].obj->_64 = 0x18;
                    gSlotTable[task->_14 + 30].obj->_64 = 0x15;
                    gSlotTable[task->_14 + 29].obj->_68 = SPANI_PLAY_MODE_FORWARD;
                    gSlotTable[task->_14 + 30].obj->_68 = SPANI_PLAY_MODE_STOP;
                    gSlotTable[task->_14 + 36].obj->rgba = (gSlotTable[task->_14 + 36].obj->rgba & ~0xFF) | 0xFF;
                } else {
                    gSlotTable[task->_14 + 29].obj->_64 = 0x15;
                    gSlotTable[task->_14 + 30].obj->_64 = 0x18;
                    gSlotTable[task->_14 + 29].obj->_68 = SPANI_PLAY_MODE_STOP;
                    gSlotTable[task->_14 + 30].obj->_68 = SPANI_PLAY_MODE_FORWARD;
                    gSlotTable[task->_14 + 37].obj->rgba = (gSlotTable[task->_14 + 37].obj->rgba & ~0xFF) | 0xFF;
                }
                break;
            }
            gSlotTable[task->_14 + 18 + lbl_2_bss_1033C._2].obj->_5C = 0xA0000;
            gSlotTable[task->_14 + 18 + lbl_2_bss_1033C._2].obj->_68 = SPANI_PLAY_MODE_REVERSE;
            gSlotTable[task->_14 + 15 + lbl_2_bss_1033C._2].obj->_5C = 0xA0000;
            gSlotTable[task->_14 + 15 + lbl_2_bss_1033C._2].obj->_68 = SPANI_PLAY_MODE_REVERSE;
            gSlotTable[task->_14 + 12 + lbl_2_bss_1033C._2].obj->rgba = (gSlotTable[task->_14 + 12 + lbl_2_bss_1033C._2].obj->rgba & ~0xFF) | 0xFF;
            gSlotTable[task->_14 + 21 + lbl_2_bss_1033C._2].obj->_5C = 0;
            gSlotTable[task->_14 + 21 + lbl_2_bss_1033C._2].obj->_68 = SPANI_PLAY_MODE_FORWARD;
        } else {
            switch (lbl_2_bss_1033C._2) {
            case OPTIONS_ROW_MUSIC:
                gSlotTable[task->_14 + 24].obj->_5C = 0;
                gSlotTable[task->_14 + 25].obj->_5C = 0;
                if (lbl_2_bss_1033C._6 != OPTIONS_SWITCH_OFF) {
                    gSlotTable[task->_14 + 7].obj->_5C = 0xF0000;
                    gSlotTable[task->_14 + 7].obj->_68 = SPANI_PLAY_MODE_STOP;
                    gSlotTable[task->_14 + 24].obj->_64 = 0x18;
                    gSlotTable[task->_14 + 25].obj->_64 = 0x15;
                    gSlotTable[task->_14 + 24].obj->_68 = SPANI_PLAY_MODE_STOP;
                    gSlotTable[task->_14 + 25].obj->_68 = SPANI_PLAY_MODE_STOP;
                    gSlotTable[task->_14 + 31].obj->rgba &= ~0xFF;
                    gSlotTable[task->_14 + 32].obj->rgba &= ~0xFF;
                    for (i = 0; i < 3; i++) {
                        gSlotTable[task->_14 + 26 + i].obj->_5C = 0;
                        if (lbl_2_bss_1033C._7 == i) {
                            gSlotTable[task->_14 + 26 + i].obj->_64 = 0x19;
                        } else {
                            gSlotTable[task->_14 + 26 + i].obj->_64 = 0x17;
                        }
                        gSlotTable[task->_14 + 26 + i].obj->_68 = SPANI_PLAY_MODE_REVERSE;
                    }
                    gSlotTable[task->_14 + 22].obj->_64 = 0x11;
                    gSlotTable[task->_14 + 22].obj->_68 = SPANI_PLAY_MODE_REVERSE;
                    gSlotTable[task->_14 + 19].obj->_64 = 0x1B;
                    gSlotTable[task->_14 + 19].obj->_68 = SPANI_PLAY_MODE_REVERSE;
                } else {
                    gSlotTable[task->_14 + 7].obj->_68 = SPANI_PLAY_MODE_FORWARD;
                    gSlotTable[task->_14 + 24].obj->_64 = 0x15;
                    gSlotTable[task->_14 + 25].obj->_64 = 0x18;
                    gSlotTable[task->_14 + 24].obj->_68 = SPANI_PLAY_MODE_STOP;
                    gSlotTable[task->_14 + 25].obj->_68 = SPANI_PLAY_MODE_STOP;
                    gSlotTable[task->_14 + 31].obj->rgba &= ~0xFF;
                    gSlotTable[task->_14 + 32].obj->rgba &= ~0xFF;
                    for (i = 0; i < 3; i++) {
                        if (lbl_2_bss_1033C._7 == i) {
                            gSlotTable[task->_14 + 26 + i].obj->_64 = 0x19;
                        } else {
                            gSlotTable[task->_14 + 26 + i].obj->_64 = 0x17;
                        }
                        gSlotTable[task->_14 + 26 + i].obj->_68 = SPANI_PLAY_MODE_FORWARD;
                    }
                    gSlotTable[task->_14 + 22].obj->_64 = 0x11;
                    gSlotTable[task->_14 + 22].obj->_68 = SPANI_PLAY_MODE_FORWARD;
                    gSlotTable[task->_14 + 19].obj->_64 = 0x1B;
                    gSlotTable[task->_14 + 19].obj->_68 = SPANI_PLAY_MODE_FORWARD;
                }
                break;
            case OPTIONS_ROW_SOUND:
                for (i = 0; i < 3; i++) {
                    gSlotTable[task->_14 + 26 + i].obj->_5C = 0;
                    if (lbl_2_bss_1033C._7 == i) {
                        gSlotTable[task->_14 + 26 + i].obj->_64 = 0x18;
                        gSlotTable[task->_14 + 26 + i].obj->_68 = SPANI_PLAY_MODE_STOP;
                        gSlotTable[task->_14 + 33].obj->rgba &= ~0xFF;
                        gSlotTable[task->_14 + 34].obj->rgba &= ~0xFF;
                        gSlotTable[task->_14 + 35].obj->rgba &= ~0xFF;
                    } else {
                        gSlotTable[task->_14 + 26 + i].obj->_64 = 0x15;
                        gSlotTable[task->_14 + 26 + i].obj->_68 = SPANI_PLAY_MODE_STOP;
                    }
                }
                break;
            case OPTIONS_ROW_VIBRATION:
                gSlotTable[task->_14 + 29].obj->_5C = 0;
                gSlotTable[task->_14 + 30].obj->_5C = 0;
                if (lbl_2_bss_1033C._8 != OPTIONS_SWITCH_OFF) {
                    gSlotTable[task->_14 + 29].obj->_64 = 0x18;
                    gSlotTable[task->_14 + 30].obj->_64 = 0x15;
                    gSlotTable[task->_14 + 29].obj->_68 = SPANI_PLAY_MODE_STOP;
                    gSlotTable[task->_14 + 30].obj->_68 = SPANI_PLAY_MODE_STOP;
                    gSlotTable[task->_14 + 36].obj->rgba &= ~0xFF;
                    gSlotTable[task->_14 + 37].obj->rgba &= ~0xFF;
                } else {
                    gSlotTable[task->_14 + 29].obj->_64 = 0x15;
                    gSlotTable[task->_14 + 30].obj->_64 = 0x18;
                    gSlotTable[task->_14 + 29].obj->_68 = SPANI_PLAY_MODE_STOP;
                    gSlotTable[task->_14 + 30].obj->_68 = SPANI_PLAY_MODE_STOP;
                    gSlotTable[task->_14 + 36].obj->rgba &= ~0xFF;
                    gSlotTable[task->_14 + 37].obj->rgba &= ~0xFF;
                }
                break;
            }
            gSlotTable[task->_14 + 18 + lbl_2_bss_1033C._2].obj->_5C = 0;
            gSlotTable[task->_14 + 18 + lbl_2_bss_1033C._2].obj->_68 = SPANI_PLAY_MODE_FORWARD;
            gSlotTable[task->_14 + 15 + lbl_2_bss_1033C._2].obj->_5C = 0;
            gSlotTable[task->_14 + 15 + lbl_2_bss_1033C._2].obj->_68 = SPANI_PLAY_MODE_FORWARD;
            gSlotTable[task->_14 + 12 + lbl_2_bss_1033C._2].obj->rgba &= ~0xFF;
            gSlotTable[task->_14 + 21 + lbl_2_bss_1033C._2].obj->_5C = 0xA0000;
            gSlotTable[task->_14 + 21 + lbl_2_bss_1033C._2].obj->_68 = SPANI_PLAY_MODE_REVERSE;
        }
        PadAddLock(0);
        gPadStep.rows[13].port[0] = 1;
    }
}

// .text:0x0009493C size:0x150
void OptionsEditToggleWait(SpaniTask* task) {
    s32 done;
    s32 count;

    if (IsOptionsPanelState(1)) {
        done = 0;
        count = 0;
        if (lbl_2_bss_1033C._6 != OPTIONS_SWITCH_OFF && lbl_2_bss_1033C._2 == OPTIONS_ROW_MUSIC && lbl_2_bss_1033C._B == 0) {
            count++;
            done += SlotObjStopAtFrame(task, 0x13, 0) != 0;
        }
        if (done == count) {
            if (lbl_2_bss_1033C._6 != OPTIONS_SWITCH_OFF && lbl_2_bss_1033C._2 == OPTIONS_ROW_MUSIC && lbl_2_bss_1033C._B == 0) {
                gSlotTable[task->_14 + 19].obj->_5C = 0;
                gSlotTable[task->_14 + 22].obj->_5C = 0;
                gSlotTable[task->_14 + 19].obj->_64 = 0x1A;
                gSlotTable[task->_14 + 22].obj->_64 = 0x10;
            }
            PadUnlock(0);
            gPadStep.rows[13].port[0] = 2;
        }
    }
}

// .text:0x000948B8 size:0x84
void OptionsBackdropTaskInit(void) {
    SpaniTask* task = gCurrentTask;

    lbl_2_bss_1033C._F = 0;
    SlotTaskCreate(task, lbl_2_data_311E4);
    gSlotTable[task->_14].obj->_5C = 0x280000;
    ((SpaniTask*)gCurrentTask)->fn = OptionsBackdropTask;
}

// .text:0x0009486C size:0x4C
void OptionsBackdropTask(void) {
    SpaniTask* task = gCurrentTask;

    if (lbl_2_bss_1033C._F != 0) {
        lbl_2_bss_1033C._F = 0;
        SlotTaskRelease(task);
        RemoveQueue();
    }
}
