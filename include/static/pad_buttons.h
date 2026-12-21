#ifndef __STATIC_PAD_BUTTONS_H_
#define __STATIC_PAD_BUTTONS_H_

#include "mssbTypes.h"

typedef union PadButtons {
    struct {
        /* 0x0 */ u16 held;
        /* 0x2 */ u16 pressed;
        /* 0x4 */ u16 repeat;
    };
    u16 fields[3];
} PadButtons; // size: 0x6

#endif // !__STATIC_PAD_BUTTONS_H_
