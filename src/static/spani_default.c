#include "static/spani_enums.h"
#include "static/spani_work.h"
#include "static/sab_entry.h"
#include "static/sprt.h"
#include "static/sprite_keyframe.h"
#include "static/sprite_buffer.h"
#include "static/text.h"
#include "static/heap.h"
#include "Dolphin/os.h"
#include "Dolphin/mtx.h"
#include "static/UnknownHomes_Static.h"
#include "string.h"
#include "static/dvdsys.h"
#include "static/voice_state.h"
#include "static/dvd_work.h"
#include "C3/SKNControl.h"
#include "static/cameras.h"

// Filled by SpaniGetKey
typedef struct SabInfo {
    /* 0x00 */ u8 _00[0x04];
    /* 0x04 */ u8 _04;
    /* 0x05 */ u8 _05;
    /* 0x06 */ u16 _06;
    /* 0x08 */ u8 _08[0x0A - 0x08];
    /* 0x0A */ u16 _0A;
    /* 0x0C */ u8 _0C[0x14 - 0x0C];
    /* 0x14 */ s16 x;
    /* 0x16 */ s16 y;
    /* 0x18 */ u8 _18[0x1C - 0x18];
    /* 0x1C */ s32 _1C;
    /* 0x20 */ s32 _20;
    /* 0x24 */ u8 _24[0x50 - 0x24];
} SabInfo; // size: 0x50

// A fixed-size SAB record array starts just after the four-byte frame header.
typedef struct SabPart {
    /* 0x00 */ AnimFrame frame;
    /* 0x04 */ SabInfo info[1];
} SabPart;


extern f32 lbl_803CBBDC;
extern f32 lbl_803CBBE0;
extern u8 lbl_803CBBE4;

Mtx lbl_800F78E0 = { { 1.0f, 0.0f, 0.0f, 0.0f }, { 0.0f, 1.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 1.0f, 0.0f } };
Mtx lbl_800F7910 = { { 0.399218738f, 0.0f, 0.0f, 0.0f }, { 0.0f, 0.399218738f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.399218738f, -511.0f } };
Mtx lbl_800F7940 = { { 0.00156250002f, 0.0f, 0.0f, 0.0f }, { 0.0f, 0.00156250002f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.00156250002f, -2.0f } };
Mtx lbl_800F7970 = { { 0.200390622f, 0.0f, 0.0f, 0.0f }, { 0.0f, 0.200390622f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.200390622f, -256.5f } };

SpaniObj* lbl_803CBC9C;
s32 gSpaniDrawStart;
void* gSpaniLoadEntry;
u8 gSpaniLoadSlot;
u8 gSpaniLoadState;

s32 gSpaniLoadId = -1;
s32 gSpaniDrawEnd = SPANI_OBJECT_COUNT;

s16 gSpaniBankIds[SPANI_OBJECT_COUNT];
u8 lbl_801F86C0[0x45000];
Mtx44 lbl_801F8680;
Mtx44 lbl_801F8640;

// .text:0x80036A3C size:0x24C mapped:0x80036A3C
void SpaniInit(void) {
    u32 kinds[SPRT_LAYER_COUNT];
    s32 i;

    C_MTXFrustum(lbl_801F8680, -0.175f, 0.175f, -0.25f, 0.25f, 1.0f, 512.0f);
    for (i = 0; i < SPRT_LAYER_COUNT; i++) {
        switch (i) {
        case 12:
            kinds[i] = 9;
            break;
        case 11:
            kinds[i] = 10;
            break;
        case 10:
        case 13:
        case 14:
            kinds[i] = 11;
            break;
        case 0:
            kinds[i] = 13;
            break;
        default:
            kinds[i] = 12;
            break;
        }
    }
    SprtInitLayers(lbl_801F86C0, sizeof(lbl_801F86C0), lbl_801F8680, 0, SPRT_LAYER_COUNT, kinds, NULL);
    SprtSetTexCoordShift(10);
    for (i = 13; i < SPRT_LAYER_COUNT; i++) {
        SprtSetLayerMode(i, 2);
    }
    for (i = 0; i < SPANI_OBJECT_COUNT; i++) {
        gSpaniBankIds[i] = -1;
    }
    lbl_803CBBE4 = 0;
    lbl_803CBBE0 = 2.0f;
    lbl_803CBBDC = 1280.0f;
    memset(gSlotRecs, 0, sizeof(gSlotRecs));
    gSpriteQuad.callback = NULL;
    gSpriteQuad.nestCallback = NULL;
}

