#ifndef __GAME_rep_12D0_H_
#define __GAME_rep_12D0_H_

#include "mssbTypes.h"

typedef struct Unk12D0PitcherStats {
    /* 0x00 */ u16 _00;
    /* 0x02 */ u16 _02;
    /* 0x04 */ u16 _04;
    /* 0x06 */ u16 _06;
    /* 0x08 */ u16 _08;
    /* 0x0A */ u16 _0A;
    /* 0x0C */ u16 _0C;
    /* 0x0E */ u16 _0E;
    /* 0x10 */ u16 _10;
    /* 0x12 */ u8 _12;
    /* 0x13 */ u8 _13;
    /* 0x14 */ u8 _14;
    /* 0x15 */ u8 _15;
    /* 0x16 */ u8 _16;
    /* 0x17 */ u8 _17;
    /* 0x18 */ u8 _18;
    /* 0x19 */ u8 _19;
    /* 0x1A */ u8 _1A;
    /* 0x1B */ u8 _1B;
    /* 0x1C */ u8 _1C;
    /* 0x1D */ u8 _1D;
} Unk12D0PitcherStats; // size: 0x1E

extern Unk12D0PitcherStats lbl_803535C8[2][9];

void fn_3_759BC(void);
void fn_3_76174(void);
void fn_3_76558(void);
void fn_3_76A9C(void);
void fn_3_76C78(void);
void fn_3_76D08(s32 rosterID, s32 result, s16 fielder, s32 streak);
void fn_3_77914(void);
void fn_3_78574(s32 fielder);
void fn_3_78730(void);
void fn_3_78AC4(void);
void fn_3_79040(void);
void fn_3_79338(void);
void fn_3_79414(void);
void fn_3_795A8(void);
void fn_3_7976C(void);
void fn_3_79A00(void);
void fn_3_79ACC(void);
void fn_3_79DD4(void);
void fn_3_79EF4(void);
void fn_3_7A154(int arg0);
void fn_3_7AB34(void);
void fn_3_7AB78(int countAppearance);
void fn_3_7AD68(void);
int fn_3_7AEA8(void);
void fn_3_7AEE8(void);
void fn_3_7AEEC(void);
void fn_3_7AF68(void);
void fn_3_7AFE4(void);
void fn_3_7B130(void);
void fn_3_7B308(void);
struct Unk12D0PlayerStats* fn_3_7BB74(void);
struct Unk12D0PitcherStats* fn_3_7BBC0(void);
void fn_3_7BBF8(void);
void fn_3_7BC0C(void);
void fn_3_7BC20(void);
void fn_3_7C190(void);
BOOL fn_3_7C194(void);

#endif // !__GAME_rep_12D0_H_
