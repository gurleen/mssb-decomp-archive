#ifndef __GAME_PAD_INPUT_H_
#define __GAME_PAD_INPUT_H_

#include "mssbTypes.h"

void RumblePlayer(int player, int effect);
int FindPadPressed(int mode, int buttons);
BOOL PadTestButton(int port, int mode, int buttons);
void PadStickToAngle(int i);
void ControlsReadPads(void);
void ControlsResetPads(void);

#endif // !__GAME_PAD_INPUT_H_