// .text:0x800369DC size:0x60 mapped:0x800369DC
void SpaniSetZoom(f32 zoom) {
    f32 inv;

    if (zoom != 0.0f) {
        inv = 1.0f / zoom;
        C_MTXFrustum(lbl_801F8640, -0.175f * inv, 0.175f * inv, 0.25f * inv, -0.25f * inv, 1.0f, 512.0f);
    }
}

// .text:0x80036824 size:0x1B8 mapped:0x80036824
u16 SpaniKeyAtFrame(s32 id, s32 anim, u16 frame) {
    s32 i = SpaniFindBank(id);
    s32 k;
    AnimFrame** pp;
    AnimTrack* a;
    AnimFrame* p;
    s32 m;
    SabInfo* info;

    if (i == -1) {
        OSPanic("spani_default.c", 298, "It is a number not registered. \n");
    }
    a = ((AnimTrack**)gSpaniBanks[i].file->tracks)[anim + 2];
    k = a->count;
    pp = &a->frames[--k];
    do {
        p = *pp--;
        m = p->count;
        info = &((SabPart*)p)->info[m];
        do {
            m--;
            info--;
            if (m == frame) {
                return info->_06;
            }
        } while (m != 0);
    } while (--k != 0);
    return 0;
}

// Read the active animation once before looking up the track in its SAB file.
static inline s32 getActiveAnim(s32 index) {
    const volatile SpaniObj* objects = gSlotRecs;

    return objects[index]._64;
}

// .text:0x8003664C size:0x1D8 mapped:0x8003664C
void SpaniSetKeyValue(s32 id, s32 index, u16 value, u32 sel) {
    s32 i = SpaniFindBank(id);
    u32 k;
    AnimFrame** pp;
    AnimTrack* a;
    AnimFrame* p;
    s32 m;
    SabInfo* info;

    if (i == -1) {
        OSPanic("spani_default.c", 350, "It is a number not registered. \n");
    }
    a = ((AnimTrack**)gSpaniBanks[i].file->tracks)[getActiveAnim(index) + 2];
    k = a->count;
    pp = &a->frames[--k];
    do {
        p = *pp--;
        m = p->count;
        info = &((SabPart*)p)->info[m];
        do {
            m--;
            info--;
            if (info->_04 != 0 && k == sel) {
                info->_06 = value;
            }
        } while (m != 0);
    } while (--k != 0);
}

// Keep the frame offset separate from the track lookup. The signed stride preserves the index register in the part loop.
#ifdef __MWERKS__
#pragma push
#pragma opt_dead_assignments off
#endif

static inline AnimFrame* getTrackFrame(AnimTrack* track, s32 part) {
    u32 frameOffset = part * (s32)sizeof(AnimFrame*) + 2 * sizeof(u32);

    return *(AnimFrame**)((u8*)track + frameOffset);
}

// .text:0x8003656C size:0xE0 mapped:0x8003656C
void SlotObjPatchLayerKeyValue(SpaniTask* task, s32 id, s32 part, s32 kind, s32 value) {
    SabInfo info;
    s32 v;
    SpaniObj* obj;
    u8 n;
    SabFile* sab;
    u16 anim;
    AnimTrack* track;
    AnimFrame* p;
    SabInfo* data;

    obj = gSlotTable[task->_14 + id].obj;
    anim = obj->_64;
    n = obj->_66;
    sab = gSpaniBanks[n].file;
    if (SpaniGetKey(gSpaniBanks[n].file, kind, 0, value, (u32*)&info) != 0) {
        v = info._1C;
    } else {
        v = 0;
    }
    track = ((AnimTrack**)gSpaniBanks[n].file->tracks)[anim + 2];
    p = getTrackFrame(track, part);
    data = ((SabPart*)p)->info;
    SpaniSetKeyField(sab, p, (u8*)&v, (u8*)&data->_1C - (u8*)data, sizeof(v));
}

