// Keep dolsqrtf2 local so this data-only object has no weak math constants.
#include "math.h"
#undef SQRT2_LINKAGE
#include "game/replay_state.h"
#include "game/replay_scene.h"
#include "game/rep_D0.h"

// MWCC emits .bss in reverse order. Each span without a direct reference
// keeps its own name so it stays out of the live state and input arrays.
g_Stats_s g_Stats;
ReplayInput g_ReplayLogic[REPLAY_FRAMES][TEAMS_PER_GAME];

// The last pitcher stat ends at 0x17D38. The input records begin at 0x24C04.
// No game REL relocation targets this interval. Its contents are unknown.
u8 lbl_3_common_bss_17D38[0xCECC];
ReplayState g_ReplayCopies;

ReplayScene lbl_3_common_bss_134C4;
u8 lbl_3_common_bss_13240[0x284];
ReplayScene* lbl_3_common_bss_1323C;

u8 lbl_3_common_bss_13238[4];
inMemCamera g_Camera;
inMemCamera* g_pCamera;

// rep_720 selects one of the camera records through this pointer.
u8 lbl_3_common_bss_DE98[0x2AF0];
lbl_3_common_bss_DE94_s lbl_3_common_bss_DE94;
UNK_StadiumCollision g_UNK_StadiumDetails;

// Unreferenced bytes following the six words in rep_4138.
static u8 lbl_3_bss_D708[0xC];
