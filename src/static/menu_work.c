#include "static/menu_flags.h"
#include "static/character_stats.h"
#include "static/static_8004A1BC.h"
#include "static/uitexture.h"
#include "Dolphin/GX/GXTypes.h"

// MWCC emits uninitialized globals in reverse declaration order.
MenuFlags lbl_803C5EA4;
#ifdef __MWERKS__
__declspec(export)
#endif
u8 lbl_803C5284[0xC20]; // no known references after the two roster entries
CharacterStats lbl_803C5144[TEAMS_PER_GAME];
MsgWindow lbl_803C50E8;
GXTlutObj lbl_803C50DC;
#ifdef __MWERKS__
// The linker also counts the palette in the first common allocation.
__declspec(export) u8 lbl_803C50D0[sizeof(GXTlutObj)];
#endif
GXTexObj lbl_803C50B0;
ScreenEffect lbl_803C5090;