// .text:0x8003649C size:0xD0 mapped:0x8003649C
void SlotObjPatchLayerCell(SpaniTask* task, s32 id, s32 part, s32 kind, s32 value) {
    SabInfo info;
    u16 v;
    SpaniObj* obj = gSlotTable[task->_14 + id].obj;
    u16 anim = obj->_64;
    u8 n = obj->_66;
    AnimTrack* track;
    AnimFrame* p;
    SabInfo* data;

    if (SpaniGetKey(gSpaniBanks[n].file, kind, 0, value, (u32*)&info) != 0) {
        v = info._06;
    } else {
        v = 0;
    }
    track = ((AnimTrack**)gSpaniBanks[n].file->tracks)[anim + 2];
    p = getTrackFrame(track, part);
    data = ((SabPart*)p)->info;
    SpaniSetKeyField(gSpaniBanks[n].file, p, (u8*)&v, (u8*)&data->_06 - (u8*)data, sizeof(v));
}

#ifdef __MWERKS__
#pragma pop
#endif

// .text:0x800363D8 size:0xC4 mapped:0x800363D8
void SlotObjSetLayerCell(SpaniTask* task, s32 id, u32 part, s32 kind, s32 value) {
    SabInfo info;
    u16 v;

    if (part < 10) {
        SpaniObj* obj = gSlotTable[task->_14 + id].obj;
        if (SpaniGetKey(gSpaniBanks[obj->_66].file, kind, 0, value, (u32*)&info) != 0) {
            v = info._06;
        } else {
            v = 0;
        }
        gSlotTable[task->_14 + id].obj->_AC[part] = v;
    }
}

// .text:0x800362F0 size:0xE8 mapped:0x800362F0
void SlotObjClearLayerCells(SpaniTask* task, s32 id) {
    s32 i;

    for (i = 0; i < 10; i++) {
        gSlotTable[task->_14 + id].obj->_AC[i] = 0xFFFF;
    }
}

// .text:0x80036270 size:0x80 mapped:0x80036270
void SlotObjGetKeyPos(SpaniTask* task, s32 id, s32 arg2, s32 arg3, s16* x, s16* y) {
    SabInfo info;
    SpaniObj* obj = gSlotTable[task->_14 + id].obj;

    SpaniGetKey(gSpaniBanks[obj->_66].file, obj->_64, arg2, arg3, (u32*)&info);
    *x = info.x;
    *y = info.y;
}

// .text:0x80036214 size:0x5C mapped:0x80036214
s32 SlotObjGetKeyValue(SpaniTask* task, s32 id, s32 arg2, s32 arg3) {
    SabInfo info;
    SpaniObj* obj = gSlotTable[task->_14 + id].obj;

    SpaniGetKey(gSpaniBanks[obj->_66].file, obj->_64, arg2, arg3, (u32*)&info);
    return info._1C;
}

// .text:0x80036134 size:0xE0 mapped:0x80036134
void SlotObjMoveToKeyPos(SpaniTask* task, s32 id, s32 arg2, s32 id2) {
    SabInfo info;
    SpaniObj* obj = gSlotTable[task->_14 + id].obj;
    s16 x;
    s16 y;

    SpaniGetKey(gSpaniBanks[obj->_66].file, obj->_64, arg2, obj->_5C >> 16, (u32*)&info);
    x = info.x;
    y = info.y;
    gSlotTable[task->_14 + id2].obj->_48.x = x;
    gSlotTable[task->_14 + id2].obj->_48.y = y;
}

