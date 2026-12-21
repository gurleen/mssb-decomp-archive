#include "static/pause_menu.h"

#ifdef __MWERKS__
#include "static/team_setup.h"
#include "static/menu_screen.h"
#include "static/static_800A8518.h"
#include "game/scoreboard.h"
#include "static/character_stats.h"
#include "static/lineup.h"
#include "static/save_state.h"
#include "static/mission_state.h"

// With common symbols enabled, MWLD adds the sizes of all 16 following
// records to the first allocation. See docs/common_bss.md.
__declspec(export) u8 lbl_80336798[
    sizeof(lbl_8034E478) + sizeof(lbl_8034E978) + sizeof(lbl_8034E9A0) +
    sizeof(lbl_80353260) + sizeof(lbl_803532A8) + sizeof(lbl_803535C8) +
    sizeof(lbl_803537E4) + sizeof(lbl_80353A90) + sizeof(lbl_80353B98) +
    sizeof(inMemRoster) + sizeof(lbl_80354720) + sizeof(lbl_80354768) +
    sizeof(lbl_803616CC) + sizeof(lbl_80361B20) + sizeof(lbl_80361C18) +
    sizeof(starMissionCompletionTracker)];
#endif

// Sixteen more bytes precede the inferred excess. Their use is unknown.
#ifdef __MWERKS__
__declspec(export)
#endif
u8 lbl_80336788[0x10];
PauseState lbl_803297E0;
