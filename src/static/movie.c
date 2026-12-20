#include "static/movie.h"
#include "static/movie_stream.h"
#include "static/dvd_work.h"
#include "static/graphic.h"
#include "Dolphin/ai.h"
#include "Dolphin/ar.h"
#include "Dolphin/gx.h"
#include "Dolphin/os.h"
#include "Dolphin/mtx.h"
#include "static/dvdsys.h"
#include "static/static_800ACF14.h"
#include "string.h"

typedef struct MovieFrame {
    /* 0x0 */ u8* buf;
    /* 0x4 */ u8 _4[0x8];
} MovieFrame; // size: 0xC

typedef struct MoviePlayer {
    /* 0x000 */ u8 _000[0x28];
    /* 0x028 */ u32 _028;
    /* 0x02C */ u8 _02C[0x30 - 0x2C];
    /* 0x030 */ u32 _030;
    /* 0x034 */ u8 _034[0xA0 - 0x34];
    /* 0x0A0 */ u8 _0A0[4];
    /* 0x0A4 */ u16 width;
    /* 0x0A6 */ u16 height;
    /* 0x0A8 */ u8 _0A8;
    /* 0x0A9 */ u8 _0A9;
    /* 0x0AA */ u8 _0AA[0xD0 - 0xAA];
    /* 0x0D0 */ u8* _0D0;
    /* 0x0D4 */ u8* _0D4;
    /* 0x0D8 */ u8 _0D8[0xE8 - 0xD8];
    /* 0x0E8 */ u8* _0E8;
    /* 0x0EC */ u8* _0EC;
    /* 0x0F0 */ struct MovieHeader* header;
    /* 0x0F4 */ MovieFrame frames[6];
    /* 0x13C */ MovieFrame* _13C[6];
    /* 0x154 */ u8* _154;
    /* 0x158 */ u8* _158;
    /* 0x15C */ u8* _15C;
    /* 0x160 */ u8* _160;
    /* 0x164 */ u8* _164;
    /* 0x168 */ u8* _168;
    /* 0x16C */ u8* _16C;
    /* 0x170 */ u8* _170;
    /* 0x174 */ s32 _174;
    /* 0x178 */ u8 _178[0x198 - 0x178];
    /* 0x198 */ OSTime pausedTime;
    /* 0x1A0 */ OSTime startTime;
    /* 0x1A8 */ u64 _1A8;
    /* 0x1B0 */ u16 dispWidth;
    /* 0x1B2 */ u16 dispHeight;
    /* 0x1B4 */ s16 dispY;
    /* 0x1B6 */ s16 dispX;
    /* 0x1B8 */ u8 _1B8;
    /* 0x1B9 */ u8 _1B9;
    /* 0x1BA */ u8 flags;
} MoviePlayer;

typedef struct MovieHeader {
    /* 0x00 */ u8 _00[0xC];
    /* 0x0C */ s32 _0C;
} MovieHeader;

extern OSMessageQueue lbl_802FB870;

extern u16 lbl_803CBAE4;
extern u32 fn_800E4B1C(void* arg);
extern void fn_800E4B90(void* arg, u8* buf, u32 blocks, u16 blockSize);
extern GXTexObj lbl_803C78A4;
extern GXTexFmt lbl_803CBAD8[2];

#define ALIGN32(x) (((x) + 31) & ~31)

extern u8 lbl_803CC17C;
extern u8 lbl_803CC17D;
extern u8 lbl_803CC17F;
extern s32 lbl_803CC19C;
extern MoviePlayer* lbl_803CC170;
extern u8 lbl_803CC17E;
extern u8 lbl_803CC181;
extern s32 lbl_803CC1A4;
extern OSThread lbl_802FB220;

extern Mtx44 lbl_802FB1E0;
extern s16* lbl_803CBB00[2];
extern u8 lbl_801112C0[0x20];
extern f32 lbl_803CC184;
extern u8 lbl_803CC194;
extern u8 lbl_802F93E0[2][0xF00];
extern u16 lbl_801101C0[0x80];
extern u8 lbl_803CBAE0;
extern s32 lbl_803CC188;
extern void (*lbl_803CC18C)(void);

const GXColor lbl_803CCEE8 = { 255, 255, 255, 255 };
extern u32* lbl_803CBAE8[2];
extern u32* lbl_803CBAF0[2];
extern u32* lbl_803CBAF8[2];
extern u8* lbl_803CC174;
extern u32 lbl_803CC178;
extern u32 lbl_803CC1A0;

