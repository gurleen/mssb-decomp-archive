#include "static/sprt.h"
#include "static/graphic.h"
#include "Dolphin/gd.h"
#include "Dolphin/gx.h"
#include "Dolphin/os.h"
#include "string.h"

typedef struct SprtProj {
    /* 0x00 */ f32 type;
    /* 0x04 */ f32 p[6];
} SprtProj; // size: 0x1C

typedef struct SprtState {
    /* 0x00 */ Mtx view;
    /* 0x30 */ SprtProj proj;
    /* 0x4C */ TextureDesc* tex[7];
    /* 0x68 */ u16 _68[8];
    /* 0x78 */ u32 zmode;
    /* 0x7C */ u32 _7C;
    /* 0x80 */ s32 _80;
    /* 0x84 */ u16 _84;
    /* 0x86 */ u16 width;
    /* 0x88 */ u16 height;
    /* 0x8A */ u8 _8A;
    /* 0x8B */ u8 _8B;
    /* 0x8C */ u8 _8C;
    /* 0x8D */ u8 _8D;
    /* 0x8E */ u8 _8E[0x90 - 0x8E];
} SprtState; // size: 0x90

typedef struct SprtLayer {
    /* 0x00 */ s32 mode;
    /* 0x04 */ void (*draw)(struct SprtLayer* layer);
    /* 0x08 */ GDCurrentDL* dl;
} SprtLayer; // size: 0xC

// Each bank has 23 layers and one extra slot. The reset walks back from
// the end slot of each bank, advancing both state pointers together.
enum { SPRT_BANK_SIZE = SPRT_LAYER_COUNT + 1 };

static GDCurrentDL lbl_803006F8[2 * SPRT_BANK_SIZE];
static SprtState lbl_802FEBF8[2 * SPRT_BANK_SIZE];
static u8 lbl_802FEBB8[0x40]; // gap between the projections and the state banks
static SprtProj lbl_802FE918[SPRT_BANK_SIZE];
static u32 lbl_802FE8B8[SPRT_BANK_SIZE];


SprtLayer lbl_80111340[2][SPRT_BANK_SIZE] = {
    { { 0, SprtDrawQueue, NULL } },
    { { 0, SprtDrawQueue, NULL } },
};
u32 lbl_80111580[8] = { 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF };
s16 lbl_801115A0[4][2] = { { 0, 0 }, { 0, 1 }, { 1, 1 }, { 1, 0 } };
Mtx44 lbl_801115B0 = {
    { 0.003125f, 0.0f, 0.0f, -1.0f },
    { 0.0f, -0.004464286f, 0.0f, 1.0f },
    { 0.0f, 0.0f, -0.000000059604645f, -1.0f },
    { 0.0f, 0.0f, 0.0f, 1.0f },
};
SprtVtx lbl_801115F0[4] = {
    { { 0.0f, 0.0f, -16777215.0f }, 0, { 0, 0 } },
    { { 0.0f, 448.0f, -16777215.0f }, 0, { 0, 1 } },
    { { 640.0f, 448.0f, -16777215.0f }, 0, { 1, 1 } },
    { { 640.0f, 0.0f, -16777215.0f }, 0, { 1, 0 } },
};

u8 lbl_803CBB18[8] = { 0x61, 0x28, 0x3B, 0xF0, 0x40 };
u8 lbl_803CBB20[8] = { 0x61, 0x28, 0x3B, 0xF0, 0x41 };
s32 lbl_803CBB28 = 640;
s32 lbl_803CBB2C = 480;
s32 lbl_803CBB30 = 1;
SprtState* lbl_803CBB34 = lbl_802FEBF8;
SprtState* lbl_803CBB38 = &lbl_802FEBF8[SPRT_BANK_SIZE];
s32 lbl_803CBB3C = 0x400;
SprtProj* lbl_803CBB40 = lbl_802FE918;

GDCurrentDL* lbl_803CC1E4;
s32 lbl_803CC1E0;
u32* lbl_803CC1D8[2];
s32 gSprtLayer;
s32 lbl_803CC1D0;
s32 lbl_803CC1CC;
s32 lbl_803CC1C8;
s32 lbl_803CC1C4;
GDCurrentDL* lbl_803CC1C0;

