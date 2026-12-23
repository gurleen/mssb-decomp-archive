#include "static/static_800A94C4.h"
#include "static/pad_state.h"
#include "Dolphin/pad.h"
#include "Dolphin/OS/OSSerial.h"

typedef struct PadConfig {
    /* 0x0 */ u32 readMask;
    /* 0x4 */ u8 repeatDelay;
    /* 0x5 */ u8 repeatRate;
    /* 0x6 */ u8 motorLock;
    /* 0x7 */ s8 dirShift;
    /* 0x8 */ s8 lo;
    /* 0x9 */ s8 hi;
    /* 0xA */ u8 _A[6];
} PadConfig;

PadConfig gPadConfig = { 0, 12, 2, 0, 32, -50, 50 };

// .text:0x800A983C size:0x28
void InitControllers(void) {
    PADInit();
    SISetSamplingRate(0);
}

// .text:0x800A97EC size:0x50
void PadStartRumble(s32 chan, u32 time, u8 cmd) {
    PadState* pad;

    pad = &gPadStates[chan];
    if (!(gPadConfig.motorLock & (1 << chan))) {
        pad->motorTime = time;
        pad->motorCmd = 0;
        if (time != 0) {
            pad->motorCmd = cmd;
        }
        pad->motorState = 1;
    }
}

// .text:0x800A97D0 size:0x1C
void PadSetStickThreshold(s8 shift, s8 threshold) {
    gPadConfig.dirShift = shift;
    gPadConfig.lo = -threshold;
    gPadConfig.hi = threshold;
}

// .text:0x800A9520 size:0x2B0
void PadRead(void) {
    u32 i;
    PadState* pad;
    PADStatus* st;
    PADStatus status[PAD_MAX_CONTROLLERS];
    u16 prev;
    u32 dirs;

    gPadConfig.readMask = PADRead(status);
    PADClamp(status);
    st = status;
    pad = gPadStates;
    for (i = 0; i < PAD_MAX_CONTROLLERS; i++, pad++, st++) {
        pad->err = st->err;
        if (pad->err == PAD_ERR_NO_CONTROLLER) {
            PADReset(PAD_CHAN0_BIT >> i);
        }
        if (pad->motorState == 1) {
            pad->motorState = 0;
            if (pad->motorCmd == 0) {
                PADControlMotor(i, PAD_MOTOR_STOP_HARD);
            } else {
                PADControlMotor(i, PAD_MOTOR_RUMBLE);
                pad->motorState = 2;
            }
        } else if (pad->motorState == 2) {
            if (--pad->motorTime == 0) {
                pad->motorState = 0;
                PADControlMotor(i, pad->motorCmd & ~1);
            }
        }
        pad->analog = *(PadAnalog*)&st->triggerLeft;
        pad->sticks = *(PadSticks*)&st->stickX;
        dirs = 0;
        dirs |= (pad->sticks.stickY < gPadConfig.lo) << 18;
        dirs |= (pad->sticks.stickY > gPadConfig.hi) << 19;
        dirs |= (pad->sticks.stickX < gPadConfig.lo) << 16;
        dirs |= (pad->sticks.stickX > gPadConfig.hi) << 17;
        dirs |= (pad->sticks.substickY < gPadConfig.lo) << 2;
        dirs |= (pad->sticks.substickY > gPadConfig.hi) << 3;
        dirs |= (pad->sticks.substickX < gPadConfig.lo);
        dirs |= (pad->sticks.substickX > gPadConfig.hi) << 1;
        pad->dirs = dirs;
        prev = pad->prev;
        dirs >>= gPadConfig.dirShift;
        pad->held = st->button | dirs;
        pad->prev = pad->held;
        pad->pressed = pad->held & ~prev;
        pad->repeat = pad->pressed;
        if (pad->prev == prev) {
            if (pad->repeatDelay < 0) {
                if (--pad->repeatTimer <= 0) {
                    pad->repeat = pad->prev;
                    pad->repeatTimer = gPadConfig.repeatRate;
                }
            } else if (--pad->repeatDelay < 0) {
                pad->repeat = pad->prev;
                pad->repeatTimer = gPadConfig.repeatRate;
            }
        } else {
            pad->repeatDelay = gPadConfig.repeatDelay;
        }
    }
}

// .text:0x800A94C4 size:0x5C
void PadRecalibrateConnected(void) {
    u32 mask = 0;
    PadState* pad = gPadStates;
    s32 i = 0;

    do {
        if (pad->err == 0) {
            mask |= PAD_CHAN0_BIT >> i;
        }
        i++;
        pad++;
    } while (i < PAD_MAX_CONTROLLERS);
    PADRecalibrate(mask);
}
