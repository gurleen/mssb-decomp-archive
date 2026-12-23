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

void DecodeImaAdpcmFrames(u8* src, u8* dst, s32 channels, u32 type, u32 samples, HVQM4AudioChannel* state);
void HVQInitTables(void);
void HVQSetPlaneDesc(struct VideoInfo* info, s32 plane_idx, u8 h_samp, u8 v_samp);
s16 HVQReadTree(struct HuffTree* tree, struct BitBuffer* buf);
s16 MvHuffDecode(struct BitBufferWithTree* bt);
void HVQDecodeBasisCounts(struct VideoState* state);
void IpicDcvDec(struct VideoState* state);
void HVQMakeNest(struct VideoState* state, s32 x, s32 y);
void WeightImBlock(u8* dst, s32 stride, u8 value, u8 top, u8 bottom, u8 left, u8 right);
s32 GetAotBasis(struct VideoState* state, u8* basis, s32* bits, u8* nest, u32 nest_stride, s32 plane_idx);
s32 GetMCAotBasis(struct VideoState* state, u8* basis, s32* bits, u8* nest, u32 nest_stride, s32 plane_idx);
s32 GetAotSum(struct VideoState* state, s32* result, u8 count, u8* nest, u32 nest_stride, s32 plane_idx);
s32 GetMCAotSum(struct VideoState* state, s32* result, u8 count, u8* nest, u32 nest_stride, s32 plane_idx);
void IntraAotBlock(struct VideoState* state, u8* dst, s32 stride, u8 value, u8 type, s32 plane_idx);
void IpicBlockDec(struct VideoState* state, u8* dst, s32 stride, struct StackState* stack);
void IpicLineDec(struct VideoState* state, u8* dst, s32 stride, struct StackState* stack, s32 count);
void IpicPlaneDec(struct VideoState* state, s32 plane_idx, u8* dst);
void InitMCPlanes(struct Plane* plane, struct MCPlane* mc, u8* dst, u8* prev, u8* next);
void MCCopyHalfPel4x4(u8* dst, s32 dst_stride, u8* src, s32 src_stride, s32 hpel_x, s32 hpel_y);
void MotionComp(struct Plane* plane, struct MCPlane* mc, s32 x, s32 y);
void HVQMarkMacroblock(struct VideoState* state, struct MCPlane* mc, s32 skip, s32 type);
void PrediAotBlock(struct VideoState* state, u8* dst, u8* src, s32 stride, u8 count, u8* nest, u32 nest_stride,
                 s32 plane_idx, s32 hpel_x, s32 hpel_y);
void BpicBlockDec(struct VideoState* state, struct MCPlane* mc, s32 x, s32 y);
void HVQDrawLayerCells(struct VideoState* state, struct MCPlane* mc);
void spread_PB_descMap(VideoInfo* info, struct MCPlane* mc);
void BpicPlaneDec(VideoInfo* info, u8* dst, u8* prev, u8* next);
void HVQM4InitDecoder(void);
void HVQM4InitSeqObj(struct VideoInfo* info, u8* p);
u32 HVQM4BuffSize(struct VideoInfo* info);
void HVQM4SetBuffer(struct VideoInfo* info, struct VideoState* state);
void HVQM4DecodeIpic(VideoInfo* info, u8* data, u8* dst);
void HVQM4DecodePpic(VideoInfo* info, u8* data, u8* dst, u8* prev);
void HVQM4DecodeBpic(VideoInfo* info, u8* data, u8* dst, u8* prev, u8* next);

#endif // !__HVQM4_HVQM4DEC_H_
