#ifndef __STATIC_STATIC_80069A68_H_
#define __STATIC_STATIC_80069A68_H_

#include "mssbTypes.h"
#include "Dolphin/mtx.h"

struct SoundBankLoad;
struct SoundGroupData;

void fn_80069A68(struct SoundBankLoad* load, struct SoundGroupData* data);
void fn_80069A98(void);
void fn_80069AD4(void);
void fn_80069B08(void);
s32 fn_80069B68(void);
void fn_80069BDC(struct TexBank* bank, s32 index, f32 alpha, s32 index2, f32 alpha2);
void fn_8006A194(struct TexBank* bank, s32 index, f32 alpha);
void fn_8006A500(struct TexBank* bank, s32 index, f32 alpha);
void fn_8006A824(struct TexBank* bank, s32 index, f32 alpha);
void fn_8006AC24(struct FadeParams* params);
void fn_8006AF6C(void);
void fn_8006AF9C(void);
void fn_8006B230(void);
void fn_8006B668(void);
void fn_8006B78C(void);
void fn_8006BB60(void);
void fn_8006BE00(void);
void fn_8006C088(s32 alt);
void fn_8006C0D0(void);

#endif // !__STATIC_STATIC_80069A68_H_
