#include "menus/rep_0200.h"
#include "menus/scene.h"
#include "menus/rep_0278.h"
#include "menus/rep_0318.h"
#include "menus/rep_0398.h"
#include "menus/rep_0438.h"
#include "menus/rep_0568.h"
#include "menus/rep_05F0.h"
#include "menus/rep_0730.h"
#include "menus/rep_0A08.h"
#include "menus/rep_0A58.h"
#include "menus/rep_0AB0.h"
#include "menus/rep_0CF0.h"
#include "menus/rep_0FD8.h"
#include "static/orderchange.h"
#include "static/static_8004A1BC.h"
#include "static/static_800B0A14.h"
#include "header_rep_data.h"
#include "Dolphin/os.h"

void (*lbl_2_data_138[])(void) = {
    fn_2_119C,  fn_2_8EEC8, fn_2_121C,  fn_2_121C,  fn_2_1164,  fn_2_27E0,
    fn_2_19D04, fn_2_54BB0, fn_2_5E104, fn_2_12F88, fn_2_110B0, fn_80048764,
    fn_2_11698, fn_8004A2BC, fn_2_1A1B4, fn_2_53408, fn_2_1B7B4, fn_2_854B0,
};

// .text:0x0000121C size:0x38
void fn_2_121C(void) {
    OSPanic("yd_step.c", 76, "Removed step was called.\n");
}

// .text:0x000011D8 size:0x44
void fn_2_11D8(void) {
    lbl_2_data_138[lbl_803CBBCC->step]();
}

// .text:0x000011A0 size:0x38
void fn_2_11A0(s32 step) {
    lbl_803CBBCC->previousStep = lbl_803CBBCC->step;
    lbl_803CBBCC->previousSubstep = lbl_803CBBCC->substep;
    lbl_803CBBCC->step = step;
    lbl_803CBBCC->substep = 0;
}

// .text:0x0000119C size:0x4
void fn_2_119C(void) {
}

// .text:0x00001164 size:0x38
void fn_2_1164(void) {
    lbl_803CC1B8->parent->_10 = 1;
    fn_800B0A14_removeQueue();
}

// .text:0x00001130 size:0x34
void fn_2_1130(s32 result) {
    lbl_803CC1B8->parent->_10 = result;
    fn_800B0A14_removeQueue();
}
