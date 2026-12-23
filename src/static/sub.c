#include "static/sub.h"
#include "static/team_setup.h"
#include "static/mission_tables.h"
#include "static/static_800ACF14.h"
#include "Dolphin/gx.h"
#include "Dolphin/os.h"
#include "static/UnknownHomes_Static.h"
#include "static/character.h"
#include "string.h"
#include "Dolphin/mtx.h"
#include "Dolphin/mtxext.h"

extern OSThread* GXGetCurrentGXThread(void);
extern void GraphicSetNtscOverscan(void);

s32 gProgressiveScan;

// 4x4 white RGB5A3 texture, the default for SetDisplayStateTexture
u16 lbl_800F76E0[16] ATTRIBUTE_ALIGN(32) = {
    0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF,
    0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF,
};

TextureDesc lbl_800F7700 = {
    lbl_800F76E0, NULL, 4, 4, GX_CLAMP, GX_CLAMP, GX_LINEAR, GX_LINEAR, 0.0f, 0, 0, 0, GX_TF_RGB5A3,
};

// .text:0x80024BB4 size:0x50
f32 LinearInterpolateToNewRange(f32 value, f32 prevMin, f32 prevMax, f32 nextMin, f32 nextMax)
{
    f32 outRange;
    f32 range = prevMax - prevMin;
    f32 t;

    if (0.0f == range) {
        t = 1.0f;
    } else {
        t = (value - prevMin) / range;
        t = (t > 1.0f) ? 1.0f : ((t < 0.0f) ? 0.0f : t);
    }
    outRange = nextMax - nextMin;
    return outRange * t + nextMin;
}

// .text:0x80024B00 size:0xB4
int LERPToNewRange_Float(int value, int inMin, int inMax, int outMin, int outMax)
{
    f32 outRange;
    f32 range = inMax - inMin;
    f32 t;

    if (0.0f == range) {
        t = 1.0f;
    } else {
        t = (value - inMin) / range;
        t = (t > 1.0f) ? 1.0f : ((t < 0.0f) ? 0.0f : t);
    }
    outRange = outMax - outMin;
    return outMin + (int)(outRange * t);
}

#ifdef __MWERKS__
#pragma push
#pragma opt_dead_assignments off
#endif
// .text:0x800249D8 size:0x128
// Each factor scales the low byte of value, including the upper three channels.
int byteWiseMultiply(int value, int factors)
{
    u32 r;
    int byte;
    f32 scale;
    u32 part;

    byte = factors & 0xFF;
    scale = byte / 255.0f;
    part = (int)((value & 0xFF) * scale);
    r = part;

    byte = (factors >> 8) & 0xFF;
    scale = byte / 255.0f;
    part = (int)((value & 0xFF) * scale);
    r |= part << 8;

    byte = (factors >> 16) & 0xFF;
    scale = byte / 255.0f;
    part = (int)((value & 0xFF) * scale);
    r |= part << 16;

    byte = (factors >> 24) & 0xFF;
    part = (int)((value & 0xFF) * (byte / 255.0f));
    r |= part << 24;
    return r;
}

// .text:0x80024974 size:0x64
int multBottomBits_asFloat(int color, int factor)
{
    int low = color & 0xFF;
    f32 scale = (factor & 0xFF) / 255.0f;

    return (color & 0xFFFFFF00) | (int)(low * scale);
}
#ifdef __MWERKS__
#pragma pop
#endif

// .text:0x80024840 size:0x134
int challengeStarRelatedInd(int character, int mission)
{
    s8 status;
    u8 def;
    s16 flags;

    def = gCharInfoTable[character].set;
    status = starMissionCompletionTracker.characters[character].inGameMissionTracker[mission].starMissionStatus;

    if (status == -2) {
        return 1;
    }
    if (g_d_GameSettings.GameModeSelected == 5 && status == -1) {
        flags = gStarMissionDefs[def][mission].flags;
        if (flags & 1) {
            return 0;
        }
        if (flags & 2) {
            if (g_d_GameSettings.challengeDifficulty < 1) {
                return 0;
            }
        } else if (flags & 4) {
            if (g_d_GameSettings.challengeDifficulty < 2) {
                return 0;
            }
        } else if (flags & 8) {
            if (g_d_GameSettings.challengeDifficulty < 3) {
                return 0;
            }
        }
        if ((flags & 0x800) && starMissionCompletionTracker._44EF == 0 && starMissionCompletionTracker._44F0 == 0 && gGameSetup.captains[1] != 9) {
            return 0;
        }
        return 1;
    }
    return 0;
}

// .text:0x800247E4 size:0x5C
s32 TexelOffset4x4(s32 x, s32 y, s32 width, s32 bytes)
{
    return bytes * ((y / 4) * 4 * width + (x / 4) * 4 * 4 + (y % 4) * 4 + x % 4);
}