static f32 ProjectionTypeValue(s32 type);

static inline void SetProjection(SprtProj* proj, Mtx44 m, s32 type) {
    s32 col = type == GX_ORTHOGRAPHIC ? 3 : 2;

    proj->type = ProjectionTypeValue(type);
    proj->p[0] = m[0][0];
    proj->p[1] = m[0][col];
    proj->p[2] = m[1][1];
    proj->p[3] = m[1][col];
    proj->p[4] = m[2][2];
    proj->p[5] = m[2][3];
}

static inline void ReserveSprite(s32 size) {
    size -= lbl_803CC1C0->end - lbl_803CC1C0->pDisplayListData;
    if (size > 0) {
        if (AllocateSprite(gSprtLayer, size) > 0) {
            OSPanic("sprt.c", 415, "SPRITE BUFFER OVERFLOW\n");
        }
    }
}

static inline s32 UpdateProjection(void) {
    if (memcmp(&lbl_803CBB38->proj, &lbl_803CBB34->proj, sizeof(SprtProj)) != 0) {
        memcpy(&lbl_803CBB38->proj, &lbl_803CBB34->proj, sizeof(SprtProj));
        ReserveSprite(0x21);
        lbl_803CC1C0->pDisplayListData[0] = 0x10;
        *(u16*)(lbl_803CC1C0->pDisplayListData + 1) = 6;
        *(u16*)(lbl_803CC1C0->pDisplayListData + 3) = 0x1020;
        lbl_803CC1C0->pDisplayListData += 5;
        *(u32*)lbl_803CC1C0->pDisplayListData = *(u32*)&lbl_803CBB34->proj.p[0];
        lbl_803CC1C0->pDisplayListData += 4;
        *(u32*)lbl_803CC1C0->pDisplayListData = *(u32*)&lbl_803CBB34->proj.p[1];
        lbl_803CC1C0->pDisplayListData += 4;
        *(u32*)lbl_803CC1C0->pDisplayListData = *(u32*)&lbl_803CBB34->proj.p[2];
        lbl_803CC1C0->pDisplayListData += 4;
        *(u32*)lbl_803CC1C0->pDisplayListData = *(u32*)&lbl_803CBB34->proj.p[3];
        lbl_803CC1C0->pDisplayListData += 4;
        *(u32*)lbl_803CC1C0->pDisplayListData = *(u32*)&lbl_803CBB34->proj.p[4];
        lbl_803CC1C0->pDisplayListData += 4;
        *(u32*)lbl_803CC1C0->pDisplayListData = *(u32*)&lbl_803CBB34->proj.p[5];
        lbl_803CC1C0->pDisplayListData += 4;
        *(u32*)lbl_803CC1C0->pDisplayListData = lbl_803CBB34->proj.type;
        lbl_803CC1C0->pDisplayListData += 4;
        return 1;
    }
    return 0;
}

static inline s32 UpdateViewMtx(void) {
    if (memcmp(lbl_803CBB38->view, lbl_803CBB34->view, sizeof(Mtx)) != 0) {
        PSMTXCopy(lbl_803CBB34->view, lbl_803CBB38->view);
        ReserveSprite(0x35);
        lbl_803CC1C0->pDisplayListData[0] = 0x10;
        *(u16*)(lbl_803CC1C0->pDisplayListData + 1) = 11;
        *(u16*)(lbl_803CC1C0->pDisplayListData + 3) = 0;
        lbl_803CC1C0->pDisplayListData += 5;
        memcpy(lbl_803CC1C0->pDisplayListData, lbl_803CBB34->view, sizeof(Mtx));
        lbl_803CC1C0->pDisplayListData += sizeof(Mtx);
        return 1;
    }
    return 0;
}

static inline s32 UpdateBlendMode(void) {
    if (lbl_803CBB38->_8A != lbl_803CBB34->_8A) {
        lbl_803CBB38->_8A = lbl_803CBB34->_8A;
        ReserveSprite(10);
        __GDCurrentDL = lbl_803CC1C0;
        switch (lbl_803CBB34->_8A) {
        case 0:
            GDSetBlendMode(GX_BM_NONE, GX_BL_ZERO, GX_BL_ZERO, GX_LO_CLEAR);
            break;
        case 1:
            GDSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
            break;
        case 2:
            GDSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_DSTALPHA, GX_LO_CLEAR);
            break;
        case 3:
            GDSetBlendMode(GX_BM_SUBTRACT, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
            break;
        }
        return 1;
    }
    return 0;
}

