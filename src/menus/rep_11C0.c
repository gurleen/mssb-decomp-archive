#include "menus/rep_11C0.h"
#include "static/menu_screen.h"
#include "menus/selection.h"
#include "header_rep_data.h"
#include "static/static_8001FE00.h"
#include "static/static_80062578.h"
#include "menus/lineup_labels.h"
#include "static/spani_work.h"
#include "static/spani_default.h"
#include "static/static_80021188.h"
#include "static/static_800531D0.h"
#include "static/orderchange.h"

extern void* lbl_803CC1B8;

// The first 0x3C4 bytes also appear in rep_0568. The last table matches
// the one at .data+0xE14 in rep_0318.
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


static inline BOOL fn_2_isState(u8 state) {
    return lbl_803C66B0.rows[13].port[0] == state ? TRUE : FALSE;
}

// .text:0x00096D20 size:0x74
void OptionsBannerShow(void) {
    fn_800B0A5C_insertQueue(ScreenBannerTaskInit, 0x3000);
    lbl_8034E978._00 = 0x5B;
    lbl_8034E978._09 = lbl_8034E978._08;
    lbl_8034E978._08 = lbl_800FEF70[0x5B].frame;
    fn_800B0A5C_insertQueue(OptionsBackdropTaskInit, 0x3000);
    fn_800B0A5C_insertQueue(OptionsPanelTaskInit, 0x3000);
}

// .text:0x00096AD4 size:0x24C
void OptionsPanelTaskInit(void) {
    SpaniTask* task = lbl_803CC1B8;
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
    if (lbl_2_bss_1033C._6 == 0) {
        lbl_80371C30[task->_14 + 16 + i].obj->_5C = 0;
        lbl_80371C30[task->_14 + 16].obj->_68 = 0;
        lbl_80371C30[task->_14 + 19].obj->_64 = 0x1B;
        lbl_80371C30[task->_14 + 22].obj->_64 = 0x11;
    }
    ((SpaniTask*)lbl_803CC1B8)->fn = RunMenuStep;
}

// .text:0x00096698 size:0x43C
void RunMenuStep(void) {
    SpaniTask* task = lbl_803CC1B8;

    switch (lbl_803C66B0.step[0]) {
    case 0x59:
        fn_2_96118(task);
        fn_2_95FE0(task);
        break;
    case 0x5A:
        fn_2_95F3C(task);
        fn_2_95E80(task);
        break;
    case 0x5B:
        if (lbl_2_bss_1033C._B != 0) {
            fn_2_95654(task);
            fn_2_95604();
        } else {
            fn_2_95B78(task);
            fn_2_95B28();
        }
        break;
    case 0x5C:
        fn_2_94A8C(task);
        fn_2_9493C(task);
        break;
    }
    if (lbl_2_bss_1033C._E != 0) {
        lbl_2_bss_1033C._E = 0;
        SlotTaskRelease(task);
        fn_800B0A14_removeQueue();
    }
}