// .text:0x800AF9B4 size:0x23C
// Copy from the DVD buffer or the ARAM staging buffer. Only return whole
// cache lines to the producer, keeping the partial line for the next read.
s32 fn_800AF9B4(u8* dest, u32 size) {
    u32 first;
    u32 consumed;
    u8* src;
    u8* wrap;
    u32 offset;
    BOOL enabled;

    if (lbl_803CC1A0 + size > lbl_803CC1A4) {
        return 0;
    }
    while (*lbl_803CBAF8[lbl_803CC181] < size) {
        if (!fn_800AFFB0() && lbl_803CC181) {
            fn_800AFD4C();
        } else if (!lbl_803CC181) {
            OSSleepThread(&lbl_803C7420.retraceQueue);
        }
        if (lbl_803CC17C) {
            return 0;
        }
        if (lbl_803CC170 != NULL && lbl_803CC170->flags == 4) {
            return 0;
        }
    }

    enabled = OSDisableInterrupts();
    offset = lbl_803CC1A0 & 31;
    if (*lbl_803CBAE8[lbl_803CC181] < *lbl_803CBAF0[lbl_803CC181]) {
        src = (u8*)*lbl_803CBAE8[lbl_803CC181] + offset;
        first = (u8*)*lbl_803CBAF0[lbl_803CC181] - src;
        wrap = NULL;
    } else {
        src = (u8*)*lbl_803CBAE8[lbl_803CC181] + offset;
        first = lbl_803CC174 + lbl_803CC178 - src;
        wrap = lbl_803CC174;
    }
    OSRestoreInterrupts(enabled);
    if (size < first) {
        memcpy(dest, src, size);
    } else {
        memcpy(dest, src, first);
        memcpy(dest + first, wrap, size - first);
    }

    consumed = ((lbl_803CC1A0 + size) & ~31) - (lbl_803CC1A0 & ~31);
    if (consumed != 0) {
        if (lbl_803CC181) {
            fn_800AFFC0(consumed);
        } else {
            fn_800A6D10(consumed);
        }
        if (lbl_803CC181) {
            s32 space = lbl_803C7A00.size - lbl_803C7A00.available;
            s32 remaining = lbl_803CC1AC - lbl_803C79D4.bytesRead;

            if (space > 0) {
                if (remaining > space) {
                    fn_800B0008(space & ~31);
                } else if (lbl_803CC1AC > lbl_803C79D4.bytesRead) {
                    fn_800B0008(remaining);
                }
            }
            if (lbl_803C79D4.bytesWritten < lbl_803CC1AC) {
                fn_800B0134(consumed);
            }
        }
    }
    lbl_803CC1A0 += size;
    return 1;
}

// .text:0x800AF5FC size:0x3B8
void fn_800AF5FC(void) {
}

// .text:0x800AF1A8 size:0x454
void fn_800AF1A8(void) {
}

// .text:0x800AED34 size:0x474
void MovDecodeThread(void) {
}

// .text:0x800AED24 size:0x10
s32 fn_800AED24(void) {
    return lbl_803CC19C == 0;
}

// .text:0x800AEB18 size:0x20C
void MovStreamThread(void) {
}

// .text:0x800AE8B8 size:0x260
void fn_800AE8B8(void) {
}

static inline void mixAudio(s16* out) {
    u8 volume = lbl_803CBAE0;
    u8 flags;
    MoviePlayer* player = lbl_803CC170;
    u32 size = lbl_803CBAE4;
    s16 sample;
    u32 i;
    u8* src;
    s16* dst;
    u32 offset;

    if (player != NULL && ((flags = player->flags) & 1) && !(flags & 8) && (player->_1B9 & 1)) {
        src = player->_158;
        if (src >= player->_160 || (src + size <= player->_160 && !(flags & 2))) {
            dst = out;
            offset = 0;
            for (i = 0; i < size / 2; i++) {
                if (src + offset > player->_15C) {
                    src = player->_154 - offset;
                }
                sample = *(s16*)(src + offset);
                offset += 2;
                *dst += (s16)((sample & 0x8000) + (((sample * lbl_801101C0[volume & 0x7F]) >> 15) & 0x7FFF));
                dst++;
            }
            player->_158 += size;
            player->_1A8 += size;
            player->pausedTime = OSGetTime();
            if (player->_158 >= player->_15C) {
                player->_158 = player->_154 + (player->_158 - player->_15C);
            }
        }
    }
}

