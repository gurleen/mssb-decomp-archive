#ifndef __STATIC_SUB_H_
#define __STATIC_SUB_H_

#include "mssbTypes.h"
#include "static/UnknownHomes_Static.h"
#include "static/mission_state.h"
#include "static/texture_desc.h"
#include "Dolphin/gx.h"

// A ring of the last positions pushed, read back from the newest or the oldest
typedef struct VecRing {
    /* 0x00 */ Vec* buf;
    /* 0x04 */ int capacity;
    /* 0x08 */ int count;
    /* 0x0C */ int head;
    /* 0x10 */ int tail;
    /* 0x14 */ int cur;
    /* 0x18 */ int step; // 0 until the first push
} VecRing; // size: 0x1C

void SetProgressiveScan(s32 progressive);
s32 GetProgressiveScan(void);
void SetProgressiveScanFlag(s32 progressive);
BOOL RingBufferPeekOldest(VecRing* ring, Vec* out);
BOOL RingBufferStepBack(VecRing* ring, Vec* out);
BOOL RingBufferPeekNewest(VecRing* ring, Vec* out);
void RingBufferPush(VecRing* ring, Vec* v);
void RingBufferInit(VecRing* ring, Vec* buf, int capacity);
int CopyTexelBlock(TextureDesc* src, TextureDesc* dst, int srcX, int srcY, int w, int h, int dstX, int dstY);
void gOz_GXSetTexture(GXTevMode mode, s32 frac, s32 useNormal);

void MtxToProjectionv(camera_803c639c_s* camera, f32* p, s32 type);
void SetDisplayStateTexture(TextureDesc* tex, GXTexMapID map, u32 tlutName);
void ProjectToTexCoords(camera_803c639c_s* camera, Mtx view, Vec* points, f32* out, s32 count, s32 arg5);
void InsertionSort(int (*compare)(const void*, const void*), void* src, void* dst, int size, int count);
s32 TexelOffset4x4(s32 x, s32 y, s32 width, s32 bytes);
int multBottomBits_asFloat(int color, int factor);
int byteWiseMultiply(int value, int factors);
int LERPToNewRange_Float(int value, int inMin, int inMax, int outMin, int outMax);
f32 LinearInterpolateToNewRange(f32 value, f32 prevMin, f32 prevMax, f32 nextMin, f32 nextMax);

#endif // !__STATIC_SUB_H_
