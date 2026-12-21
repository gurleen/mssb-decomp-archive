// Keep the inline math constants local to this data-only object.
#include "math.h"
#undef SQRT2_LINKAGE
#include "game/UnknownHomes_Game.h"
#include "game/pause_state.h"
#include "game/stadium_state.h"
#include "game/effects_state.h"
#include "game/roster_state.h"

// MWCC emits these globals in reverse order.
UnkBss37400 lbl_3_common_bss_37400;
MiniGameStruct g_Minigame;
Unk1E08State lbl_3_common_bss_35154;
StadiumState lbl_3_common_bss_350E4;
PracticeStruct g_Practice;
GamePauseState lbl_3_common_bss_34C90;