// .text:0x00096118 size:0x580
void fn_2_96118(SpaniTask* task) {
    s32 i;
    s32 j;

    if (fn_2_isState(0)) {
        lbl_80371C30[task->_14].obj->_68 = 1;
        for (i = 0; i < 3; i++) {
            if (i == lbl_2_bss_1033C._2) {
                lbl_80371C30[task->_14 + 15 + i].obj->_5C = 0;
                lbl_80371C30[task->_14 + 15 + i].obj->_68 = 1;
                lbl_80371C30[task->_14 + 18 + i].obj->_5C = 0;
                lbl_80371C30[task->_14 + 18 + i].obj->_68 = 1;
            } else if (lbl_2_bss_1033C._6 != 0 || i != 1) {
                lbl_80371C30[task->_14 + 15 + i].obj->_5C = 0;
                lbl_80371C30[task->_14 + 15 + i].obj->_68 = 0;
                lbl_80371C30[task->_14 + 18 + i].obj->_5C = 0;
                lbl_80371C30[task->_14 + 18 + i].obj->_68 = 0;
                lbl_80371C30[task->_14 + 6 + i].obj->_5C = 0;
                lbl_80371C30[task->_14 + 6 + i].obj->_68 = 1;
            }
            switch (i) {
            case 0:
                lbl_80371C30[task->_14 + 24].obj->_5C = 0;
                lbl_80371C30[task->_14 + 25].obj->_5C = 0;
                if (lbl_2_bss_1033C._6 != 0) {
                    lbl_80371C30[task->_14 + 24].obj->_64 = 0x18;
                    lbl_80371C30[task->_14 + 25].obj->_64 = 0x15;
                    lbl_80371C30[task->_14 + 24].obj->_68 = 0;
                    lbl_80371C30[task->_14 + 25].obj->_68 = 0;
                } else {
                    lbl_80371C30[task->_14 + 24].obj->_64 = 0x15;
                    lbl_80371C30[task->_14 + 25].obj->_64 = 0x18;
                    lbl_80371C30[task->_14 + 24].obj->_68 = 0;
                    lbl_80371C30[task->_14 + 25].obj->_68 = 0;
                }
                break;
            case 1:
                for (j = 0; j < 3; j++) {
                    lbl_80371C30[task->_14 + 26 + j].obj->_5C = 0;
                    if (lbl_2_bss_1033C._6 != 0) {
                        if (lbl_2_bss_1033C._7 == j) {
                            lbl_80371C30[task->_14 + 26 + j].obj->_64 = 0x18;
                            lbl_80371C30[task->_14 + 26 + j].obj->_68 = 0;
                        } else {
                            lbl_80371C30[task->_14 + 26 + j].obj->_64 = 0x15;
                            lbl_80371C30[task->_14 + 26 + j].obj->_68 = 0;
                        }
                    } else {
                        lbl_80371C30[task->_14 + 7].obj->_68 = 1;
                        if (lbl_2_bss_1033C._7 == j) {
                            lbl_80371C30[task->_14 + 26 + j].obj->_64 = 0x19;
                        } else {
                            lbl_80371C30[task->_14 + 26 + j].obj->_64 = 0x17;
                        }
                        lbl_80371C30[task->_14 + 26 + j].obj->_68 = 1;
                    }
                }
                break;
            case 2:
                lbl_80371C30[task->_14 + 29].obj->_5C = 0;
                lbl_80371C30[task->_14 + 30].obj->_5C = 0;
                if (lbl_2_bss_1033C._8 != 0) {
                    lbl_80371C30[task->_14 + 29].obj->_64 = 0x18;
                    lbl_80371C30[task->_14 + 30].obj->_64 = 0x15;
                    lbl_80371C30[task->_14 + 29].obj->_68 = 0;
                    lbl_80371C30[task->_14 + 30].obj->_68 = 0;
                } else {
                    lbl_80371C30[task->_14 + 29].obj->_64 = 0x15;
                    lbl_80371C30[task->_14 + 30].obj->_64 = 0x18;
                    lbl_80371C30[task->_14 + 29].obj->_68 = 0;
                    lbl_80371C30[task->_14 + 30].obj->_68 = 0;
                }
                break;
            }
            lbl_80371C30[task->_14 + 12 + i].obj->rgba &= ~0xFF;
            lbl_80371C30[task->_14 + 21 + i].obj->_5C = 0;
            lbl_80371C30[task->_14 + 21 + i].obj->_68 = 0;
        }
        fn_800626EC(0);
        lbl_803C66B0.rows[13].port[0] = 1;
    }
}

// .text:0x00095FE0 size:0x138
void fn_2_95FE0(SpaniTask* task) {
    s32 done;
    s32 count;
    s32 i;

    if (fn_2_isState(1)) {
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
                lbl_80371C30[task->_14 + i].obj->rgba = (lbl_80371C30[task->_14 + i].obj->rgba & ~0xFF) | 0xFF;
            }
            PadUnlock(0);
            lbl_803C66B0.rows[13].port[0] = 2;
        }
    }
}

// .text:0x00095F3C size:0xA4
void fn_2_95F3C(SpaniTask* task) {
    if (fn_2_isState(0)) {
        lbl_80371C30[task->_14].obj->_68 = 4;
        lbl_80371C30[task->_14 + 1].obj->_68 = 4;
        lbl_80371C30[task->_14 + 3].obj->_68 = 4;
        lbl_80371C30[task->_14 + 4].obj->_68 = 4;
        fn_800626EC(0);
        lbl_803C66B0.rows[13].port[0] = 1;
    }
}

