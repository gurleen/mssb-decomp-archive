#ifndef __MENUS_RANDOM_H_
#define __MENUS_RANDOM_H_

#include "mssbTypes.h"

// Menu setup adds the system tick to this seed before drawing random choices.
extern u32 lbl_803CB750;

static inline u32 AdvanceMenuRandom(void) {
    lbl_803CB750 = lbl_803CB750 * 0x5D588B65 + 1;
    return lbl_803CB750;
}

#endif // !__MENUS_RANDOM_H_