static inline int findInsertionIndex(int (*compare)(const void*, const void*), void* src, u8* buf, int size, int n)
{
    int c;
    int lo;
    int hi;
    int mid;

    hi = n;
    lo = 0;

    while (lo != hi) {
        mid = lo + (hi - lo) / 2;
        c = compare(src, buf + mid * size);
        if (c == 0) {
            lo = mid;
            break;
        }
        if (c < 0) {
            hi = mid;
        } else {
            lo = mid + 1;
        }
    }
    return lo;
}

// .text:0x800246D4 size:0x110
void InsertionSort(int (*compare)(const void*, const void*), void* src, void* dst, int size, int count)
{
    int tail;
    int total;
    int lo;
    int offset;
    int n;
    int remaining;
    u8* buf;

    total = size * count;
    buf = HeapAllocHigh(0x20, total);
    n = 0;
    remaining = count;
    while (remaining-- != 0) {
        lo = findInsertionIndex(compare, src, buf, size, n);
        offset = lo * size;
        tail = n - lo;
        if (tail != 0) {
            memmove(buf + offset + size, buf + offset, tail * size);
        }
        memcpy(buf + offset, src, size);
        src = (u8*)src + size;
        n++;
    }
    memcpy(dst, buf, total);
    HeapFreeHigh(buf);
}

// .text:0x800245EC size:0xE8
void ProjectToTexCoords(camera_803c639c_s* camera, Mtx view, Vec* points, f32* out, s32 count, s32 arg5)
{
    Vec v;
    Mtx44 m;

    PSMTX44Identity(m);
    PSMTXCopy(view, m);
    PSMTX44Concat(camera->proj, m, m);
    while (count-- != 0) {
        PSMTX44MultVec(m, points, &v);
        points++;
        out[0] = 0.5f * v.x + 0.5f;
        out[1] = 0.5f * v.y * -arg5 + 0.5f;
        out += 2;
    }
}

// .text:0x80024404 size:0x1E8
void SetDisplayStateTexture(TextureDesc* tex, GXTexMapID map, u32 tlutName)
{
    GXTexObj texObj;
    GXTlutObj tlutObj;
    GXTexWrapMode wrapS;
    GXTexWrapMode wrapT;

    if (OSGetCurrentThread() != GXGetCurrentGXThread()) {
        OSPanic("sub.c", 574, "gOz_GXSetTexture was called in thread that is not current GX thread.\n");
    }
    if (tex == NULL) {
        tex = &lbl_800F7700;
    }
    // A repeating wrap mode needs a power-of-two size: count the size's set bits
    wrapS = tex->wrapS;
    if (wrapS != GX_CLAMP) {
        u32 n = 0;
        u16 w = tex->width;
        while (w != 0) {
            n += w & 1;
            w >>= 1;
        }
        if (n > 1) {
            wrapS = GX_CLAMP;
        }
    }
    wrapT = tex->wrapT;
    if (wrapT != GX_CLAMP) {
        u16 h = tex->height;
        u32 n = 0;
        while (h != 0) {
            n += h & 1;
            h >>= 1;
        }
        if (n > 1) {
            wrapT = GX_CLAMP;
        }
    }
    if (tex->tlut != NULL) {
        GXInitTexObjCI(&texObj, tex->image, tex->width, tex->height, tex->format, wrapS, wrapT, tex->minLOD != tex->maxLOD, tlutName);
        GXInitTlutObj(&tlutObj, tex->tlut, tex->tlutFormat, tex->tlutCount);
        GXLoadTlut(&tlutObj, tlutName);
    } else {
        GXInitTexObj(&texObj, tex->image, tex->width, tex->height, tex->format, wrapS, wrapT, tex->minLOD != tex->maxLOD);
    }
    GXInitTexObjLOD(&texObj, tex->minFilter, tex->magFilter, tex->minLOD, tex->maxLOD, tex->lodBias, GX_FALSE, GX_FALSE, GX_ANISO_1);
    GXLoadTexObj(&texObj, map);
}

// .text:0x80024390 size:0x74
void MtxToProjectionv(camera_803c639c_s* camera, f32* p, s32 type)
{
    s32 col = (type == GX_PERSPECTIVE) ? 2 : 3;

    p[0] = type;
    p[1] = camera->proj[0][0];
    p[2] = camera->proj[0][col];
    p[3] = camera->proj[1][1];
    p[4] = camera->proj[1][col];
    p[5] = camera->proj[2][2];
    p[6] = camera->proj[2][3];
}

// .text:0x80024184 size:0x20C
void gOz_GXSetTexture(GXTevMode mode, s32 frac, s32 useNormal)
{
    if (OSGetCurrentThread() != GXGetCurrentGXThread()) {
        OSPanic("sub.c", 674, "gOz_GXSetTexture was called in thread that is not current GX thread.\n");
    }
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    if (useNormal) {
        GXSetVtxDesc(GX_VA_NRM, GX_DIRECT);
        GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_NRM, GX_NRM_NBT, GX_F32, 0);
    }
    switch (mode) {
    case GX_MODULATE:
    case GX_PASSCLR:
        GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
        GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
        if (mode == GX_PASSCLR) {
            break;
        }
    case GX_REPLACE:
        GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
        if (frac < 0) {
            GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
        } else {
            GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_U16, frac);
        }
        break;
    }
    GXSetTevOrder(GX_TEVSTAGE0, mode == GX_PASSCLR ? GX_TEXCOORD_NULL : GX_TEXCOORD0, mode == GX_PASSCLR ? GX_TEXMAP_NULL : GX_TEXMAP0,
                  mode == GX_REPLACE ? GX_COLOR_NULL : GX_COLOR0A0);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_VTX, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2X4, GX_TG_TEX0, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);
    GXSetNumChans(mode != GX_REPLACE);
    GXSetNumTexGens(mode != GX_PASSCLR);
    GXSetNumTevStages(1);
    GXSetTevOp(GX_TEVSTAGE0, mode);
}

