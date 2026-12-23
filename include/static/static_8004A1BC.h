#ifndef __STATIC_STATIC_8004A1BC_H_
#define __STATIC_STATIC_8004A1BC_H_

#include "mssbTypes.h"

// The message window at lbl_803C50E8
typedef struct MsgWindow {
    /* 0x00 */ u8 _00;
    /* 0x01 */ u8 _01[2];
    /* 0x03 */ u8 port;
    /* 0x04 */ u8 _04;
    /* 0x05 */ u8 _05[0x09 - 0x05];
    /* 0x09 */ u8 _09;
    /* 0x0A */ u8 _0A[0x3E - 0x0A];
    /* 0x3E */ u8 _3E;
    /* 0x3F */ u8 msg;
    /* 0x40 */ u8 _40;
    /* 0x41 */ u8 _41;
    /* 0x42 */ u8 _42[2];
    /* 0x44 */ u8 _44;
    /* 0x45 */ u8 result;
    /* 0x46 */ u8 _46;
    /* 0x47 */ u8 _47;
    /* 0x48 */ u8 _48;
    /* 0x49 */ u8 _49;
    /* 0x4A */ u16 _4A;
    /* 0x4C */ u8 _4C;
    /* 0x4D */ u8 _4D;
    /* 0x4E */ u8 _4E;
    /* 0x4F */ u8 _4F;
    /* 0x50 */ u16 _50;
    /* 0x52 */ u8 _52;
    /* 0x53 */ u8 _53;
    /* 0x54 */ u32 badBlocks;
    /* 0x58 */ u8 _58[4];
} MsgWindow; // size: 0x5C

extern MsgWindow lbl_803C50E8;

void fn_8004A1BC(void);
void fn_8004A2BC(void);
s32 MessageBoxClaim(MsgWindow* window);
s32 OpenMessageBox(MsgWindow* window, u8 arg1, u8 msg, u8 arg3, u8 arg4);
void MessageBoxTask(void);
void MessageBoxYesNoTask(void);
void MessageBoxOkCancelTask(void);

#endif // !__STATIC_STATIC_8004A1BC_H_
