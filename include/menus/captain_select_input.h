#ifndef __MENUS_CAPTAIN_SELECT_INPUT_H_
#define __MENUS_CAPTAIN_SELECT_INPUT_H_

#include "mssbTypes.h"
#include "static/team_setup.h"

void CaptainSelectDebugSaveFlagsInput(PadButtons* pad);
void CaptainSelectDebugSaveFlagInput(PadButtons* pad);
void CaptainSelectDebugUnlockCharsInput(PadButtons* pad);
void CaptainSelectDebugSettingsInput(PadButtons* pad);
void CaptainSelectDebugMenuInput(PadButtons* pad);
void CaptainSelectDebugInput(PadButtons* pad);
void TeamSelectDebugCamInput(PadButtons* pad);
void CaptainSelectGuestPadInput(void);
void CaptainSelectPlayCharAnim(u8 port, s32 mode);
void CaptainSelectStickMove(u8 port, PadButtons* pad);
void CaptainSelectPickRandom(s32 team);
void CaptainSelectMarkPicked(u8 port);
BOOL CaptainSelectHoldToConfirm(s32 a, s32 b, u8 port, u8 value);
void CaptainSelectCancel(u8 port);
void CaptainSelectConfirm(u8 port);
void MenuCursorWrapInput(s32* value, u8 port, s32 max);
void CaptainSelectSideInput(s32 port, u16 hold, u16 trg, u16 rep);
void CaptainSelectPadInput(u8 port);
void CaptainSelectResetPicks(void);
void TeamSelectCameraUpdate(void);
void CaptainSelectUpdateModelLights(void);
void TeamSelectSetupLights(void);
void CaptainSelectSetupProjection(void);

#endif // !__MENUS_CAPTAIN_SELECT_INPUT_H_