// .text:0x00095E80 size:0xBC
void fn_2_95E80(SpaniTask* task) {
    s32 done;
    s32 count;

    if (fn_2_isState(1)) {
        done = 0;
        count = 0;
        count++;
        done += SlotObjStopAtFrame(task, 0, 0) != 0;
        if ((lbl_80371C30[task->_14].obj->_5C >> 16) == 3) {
            changeScene(3, 6);
        }
        if (done == count) {
            lbl_2_bss_1033C._E = 1;
            PadUnlock(0);
            lbl_803C66B0.rows[13].port[0] = 2;
        }
    }
}

// .text:0x00095B78 size:0x308
void fn_2_95B78(SpaniTask* task) {
    s32 i;

    if (fn_2_isState(0)) {
        for (i = 0; i < 3; i++) {
            if (i == lbl_2_bss_1033C._2) {
                lbl_80371C30[task->_14 + 15 + i].obj->_5C = 0;
                lbl_80371C30[task->_14 + 15 + i].obj->_68 = 1;
                lbl_80371C30[task->_14 + 18 + i].obj->_5C = 0;
                lbl_80371C30[task->_14 + 18 + i].obj->_68 = 1;
                lbl_80371C30[task->_14 + 6 + i].obj->_68 = 4;
            } else if (i == lbl_2_bss_1033C._4) {
                lbl_80371C30[task->_14 + 15 + i].obj->_5C = 0xA0000;
                lbl_80371C30[task->_14 + 15 + i].obj->_68 = 4;
                lbl_80371C30[task->_14 + 18 + i].obj->_5C = 0xA0000;
                lbl_80371C30[task->_14 + 18 + i].obj->_68 = 4;
                lbl_80371C30[task->_14 + 6 + i].obj->_68 = 1;
            } else if (lbl_2_bss_1033C._6 != 0 || i != 1) {
                lbl_80371C30[task->_14 + 15 + i].obj->_5C = 0;
                lbl_80371C30[task->_14 + 15 + i].obj->_68 = 0;
                lbl_80371C30[task->_14 + 18 + i].obj->_5C = 0;
                lbl_80371C30[task->_14 + 18 + i].obj->_68 = 0;
                lbl_80371C30[task->_14 + 6 + i].obj->_5C = 0xF0000;
                lbl_80371C30[task->_14 + 6 + i].obj->_68 = 0;
            }
        }
        lbl_80371C30[task->_14 + 3].obj->_5C = 0;
        SlotObjSetLayerCell(task, 3, 1, 4, lbl_2_bss_1033C._2);
        lbl_80371C30[task->_14 + 3].obj->_68 = 1;
        lbl_80371C30[task->_14 + 4].obj->_5C = 0;
        SlotObjSetLayerCell(task, 4, 1, 3, lbl_2_bss_1033C._2);
        lbl_80371C30[task->_14 + 4].obj->_68 = 1;
        fn_800626EC(0);
        lbl_803C66B0.rows[13].port[0] = 1;
    }
}

// .text:0x00095B28 size:0x50
void fn_2_95B28(void) {
    if (fn_2_isState(1)) {
        PadUnlock(0);
        lbl_803C66B0.rows[13].port[0] = 2;
    }
}