static inline s32 UpdateAlphaCompare(void) {
    s32 mode = 0;

    if (lbl_803CBB34->_8C != 0) {
        mode = 2;
    }
    if (lbl_803CBB38->_8D == mode) {
        return 0;
    }
    lbl_803CBB38->_8D = mode;
    if (mode != 0) {
        if (lbl_803CBB38->zmode != 0x40000013) {
            lbl_803CBB38->zmode = 0x40000013;
            ReserveSprite(5);
            lbl_803CC1C0->pDisplayListData[0] = 0x61;
            *(u32*)(lbl_803CC1C0->pDisplayListData + 1) = 0x40000013;
            lbl_803CC1C0->pDisplayListData += 5;
        }
        ReserveSprite(5);
        __GDCurrentDL = lbl_803CC1C0;
        GDSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_AND, GX_ALWAYS, 0);
        __GDCurrentDL = NULL;
    } else {
        if (lbl_803CBB38->zmode != lbl_803CBB34->zmode) {
            lbl_803CBB38->zmode = lbl_803CBB34->zmode;
            ReserveSprite(5);
            lbl_803CC1C0->pDisplayListData[0] = 0x61;
            *(u32*)(lbl_803CC1C0->pDisplayListData + 1) = lbl_803CBB34->zmode;
            lbl_803CC1C0->pDisplayListData += 5;
        }
        ReserveSprite(5);
        __GDCurrentDL = lbl_803CC1C0;
        GDSetAlphaCompare(GX_GREATER, 0, GX_AOP_AND, GX_ALWAYS, 0);
        __GDCurrentDL = NULL;
    }
    return 1;
}

static inline s32 UpdateZMode(void) {
    if (lbl_803CBB38->zmode != lbl_803CBB34->zmode) {
        lbl_803CBB38->zmode = lbl_803CBB34->zmode;
        ReserveSprite(5);
        lbl_803CC1C0->pDisplayListData[0] = 0x61;
        *(u32*)(lbl_803CC1C0->pDisplayListData + 1) = lbl_803CBB38->zmode;
        lbl_803CC1C0->pDisplayListData += 5;
        return 1;
    }
    return 0;
}

static inline void SetLayerPointers(s32 index) {
    SprtState* state = &lbl_802FEBF8[index];

    lbl_803CBB34 = state;
    lbl_803CBB38 = state + SPRT_BANK_SIZE;
    lbl_803CBB40 = &lbl_802FE918[index];
    lbl_803CC1C0 = &lbl_803CC1E4[index];
}

// .text:0x800B2854 size:0x274
void SprtInitLayers(u8* buf, s32 size, Mtx44 proj, s32 projType, s32 count, u32* handles, u32* sizes) {
    s32 i;
    u8* front;
    u8* back;
    s32 n;

    lbl_803CBB30 = count;
    lbl_803CC1E0 = size / 2;
    memcpy(lbl_802FE8B8, handles, count * sizeof(u32));
    size /= 2;
    front = buf;
    back = buf + size;
    size /= count;
    for (i = 0; i < count; i++) {
        n = sizes != NULL ? (s32)sizes[i] : size;
        GDInitGDLObj(&lbl_803006F8[i], front, n);
        GDInitGDLObj(&lbl_803006F8[i] + SPRT_BANK_SIZE, back, n);
        SetProjection(&lbl_803CBB40[i], proj, projType);
        front += n;
        back += n;
    }
    gSprtLayer = lbl_803CBB30;
    lbl_803CC1E4 = &lbl_803006F8[SPRT_BANK_SIZE * lbl_803CC1C4];
    SetLayerPointers(gSprtLayer);
    lbl_803CC1C0->end = lbl_803CC1E4[0].begin + lbl_803CC1E0;
    while (gSprtLayer != 0) {
        gSprtLayer--;
        lbl_803CC1C0--;
        lbl_803CBB34--;
        lbl_803CBB38--;
        lbl_803CBB40--;
        memset(lbl_803CBB34, 0, sizeof(SprtState));
        PSMTXIdentity(lbl_803CBB34->view);
        memcpy(&lbl_803CBB34->proj, lbl_803CBB40, sizeof(SprtProj));
        lbl_803CBB34->_8A = 1;
        lbl_803CBB34->_80 = -1;
        memcpy(lbl_803CBB38, lbl_803CBB34, sizeof(SprtState));
    }
    lbl_803CC1D8[1] = NULL;
    lbl_803CC1D8[0] = NULL;
}