// .text:0x80035F20 size:0x214 mapped:0x80035F20
SabInfo* SpaniFindKey(s32 id, s32 index, u16 frame, s16 sel) {
    s32 i = SpaniFindBank(id);
    u32 k;
    AnimFrame** pp;
    AnimTrack* a;
    AnimFrame* p;
    s32 m;
    SabInfo* info;

    if (i == -1) {
        OSPanic("spani_default.c", 796, "It is a number not registered. \n");
    }
    a = ((AnimTrack**)gSpaniBanks[i].file->tracks)[getActiveAnim(index) + 2];
    k = a->count;
    pp = &a->frames[--k];
    if (sel == -1) {
        AnimFrame* last;
        s32 count;

        last = *pp;
        count = last->count;
        info = &((SabPart*)last)->info[count];
        do {
            count--;
            info--;
        } while (count != 0);
        return &info[frame];
    }
    do {
        p = *pp--;
        m = p->count;
        info = &((SabPart*)p)->info[m];
        do {
            if (k == sel) {
                goto found;
            }
            m--;
            info--;
        } while (m != 0);
    } while (--k != 0);
found:
    if (m != 0) {
        do {
            m--;
            info--;
        } while (m != 0);
    }
    return info;
}

// .text:0x80035EEC size:0x34 mapped:0x80035EEC
void SlotRecClampFrame(u32 frame, s32 index) {
    if (gSlotRecs[index]._5C > (frame << 16)) {
        gSlotRecs[index]._5C = frame << 16;
        gSlotRecs[index]._68 = SPANI_PLAY_MODE_STOP;
    }
}

// .text:0x80035ED0 size:0x1C mapped:0x80035ED0
void SlotRecFree(s32 index) {
    gSlotRecs[index]._54 = 0;
}

// .text:0x80035DD4 size:0xFC mapped:0x80035DD4
s32 SpaniFindBank(s32 id) {
    s32 i;

    for (i = 0; i < SPANI_OBJECT_COUNT; i++) {
        if (id == gSpaniBankIds[i]) {
            return i;
        }
    }
    return -1;
}

// .text:0x80035CA4 size:0x130 mapped:0x80035CA4
void SpaniUnregister(s32 id) {
    s32 i = SpaniFindBank(id);

    if (i != -1) {
        gSpaniBankIds[i] = -1;
        gSpaniBanks[i].data = NULL;
        gSpaniBanks[i].texture = NULL;
        gSpaniBanks[i].file = NULL;
        PSMTXIdentity(gSpaniBanks[i].mtx);
    }
}

// .text:0x80035B50 size:0x154 mapped:0x80035B50
void SpaniFree(s32 id) {
    s32 i = SpaniFindBank(id);

    if (i != -1) {
        gSpaniBankIds[i] = -1;
        HeapFreeLow(gSpaniBanks[i].data);
        gSpaniBanks[i].data = NULL;
        gSpaniBanks[i].texture = NULL;
        gSpaniBanks[i].file = NULL;
        PSMTXIdentity(gSpaniBanks[i].mtx);
    }
}

// .text:0x80035A00 size:0x150 mapped:0x80035A00
void SpaniUnregisterAll(void) {
    s32 i;

    for (i = 0; i < 25; i++) {
        if (i > 1U) {
            SpaniUnregister(i);
        }
    }
}

static inline s8 findFreeSab(void) {
    u8 i = 0;

    do {
        if (gSpaniBanks[i].data == NULL) {
            return i;
        }
    } while (++i < SAB_ENTRY_COUNT);
    return -1;
}

// .text:0x80035838 size:0x1C8 mapped:0x80035838
BOOL SpaniLoad(void* entry, u8 id) {
    u8 done = FALSE;
    u32* file;
    s32 i;

    if (gSpaniLoadState == 2) {
        gSpaniLoadState = 0;
        gSpaniLoadEntry = NULL;
        gSpaniLoadId = -1;
    }
    switch (gSpaniLoadState) {
    case 0:
        gSpaniLoadSlot = findFreeSab();
        if (gSpaniLoadSlot == -1) {
            OSReport(" SabNo = %d not to add  \n", gSpaniLoadSlot);
            OSPanic("spani_default.c", 1114, "gasSpani No Empty \n");
        }
        gSpaniBankIds[gSpaniLoadSlot] = id;
        file = ARAMTransfer(entry, 0, 0, 0);
        gSpaniBanks[gSpaniLoadSlot].data = file;
        gSpaniLoadEntry = entry;
        gSpaniLoadId = id;
        gSpaniLoadState++;
        break;
    case 1:
        if (gDvdSys.transfer.idle == 1) {
            i = gSpaniLoadSlot;
            file = gSpaniBanks[i].data;
            gSpaniBanks[i].texture = (TexFile*)((u8*)file + file[0]);
            gSpaniBanks[i].file = (SabFile*)((u8*)file + file[1]);
            convertTextureHeader(gSpaniBanks[i].texture);
            FixupFileOffsets((struct RelocHeader*)gSpaniBanks[i].file);
            done = TRUE;
            gSpaniLoadState++;
        }
        break;
    }
    return done;
}

