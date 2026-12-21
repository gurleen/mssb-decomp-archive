// Keep the SDK's tentative globals in a single translation unit.
#include "static_800A94C4.c"
#include "pad_state.c"
#include "../Dolphin/pad/Padclamp.c"
#include "../game/controls.c"
#include "../game/play_state.c"
#include "../game/mode_state.c"
#include "../game/animation_state.c"
#include "../game/replay_state.c"
#include "../game/player_parameters.c"
#include "display_state.c"
#include "../game/rep_D68.c"
#include "../game/rep_1838.c"
#undef REP_HEADER_DATA
#include "../game/rep_10E8.c"
#undef REP_HEADER_DATA

// rep_1330 defines this helper locally. Preserve its linkage before rep_12D0.h.
static inline BOOL fn_3_7C194(void);
#include "../game/rep_1200.c"
#undef REP_HEADER_DATA
__typeof__(lbl_8036E548) lbl_8036E548;
VecXYZ lbl_3_data_21380;
f32 lbl_3_data_2138C[4];

// The unused model and fielder declarations in these units have private layouts.
#define lbl_8036E548 runnerModels
#define g_Fielders runnerFielders
#include "../game/rep_13B8.c"
#undef REP_HEADER_DATA
#undef g_Fielders
#undef lbl_8036E548
#define lbl_8036E548 replayModels
#include "../game/rep_1330.c"
#undef lbl_8036E548

void setup(void) {
    fn_3_6D4A0();
    g_d_GameSettings._10 = 1;
    g_d_GameSettings.PlayerPorts[1] = 1;
    g_GameLogic.teamFielding = 1;
    g_GameLogic.teams[1] = 1;
    g_Stats._37 = 1;
    g_Stats._3F[1] = 1;
    for (int i = 1; i < 4; i++) {
        g_Runners[i].runnerOnFieldOrOutOrScored = 1;
    }
    fn_3_75090();
    fn_800A97EC(1, 4, 1);
}

// Isolate the two human inputs from the rest of the match and rendering.
void step(void) {
    fn_800A9520();
    fn_3_6D304();
    fn_3_7D2E0();
    if (g_Pitcher.pitcherActionState == PITCHER_ACTION_STATE_PRE_PITCH) {
        fn_3_74D0C();
    } else {
        fn_3_74128();
    }
    fn_3_7EA68();
}
