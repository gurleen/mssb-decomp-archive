#ifndef __HVQM4_HVQM4DEC_H_
#define __HVQM4_HVQM4DEC_H_

#include "types.h"

typedef struct HVQM4AudioChannel {
    /* 0x00 */ u8* src;
    /* 0x04 */ u8* dst;
    /* 0x08 */ s16 sample;
    /* 0x0A */ u8 nibble;
    /* 0x0B */ u8 stepIndex;
    /* 0x0C */ u32 _0C;
    /* 0x10 */ u8* start;
    /* 0x14 */ u8* end;
} HVQM4AudioChannel; // size: 0x18

struct VideoState;

typedef struct VideoInfo {
    /* 0x0 */ struct VideoState* state;
    /* 0x4 */ u16 width;
    /* 0x6 */ u16 height;
    /* 0x8 */ u8 h_samp;
    /* 0x9 */ u8 v_samp;
} VideoInfo;

struct BitBuffer;
struct BitBufferWithTree;
struct HuffTree;
struct StackState;
struct VideoState;
struct Plane;
struct MCPlane;

void fn_800DFDD4(u8* src, u8* dst, s32 channels, u32 type, u32 samples, HVQM4AudioChannel* state);
void fn_800E0488(void);
void fn_800E07E8(struct VideoInfo* info, s32 plane_idx, u8 h_samp, u8 v_samp);
s16 fn_800E0904(struct HuffTree* tree, struct BitBuffer* buf);
s16 fn_800E0CC8(struct BitBufferWithTree* bt);
void fn_800E0D60(struct VideoState* state);
void fn_800E10B4(struct VideoState* state);
void fn_800E11C8(struct VideoState* state, s32 x, s32 y);
void fn_800E156C(u8* dst, s32 stride, u8 value, u8 top, u8 bottom, u8 left, u8 right);
s32 fn_800E1708(struct VideoState* state, u8* basis, s32* bits, u8* nest, u32 nest_stride, s32 plane_idx);
s32 fn_800E1BB4(struct VideoState* state, u8* basis, s32* bits, u8* nest, u32 nest_stride, s32 plane_idx);
s32 fn_800E20A0(struct VideoState* state, s32* result, u8 count, u8* nest, u32 nest_stride, s32 plane_idx);
s32 fn_800E2310(struct VideoState* state, s32* result, u8 count, u8* nest, u32 nest_stride, s32 plane_idx);
void fn_800E2580(struct VideoState* state, u8* dst, s32 stride, u8 value, u8 type, s32 plane_idx);
void fn_800E2898(struct VideoState* state, u8* dst, s32 stride, struct StackState* stack);
void fn_800E29DC(struct VideoState* state, u8* dst, s32 stride, struct StackState* stack, s32 count);
void fn_800E2AB0(struct VideoState* state, s32 plane_idx, u8* dst);
void fn_800E2B8C(struct Plane* plane, struct MCPlane* mc, u8* dst, u8* prev, u8* next);
void fn_800E2C18(u8* dst, s32 dst_stride, u8* src, s32 src_stride, s32 hpel_x, s32 hpel_y);
void fn_800E32E8(struct Plane* plane, struct MCPlane* mc, s32 x, s32 y);
void fn_800E33AC(struct VideoState* state, struct MCPlane* mc, s32 skip, s32 type);
void fn_800E3860(struct VideoState* state, u8* dst, u8* src, s32 stride, u8 count, u8* nest, u32 nest_stride,
                 s32 plane_idx, s32 hpel_x, s32 hpel_y);
void fn_800E3E3C(struct VideoState* state, struct MCPlane* mc, s32 x, s32 y);
void fn_800E40E4(struct VideoState* state, struct MCPlane* mc);
void fn_800E423C(VideoInfo* info, struct MCPlane* mc);
void fn_800E46D4(VideoInfo* info, u8* dst, u8* prev, u8* next);
void fn_800E4AC8(void);
void fn_800E4AE8(struct VideoInfo* info, u8* p);
u32 fn_800E4B1C(struct VideoInfo* info);
void fn_800E4B90(struct VideoInfo* info, struct VideoState* state);
void fn_800E4FF4(VideoInfo* info, u8* data, u8* dst);
void fn_800E591C(VideoInfo* info, u8* data, u8* dst, u8* prev);
void fn_800E5940(VideoInfo* info, u8* data, u8* dst, u8* prev, u8* next);

#endif // !__HVQM4_HVQM4DEC_H_
