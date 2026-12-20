#ifndef __STATIC_SAVE_FLAGS_H_
#define __STATIC_SAVE_FLAGS_H_

#include "mssbTypes.h"

// These sizes include word alignment. SaveHeader._4F copies 0xF7 flag bytes.
// The selection menu uses the first 54 bytes of the second array, one per character.
extern u8 lbl_80361B20[0xF8];
extern u8 lbl_80361C18[0x38];

#endif // !__STATIC_SAVE_FLAGS_H_