// .text:0x800B27DC size:0x78
void SprtSetProjection(Mtx44 m, GXProjectionType type) {
    SetProjection(&lbl_803CBB34->proj, m, type);
}

// .text:0x800B27A4 size:0x38
void SprtSetTexCoordShift(s32 shift) {
    s16 one;

    if (shift >= 0 && shift <= 14) {
        one = 1 << shift;
        lbl_803CC1C8 = shift;
        lbl_801115A0[3][0] = one;
        lbl_801115A0[2][1] = one;
        lbl_801115A0[2][0] = one;
        lbl_801115A0[1][1] = one;
    }
}

// .text:0x800B251C size:0x288
void SprtFlushFrame(void) {
    s32 i;
    u32 len;

    if (lbl_803CC1C0 != NULL) {
        lbl_803CC1C0 = lbl_803CC1E4;
        for (i = 0; i < lbl_803CBB30; i++) {
            len = lbl_803CC1C0->pDisplayListData - lbl_803CC1C0->begin;
            if (len != 0) {
                while (len & 31) {
                    len++;
                    *lbl_803CC1C0->pDisplayListData = 0;
                    lbl_803CC1C0->pDisplayListData++;
                }
                DCStoreRangeNoSync(lbl_803CC1C0->begin, len);
                lbl_80111340[lbl_803CC1C4][i].dl = lbl_803CC1C0;
                lbl_80111340[lbl_803CC1C4][i].draw = SprtDrawQueue;
                GraphicAddToDrawList(lbl_802FE8B8[i], &lbl_80111340[lbl_803CC1C4][i]);
            }
            lbl_803CC1C0++;
        }
        gSprtLayer = lbl_803CBB30;
        lbl_803CC1C4 ^= 1;
        lbl_803CC1E4 = &lbl_803006F8[SPRT_BANK_SIZE * lbl_803CC1C4];
        SetLayerPointers(gSprtLayer);
        lbl_803CC1C0->end = lbl_803CC1E4[0].begin + lbl_803CC1E0;
        while (gSprtLayer != 0) {
            gSprtLayer--;
            lbl_803CC1C0--;
            lbl_803CBB34--;
            lbl_803CBB38--;
            lbl_803CBB40--;
            memset(lbl_803CBB34, 0, sizeof(SprtState));
            PSMTXIdentity(lbl_803CBB34->view);
            memcpy(&lbl_803CBB34->proj, lbl_803CBB40, sizeof(SprtProj));
            lbl_803CBB34->_8A = 1;
            lbl_803CBB34->_80 = -1;
            memcpy(lbl_803CBB38, lbl_803CBB34, sizeof(SprtState));
            if (lbl_803CC1D8[lbl_803CC1C4] != NULL) {
                lbl_803CC1C0->length = lbl_803CC1D8[lbl_803CC1C4][gSprtLayer];
                lbl_803CC1C0->begin = lbl_803CC1C0->end - lbl_803CC1C0->length;
                if (gSprtLayer != 0) {
                    lbl_803CC1C0[-1].end = lbl_803CC1C0->begin;
                }
            }
            lbl_803CC1C0->pDisplayListData = lbl_803CC1C0->begin;
        }
        lbl_803CC1D8[lbl_803CC1C4] = NULL;
    }
}

// .text:0x800B24D4 size:0x48
void SprtSetLayer(s32 index) {
    gSprtLayer = index;
    SetLayerPointers(index);
}

