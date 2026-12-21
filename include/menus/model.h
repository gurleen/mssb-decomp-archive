#ifndef __MENUS_MODEL_H_
#define __MENUS_MODEL_H_

#include "mssbTypes.h"

static inline s32 HasAltAnims(s8 kind) {
    s32 result = 0;

    if (kind == 0x12 || kind == 0x26 || kind == 0x28 || kind == 0x29) {
        result = 1;
    }
    return result != 0;
}

static inline void GetMenuModelParts(const s8* kind, s32* first, s32* second) {
    if (HasAltAnims(*kind) & 1) {
        switch (*kind) {
        case 0x12:
            *first = 4;
            *second = 5;
            break;
        case 0x26:
            *first = 2;
            *second = 3;
            break;
        case 0x28:
        case 0x29:
            *first = 6;
            *second = 7;
            break;
        }
    } else {
        *first = 1;
        *second = 0;
    }
}

#endif // !__MENUS_MODEL_H_