// .text:0x800AE5B8 size:0x300
void fn_800AE5B8(void) {
    s16* buf;
    s16* dma;
    BOOL enabled;

    lbl_803CC18C();
    lbl_803CC188 ^= 1;
    buf = (s16*)lbl_802F93E0[lbl_803CC188];
    dma = OSPhysicalToCached(AIGetDMAStartAddr());
    if (dma != NULL) {
        enabled = OSEnableInterrupts();
        DCInvalidateRange(dma, lbl_803CBAE4);
        mixAudio(dma);
        DCFlushRange(dma, lbl_803CBAE4);
        OSRestoreInterrupts(enabled);
    } else {
        AIInitDMA((u32)buf, lbl_803CBAE4);
        enabled = OSEnableInterrupts();
        memset(buf, 0, lbl_803CBAE4);
        mixAudio(buf);
        DCFlushRange(buf, lbl_803CBAE4);
        OSRestoreInterrupts(enabled);
    }
}

// .text:0x800AE298 size:0x320
void YUV2RGB_(void) {
}

// .text:0x800ADF60 size:0x338
void YUV2RGB(void) {
}

// .text:0x800ADD70 size:0x1F0
void fn_800ADD70(void) {
    f32 proj[7];
    Mtx mtx;
    MoviePlayer* player;
    s16* verts;

    player = lbl_803CC170;
    if (player != NULL) {
        GXGetProjectionv(proj);
        GXSetProjection(lbl_802FB1E0, GX_ORTHOGRAPHIC);
        GXInvalidateTexAll();
        GXLoadTexObj(&lbl_803C78A4, GX_TEXMAP0);
        GXInvalidateVtxCache();
        GXClearVtxDesc();
        GXSetVtxDesc(GX_VA_POS, GX_INDEX8);
        GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
        GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_S16, 0);
        GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_U8, 0);
        lbl_803CC194 ^= 1;
        verts = lbl_803CBB00[lbl_803CC194];
        verts[0] = verts[9] = player->dispX;
        verts[1] = verts[4] = player->dispY;
        verts[3] = verts[6] = player->dispX + player->dispWidth - 1;
        verts[7] = verts[10] = player->dispY + player->dispHeight - 1;
        verts[2] = verts[5] = verts[8] = verts[11] = lbl_803CC184;
        DCFlushRange(verts, 0x18);
        GXSetArray(GX_VA_POS, verts, 6);
        GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_REG, GX_SRC_REG, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
        GXSetNumChans(1);
        GXSetNumTexGens(1);
        GXSetNumTevStages(1);
        GXSetChanMatColor(GX_COLOR0A0, lbl_803CCEE8);
        GXSetTevOp(GX_TEVSTAGE0, GX_REPLACE);
        GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
        PSMTXIdentity(mtx);
        GXLoadPosMtxImm(mtx, GX_PNMTX0);
        GXSetCurrentMtx(GX_PNMTX0);
        GXCallDisplayList(lbl_801112C0, 0x20);
        GXSetProjectionv(proj);
    }
}

// .text:0x800ADC40 size:0x130
void fn_800ADC40(void) {
}

// .text:0x800ADBFC size:0x44
void fn_800ADBFC(void) {
    if (lbl_803CC17F != 0) {
        lbl_803CC17C = 1;
        OSSendMessage(&lbl_802FB870, (OSMessage)4, OS_MESSAGE_NOBLOCK);
    }
}

// .text:0x800ADB04 size:0xF8
s32 fn_800ADB04(MovieHeader* header, MoviePlayer* player, u8 arg2, u8 stream) {
    s32 i;

    if (fn_800ADAFC()) {
        return 0;
    }
    lbl_803CC181 = stream;
    lbl_803CC170 = player;
    player->header = header;
    lbl_803CC1A4 = header->_0C;
    if (lbl_803CC181 != 0) {
        lbl_803CC1AC = lbl_803CC1A4;
        if (lbl_803C7A00.data != NULL) {
            fn_800ACFB0(lbl_803C7A00.data);
        }
    }
    for (i = 0; i < 6; i++) {
        lbl_803CC170->_13C[i] = &lbl_803CC170->frames[i];
    }
    lbl_803CC170->_1B8 = arg2;
    if (lbl_803CC17E == 0) {
        OSResumeThread(&lbl_802FB220);
    }
    OSSendMessage(&lbl_802FB870, (OSMessage)0, OS_MESSAGE_NOBLOCK);
    return 1;
}

// .text:0x800ADAFC size:0x8
s32 fn_800ADAFC(void) {
    return lbl_803CC17D;
}

// .text:0x800AD9F4 size:0x108
void fn_800AD9F4(MoviePlayer* player) {
    if (player != NULL) {
        if (player->flags & 3) {
            if (!fn_800AD780(player)) {
                OSSendMessage(&lbl_802FB870, (OSMessage)2, OS_MESSAGE_NOBLOCK);
            }
        }
        OSSendMessage(&lbl_802FB870, (OSMessage)3, OS_MESSAGE_NOBLOCK);
    }
}