// .text:0x800B2240 size:0x294
void SprtDrawQueue(SprtLayer* layer) {
    GDCurrentDL* dl = layer->dl;
    GXColor fogColor;
    GXTexObj texObj;
    Mtx identity;

    GXSetScissor(lbl_803CC1CC, lbl_803CC1D0, lbl_803CBB28, lbl_803CBB2C);
    GXSetZMode(GX_TRUE, GX_ALWAYS, GX_TRUE);
    GXSetZCompLoc(GX_TRUE);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
    GXSetCullMode(GX_CULL_NONE);
    fogColor.r = fogColor.g = fogColor.b = 0;
    GXSetFog(GX_FOG_NONE, 0.0f, 0.0f, 0.0f, 0.0f, fogColor);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_U16, lbl_803CC1C8);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_VTX, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
    GXSetNumChans(1);
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2X4, GX_TG_TEX0, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);
    GXInitTexObj(&texObj, lbl_80111580, 4, 4, GX_TF_RGB5A3, GX_CLAMP, GX_CLAMP, GX_FALSE);
    GXInitTexObjLOD(&texObj, GX_LINEAR, GX_LINEAR, 0.0f, 0.0f, 0.0f, GX_FALSE, GX_FALSE, GX_ANISO_1);
    GXLoadTexObj(&texObj, GX_TEXMAP0);
    GXLoadTexObj(&texObj, GX_TEXMAP1);
    GXSetNumTevStages(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_RASC, GX_CC_TEXC, GX_CC_ZERO);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_RASA, GX_CA_TEXA, GX_CA_ZERO);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_FALSE, GX_TEVPREV);
    GXSetNumIndStages(0);
    GXSetTevDirect(GX_TEVSTAGE0);
    GXSetProjectionv((f32*)lbl_803CBB40);
    PSMTXIdentity(identity);
    GXLoadPosMtxImm(identity, GX_PNMTX0);
    GXSetCurrentMtx(GX_PNMTX0);
    GXCallDisplayList(dl->begin, dl->pDisplayListData - dl->begin);
}


// .text:0x800B21A8 size:0x98
void SprtOverrideZMode(s32 mode) {
    u32 zmode;

    if (mode == 2) {
        zmode = lbl_803CBB34->zmode;
        if (SprtSetZMode(1, GX_LESS, 1)) {
            lbl_803CBB34->_7C = zmode;
        }
    } else if (mode != 0) {
        SprtSetZMode(1, GX_LEQUAL, 1);
    } else {
        SprtSetZMode(1, GX_ALWAYS, 1);
    }
}

// .text:0x800B216C size:0x3C
s32 SprtSetZMode(u8 enable, s32 func, u8 update) {
    u32 zmode = (enable | (func << 1) | (update << 4)) | 0x40000000;

    if (lbl_803CBB34->zmode == zmode) {
        return 0;
    }
    lbl_803CBB34->zmode = zmode;
    return 1;
}

// .text:0x800B2160 size:0xC
void SprtSetBlendMode(u8 value) {
    lbl_803CBB34->_8A = value;
}

// .text:0x800B1EBC size:0x2A4
s32 SprtLoadTexture(TextureDesc* tex, s32 id, u32 width, u32 height) {
    u16 v;
    GXTexMapID map = id + 1;
    GXTexCoordID coord = id;
    u32 tmem;
    s32 dirty;
    u32 n;
    s32 wrapS;
    s32 wrapT;
    u16 bits;

    lbl_803CBB34->_68[id] = lbl_803CBB34->_84;
    dirty = 0;
    lbl_803CBB34->_84++;
    if (lbl_803CBB34->tex[id] != tex) {
        lbl_803CBB34->tex[id] = tex;
        ReserveSprite(((tex->tlut != NULL) * 7 + 4) * 5);
        if (tex->tlut != NULL) {
            n = 1;
            while (n * 16 < tex->tlutCount) {
                n *= 2;
            }
            tmem = (id << 13) + 0xC0000;
            GDLoadTlut(tex->tlut, tmem, n);
            GDSetTexTlut(map, tmem, tex->tlutFormat);
        }
        wrapS = tex->wrapS;
        if (wrapS != GX_CLAMP) {
            v = tex->width;
            bits = 0;
            while (v != 0) {
                bits += v & 1;
                v >>= 1;
            }
            if (bits > 1) {
                wrapS = GX_CLAMP;
            }
        }
        wrapT = tex->wrapT;
        if (wrapT != GX_CLAMP) {
            v = tex->height;
            bits = 0;
            while (v != 0) {
                bits += v & 1;
                v >>= 1;
            }
            if (bits > 1) {
                wrapT = GX_CLAMP;
            }
        }
        GDSetTexLookupMode(map, wrapS, wrapT, tex->minFilter, tex->magFilter, tex->minLOD, tex->maxLOD, tex->lodBias, 0, 0, 0);
        GDSetTexImgAttr(map, tex->width, tex->height, tex->format);
        GDSetTexImgPtr(map, tex->image);
        dirty = 1;
    }
    if (lbl_803CBB34->width != width || lbl_803CBB34->height != height) {
        lbl_803CBB34->width = width;
        lbl_803CBB34->height = height;
        ReserveSprite(15);
        GDSetTexCoordScale2(coord, width, 0, 0, height, 0, 0);
        dirty = 1;
    }
    return dirty;
}


