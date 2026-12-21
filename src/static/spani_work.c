#include "static/spani_work.h"
#include "static/sab_entry.h"
#include "static/aram_queue.h"

// Prevent the linker from removing the two unreferenced spans.
#ifdef __MWERKS__
#define KEEP_STORAGE __declspec(export)
#else
#define KEEP_STORAGE
#endif

// MWCC emits globals in reverse order. With common symbols enabled,
// MWLD also counts the objects and animation files in the slot table.
SabEntry lbl_803C4BE0[SAB_ENTRY_COUNT];
SpaniObj lbl_8039C3E0[SPANI_OBJECT_COUNT];
#ifdef __MWERKS__
KEEP_STORAGE u8 lbl_80373730[sizeof(lbl_8039C3E0) + sizeof(lbl_803C4BE0)];
#endif
SpaniSlot lbl_80371C30[SPANI_OBJECT_COUNT];
KEEP_STORAGE u8 lbl_80371C18[0x18];
AramQueue lbl_803716B8;
