#ifndef __STATIC_CHAR_SELECT_H_
#define __STATIC_CHAR_SELECT_H_

#include "mssbTypes.h"

void MessageWindowResetAutoAdvance(void);
void MessageWindowSetAutoAdvance(s32 v);
void MessageWindowSetText(s32 arg1, s32 arg2);
void MessageWindowSetStringArgs(s16 a, s16 b, s16 c, s16 d);
s32 MessageWindowPollYesNo(u16 buttons);
void MessageWindowClose(void);
void MessageWindowRequestClose(void);
void MessageWindowOpen(s32 a, s32 b, s32 c, s32 d, u16 e);
void MessageWindowTask(void);
void MessageWindowCreate(void);
void CaptainSelectSetPortraitCursor(s32 search, s32 kind);
void CaptainSelectSetPortraitOwner(s8 v, s32 kind, s32 on);
s16 CaptainSelectStepCursor(s32 player, s32 trig, u16 rep);
s32 CaptainSelectPortraitClose(s32 mode);
void CaptainSelectResetPortraitState(s8 v, s32 mode, u8 sel);
void CaptainSelectPortraitTask(void);
void CaptainSelectBuildPortrait(void);
void CaptainSelectSetCursors(s32 search, s32 a, s32 b, s32 c, s32 d);
void CaptainSelectSetCellOwner(s8 v, s32 kind, s32 on);
s16 CaptainSelectMoveCursor(s32 player, u16 held, u16 trig, u16 rep);
s32 CaptainSelectGridClose(s32 mode);
void CaptainSelectResetGridState(s32 a, s32 b, s32 c, s32 d, s32 mode);
void CaptainSelectGridTask(void);
void CaptainSelectBuildGrid(void);
s32 CharSelectGridPick(s32 i);
void CharSelectGridMarkTaken(s32 id);
s32 CharSelectGridBumpCursor(s32 from, s32 to);
void CharSelectSetCursors(s32 search, s32 a, s32 b, s32 c, s32 d, s32 force);
void CharSelectSetCellOwner(s8 v, s32 kind, s32 on);
s16 CharSelectMoveCursor(s32 player, u16 held, u16 trig, u16 rep, s32 solo);
s32 CharSelectGridClose(s32 mode);
void CharSelectGridOpen(s32 a, s32 b, s32 c, s32 d, s32 mode, s32 open);
void CharSelectGridTask(void);
void CharSelectGridBuildSprites(void);
void CharSelectGridReset(void);

#endif
