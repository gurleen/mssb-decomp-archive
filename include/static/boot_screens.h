#ifndef __STATIC_BOOT_SCREENS_H_
#define __STATIC_BOOT_SCREENS_H_

#include "mssbTypes.h"
#include "Dolphin/mtx.h"

struct FadeParams;
struct TexBank;

struct SoundBankLoad;
struct SoundGroupData;

void BootSoundBankLoaded(struct SoundBankLoad* load, struct SoundGroupData* data);
void LoadingSpriteRelease(void);
void LoadingSpriteWaitEnd(void);
void LoadingSpriteTask(void);
s32 LoadingSpriteStart(void);
void BootDrawBackgroundAndPrompt(struct TexBank* bank, s32 index, f32 alpha, s32 index2, f32 alpha2);
void BootDrawMaskedLogo(struct TexBank* bank, s32 index, f32 alpha);
void BootDrawCenteredTexture(struct TexBank* bank, s32 index, f32 alpha);
void BootDrawRedTintedLogo(struct TexBank* bank, s32 index, f32 alpha);
void BootFadeDraw(struct FadeParams* params);
void BootFlowWaitRemoveTask(void);
void OpeningMovieTask(void);
void BootScreenSpriteTask(void);
void BootFlowTask(void);
void BootLogoScreensTask(void);
void BootWaitScreenTask(void);
void BootScreensLoadTask(void);
void SwitchRenderMode(s32 alt);
void* BootScreensStart(void);

#endif // !__STATIC_BOOT_SCREENS_H_
