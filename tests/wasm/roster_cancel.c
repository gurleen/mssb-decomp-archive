// Provide the shared state normally supplied by the DOL and other menu units.
#include "../menus/team_roster_select.c"

GameInitVariables g_d_GameSettings;
TeamSetup gGameSetup;
TeamSelection gTeamPicks;
PadLock gPadStep;
MenuLineupState gTeamSelectMenu;
MenuPortState lbl_2_bss_100B8;
u8 lbl_2_bss_100B4[2];
u8 gSfxVolumes[0x10];
s16 gCharVariantGroups[28][5];
MenuFlags lbl_803C5EA4;
MenuSceneState scene;
MenuSceneState* gMenuState = &scene;