// .text:0x00095654 size:0x4D4
void fn_2_95654(SpaniTask* task) {
    s32 i;

    if (fn_2_isState(0)) {
        switch (lbl_2_bss_1033C._2) {
        case 0:
            lbl_80371C30[task->_14 + 24].obj->_64 = 0x15;
            lbl_80371C30[task->_14 + 25].obj->_64 = 0x15;
            if (lbl_2_bss_1033C._6 != 0) {
                lbl_80371C30[task->_14 + 24].obj->_5C = 0;
                lbl_80371C30[task->_14 + 25].obj->_5C = 0xF0000;
                lbl_80371C30[task->_14 + 24].obj->_68 = 1;
                lbl_80371C30[task->_14 + 25].obj->_68 = 4;
                lbl_80371C30[task->_14 + 31].obj->rgba = (lbl_80371C30[task->_14 + 31].obj->rgba & ~0xFF) | 0xFF;
                lbl_80371C30[task->_14 + 32].obj->rgba &= ~0xFF;
            } else {
                lbl_80371C30[task->_14 + 24].obj->_5C = 0xF0000;
                lbl_80371C30[task->_14 + 25].obj->_5C = 0;
                lbl_80371C30[task->_14 + 24].obj->_68 = 4;
                lbl_80371C30[task->_14 + 25].obj->_68 = 1;
                lbl_80371C30[task->_14 + 31].obj->rgba &= ~0xFF;
                lbl_80371C30[task->_14 + 32].obj->rgba = (lbl_80371C30[task->_14 + 32].obj->rgba & ~0xFF) | 0xFF;
            }
            break;
        case 1:
            lbl_80371C30[task->_14 + 26].obj->_64 = 0x15;
            lbl_80371C30[task->_14 + 27].obj->_64 = 0x15;
            lbl_80371C30[task->_14 + 28].obj->_64 = 0x15;
            for (i = 0; i < 3; i++) {
                if (lbl_2_bss_1033C._6 != 0) {
                    if (lbl_2_bss_1033C._7 == i) {
                        lbl_80371C30[task->_14 + 26 + i].obj->_5C = 0;
                        lbl_80371C30[task->_14 + 26 + i].obj->_68 = 1;
                        lbl_80371C30[task->_14 + 33 + i].obj->rgba = (lbl_80371C30[task->_14 + 33 + i].obj->rgba & ~0xFF) | 0xFF;
                    } else {
                        if (lbl_2_bss_1033C._9 == i) {
                            lbl_80371C30[task->_14 + 26 + i].obj->_5C = 0xF0000;
                            lbl_80371C30[task->_14 + 26 + i].obj->_68 = 4;
                        } else {
                            lbl_80371C30[task->_14 + 26 + i].obj->_5C = 0;
                            lbl_80371C30[task->_14 + 26 + i].obj->_68 = 0;
                        }
                        lbl_80371C30[task->_14 + 33 + i].obj->rgba &= ~0xFF;
                    }
                }
            }
            break;
        case 2:
            lbl_80371C30[task->_14 + 29].obj->_64 = 0x15;
            lbl_80371C30[task->_14 + 30].obj->_64 = 0x15;
            if (lbl_2_bss_1033C._8 != 0) {
                lbl_80371C30[task->_14 + 29].obj->_5C = 0;
                lbl_80371C30[task->_14 + 30].obj->_5C = 0xF0000;
                lbl_80371C30[task->_14 + 29].obj->_68 = 1;
                lbl_80371C30[task->_14 + 30].obj->_68 = 4;
                lbl_80371C30[task->_14 + 36].obj->rgba = (lbl_80371C30[task->_14 + 36].obj->rgba & ~0xFF) | 0xFF;
                lbl_80371C30[task->_14 + 37].obj->rgba &= ~0xFF;
            } else {
                lbl_80371C30[task->_14 + 29].obj->_5C = 0xF0000;
                lbl_80371C30[task->_14 + 30].obj->_5C = 0;
                lbl_80371C30[task->_14 + 29].obj->_68 = 4;
                lbl_80371C30[task->_14 + 30].obj->_68 = 1;
                lbl_80371C30[task->_14 + 36].obj->rgba &= ~0xFF;
                lbl_80371C30[task->_14 + 37].obj->rgba = (lbl_80371C30[task->_14 + 37].obj->rgba & ~0xFF) | 0xFF;
            }
            break;
        }
        fn_800626EC(0);
        lbl_803C66B0.rows[13].port[0] = 1;
    }
}

// .text:0x00095604 size:0x50
void fn_2_95604(void) {
    if (fn_2_isState(1)) {
        PadUnlock(0);
        lbl_803C66B0.rows[13].port[0] = 2;
    }
}