// .text:0x800B1500 size:0x9BC
// Keep the update flag in r30. Each display list length has its own lifetime.
#ifdef __MWERKS__
#pragma push
#pragma opt_lifetimes off
#endif
void DrawSprite(s32 prim, SprtVtx* verts, s32 count, TextureDesc* tex, u32 width, u32 height) {
    s32 dirty;
    s32 update;
    s32 changed;
    u8* cmd;
    u8* hdr;
    u16 n;
    s32 size;

    dirty = 0;
    if (tex != NULL) {
        __GDCurrentDL = lbl_803CC1C0;
        dirty = SprtLoadTexture(tex, 0, width, height);
        __GDCurrentDL = NULL;
    }
    dirty |= UpdateProjection();
    dirty |= UpdateViewMtx();
    dirty |= UpdateBlendMode();
    changed = UpdateAlphaCompare();
    if (changed == 0) {
        changed = UpdateZMode();
    }
    update = dirty | changed;

    // Only the outer tests survive in the DOL. The scans model stripped
    // diagnostics. Neither result changes the display list.
    if (verts[0].color == 0) {
        s32 i;
        s32 zeroColors = 1;
        for (i = 1; i < 4; i++) {
            if (i < count && verts[i].color == 0) {
                zeroColors++;
            }
        }
    }
    dirty = update;
    if ((0.0f == verts[0].pos.x && 0.0f == verts[0].pos.y) ||
        (0.0f == verts[1].pos.x && 0.0f == verts[1].pos.y) ||
        (0.0f == verts[2].pos.x && 0.0f == verts[2].pos.y) || 0.0f == verts[3].pos.x) {
        s32 i;
        s32 origins = 0;
        for (i = 0; i < 4; i++) {
            if (i < count && verts[i].pos.x == 0.0f && verts[i].pos.y == 0.0f) {
                origins++;
            }
        }
    }

    if ((lbl_803CBB34->_8B == 1) == !tex) {
        cmd = lbl_803CBB20;
        if (tex == NULL) {
            cmd = lbl_803CBB18;
        }
        ReserveSprite(5);
        memcpy(lbl_803CC1C0->pDisplayListData, cmd, 5);
        dirty = 1;
        lbl_803CC1C0->pDisplayListData += 5;
        lbl_803CBB34->_8B = tex != NULL;
    }
    if (lbl_803CBB34->_80 >= 0 && dirty == 0) {
        s32 existingSize;

        hdr = lbl_803CC1C0->begin + lbl_803CBB34->_80;
        n = *(u16*)(hdr + 1);
        existingSize = n * sizeof(SprtVtx) + 3;
        if (hdr[0] == GX_QUADS && prim == GX_QUADS && lbl_803CC1C0->pDisplayListData == hdr + existingSize &&
            n < 0xFFFF - count) {
            s32 appendSize;
            u8* command;

            appendSize = count * sizeof(SprtVtx);
            ReserveSprite(appendSize);
            command = lbl_803CC1C0->begin + lbl_803CBB34->_80;
            memcpy(lbl_803CC1C0->pDisplayListData, verts, appendSize);
            lbl_803CC1C0->pDisplayListData += appendSize;
            *(u16*)(command + 1) += count;
            return;
        }
    }
    size = count * sizeof(SprtVtx);
    lbl_803CBB34->_80 = lbl_803CC1C0->pDisplayListData - lbl_803CC1C0->begin;
    ReserveSprite(size + 3);
    lbl_803CC1C0->pDisplayListData[0] = prim;
    *(u16*)(lbl_803CC1C0->pDisplayListData + 1) = count;
    lbl_803CC1C0->pDisplayListData += 3;
    memcpy(lbl_803CC1C0->pDisplayListData, verts, size);
    lbl_803CC1C0->pDisplayListData += size;
}
#ifdef __MWERKS__
#pragma pop
#endif

