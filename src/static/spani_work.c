#include "static/spani_work.h"
#include "static/sab_entry.h"
#include "static/aram_queue.h"

// Prevent the linker from removing the two unreferenced spans.
#ifdef __MWERKS__
#define KEEP_STORAGE __declspec(export)
#else
#define KEEP_STORAGE
#endif

// MWCC emits the records in reverse order. Keep spans with unknown
// contents separate from the 864 slots cleared by the animation code.
SabEntry lbl_803C4BE0[SAB_ENTRY_COUNT];
SpaniObj lbl_8039C3E0[SPANI_OBJECT_COUNT];
KEEP_STORAGE u8 lbl_80373730[0x28CB0];
SpaniSlot lbl_80371C30[SPANI_OBJECT_COUNT];
KEEP_STORAGE u8 lbl_80371C18[0x18];
AramQueue lbl_803716B8;