// .text:0x80023F0C size:0x278
// Copies a rectangle of 4-bit, 8-bit or compressed texels between two textures, a tile at a time
int CopyTexelBlock(TextureDesc* src, TextureDesc* dst, int srcX, int srcY, int w, int h, int dstX, int dstY)
{
    int srcStride;
    int dstStride;
    u8* from;
    u8* to;

    if (src->format != dst->format) {
        return 1;
    }
    if (src->tlut != NULL) {
        switch (src->format) {
        case GX_TF_C4:
            srcStride = (src->width + 7) / 8;
            dstStride = (dst->width + 7) / 8;
            w = (w + 7) / 8 + ((srcX & 7) != 0);
            srcX /= 8;
            h = (h + 7) / 8 + ((srcY & 7) != 0);
            srcY /= 8;
            dstX /= 8;
            dstY /= 8;
            break;
        case GX_TF_C8:
            srcStride = (src->width + 7) / 8;
            dstStride = (dst->width + 7) / 8;
            w = (w + 7) / 8 + ((srcX & 7) != 0);
            srcX /= 8;
            h = (h + 3) / 4 + ((srcY & 3) != 0);
            srcY /= 4;
            dstX /= 8;
            dstY /= 4;
            break;
        case GX_TF_C14X2:
            return 1;
        }
    } else {
        switch (src->format) {
        case GX_TF_CMPR:
            srcStride = (src->width + 7) / 8;
            dstStride = (dst->width + 7) / 8;
            w = (w + 7) / 8 + ((srcX & 7) != 0);
            srcX /= 8;
            h = (h + 7) / 8 + ((srcY & 7) != 0);
            srcY /= 8;
            dstX /= 8;
            dstY /= 8;
            break;
        default:
            return 1;
        }
    }
    from = (u8*)src->image + (srcX + srcStride * srcY) * 32;
    to = (u8*)dst->image + (dstX + dstStride * dstY) * 32;
    while (h != 0) {
        memcpy(to, from, w * 32);
        from += srcStride * 32;
        to += dstStride * 32;
        h--;
    }
    return 0;
}

// .text:0x80023EEC size:0x20
void RingBufferInit(VecRing* ring, Vec* buf, int capacity)
{
    ring->buf = buf;
    ring->capacity = capacity;
    ring->count = 0;
    ring->head = 0;
    ring->tail = 0;
    ring->step = 0;
}

// .text:0x80023E48 size:0xA4
void RingBufferPush(VecRing* ring, Vec* v)
{
    ring->head = (ring->head + ring->step) % ring->capacity;
    if (ring->tail == ring->head) {
        ring->tail = (ring->tail + ring->step) % ring->capacity;
    }
    ring->step = 1;
    ring->buf[ring->head] = *v;
    ring->count += ring->count < ring->capacity;
}

// .text:0x80023DFC size:0x4C
BOOL RingBufferPeekNewest(VecRing* ring, Vec* out)
{
    if (ring->count != 0) {
        ring->cur = ring->head;
        *out = ring->buf[ring->cur];
        return TRUE;
    }
    return FALSE;
}

// .text:0x80023D98 size:0x64
BOOL RingBufferStepBack(VecRing* ring, Vec* out)
{
    if (ring->cur == ring->tail) {
        return FALSE;
    }
    ring->cur = (ring->cur + ring->capacity - 1) % ring->capacity;
    *out = ring->buf[ring->cur];
    return TRUE;
}

// .text:0x80023D4C size:0x4C
BOOL RingBufferPeekOldest(VecRing* ring, Vec* out)
{
    if (ring->count != 0) {
        ring->cur = ring->tail;
        *out = ring->buf[ring->cur];
        return TRUE;
    }
    return FALSE;
}

// .text:0x80023D44 size:0x8
void SetProgressiveScanFlag(s32 progressive)
{
    gProgressiveScan = progressive;
}

// .text:0x80023D3C size:0x8
s32 GetProgressiveScan(void)
{
    return gProgressiveScan;
}

// .text:0x80023CF4 size:0x48
void SetProgressiveScan(s32 progressive)
{
    if (progressive) {
        OSSetProgressiveMode(TRUE);
        GraphicSetNtscOverscan();
    } else {
        OSSetProgressiveMode(FALSE);
    }
    gProgressiveScan = progressive;
}
