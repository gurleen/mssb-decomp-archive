#ifndef __GAME_CONTROLS_H_
#define __GAME_CONTROLS_H_

#include "mssbTypes.h"
#include "Dolphin/pad.h"

typedef enum {
    INPUT_BUTTON_LEFT = PAD_BUTTON_LEFT,
    INPUT_BUTTON_RIGHT = PAD_BUTTON_RIGHT,
    INPUT_BUTTON_DOWN = PAD_BUTTON_DOWN,
    INPUT_BUTTON_UP = PAD_BUTTON_UP,
    INPUT_TRIGGER_Z = PAD_TRIGGER_Z,
    INPUT_TRIGGER_R = PAD_TRIGGER_R,
    INPUT_TRIGGER_L = PAD_TRIGGER_L,
    INPUT_BUTTON_A = PAD_BUTTON_A,
    INPUT_BUTTON_B = PAD_BUTTON_B,
    INPUT_BUTTON_X = PAD_BUTTON_X,
    INPUT_BUTTON_Y = PAD_BUTTON_Y,
    INPUT_BUTTON_MENU = PAD_BUTTON_MENU,
    INPUT_BUTTON_START = PAD_BUTTON_START,
} INPUT_BUTTON;

typedef struct _InputStruct {
    /*0x00*/ sAng controlStickAngle;
    /*0x02*/ s16 controlStickMagnitude;
    /*0x04*/ E(u16, INPUT_BUTTON) buttonInput;
    /*0x06*/ E(u16, INPUT_BUTTON) newButtonInput; // pressed this frame
    /*0x08*/ E(u16, INPUT_BUTTON) repeatButtonInput;
    /*0x0A*/ s8 right_left;
    /*0x0B*/ s8 up_down;
    /*0x0C*/ u8 rightTriggerDistance;
    /*0x0D*/ u8 leftTriggerDistance;
    /*0x0E*/ u8 _0E;
    /*0x0F*/ u8 _0F; // padding
} InputStruct; // size: 0x10

extern InputStruct g_Controls[PAD_MAX_CONTROLLERS];

#endif // !__GAME_CONTROLS_H_