// .text:0x00094A8C size:0xB78
void fn_2_94A8C(SpaniTask* task) {
    s32 i;

    if (fn_2_isState(0)) {
        if (lbl_2_bss_1033C._B != 0) {
            switch (lbl_2_bss_1033C._2) {
            case 0:
                lbl_80371C30[task->_14 + 24].obj->_5C = 0;
                lbl_80371C30[task->_14 + 25].obj->_5C = 0;
                if (lbl_2_bss_1033C._6 != 0) {
                    lbl_80371C30[task->_14 + 24].obj->_64 = 0x18;
                    lbl_80371C30[task->_14 + 25].obj->_64 = 0x15;
                    lbl_80371C30[task->_14 + 24].obj->_68 = 1;
                    lbl_80371C30[task->_14 + 25].obj->_68 = 0;
                    lbl_80371C30[task->_14 + 31].obj->rgba = (lbl_80371C30[task->_14 + 31].obj->rgba & ~0xFF) | 0xFF;
                } else {
                    lbl_80371C30[task->_14 + 24].obj->_64 = 0x15;
                    lbl_80371C30[task->_14 + 25].obj->_64 = 0x18;
                    lbl_80371C30[task->_14 + 24].obj->_68 = 0;
                    lbl_80371C30[task->_14 + 25].obj->_68 = 1;
                    lbl_80371C30[task->_14 + 32].obj->rgba = (lbl_80371C30[task->_14 + 32].obj->rgba & ~0xFF) | 0xFF;
                }
                break;
            case 1:
                for (i = 0; i < 3; i++) {
                    lbl_80371C30[task->_14 + 26 + i].obj->_5C = 0;
                    if (lbl_2_bss_1033C._7 == i) {
                        lbl_80371C30[task->_14 + 26 + i].obj->_64 = 0x18;
                        lbl_80371C30[task->_14 + 26 + i].obj->_68 = 1;
                        lbl_80371C30[task->_14 + 33 + i].obj->rgba = (lbl_80371C30[task->_14 + 33 + i].obj->rgba & ~0xFF) | 0xFF;
                    } else {
                        lbl_80371C30[task->_14 + 26 + i].obj->_64 = 0x15;
                        lbl_80371C30[task->_14 + 26 + i].obj->_68 = 0;
                    }
                }
                break;
            case 2:
                lbl_80371C30[task->_14 + 29].obj->_5C = 0;
                lbl_80371C30[task->_14 + 30].obj->_5C = 0;
                if (lbl_2_bss_1033C._8 != 0) {
                    lbl_80371C30[task->_14 + 29].obj->_64 = 0x18;
                    lbl_80371C30[task->_14 + 30].obj->_64 = 0x15;
                    lbl_80371C30[task->_14 + 29].obj->_68 = 1;
                    lbl_80371C30[task->_14 + 30].obj->_68 = 0;
                    lbl_80371C30[task->_14 + 36].obj->rgba = (lbl_80371C30[task->_14 + 36].obj->rgba & ~0xFF) | 0xFF;
                } else {
                    lbl_80371C30[task->_14 + 29].obj->_64 = 0x15;
                    lbl_80371C30[task->_14 + 30].obj->_64 = 0x18;
                    lbl_80371C30[task->_14 + 29].obj->_68 = 0;
                    lbl_80371C30[task->_14 + 30].obj->_68 = 1;
                    lbl_80371C30[task->_14 + 37].obj->rgba = (lbl_80371C30[task->_14 + 37].obj->rgba & ~0xFF) | 0xFF;
                }
                break;
            }
            lbl_80371C30[task->_14 + 18 + lbl_2_bss_1033C._2].obj->_5C = 0xA0000;
            lbl_80371C30[task->_14 + 18 + lbl_2_bss_1033C._2].obj->_68 = 4;
            lbl_80371C30[task->_14 + 15 + lbl_2_bss_1033C._2].obj->_5C = 0xA0000;
            lbl_80371C30[task->_14 + 15 + lbl_2_bss_1033C._2].obj->_68 = 4;
            lbl_80371C30[task->_14 + 12 + lbl_2_bss_1033C._2].obj->rgba = (lbl_80371C30[task->_14 + 12 + lbl_2_bss_1033C._2].obj->rgba & ~0xFF) | 0xFF;
            lbl_80371C30[task->_14 + 21 + lbl_2_bss_1033C._2].obj->_5C = 0;
            lbl_80371C30[task->_14 + 21 + lbl_2_bss_1033C._2].obj->_68 = 1;
        } else {
            switch (lbl_2_bss_1033C._2) {
            case 0:
                lbl_80371C30[task->_14 + 24].obj->_5C = 0;
                lbl_80371C30[task->_14 + 25].obj->_5C = 0;
                if (lbl_2_bss_1033C._6 != 0) {
                    lbl_80371C30[task->_14 + 7].obj->_5C = 0xF0000;
                    lbl_80371C30[task->_14 + 7].obj->_68 = 0;
                    lbl_80371C30[task->_14 + 24].obj->_64 = 0x18;
                    lbl_80371C30[task->_14 + 25].obj->_64 = 0x15;
                    lbl_80371C30[task->_14 + 24].obj->_68 = 0;
                    lbl_80371C30[task->_14 + 25].obj->_68 = 0;
                    lbl_80371C30[task->_14 + 31].obj->rgba &= ~0xFF;
                    lbl_80371C30[task->_14 + 32].obj->rgba &= ~0xFF;
                    for (i = 0; i < 3; i++) {
                        lbl_80371C30[task->_14 + 26 + i].obj->_5C = 0;
                        if (lbl_2_bss_1033C._7 == i) {
                            lbl_80371C30[task->_14 + 26 + i].obj->_64 = 0x19;
                        } else {
                            lbl_80371C30[task->_14 + 26 + i].obj->_64 = 0x17;
                        }
                        lbl_80371C30[task->_14 + 26 + i].obj->_68 = 4;
                    }
                    lbl_80371C30[task->_14 + 22].obj->_64 = 0x11;
                    lbl_80371C30[task->_14 + 22].obj->_68 = 4;
                    lbl_80371C30[task->_14 + 19].obj->_64 = 0x1B;
                    lbl_80371C30[task->_14 + 19].obj->_68 = 4;
                } else {
                    lbl_80371C30[task->_14 + 7].obj->_68 = 1;
                    lbl_80371C30[task->_14 + 24].obj->_64 = 0x15;
                    lbl_80371C30[task->_14 + 25].obj->_64 = 0x18;
                    lbl_80371C30[task->_14 + 24].obj->_68 = 0;
                    lbl_80371C30[task->_14 + 25].obj->_68 = 0;
                    lbl_80371C30[task->_14 + 31].obj->rgba &= ~0xFF;
                    lbl_80371C30[task->_14 + 32].obj->rgba &= ~0xFF;
                    for (i = 0; i < 3; i++) {
                        if (lbl_2_bss_1033C._7 == i) {
                            lbl_80371C30[task->_14 + 26 + i].obj->_64 = 0x19;
                        } else {
                            lbl_80371C30[task->_14 + 26 + i].obj->_64 = 0x17;
                        }
                        lbl_80371C30[task->_14 + 26 + i].obj->_68 = 1;
                    }
                    lbl_80371C30[task->_14 + 22].obj->_64 = 0x11;
                    lbl_80371C30[task->_14 + 22].obj->_68 = 1;
                    lbl_80371C30[task->_14 + 19].obj->_64 = 0x1B;
                    lbl_80371C30[task->_14 + 19].obj->_68 = 1;
                }
                break;
            case 1:
                for (i = 0; i < 3; i++) {
                    lbl_80371C30[task->_14 + 26 + i].obj->_5C = 0;
                    if (lbl_2_bss_1033C._7 == i) {
                        lbl_80371C30[task->_14 + 26 + i].obj->_64 = 0x18;
                        lbl_80371C30[task->_14 + 26 + i].obj->_68 = 0;
                        lbl_80371C30[task->_14 + 33].obj->rgba &= ~0xFF;
                        lbl_80371C30[task->_14 + 34].obj->rgba &= ~0xFF;
                        lbl_80371C30[task->_14 + 35].obj->rgba &= ~0xFF;
                    } else {
                        lbl_80371C30[task->_14 + 26 + i].obj->_64 = 0x15;
                        lbl_80371C30[task->_14 + 26 + i].obj->_68 = 0;
                    }
                }
                break;
            case 2:
                lbl_80371C30[task->_14 + 29].obj->_5C = 0;
                lbl_80371C30[task->_14 + 30].obj->_5C = 0;
                if (lbl_2_bss_1033C._8 != 0) {
                    lbl_80371C30[task->_14 + 29].obj->_64 = 0x18;
                    lbl_80371C30[task->_14 + 30].obj->_64 = 0x15;
                    lbl_80371C30[task->_14 + 29].obj->_68 = 0;
                    lbl_80371C30[task->_14 + 30].obj->_68 = 0;
                    lbl_80371C30[task->_14 + 36].obj->rgba &= ~0xFF;
                    lbl_80371C30[task->_14 + 37].obj->rgba &= ~0xFF;
                } else {
                    lbl_80371C30[task->_14 + 29].obj->_64 = 0x15;
                    lbl_80371C30[task->_14 + 30].obj->_64 = 0x18;
                    lbl_80371C30[task->_14 + 29].obj->_68 = 0;
                    lbl_80371C30[task->_14 + 30].obj->_68 = 0;
                    lbl_80371C30[task->_14 + 36].obj->rgba &= ~0xFF;
                    lbl_80371C30[task->_14 + 37].obj->rgba &= ~0xFF;
                }
                break;
            }
            lbl_80371C30[task->_14 + 18 + lbl_2_bss_1033C._2].obj->_5C = 0;
            lbl_80371C30[task->_14 + 18 + lbl_2_bss_1033C._2].obj->_68 = 1;
            lbl_80371C30[task->_14 + 15 + lbl_2_bss_1033C._2].obj->_5C = 0;
            lbl_80371C30[task->_14 + 15 + lbl_2_bss_1033C._2].obj->_68 = 1;
            lbl_80371C30[task->_14 + 12 + lbl_2_bss_1033C._2].obj->rgba &= ~0xFF;
            lbl_80371C30[task->_14 + 21 + lbl_2_bss_1033C._2].obj->_5C = 0xA0000;
            lbl_80371C30[task->_14 + 21 + lbl_2_bss_1033C._2].obj->_68 = 4;
        }
        fn_800626EC(0);
        lbl_803C66B0.rows[13].port[0] = 1;
    }
}