// .text:0x80035750 size:0xE8 mapped:0x80035750
void SpaniRegister(SabFile* sab, void* tex, s32 id) {
    s32 i = findFreeSab();

    if (i == -1) {
        OSReport(" SabNo = %d not to add  \n", i);
        OSPanic("spani_default.c", 1180, "gasSpani No Empty \n");
    }
    gSpaniBankIds[i] = id;
    gSpaniBanks[i].data = sab;
    gSpaniBanks[i].texture = tex;
    gSpaniBanks[i].file = sab;
    convertTextureHeader(gSpaniBanks[i].texture);
    FixupFileOffsets((struct RelocHeader*)gSpaniBanks[i].file);
}

// .text:0x800356B8 size:0x98 mapped:0x800356B8
void SlotTableInit(void) {
    s32 i;

    for (i = 0; i < SPANI_OBJECT_COUNT; i++) {
        gSlotRecs[i].parent = NULL;
        gSlotRecs[i].next = NULL;
        gSlotRecs[i].child = NULL;
        gSlotRecs[i]._54 = 0;
        PSMTXIdentity(gSlotRecs[i].mtx);
        gSlotTable[i].obj = NULL;
        gSlotTable[i].task = NULL;
    }
    TextInit();
    gMessageWindow._00 = 0;
}

#ifdef __MWERKS__
#pragma push
#pragma opt_dead_assignments off
#endif

