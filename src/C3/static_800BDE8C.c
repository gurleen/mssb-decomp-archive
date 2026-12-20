#include "C3/static_800BDE8C.h"
#include "static/graphic.h"
#include "static/model_work.h"
#include "static/static_800ACF14.h"
#include "string.h"

ShadowState lbl_803009F8;

f32 lbl_803CBB68 = 20.0f;

int __abs(int n);

#define ALIGN32(x) (((u32)(x) + 0x1F) & ~0x1F)

// .text:0x800BDE8C size:0x14
void fn_800BDE8C(u32 arg0) {
    lbl_803009F8._4C = (arg0 & 7) << 5;
}

// .text:0x800BDEA0 size:0xD0
void fn_800BDEA0(void) {
    if (lbl_803009F8.enabled) {
        if (lbl_803009F8._20 != NULL) {
            lbl_803009F8._20(lbl_803009F8.entries->view, 0);
        }
        GXSetTexCopySrc(0, 0, 640, 448);
        GXSetTexCopyDst(640, 480, GX_CTF_R4, GX_FALSE);
        GXCopyTex(*lbl_803009F8.copyBuf, GX_TRUE);
        GXPixModeSync();
        lbl_803009F8._24 = 0;
        lbl_803009F8.range[0].min = lbl_803009F8.range[1].min = lbl_803009F8.range[2].min = 100000000.0f;
        lbl_803009F8.range[0].max = lbl_803009F8.range[1].max = lbl_803009F8.range[2].max = -100000000.0f;
        lbl_803009F8.center.x = lbl_803009F8.center.y = lbl_803009F8.center.z = 0.0f;
    }
}

// .text:0x800BDF70 size:0x70
void fn_800BDF70(void* model) {
    ActorSlot* slot = model;

    if (lbl_803009F8.enabled && lbl_803009F8.draw != NULL && slot->_6C && (slot->actor->_98 & 0x24) && (slot->actor->_98 & 0x12)) {
        lbl_803009F8.draw(slot, lbl_803009F8.entries->view);
    }
}

// .text:0x800BDFE0 size:0xBC
// 95.00%: registers only; the target gives group r29 and i r28 (and saves r28 later). int,
// a slot pointer and a group copy were tried.
void fn_800BDFE0(struct ModelTable* group) {
    s32 i;

    if (lbl_803009F8.enabled && lbl_803009F8.draw != NULL) {
        for (i = 0; i < group->count; i++) {
            if (group->slots[i]._6C && (group->slots[i].node->flags & 0x24) && (group->slots[i].node->flags & 0x12)) {
                lbl_803009F8.draw(&group->slots[i], lbl_803009F8.entries->view);
            }
        }
    }
}