// .text:0x0009493C size:0x150
void fn_2_9493C(SpaniTask* task) {
    s32 done;
    s32 count;

    if (fn_2_isState(1)) {
        done = 0;
        count = 0;
        if (lbl_2_bss_1033C._6 != 0 && lbl_2_bss_1033C._2 == 0 && lbl_2_bss_1033C._B == 0) {
            count++;
            done += SlotObjStopAtFrame(task, 0x13, 0) != 0;
        }
        if (done == count) {
            if (lbl_2_bss_1033C._6 != 0 && lbl_2_bss_1033C._2 == 0 && lbl_2_bss_1033C._B == 0) {
                lbl_80371C30[task->_14 + 19].obj->_5C = 0;
                lbl_80371C30[task->_14 + 22].obj->_5C = 0;
                lbl_80371C30[task->_14 + 19].obj->_64 = 0x1A;
                lbl_80371C30[task->_14 + 22].obj->_64 = 0x10;
            }
            PadUnlock(0);
            lbl_803C66B0.rows[13].port[0] = 2;
        }
    }
}

// .text:0x000948B8 size:0x84
void OptionsBackdropTaskInit(void) {
    SpaniTask* task = lbl_803CC1B8;

    lbl_2_bss_1033C._F = 0;
    SlotTaskCreate(task, lbl_2_data_311E4);
    lbl_80371C30[task->_14].obj->_5C = 0x280000;
    ((SpaniTask*)lbl_803CC1B8)->fn = OptionsBackdropTask;
}

// .text:0x0009486C size:0x4C
void OptionsBackdropTask(void) {
    SpaniTask* task = lbl_803CC1B8;

    if (lbl_2_bss_1033C._F != 0) {
        lbl_2_bss_1033C._F = 0;
        SlotTaskRelease(task);
        fn_800B0A14_removeQueue();
    }
}
