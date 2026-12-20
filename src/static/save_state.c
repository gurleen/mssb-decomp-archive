// Keep dolsqrtf2 local so this data-only object has no weak math constants.
#include "math.h"
#undef SQRT2_LINKAGE
#include "game/UnknownHomes_Game.h"
#include "static/save_state.h"

// MWCC emits .bss in reverse declaration order.
StarMissionCompletionTracker starMissionCompletionTracker;
u8 lbl_80361C18[0x38];
u8 lbl_80361B20[0xF8];
MinigameRecords lbl_803616CC;
SaveData lbl_80354768;