// .text:0x80035168 size:0x550 mapped:0x80035168
void SpaniDrawAll(void) {
    SpaniObj* o;
    s32 i;
    s32 j;
    u32 color;
    MtxPtr depth;
    u16* out;
    Mtx tmp;
    Mtx m;
    SabFile* sab;
    AnimFrame* p;
    AnimTrack* track;
    SabInfo* data;

    if (gPadStates[0].held & 0x1000) {
        if (gPadStates[3].repeat & 1) {
            if (gSpaniDrawEnd > gSpaniDrawStart) {
                gSpaniDrawEnd--;
            }
        } else if ((gPadStates[3].repeat & 2) && gSpaniDrawEnd < SPANI_OBJECT_COUNT) {
            gSpaniDrawEnd++;
        }
        if (gPadStates[3].repeat & 4) {
            if (gSpaniDrawStart > 0) {
                gSpaniDrawStart--;
            }
        } else if ((gPadStates[3].repeat & 8) && gSpaniDrawStart < gSpaniDrawEnd) {
            gSpaniDrawStart++;
        }
    }
    SwapSpriteNestCallback(SlotObjAttachChildren);
    for (i = gSpaniDrawStart, o = &gSlotRecs[i]; i < gSpaniDrawEnd; o++, i++) {
        if (o->_54 == 0) {
            continue;
        }
        if (!(o->_54 & SPANI_FLAG_VISIBLE)) {
            if (o->_54 & SPANI_FLAG_TEXT) {
                TextDrawForSprite((struct TextModel*)o, FALSE);
            }
            continue;
        }
        if (o->parent != NULL && o->_A8 == 0) {
            if (o->_54 & SPANI_FLAG_TEXT) {
                TextDrawForSprite((struct TextModel*)o, FALSE);
            }
            continue;
        }
        SprtSetLayer(o->_67);
        if (o->_70 != 0) {
            SprtSetProjection(lbl_801F8640, GX_PERSPECTIVE);
            depth = lbl_800F78E0;
            SprtOverrideZMode(o->_71);
        } else {
            SprtSetProjection(lbl_801F8680, GX_PERSPECTIVE);
            if (o->_67 == 0x15) {
                depth = lbl_800F7970;
                lbl_803CBBE0 = 256.5f;
                SprtSetZMode(1, 3, 0);
            } else {
                if (o->_67 >= 0xF && o->_67 <= 0x16) {
                    depth = lbl_800F7910;
                    lbl_803CBBE0 = 511.0f;
                } else {
                    depth = lbl_800F7940;
                    lbl_803CBBE0 = 2.0f;
                }
                SprtOverrideZMode(o->_71);
            }
        }
        o->_3C.x = o->_48.x;
        o->_3C.y = o->_48.y;
        o->_3C.z = o->_48.z;
        if (o->_70 != 0) {
            PSMTXScale(o->mtx, -o->_6C, o->_6C, 1.0f);
            PSMTXInverse(GetCameraSnapshot(0)->view, tmp);
            tmp[2][3] = 0.0f;
            tmp[1][3] = 0.0f;
            tmp[0][3] = 0.0f;
            PSMTXConcat(tmp, o->mtx, o->mtx);
            PSMTXTrans(tmp, o->_3C.x, o->_3C.y, o->_3C.z);
            PSMTXConcat(tmp, o->mtx, o->mtx);
            PSMTXConcat(GetCameraSnapshot(0)->view, o->mtx, o->mtx);
            o->_74 = o->color;
        } else {
            if (o->parent == NULL) {
                o->_3C.x -= (s32)(gSpaniBanks[o->_66].file->width / 2U);
                o->_3C.y -= (s32)(gSpaniBanks[o->_66].file->height / 2U);
                o->_74 = o->color;
                PSMTXIdentity(o->_78);
            }
            o->_3C.z = 0.0f;
            PSMTXTrans(o->mtx, o->_3C.x, o->_3C.y, 0.0f);
            PSMTXConcat(o->_78, o->mtx, o->mtx);
        }
        color = o->_74_rgba;
        lbl_803CBBE4 = o->_70;
        for (j = 0; j < 10; j++) {
            if (o->_AC[j] != 0xFFFF) {
                sab = gSpaniBanks[o->_66].file;
                track = ((AnimTrack**)sab->tracks)[o->_64 + 2];
                p = getTrackFrame(track, j);
                data = ((SabPart*)p)->info;
                SpaniSetKeyField(sab, p, (u8*)&o->_AC[j], (u8*)&data->_06 - (u8*)data, sizeof(o->_AC[j]));
            }
        }
        if (o->parent == NULL) {
            PSMTXConcat(depth, o->mtx, m);
        } else {
            PSMTXCopy(o->mtx, m);
        }
        lbl_803CBC9C = o;
        if (!(o->_54 & SPANI_FLAG_TEXT)) {
            o->_69 = DrawSpriteAnim(&o->_5C, gSpaniBanks[o->_66].file, o->_64, m, 0, color, &out, gSpaniBanks[o->_66].texture);
        }
        o->_A8 = 0;
        if (o->_68 == SPANI_PLAY_MODE_FORWARD) {
            switch (o->_69) {
            case 0:
                o->_5C += o->_60;
                break;
            case 1:
                o->_5C = 0;
                break;
            case 2:
            case 3:
                break;
            default:
                o->_5C += o->_60;
                break;
            }
        } else if (o->_68 == SPANI_PLAY_MODE_REVERSE) {
            if (o->_5C > o->_60) {
                o->_5C -= o->_60;
            } else {
                o->_5C = 0;
            }
        }
        if (o->_54 & SPANI_FLAG_TEXT) {
            TextDrawForSprite((struct TextModel*)o, TRUE);
        }
    }
    for (i = 1; i < 9; i++) {
        SprtSetLayer(i);
        SprtOverrideZMode(0);
        DrawTextOnCondition(i);
    }
    SprtSetLayer(2);
}

#ifdef __MWERKS__
#pragma pop
#endif

