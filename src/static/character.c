#include "static/character.h"
#include "static/model_work.h"
#include "static/UnknownHomes_Static.h"

// .text:0x80024C6C size:0xC0
s32 PickPoseAnimation(ModelActor* actor, s32 part) {
    if (actor->_274 == 0) {
        return -1;
    }
    if (actor->_254 >= 9) {
        return -1;
    }
    if (actor->_25A != part) {
        switch (actor->_252) {
        case 38:
        case 40:
        case 41:
            return -1;
        case 14:
        case 16:
        case 37:
        case 44:
        case 45:
        case 46:
        case 47:
            return 2;
        default:
            return 2;
        }
    }
    switch (actor->_252) {
    case 18:
    case 38:
    case 40:
    case 41:
        return -1;
    case 14:
    case 16:
    case 37:
    case 44:
    case 45:
    case 46:
    case 47:
        return 0;
    default:
        return 1;
    }
}

// .text:0x80024C04 size:0x68
// Only the six unlockable character sets have a corresponding save flag.
BOOL fn_80024C04(s32 id) {
    s32 i;

    for (i = 0; i < 6; i++) {
        if (lbl_803CB748[i] == gCharInfoTable[id].set) {
            if (g_d_GameSettings.characterSetUnlocked[i] == 0) {
                return FALSE;
            }
            break;
        }
    }
    return TRUE;
}
