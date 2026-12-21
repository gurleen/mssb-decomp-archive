#include "menus/work.h"
#include "menus/lineup_state.h"
#include "menus/lineup_backup.h"
#include "menus/sequence_state.h"
#include "menus/cursors.h"
#include "menus/scene_storage.h"
#include "menus/message_state.h"
#include "menus/scene.h"
#include "menus/camera.h"
#include "menus/selection.h"

#ifdef __MWERKS__
#define MENU_STORAGE __declspec(export)
#else
#define MENU_STORAGE
#endif

// MWCC emits these uninitialized globals in reverse declaration order.
// The menu references two counters in the final record. The use of
// the rest of this allocation and of the gaps below remains unknown.
MENU_STORAGE u8 lbl_2_bss_340250[0x340DDC - 0x340250];
MenuCardState lbl_2_bss_340234;
MenuSceneAnimations lbl_2_bss_3401C0;
MenuSceneAnimations* lbl_2_bss_3401BC;
#ifdef __MWERKS__
// The first common symbol also includes both animation variables.
MENU_STORAGE u8 lbl_2_bss_340144[sizeof(MenuSceneAnimations*) + sizeof(MenuSceneAnimations)];
#endif
struct Game0F60* lbl_2_bss_340140;
MENU_STORAGE u8 lbl_2_bss_340108[0x340140 - 0x340108];
MenuSceneTextures lbl_2_bss_34009C;
MENU_STORAGE u8 lbl_2_bss_33FBF8[0x34009C - 0x33FBF8];
s8 lbl_2_bss_33FBF5;
u8 lbl_2_bss_33FBF0[5];

MenuState0F10 lbl_2_bss_33FBCC;
#ifdef __MWERKS__
// MWLD includes the menu state in the size of the leading message window.
MENU_STORAGE u8 lbl_2_bss_33FBA8[sizeof(MenuState0F10)];
#endif
MsgWindow lbl_2_bss_33FB4C;

MenuWork lbl_2_bss_1A8250;
MenuWork* lbl_2_bss_1A824C;
void* lbl_2_bss_1A8248; // starMissionCompletionTracker
void* lbl_2_bss_1A8244; // lbl_80361B20
void* lbl_2_bss_1A8240; // lbl_803616CC
MenuSceneState* lbl_2_bss_1A823C;
void* lbl_2_bss_1A8238; // starMissionCompletionTracker + 0x1610
MenuMainTable* lbl_2_bss_1A8234;
MenuSubTable* lbl_2_bss_1A8230;
MenuCamera lbl_2_bss_1A81D4;

#ifdef __MWERKS__
// With -common on, MWLD counts the whole group in the first symbol.
// Our -common off build must reserve that space explicitly. No menu
// relocation points here. See docs/common_bss.md.
u8 lbl_2_bss_1085C[sizeof(MenuCamera) + 8 * sizeof(void*) + sizeof(MenuWork)];
#endif

// The loader accesses 0x4 and 0x8 in the texture record. The following
// 0x504 bytes have no identified use.
u8 lbl_2_bss_10358[0x504];
TexFile0730 lbl_2_bss_1034C;
MenuChoice lbl_2_bss_1033C;
Slot0568 lbl_2_bss_101AC[4];
Light04B0 lbl_2_bss_10164;
MenuView lbl_2_bss_1010C;
MenuPortState lbl_2_bss_100B8;

u8 lbl_2_bss_100B4[2];
MENU_STORAGE u8 lbl_2_bss_F4D0[0x100B4 - 0xF4D0];
MenuLineupState lbl_2_bss_F468;
MenuCursors lbl_2_bss_F410;
MENU_STORAGE u8 lbl_2_bss_F40C[4];
CharacterStats lbl_2_bss_E8CC[2][9];
#ifdef __MWERKS__
// The lineup is followed by both teams' stats, four bytes of unknown
// use and the cursors. MWLD counts these in the first symbol as well.
MENU_STORAGE u8 lbl_2_bss_DD30[sizeof(lbl_2_bss_E8CC) + 4 + sizeof(MenuCursors)];
#endif
MenuLineupBackup lbl_2_bss_DCE8;
MENU_STORAGE u8 lbl_2_bss_D988[0xDCE8 - 0xD988];
void** lbl_2_bss_D984;
SND_SEQID lbl_2_bss_D974[4];
#ifdef __MWERKS__
MENU_STORAGE u8 lbl_2_bss_D960[sizeof(lbl_2_bss_D974) + sizeof(lbl_2_bss_D984)];
#endif
s16 lbl_2_bss_D958[4];
MENU_STORAGE u8 lbl_2_bss_B648[0xD958 - 0xB648];
