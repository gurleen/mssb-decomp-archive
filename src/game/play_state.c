// Keep dolsqrtf2 local so this data-only object has no weak math constants.
#include "math.h"
#undef SQRT2_LINKAGE
#include "game/play_state.h"
#include "game/animation_state.h"

// rep_E08 initializes four throw records and nine fielder animations.
// The intervening bytes have no direct references.
FielderAnimationState g_UnkAnimation_31EAC[9];
u8 lbl_3_common_bss_31B1C[0x390];
ThrowState g_UnkThrowing_31ACC[4];

// MWCC emits .bss in reverse declaration order. The simulation seed and
// delay counters follow the eleven globals copied by rep_1330.
UnkSimulationRelatedStruct g_UnkSimulation_31AC0;

AIStruct g_AiLogic;
GameControlsStruct g_GameLogic;
inMemStrikes g_Strikes;
InMemScores g_Scores;
g_FieldingLogic_s g_FieldingLogic;
InMemRunningLogic g_RunningLogic;
InMemBallType g_Ball;
InMemPitcherType g_Pitcher;
InMemBatterType g_Batter;
UnkAC8Fielder g_Fielders[PLAYERS_PER_TEAM];
InMemRunnerType g_Runners[4];
