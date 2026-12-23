#include "menus/yd_step.h"
#include "menus/scene.h"
#include "menus/mode_select.h"
#include "menus/team_roster_select.h"
#include "menus/stadium_select.h"
#include "menus/captain_select.h"
#include "menus/team_select_models.h"
#include "menus/return_from_game.h"
#include "menus/challenge_map_enter.h"
#include "menus/challenge_save.h"
#include "menus/catalog_menu.h"
#include "menus/records_menu.h"
#include "menus/progressive_scan_prompt.h"
#include "menus/title_screen.h"
#include "static/orderchange.h"
#include "static/message_box.h"
#include "static/task_queue.h"
#include "header_rep_data.h"
#include "Dolphin/os.h"

void (*lbl_2_data_138[])(void) = {
    MenuStepIdle,  TitleScreenStep, StepRemovedPanic,  StepRemovedPanic,  MenuChildTaskFinish,  ModeSelectScreenStep,
    OptionsMenuStep, CatalogMenuStep, RecordMenuStep, CaptainSelectStep, TeamRosterSelectStep, OrderChangeMenuStep,
    StadiumSelectStep, MatchOptionsStep, ReturnFromGameStep, ChallengeSaveStep, ChallengeMapEnterStep, ProgressiveScanPromptStep,
};

// .text:0x0000121C size:0x38
void StepRemovedPanic(void) {
    OSPanic("yd_step.c", 76, "Removed step was called.\n");
}

// .text:0x000011D8 size:0x44
void RunMenuState(void) {
    lbl_2_data_138[gMenuState->step]();
}

// .text:0x000011A0 size:0x38
void MenuSetState_menus(s32 step) {
    gMenuState->previousStep = gMenuState->step;
    gMenuState->previousSubstep = gMenuState->substep;
    gMenuState->step = step;
    gMenuState->substep = 0;
}

// .text:0x0000119C size:0x4
void MenuStepIdle(void) {
}

// .text:0x00001164 size:0x38
void MenuChildTaskFinish(void) {
    gCurrentTask->parent->_10 = 1;
    RemoveQueue();
}

// .text:0x00001130 size:0x34
void MenuChildTaskFinishWith(s32 result) {
    gCurrentTask->parent->_10 = result;
    RemoveQueue();
}
