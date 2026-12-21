// Keep dolsqrtf2 local so the object has no weak math constants.
#include "math.h"
#undef SQRT2_LINKAGE
#include "game/UnknownHomes_Game.h"
#include "game/pitching_state.h"
#include "game/sound_state.h"

// MWCC emits .bss in reverse order. Keep the two unreferenced spans
// separate from the arrays so their bounds agree with the readers.
GameVoiceState lbl_3_common_bss_34C58;
u8 lbl_3_common_bss_34C20[0x38];
GameEmitterState lbl_3_common_bss_32B20;
lbl_3_common_bss_32A94_s lbl_3_common_bss_32A94;
PitcherGameState lbl_3_common_bss_32A38[2][9];
u8 lbl_3_common_bss_32950[0xE8];
s8 lbl_3_common_bss_32888[2][100];