// .text:0x800AD95C size:0x98
void fn_800AD95C(MoviePlayer* player, u8 arg) {
    u8 flags;

    if (player != NULL) {
        flags = player->flags;
        if (flags == 0 || flags == 4) {
            player->_1B9 = arg;
            OSSendMessage(&lbl_802FB870, (OSMessage)1, OS_MESSAGE_NOBLOCK);
        } else if (flags & 2) {
            player->flags = 1;
            player->pausedTime += OSGetTime() - player->startTime;
        }
    }
}

// .text:0x800AD914 size:0x48
void fn_800AD914(MoviePlayer* player) {
    if (player->flags & 1) {
        player->flags = 2;
        player->startTime = OSGetTime();
    }
}

// .text:0x800AD830 size:0xE4
void fn_800AD830(MoviePlayer* player) {
    if (!fn_800AD780(player)) {
        OSSendMessage(&lbl_802FB870, (OSMessage)2, OS_MESSAGE_NOBLOCK);
    }
}

// .text:0x800AD780 size:0xB0
s32 fn_800AD780(MoviePlayer* player) {
    u32 status = fn_800AD490(player);

    if (status == 0) {
        return 1;
    }
    if (status == 4 && lbl_803CC170 == NULL) {
        return 1;
    }
    return 0;
}

// .text:0x800AD6BC size:0xC4
// 83.88%: scheduling and registers of the size terms differ; locals, orders and += chains tried.
u32 fn_800AD6BC(MoviePlayer* player) {
    u32 audio;
    u32 sample;
    u32 pixels;
    u32 blocks;
    u32 size;

    sample = player->_0A8 * player->_0A9;
    pixels = player->width * player->height;
    audio = ALIGN32(player->_030);
    blocks = lbl_803CBAE4 * ((audio + lbl_803CBAE4 - 1) / lbl_803CBAE4);

    size = ALIGN32(player->_028);
    size += ALIGN32(pixels << (player->_1B8 + 1)) * 2;
    size += audio;
    size += blocks * 0x1C;
    size += ALIGN32(pixels * (sample + 2) / sample) * 6;
    size += ALIGN32(fn_800E4B1C(player->_0A0));
    return size;
}

// .text:0x800AD500 size:0x1BC
void fn_800AD500(MoviePlayer* player, u8* buf) {
    u32 blocks;
    u32 pixels;
    u32 texSize;
    u16 width;
    u16 height;
    u8 a;
    u8 b;
    u32 blockSize;
    u32 sample;
    u32 frameSize;
    s32 i;

    width = player->width;
    height = player->height;
    a = player->_0A8;
    b = player->_0A9;
    blocks = lbl_803CBAE4 * ((ALIGN32(player->_030) + lbl_803CBAE4 - 1) / lbl_803CBAE4);
    pixels = width * height;
    blockSize = blocks * 0x1C;
    texSize = pixels << (player->_1B8 + 1);

    fn_800E4B90(player->_0A0, buf, blocks, lbl_803CBAE4);
    player->_16C = buf + ALIGN32(fn_800E4B1C(player->_0A0));
    player->_170 = player->_16C + ALIGN32(texSize);
    memset(player->_16C, 0, ALIGN32(texSize) * 2);
    GXInitTexObj(&lbl_803C78A4, player->_16C, width, height, lbl_803CBAD8[player->_1B8], GX_CLAMP, GX_CLAMP, GX_FALSE);
    player->_174 = 0;
    player->_164 = player->_170 + ALIGN32(texSize);
    player->_168 = player->_164 + ALIGN32(player->_028);
    memset(player->_168, 0, blockSize);
    sample = a * b;
    player->_0D0 = player->_0E8 = player->_154 = player->_168 + ALIGN32(player->_030);
    player->_158 = player->_160 = player->_154;
    player->_0D4 = player->_0EC = player->_15C = player->frames[0].buf = player->_154 + blockSize;
    frameSize = ALIGN32(pixels * (sample + 2) / sample);
    for (i = 1; i < 6; i++) {
        player->frames[i].buf = player->frames[i - 1].buf + frameSize;
    }
}

// .text:0x800AD490 size:0x70
u32 fn_800AD490(MoviePlayer* player) {
    u8 flags;
    s8 error;

    if (player == NULL) {
        return 0xC0000000;
    }
    flags = player->flags;
    if (flags & 4) {
        return 4;
    }
    error = lbl_803C6CF8.driveStatus;
    switch (error) {
    case 0:
        break;
    case -1:
        return 0xA0000000;
    default:
        return error | 0x80000000;
    }
    if (flags & 2) {
        return flags & 0x12;
    }
    if (flags & 1) {
        return 1;
    }
    return 0;
}

// .text:0x800AD070 size:0x420
void fn_800AD070(void) {
}