// Keep the signed conversion constant before the sprite diagnostics in .sdata2.
static f32 ProjectionTypeValue(s32 type) {
    return type;
}

// .text:0x800B1468 size:0x98
void DrawSpriteQuadVerts(Vec* pos, u32 color, TextureDesc* tex) {
    SprtVtx verts[4];
    s32 i;

    for (i = 0; i < 4; i++) {
        memcpy(&verts[i].pos, &pos[i], sizeof(Vec));
        verts[i].color = color;
        memcpy(verts[i].st, lbl_801115A0[i], sizeof(lbl_801115A0[i]));
    }
    DrawSprite(GX_QUADS, verts, 4, tex, tex->width, tex->height);
}

// .text:0x800B13C0 size:0xA8
void DrawSpriteVerts(Vec* pos, u32* colors, s32 count) {
    s32 i;

    for (i = 0; i < count; i++) {
        memcpy(&lbl_803C8A24[i].pos, &pos[i], sizeof(Vec));
        lbl_803C8A24[i].color = colors[i];
        memcpy(lbl_803C8A24[i].st, lbl_801115A0[0], sizeof(lbl_801115A0[0]));
    }
    DrawSprite(GX_TRIANGLEFAN, lbl_803C8A24, count, NULL, 0, 0);
}

// .text:0x800B1388 size:0x38
void DrawSpriteQuad(SprtVtx* verts) {
    DrawSprite(GX_QUADS, verts, 4, NULL, 0, 0);
}

// .text:0x800B1350 size:0x38
void DrawSprite_TexObj(SprtVtx* verts, TextureDesc* tex) {
    DrawSprite(GX_QUADS, verts, 4, tex, tex->width, tex->height);
}

// .text:0x800B1314 size:0x3C
void DrawSpriteGlyph(SprtVtx* verts, TextureDesc* tex, u32 width, u32 height) {
    DrawSprite(GX_QUADS, verts, 4, tex, width, height);
}

// .text:0x800B12DC size:0x38
void DrawNullSpriteFan(SprtVtx* verts, s32 count) {
    DrawSprite(GX_TRIANGLEFAN, verts, count, NULL, 0, 0);
}

// .text:0x800B12A4 size:0x38
void DrawNullSprite(SprtVtx* verts, s32 count) {
    DrawSprite(GX_TRIANGLESTRIP, verts, count, NULL, 0, 0);
}

// .text:0x800B1188 size:0x11C
void SprtDrawFarPlaneQuad(void) {
    SprtProj proj;
    u8 c;
    u32 zmode;
    s16 one;

    memcpy(&proj, &lbl_803CBB38->proj, sizeof(SprtProj));
    zmode = lbl_803CBB38->zmode;
    c = lbl_803CBB38->_8C;
    one = 1 << lbl_803CC1C8;
    lbl_801115F0[3].st[0] = one;
    lbl_801115F0[2].st[0] = one;
    lbl_801115F0[2].st[1] = one;
    lbl_801115F0[1].st[1] = one;
    SprtSetProjection(lbl_801115B0, GX_ORTHOGRAPHIC);
    SprtSetForceDepthTest(1);
    SprtOverrideZMode(0);
    DrawSprite(GX_QUADS, lbl_801115F0, 4, NULL, 0, 0);
    memcpy(&lbl_803CBB34->proj, &proj, sizeof(SprtProj));
    lbl_803CBB34->_8C = c;
    lbl_803CBB34->zmode = zmode;
}

// .text:0x800B117C size:0xC
void SprtSetForceDepthTest(u8 value) {
    lbl_803CBB34->_8C = value;
}

