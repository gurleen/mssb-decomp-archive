#ifndef __MENUS_MENU_DIALOG_H_
#define __MENUS_MENU_DIALOG_H_

#include "mssbTypes.h"

struct MenuItem09B8;

s16 MenuDialogScriptStep(void);
void MenuDialogScriptInitState(s32 arg0);
void MenuDialogScriptTask(void);
void RunMenuDialogScript(s16 arg0, s16 arg1);
void MenuDialogScriptLoad(s16 arg0);
void StartMenuDialogScript(s16 arg0);
void MenuDialogCopyLineToOutput(s32 idx);
void MenuDialogAppendLineText(s32 idx, s32 sel, u16* p);
void MenuDialogClearLineBuffer(s32 idx);
void MenuDialogAppendOutputText(s32 idx, s32 sel, u16* p);
void MenuDialogClearOutputBuffer(s32 idx);
void MenuDialogClearAllOutputBuffers(void);
void fn_2_5118C(void);
void MenuDialogScriptInitStateEx(s32 arg0, s32 arg1);
void fn_2_512B4(void);
s32 fn_2_512B8(void);
void MenuTextSlotCountCodes(s32 idx);
void MenuTextCursorResetPeriodically(struct MenuItem09B8* item, s32 k);
void fn_2_513DC(void);
void MenuDrawTextStub(void* text, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7);
void fn_2_513E4(void);
u16 MenuTextWidthScaled(u16* p, u16 k);
u16 MenuTextIdWidthScaled(s32 idx, u16 k);
u16* MenuTextGetString(s32 idx, u16 k);
void MenuSceneSelectTextFile(s32 index);

#endif // !__MENUS_MENU_DIALOG_H_
