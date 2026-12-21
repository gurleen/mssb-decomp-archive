#include "menus/work.h"
#include "menus/message_state.h"
#include "menus/scene.h"
#include "menus/camera.h"
#include "menus/selection.h"

// MWCC emits these uninitialized globals in reverse declaration order.
MenuState0F10 lbl_2_bss_33FBCC;
#ifdef __MWERKS__
// MWLD includes the menu state in the size of the leading message window.
__declspec(export) u8 lbl_2_bss_33FBA8[sizeof(MenuState0F10)];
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
