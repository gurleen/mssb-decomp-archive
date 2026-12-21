// Keep the inline math constants local to this data-only object.
#include "math.h"
#undef SQRT2_LINKAGE
#include "game/UnknownHomes_Game.h"
#include "game/pause_state.h"

// MWCC emits these globals in reverse order.
PracticeStruct g_Practice;
GamePauseState lbl_3_common_bss_34C90;