// .text:0x800BE09C size:0xBC
void fn_800BE09C(struct ModelTable* table, ShadowCamera* camera) {
    if (lbl_803009F8.enabled) {
        GXSetScissor(2, 2, 636, 476);
        GXSetViewport(0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
        if (lbl_803009F8.setup != NULL) {
            lbl_803009F8.setup(&table);
        }
        fn_800BE498(camera->view, 640.0f, 448.0f, 1.0f, 512.0f, 1280.0f);
        fn_800BE158(lbl_803009F8.entries, camera);
    }
}

// .text:0x800BE158 size:0x340
void fn_800BE158(ShadowEntry* shadow, ShadowCamera* camera) {
    Vec v;
    f32 extent;
    f32 t;
    f32 dist;
    f32 back;
    f32 sx;
    f32 sz;
    f32 size;

    t = camera->eye.y / (camera->eye.y - camera->target.y);
    PSVECSubtract(&camera->target, &camera->eye, &v);
    PSVECScale(&v, t, &v);
    dist = PSVECMag(&v);
    PSVECAdd(&camera->eye, &v, &v);
    back = 100.0f;
    if (lbl_803009F8._24 != 0) {
        sx = __abs((s32)(lbl_803009F8.range[0].max - lbl_803009F8.range[0].min));
        sz = __abs((s32)(lbl_803009F8.range[2].max - lbl_803009F8.range[2].min));
        extent = (sx >= sz ? sx : sz) / 1.4f;
        if (extent < 15.0f) {
            extent = 15.0f;
        }
        shadow->target.x = (lbl_803009F8.range[0].min + lbl_803009F8.range[0].max) / 2.0f;
        shadow->target.y = 0.0f;
        shadow->target.z = (lbl_803009F8.range[2].min + lbl_803009F8.range[2].max) / 2.0f;
    } else {
        extent = 10.0f;
        shadow->target.x = 0.0f;
        shadow->target.y = 0.0f;
        shadow->target.z = 0.0f;
    }
    if (extent < lbl_803CBB68 || dist > 23.0f) {
        C_MTXOrtho(shadow->proj, -extent, extent, extent, -extent, shadow->near, shadow->far);
        GXSetProjection(shadow->proj, GX_ORTHOGRAPHIC);
        C_MTXLightOrtho(shadow->mtx, extent, -extent, extent, -extent, 0.5f, 0.5f, 0.5f, 0.5f);
    } else {
        back = 2.5f * (camera->eye.y - 2.0f);
        if (back > -20.0f) {
            back = -20.0f;
        }
        size = 12.0f;
        shadow->target.x = v.x;
        shadow->target.y = 0.0f;
        shadow->target.z = v.z;
        back *= -1.0f;
        C_MTXOrtho(shadow->proj, -size, size, size, -size, shadow->near, shadow->far);
        GXSetProjection(shadow->proj, GX_ORTHOGRAPHIC);
        C_MTXLightOrtho(shadow->mtx, size, -size, size, -size, 0.5f, 0.5f, 0.5f, 0.5f);
    }
    PSVECScale(&shadow->pos, back, &v);
    PSVECAdd(&shadow->target, &v, &shadow->eye);
    shadow->up.y = lbl_803009F8._4D;
    C_MTXLookAt(shadow->view, &shadow->eye, &shadow->up, &shadow->target);
    PSMTXConcat(shadow->mtx, shadow->view, shadow->mtx);
}

// .text:0x800BE498 size:0x56C
// Clip the ground plane against the right side of the view frustum. Reflect the
// two intersections across the camera's YZ plane to get the opposite corners.
void fn_800BE498(Mtx view, f32 width, f32 height, f32 nearZ, f32 farZ, f32 focal) {
    Mtx inverse;
    Vec points[4];
    Vec origins[4];
    Vec normal;
    Vec origin;
    f32 ratio[4];
    f32 d;
    s32 i;

    if (lbl_803009F8._4C & 0x40) {
        return;
    }

    origin.x = 0.0f;
    origin.y = 0.0f;
    origin.z = 0.0f;
    normal.x = 0.0f;
    normal.y = -1.0f;
    normal.z = 0.0f;
    PSMTXMultVec(view, &origin, &origin);
    PSMTXMultVec(view, &normal, &normal);
    PSVECSubtract(&normal, &origin, &normal);
    if (PSVECMag(&normal) == 0.0f) {
        return;
    }
    PSVECNormalize(&normal, &normal);
    d = -PSVECDotProduct(&normal, &origin);

    origins[0].x = width * nearZ / focal / 2.0f;
    origins[0].y = 0.0f;
    origins[0].z = -nearZ;
    points[0].x = 0.0f;
    points[0].y = height * nearZ / focal / 2.0f;
    points[0].z = 0.0f;

    origins[1].x = width * farZ / focal / 2.0f;
    origins[1].y = 0.0f;
    origins[1].z = -farZ;
    points[1].x = 0.0f;
    points[1].y = height * farZ / focal / 2.0f;
    points[1].z = 0.0f;

    origins[2].x = origins[1].x;
    origins[2].y = height * farZ / focal / 2.0f;
    origins[2].z = -farZ;
    points[2].x = origins[0].x - origins[1].x;
    points[2].y = points[0].y - points[1].y;
    points[2].z = -nearZ - origins[1].z;

    origins[3].x = origins[1].x;
    origins[3].y = -origins[2].y;
    origins[3].z = origins[1].z;
    points[3].x = points[2].x;
    points[3].y = -points[2].y;
    points[3].z = points[2].z;

    for (i = 0; i < 4; i++) {
        ratio[i] = PSVECDotProduct(&normal, &points[i]);
        if (ratio[i] == 0.0f) {
            points[i].z = 0.0f;
        } else {
            ratio[i] = -(d + PSVECDotProduct(&normal, &origins[i])) / ratio[i];
            PSVECScale(&points[i], ratio[i], &points[i]);
            PSVECAdd(&origins[i], &points[i], &points[i]);
        }
        if (ratio[i] < 0.0f) {
            ratio[i] = -ratio[i];
        }
    }

    if (points[2].z <= -nearZ && points[2].z >= -farZ && points[3].z <= -nearZ && points[3].z >= -farZ) {
        memcpy(&points[0], &points[2], sizeof(Vec));
        memcpy(&points[1], &points[3], sizeof(Vec));
    } else if (ratio[0] <= 1.0f && ratio[1] <= 1.0f) {
        // Both intersections already lie on the near and far edges.
    } else if (ratio[0] <= 1.0f || ratio[1] <= 1.0f) {
        if (points[2].z <= -nearZ && points[2].z >= -farZ) {
            memcpy(&points[3], &points[2], sizeof(Vec));
        }
        if (ratio[0] < 1.0f) {
            memcpy(&points[1], &points[3], sizeof(Vec));
        } else {
            memcpy(&points[0], &points[3], sizeof(Vec));
        }
    } else {
        return;
    }

    PSMTXInverse(view, inverse);
    PSMTXMultVec(inverse, &points[1], &origins[3]);
    points[2].x = -points[1].x;
    points[2].y = points[1].y;
    points[2].z = points[1].z;
    PSMTXMultVec(inverse, &points[2], &origins[0]);
    PSMTXMultVec(inverse, &points[0], &origins[2]);
    points[2].x = -points[0].x;
    points[2].y = points[0].y;
    points[2].z = points[0].z;
    PSMTXMultVec(inverse, &points[2], &origins[1]);

    points[0].x = 10000.0f;
    points[0].z = 10000.0f;
    points[1].x = -10000.0f;
    points[1].z = -10000.0f;
    for (i = 0; i < 4; i++) {
        if (origins[i].x < points[0].x) {
            points[0].x = origins[i].x;
        }
        if (origins[i].x > points[1].x) {
            points[1].x = origins[i].x;
        }
        if (origins[i].z < points[0].z) {
            points[0].z = origins[i].z;
        }
        if (origins[i].z > points[1].z) {
            points[1].z = origins[i].z;
        }
    }
    lbl_803009F8.range[0].min = points[0].x;
    lbl_803009F8.range[0].max = points[1].x;
    lbl_803009F8.range[2].min = points[0].z;
    lbl_803009F8.range[2].max = points[1].z;
    if (lbl_803009F8.range[0].min < -68.0f) {
        lbl_803009F8.range[0].min = -68.0f;
    }
    if (lbl_803009F8.range[0].max > 68.0f) {
        lbl_803009F8.range[0].max = 68.0f;
    }
    if (lbl_803009F8.range[2].min < -36.0f) {
        lbl_803009F8.range[2].min = -36.0f;
    }
    if (lbl_803009F8.range[2].max > 100.0f) {
        lbl_803009F8.range[2].max = 100.0f;
    }
}

// .text:0x800BEA04 size:0x138
void fn_800BEA04(Vec pos) {
    lbl_803009F8.range[0].min = lbl_803009F8.range[0].min <= pos.x ? lbl_803009F8.range[0].min : pos.x;
    lbl_803009F8.range[0].max = lbl_803009F8.range[0].max >= pos.x ? lbl_803009F8.range[0].max : pos.x;
    lbl_803009F8.range[1].min = lbl_803009F8.range[1].min <= pos.y ? lbl_803009F8.range[1].min : pos.y;
    lbl_803009F8.range[1].max = lbl_803009F8.range[1].max >= pos.y ? lbl_803009F8.range[1].max : pos.y;
    lbl_803009F8.range[2].min = lbl_803009F8.range[2].min <= pos.z ? lbl_803009F8.range[2].min : pos.z;
    lbl_803009F8.range[2].max = lbl_803009F8.range[2].max >= pos.z ? lbl_803009F8.range[2].max : pos.z;
    PSVECAdd(&lbl_803009F8.center, &pos, &lbl_803009F8.center);
    lbl_803009F8._24++;
}

// .text:0x800BEB3C size:0x44
void fn_800BEB3C(void) {
    lbl_803009F8._24 = 0;
    lbl_803009F8.range[0].min = lbl_803009F8.range[1].min = lbl_803009F8.range[2].min = 100000000.0f;
    lbl_803009F8.range[0].max = lbl_803009F8.range[1].max = lbl_803009F8.range[2].max = -100000000.0f;
    lbl_803009F8.center.x = lbl_803009F8.center.y = lbl_803009F8.center.z = 0.0f;
}

// .text:0x800BEB80 size:0x20
MtxPtr fn_800BEB80(u8 index) {
    return lbl_803009F8.entries[index].mtx;
}

// .text:0x800BEBA0 size:0x10
u8 fn_800BEBA0(void) {
    return lbl_803009F8.enabled;
}

// .text:0x800BEBB0 size:0x10
u8 GetDrawShadows(void) {
    return lbl_803009F8.enabled;
}

// .text:0x800BEBC0 size:0xC
void DrawShadows(u8 enable) {
    lbl_803009F8.enabled = enable;
}

// .text:0x800BEBCC size:0x34
// 79.23%: the target loads the Vec's three words before the entry address and stores them
// after; a Vec pointer, a state pointer and a local copy compile the same as this.
void fn_800BEBCC(u8 index, const Vec* pos) {
    lbl_803009F8.entries[index].pos = *pos;
}

// .text:0x800BEC00 size:0x30
void fn_800BEC00(s32 arg0) {
    if (arg0 != 0) {
        lbl_803009F8._4D = -1;
    } else {
        lbl_803009F8._4D = 1;
    }
}

// .text:0x800BEC30 size:0x3D8
// The loop initializes its offsets from a single zero in the target.
void fn_800BEC30(u8 count) {
    Vec dirs[4] = {
        { 1.3f, 1.0f, 1.3f },
        { 1.3f, 1.0f, -1.3f },
        { -1.3f, 1.0f, 1.3f },
        { -1.3f, 1.0f, -1.3f },
    };
    u32 hi;
    int i;
    u32 tex;
    u32 cur;
    u32 size;
    u32 end;
    u32 v;

    hi = (u32)lbl_803C7898.hi;
    lbl_803009F8.copyBuf = (void**)ALIGN32(lbl_803C7898.lo);
    tex = ALIGN32((u32)lbl_803009F8.copyBuf + count * sizeof(void*));
    size = GXGetTexBufferSize(640, 480, GX_TF_I4, GX_FALSE, 0);
    lbl_803009F8.copyBuf[0] = (void*)ALIGN32(tex);
    cur = ALIGN32(size + (u32)lbl_803009F8.copyBuf[0]);
    lbl_803009F8.texObj = (GXTexObj*)ALIGN32(cur);
    cur = ALIGN32((u32)lbl_803009F8.texObj + count * sizeof(GXTexObj));
    lbl_803009F8.tlut = (GXTlutObj*)ALIGN32(cur);
    cur = ALIGN32((u32)lbl_803009F8.tlut + sizeof(GXTlutObj));
    lbl_803009F8.tlutData = (u16*)ALIGN32(cur);
    cur = ALIGN32((u32)lbl_803009F8.tlutData + 16 * sizeof(u16));
    v = 0x11110;
    do {
        v -= 0x1111;
        lbl_803009F8.tlutData[v & 0xF] = v;
    } while (v != 0);
    lbl_803009F8.entries = (ShadowEntry*)ALIGN32(cur);
    end = ALIGN32((u32)lbl_803009F8.entries + count * sizeof(ShadowEntry));
    fn_800AD054((void*)end, (void*)hi);
    lbl_803C7420.heapLo = (void*)end;
    lbl_803C7420.heapHi = (void*)hi;
    lbl_803C7420.heapSize = ALIGN32(hi - end);
    OSSetArenaLo((void*)hi);
    for (i = 0; i < count; i++) {
        GXInitTexObjCI(&lbl_803009F8.texObj[i], lbl_803009F8.copyBuf[i], 640, 480, GX_TF_C4, GX_CLAMP, GX_CLAMP, GX_FALSE, GX_TLUT15);
        GXInitTlutObj(lbl_803009F8.tlut, lbl_803009F8.tlutData, GX_TL_IA8, 16);
        GXInitTexObjLOD(&lbl_803009F8.texObj[i], GX_LINEAR, GX_LINEAR, 0.0f, 0.0f, 0.0f, GX_FALSE, GX_FALSE, GX_ANISO_1);
        lbl_803009F8.entries[i]._28 = 0.175f;
        lbl_803009F8.entries[i]._24 = 0.25f;
        lbl_803009F8.entries[i].near = 1.0f;
        lbl_803009F8.entries[i].far = 512.0f;
        lbl_803009F8.entries[i].eye.x = 100.0f;
        lbl_803009F8.entries[i].eye.y = 100.0f;
        lbl_803009F8.entries[i].eye.z = 100.0f;
        lbl_803009F8.entries[i].up.x = 0.0f;
        lbl_803009F8.entries[i].up.y = 1.0f;
        lbl_803009F8.entries[i].up.z = 0.0f;
        lbl_803009F8.entries[i].target.x = 0.0f;
        lbl_803009F8.entries[i].target.y = 0.0f;
        lbl_803009F8.entries[i].target.z = 50.0f;
        lbl_803009F8.entries[i].pos = dirs[i];
    }
    lbl_803009F8.count = count;
    lbl_803009F8.enabled = 0;
    lbl_803009F8.setup = NULL;
    lbl_803009F8.draw = NULL;
    lbl_803009F8._4D = 1;
}

// .text:0x800BF008 size:0x30
void fn_800BF008(void) {
    GXLoadTlut(lbl_803009F8.tlut, GX_TLUT15);
}

// .text:0x800BF038 size:0x10
void fn_800BF038(void (*arg0)(MtxPtr view, s32 arg1)) {
    lbl_803009F8._20 = arg0;
}

// .text:0x800BF048 size:0x10
void fn_800BF048(ShadowSetupCallback setup) {
    lbl_803009F8.setup = setup;
}

// .text:0x800BF058 size:0x10
void fn_800BF058(ShadowCallback draw) {
    lbl_803009F8.draw = draw;
}

// .text:0x800BF068 size:0xC
ShadowState* fn_800BF068(void) {
    return &lbl_803009F8;
}
