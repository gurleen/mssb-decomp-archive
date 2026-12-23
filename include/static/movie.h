#ifndef __STATIC_MOVIE_H_
#define __STATIC_MOVIE_H_

#include "mssbTypes.h"

struct AssetLoadInstructions;
struct MoviePlayer;

void MovieUpdateFrameTask(void);
u32 MovieGetState(struct MoviePlayer* player);
void MovieSetBuffer(struct MoviePlayer* player, u8* buf);
u32 MovieGetBufferSize(struct MoviePlayer* player);
s32 MovieIsStopped(struct MoviePlayer* player);
void MovieStop(struct MoviePlayer* player);
void MoviePause(struct MoviePlayer* player);
void MoviePlay(struct MoviePlayer* player, u8 arg);
void MovieClose(struct MoviePlayer* player);
s32 MovieIsOpen(void);
s32 MovieOpen(struct AssetLoadInstructions* header, struct MoviePlayer* player, u8 arg2, u8 stream);
void MovieQuit(void);
void MovieInit(void* buffer, u32 size);
void MovieDrawFrame(void);
void YUV2RGB(u8* src, u32* dst, s32 width, s32 height);
void YUV2RGB_(u8* src, u32* dst, s32 width, s32 height);
void MovieAudioDmaCallback(void);
void* sNp_MovDecodeThread(void* arg);
s32 MovStreamThread(struct MoviePlayer* player);
s32 MovieThreadsIdle(void);
void* MovDecodeThread(void* arg);
s32 MovieReadChunk(struct MoviePlayer* player);
s32 MovieSyncFrame(struct MoviePlayer* player, u32 type, u32 number);
s32 MovieStreamRead(u8* dest, u32 size);
void MovieRingFreeAram(void);
void MovieRingReset(void);
s32 MovieRingFill(void);
BOOL MovieRingBusy(void);
void MovieRingConsume(u32 n);
s32 MovieRingRefill(u32 size);
s32 MovieRingStoreFromDvd(u32 size);
void MovieRingReadAram(u8* dest, u32 size);
void MovieRingReadDone(u32 request);
void MovieRingWriteAram(u8* src, u32 size);
void MovieRingWriteDone(u32 request);
void MovieRingInit(s32 aramSize, u32 size);

#endif // !__STATIC_MOVIE_H_