// .text:0x800B0D68 size:0x414
s32 AllocateSprite(s32 index, s32 size) {
    s32 leftIndex;
    u8* leftSrc;
    s32 leftAmount;
    s32 rightIndex;
    u8* rightSrc;
    s32 rightAmount;
    s32 lo;
    s32 hi;
    s32 last;
    u8* flushStart;
    u8* flushEnd;
    s32 need;
    s32 avail;
    s32 moved;
    u8* dst;

    if (size <= 0) {
        return 0;
    }
    if (size < lbl_803CBB3C) {
        size = lbl_803CBB3C * ((lbl_803CBB3C - 1 + size) / lbl_803CBB3C);
    } else {
        size = (size + 31) / 32 * 32;
    }
    need = size;
    lo = index;
    last = lbl_803CBB30 - 1;
    hi = index;
    flushEnd = lbl_803CC1E4[0].begin;
    flushStart = lbl_803CC1E4[last].end;
    do {
        // Take unused space from the nearest earlier layer.
        lo -= lo > 0;
        avail = lbl_803CC1E4[lo].length - ((lbl_803CC1E4[lo].pDisplayListData - lbl_803CC1E4[lo].begin + 31) & ~31);
        leftAmount = (lo != index) * (need <= avail ? need : avail);
        if (leftAmount != 0) {
            lbl_803CC1E4[lo].length -= leftAmount;
            lbl_803CC1E4[lo].end -= leftAmount;
            leftSrc = lbl_803CC1E4[lo + 1].begin;
            moved = 0;
            leftIndex = lo;
            do {
                leftIndex++;
                moved += lbl_803CC1E4[leftIndex].length;
                lbl_803CC1E4[leftIndex].begin -= leftAmount;
                lbl_803CC1E4[leftIndex].end -= leftAmount;
                lbl_803CC1E4[leftIndex].pDisplayListData -= leftAmount;
            } while (leftIndex < index);
            if (moved != 0) {
                dst = leftSrc - leftAmount;
                memmove(dst, leftSrc, moved);
                if (flushStart > dst) {
                    flushStart = dst;
                }
                if (flushEnd < leftSrc) {
                    flushEnd = leftSrc;
                }
            }
            need -= leftAmount;
            lbl_803CC1E4[index].length += leftAmount;
            lbl_803CC1E4[index].end += leftAmount;
        }

        // Moving the later layers in the other direction leaves the current data in place.
        hi += hi < last;
        avail = lbl_803CC1E4[hi].length - ((lbl_803CC1E4[hi].pDisplayListData - lbl_803CC1E4[hi].begin + 31) & ~31);
        rightAmount = (hi != index) * (need <= avail ? need : avail);
        if (rightAmount != 0) {
            lbl_803CC1E4[hi].length -= rightAmount;
            lbl_803CC1E4[hi].end -= rightAmount;
            rightSrc = lbl_803CC1E4[index + 1].begin;
            moved = 0;
            for (rightIndex = index + 1; rightIndex <= hi; rightIndex++) {
                moved += lbl_803CC1E4[rightIndex].length;
                lbl_803CC1E4[rightIndex].begin += rightAmount;
                lbl_803CC1E4[rightIndex].end += rightAmount;
                lbl_803CC1E4[rightIndex].pDisplayListData += rightAmount;
            }
            if (moved != 0) {
                dst = rightSrc + rightAmount;
                memmove(dst, rightSrc, moved);
                if (flushEnd < dst) {
                    flushEnd = dst;
                }
                if (flushStart > rightSrc) {
                    flushStart = rightSrc;
                }
            }
            need -= rightAmount;
            lbl_803CC1E4[index].length += rightAmount;
            lbl_803CC1E4[index].end += rightAmount;
        }
    } while (need > 0 && (lo != 0 || last - hi != 0));
    if (flushStart < flushEnd) {
        DCStoreRange(flushStart, flushEnd - flushStart);
    }
    if (need > 0) {
        return need;
    }
    return 0;
}

// .text:0x800B0D38 size:0x30
void SprtSetLayerMode(s32 index, s32 mode) {
    if (index >= 0 && index < lbl_803CBB30) {
        lbl_80111340[1][index].mode = mode;
        lbl_80111340[0][index].mode = mode;
    }
}

// .text:0x800B0D28 size:0x10
void SprtSetLayerSizes(u32* value) {
    lbl_803CC1D8[0] = value;
    lbl_803CC1D8[1] = value;
}
