#ifndef __MENUS_MODE_SELECT_H_
#define __MENUS_MODE_SELECT_H_

#include "mssbTypes.h"

typedef struct MenuSortEntry {
    s32 value;
    s32 key;
} MenuSortEntry;

void fn_2_1254(void);
u32 MenuReadSizedValue(const void* data, u32 offset, s32 size);
void SaturatingAddS16(s16* value, s16 amount);
void SaturatingAddU8(u8* value, u16 amount);
void SaturatingAddU16(u16* value, u16 amount);
void SaturatingAddS32(u32* value, u16 amount);
void MenuInsertionSortByKey(MenuSortEntry* entries, s32 count, s32 descending);
BOOL MenuTextEqual(const u16* a, const u16* b);
s32 MenuTextWidth(const u16* text);
s32 MenuRandRange(s32 min, s32 max);
u32 MenuRandNext(void);
void ModeSelectHandlePad(void);
void ModeSelectHandlePadDuplicate(void);
void GameSetupListConnectedPads(void);
void MenuInputStateClear(void);
void MenuPlayButtonSE(u16 buttons);
void ModeSelectResetSetup(void);
void MenuStepIndexByFlags(s32* cursor, u8 port, s32 count);
void fn_2_1DC4(void);
void ModeSelectApplyChoice(void);
void ModeSelectMenuStep(void);
void ModeSelectScreenStep(void);

#endif // !__MENUS_MODE_SELECT_H_