// .text:0x80034F50 size:0x218 mapped:0x80034F50
SpaniObj* SlotObjCreate(SpaniDesc* desc) {
    s32 i;
    s32 j;
    SpaniObj* o;

    for (i = 0; i < SPANI_OBJECT_COUNT; i++) {
        if (gSlotRecs[i]._54 == 0) {
            for (j = 0; j < SPANI_OBJECT_COUNT; j++) {
                if (desc->_14 == gSpaniBankIds[j]) {
                    break;
                }
            }
            o = &gSlotRecs[i];
            o->_54 = SPANI_FLAG_IN_USE;
            if (desc->_00 == SPANI_DESC_KIND_TEXT) {
                o->_54 |= SPANI_FLAG_TEXT;
            }
            o->color = desc->color;
            o->_74 = desc->color;
            o->_64 = desc->_02;
            o->_67 = desc->_11;
            o->_66 = j;
            o->_48.x = desc->x;
            o->_48.y = desc->y;
            o->_48.z = 0.0f;
            o->_6C = desc->_18;
            o->_70 = desc->_1C;
            o->next = NULL;
            o->child = NULL;
            o->_72 = desc->_1E;
            o->_71 = desc->_1D;
            if (desc->_10 == SPANI_DESC_PLAY_HIDDEN_STOP) {
                o->_68 = SPANI_PLAY_MODE_STOP;
            } else if (desc->_10 == SPANI_DESC_PLAY_HIDDEN_FORWARD) {
                o->_68 = SPANI_PLAY_MODE_FORWARD;
            } else {
                o->_68 = desc->_10;
                o->_54 |= SPANI_FLAG_VISIBLE;
            }
            o->_5C = 0;
            o->_60 = 0x10000;
            o->_A8 = 0;
            PSMTXIdentity(o->mtx);
            return o;
        }
    }
    return NULL;
}

// .text:0x80034E20 size:0x130 mapped:0x80034E20
void SlotTaskCreate(SpaniTask* task, SpaniDesc* desc) {
    SpaniSlot* base;
    s32 n = 0;
    s32 i;
    SpaniDesc* current;
    s32 j;
    SpaniObj* o;

    for (i = 0; i < SPANI_OBJECT_COUNT; i++) {
        if (gSlotTable[i].obj == NULL) {
            task->_14 = i;
            base = &gSlotTable[i];
            base->task = task;
            break;
        }
    }
    current = desc;
    for (;; current++, n++) {
        s32 slot = n + i;

        if (current->_00 == SPANI_DESC_KIND_END) {
            break;
        }
        gSlotTable[slot].obj = SlotObjCreate(current);
        o = gSlotTable[slot].obj;
        if (current->_12 == 0xFF || n == 0) {
            o->parent = NULL;
        } else {
            o->parent = base[current->_12].obj;
            o->next = o->parent->child;
            o->parent->child = o;
        }
        for (j = 0; j < 10; j++) {
            o->_AC[j] = 0xFFFF;
        }
    }
    task->_16 = n;
}

// .text:0x80034CEC size:0x134 mapped:0x80034CEC
void SlotTaskRelease(SpaniTask* task) {
    SpaniObj* o;
    s32 first = task->_14;
    s32 i;
    s32 j;

    for (i = 0; i < task->_16; i++) {
        o = gSlotTable[first + i].obj;
        if (o != NULL) {
            o->_54 = 0;
        }
    }
    for (j = first, i += first; i < SPANI_OBJECT_COUNT; i++, j++) {
        gSlotTable[j].obj = gSlotTable[i].obj;
        gSlotTable[j].task = gSlotTable[i].task;
        if (gSlotTable[j].task != NULL) {
            gSlotTable[j].task->_14 = j;
        }
    }
    for (; j < SPANI_OBJECT_COUNT; j++) {
        gSlotTable[j].obj = NULL;
        gSlotTable[j].task = NULL;
    }
}

// .text:0x80034BCC size:0x120 mapped:0x80034BCC
s32 SlotObjAttachChildren(SpriteBuffer* hook) {
    SpaniObj* o;

    for (o = lbl_803CBC9C->child; o != NULL; o = o->next) {
        if (o->parent->_64 == hook->nest->index && o->_72 == hook->nest->layer) {
            PSMTXCopy(hook->mtx, o->_78);
            o->_74.r = hook->rgba[0] * o->color.r / 255;
            o->_74.g = hook->rgba[1] * o->color.g / 255;
            o->_74.b = hook->rgba[2] * o->color.b / 255;
            o->_74.a = hook->rgba[3] * o->color.a / 255;
            o->_A8 = 1;
        }
    }
    return 0;
}
