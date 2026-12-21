// Keep dolsqrtf2 local to this data-only object.
#include "math.h"
#undef SQRT2_LINKAGE
#include "game/UnknownHomes_Game.h"
#include "game/animation_state.h"
#include "game/hud_state.h"

// MWCC emits the globals in reverse order. The two unreferenced spans
// have no known type and are outside the fields accessed by game code.
u8 lbl_3_common_bss_32804[0x44];
GameHudState lbl_3_common_bss_32724;
lbl_3_common_bss_32718_struct g_UnkSound_32718;
u8 lbl_3_common_bss_32244[0x4D4];
CameraAngleState lbl_3_common_bss_3223C;

u8 lbl_3_common_bss_32234[6];
AnimationState32230 lbl_3_common_bss_32230;
AnimationState32220 lbl_3_common_bss_32220;
RunnerAnimationState lbl_3_common_bss_321A0[4];
