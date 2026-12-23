#ifndef __STATIC_STATIC_80069A68_H_
#define __STATIC_STATIC_80069A68_H_

#include "mssbTypes.h"
#include "Dolphin/mtx.h"

struct SoundBankLoad;
struct SoundGroupData;

void fn_80069A68(struct SoundBankLoad* load, struct SoundGroupData* data);
void LoadingSpriteRelease(void);
void LoadingSpriteWaitEnd(void);
void LoadingSpriteTask(void);
s32 LoadingSpriteStart(void);
void fn_80069BDC(struct TexBank* bank, s32 index, f32 alpha, s32 index2, f32 alpha2);
void fn_8006A194(struct TexBank* bank, s32 index, f32 alpha);
void fn_8006A500(struct TexBank* bank, s32 index, f32 alpha);
void fn_8006A824(struct TexBank* bank, s32 index, f32 alpha);
void BootFadeDraw(struct FadeParams* params);
void fn_8006AF6C(void);
void OpeningMovieTask(void);
void BootScreenSpriteTask(void);
void BootFlowTask(void);
void BootLogoScreensTask(void);
void BootWaitScreenTask(void);
void BootScreensLoadTask(void);
void SwitchRenderMode(s32 alt);
void BootScreensStart(void);

#endif // !__STATIC_STATIC_80069A68_H_
