#ifndef __MENUS_MENU_SOUND_H_
#define __MENUS_MENU_SOUND_H_

#include "mssbTypes.h"

void MenuSfxFadeOutStart(u16 frames);
void MenuSfxFadeTask(void);
void MenuSfxKeyOff(void);
void MenuSfxSetVolume(u8 volume);
void MenuSeqSetVolume(u16 index, u16 time, u8 mode);
void MenuSeqPlayIfChanged(u16 index, s16 song);
void MenuSeqRestart(u16 index, s16 song);
void MenuSeqStopAll(void);
void MenuSeqStop(u16 index);
void MenuSeqInitTable(void** files);
BOOL MenusPushSoundGroup(u8* arg);

#endif // !__MENUS_MENU_SOUND_H_
