#ifndef __STATIC_MOVIE_H_
#define __STATIC_MOVIE_H_

#include "mssbTypes.h"

struct AssetLoadInstructions;
struct MoviePlayer;

void fn_800AD070(void);
u32 fn_800AD490(struct MoviePlayer* player);
void fn_800AD500(struct MoviePlayer* player, u8* buf);
u32 fn_800AD6BC(struct MoviePlayer* player);
s32 fn_800AD780(struct MoviePlayer* player);
void fn_800AD830(struct MoviePlayer* player);
void fn_800AD914(struct MoviePlayer* player);
void fn_800AD95C(struct MoviePlayer* player, u8 arg);
void fn_800AD9F4(struct MoviePlayer* player);
s32 fn_800ADAFC(void);
s32 fn_800ADB04(struct AssetLoadInstructions* header, struct MoviePlayer* player, u8 arg2, u8 stream);
void fn_800ADBFC(void);
void fn_800ADC40(void* buffer, u32 size);
void fn_800ADD70(void);
void YUV2RGB(u8* src, u32* dst, s32 width, s32 height);
void YUV2RGB_(u8* src, u32* dst, s32 width, s32 height);
void fn_800AE5B8(void);
void* fn_800AE8B8(void* arg);
s32 MovStreamThread(struct MoviePlayer* player);
s32 fn_800AED24(void);
void* MovDecodeThread(void* arg);
s32 fn_800AF1A8(struct MoviePlayer* player);
s32 fn_800AF5FC(struct MoviePlayer* player, u32 type, u32 number);
s32 fn_800AF9B4(u8* dest, u32 size);
void fn_800AFBF0(void);
void fn_800AFC10(void);
s32 fn_800AFD4C(void);
BOOL fn_800AFFB0(void);
void fn_800AFFC0(u32 n);
s32 fn_800B0008(u32 size);
s32 fn_800B0134(u32 size);
void fn_800B0230(u8* dest, u32 size);
void fn_800B0390(u32 request);
void fn_800B03F4(u8* src, u32 size);
void fn_800B0580(u32 request);
void fn_800B05E4(s32 aramSize, u32 size);

#endif // !__STATIC_MOVIE_H_
