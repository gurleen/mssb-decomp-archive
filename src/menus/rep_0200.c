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
    fn_2_119C,  TitleScreenStep, StepRemovedPanic,  StepRemovedPanic,  MenuChildTaskFinish,  ModeSelectScreenStep,
    OptionsMenuStep, CatalogMenuStep, RecordMenuStep, CaptainSelectStep, TeamRosterSelectStep, fn_80048764,
    StadiumSelectStep, fn_8004A2BC, ReturnFromGameStep, ChallengeSaveStep, ChallengeMapEnterStep, ProgressiveScanPromptStep,
};

// .text:0x0000121C size:0x38
void StepRemovedPanic(void) {
    OSPanic("yd_step.c", 76, "Removed step was called.\n");
}

// .text:0x000011D8 size:0x44
void RunMenuState(void) {
    lbl_2_data_138[lbl_803CBBCC->step]();
}

// .text:0x000011A0 size:0x38
void MenuSetState_menus(s32 step) {
    lbl_803CBBCC->previousStep = lbl_803CBBCC->step;
    lbl_803CBBCC->previousSubstep = lbl_803CBBCC->substep;
    lbl_803CBBCC->step = step;
    lbl_803CBBCC->substep = 0;
}

// .text:0x0000119C size:0x4
void fn_2_119C(void) {
}

// .text:0x00001164 size:0x38
void MenuChildTaskFinish(void) {
    lbl_803CC1B8->parent->_10 = 1;
    fn_800B0A14_removeQueue();
}

// .text:0x00001130 size:0x34
void MenuChildTaskFinishWith(s32 result) {
    lbl_803CC1B8->parent->_10 = result;
    fn_800B0A14_removeQueue();
}
