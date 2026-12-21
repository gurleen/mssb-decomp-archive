#ifndef __MENUS_rep_0278_H_
#define __MENUS_rep_0278_H_

#include "mssbTypes.h"

typedef struct MenuSortEntry {
    s32 value;
    s32 key;
} MenuSortEntry;

void fn_2_1254(void);
u32 fn_2_1258(const void* data, u32 offset, s32 size);
void fn_2_12A0(s16* value, s16 amount);
void fn_2_12CC(u8* value, u16 amount);
void fn_2_12F8(u16* value, u16 amount);
void fn_2_1328(u32* value, u16 amount);
void fn_2_1354(MenuSortEntry* entries, s32 count, s32 descending);
BOOL fn_2_145C(const u16* a, const u16* b);
s32 fn_2_148C(const u16* text);
s32 fn_2_14F8(s32 min, s32 max);
u32 fn_2_1554(void);
void fn_2_1578(void);
void fn_2_1800(void);
void fn_2_1A88(void);
void fn_2_1BAC(void);
void fn_2_1C34(u16 buttons);
void fn_2_1D28(void);
void fn_2_1D54(s32* cursor, u8 port, s32 count);
void fn_2_1DC4(void);
void fn_2_1DC8(void);
void fn_2_1F30(void);
void fn_2_27E0(void);

#endif // !__MENUS_rep_0278_H_
