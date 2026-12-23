#include "static/model.h"
#include "static/aram_queue.h"
#include "static/character_stats.h"
#include "static/lineup.h"
#include "static/scene.h"
#include "static/model_work.h"
#include "static/UnknownHomes_Static.h"
#include "static/character.h"
#include "string.h"
#include "math.h"
#include "Dolphin/os.h"
#include "C3/control.h"
#include "C3/geoPalette.h"
#include "C3/anim.h"
#include "C3/actor.h"
#include "C3/skinning.h"
#include "C3/shadow.h"
#include "Dolphin/gx.h"
#include "static/sound_system.h"
#include "static/mcard_tasks.h"
#include "static/anim.h"
#include "static/load_queue.h"
#include "static/stadium_lights.h"
#include "static/dvd_work.h"
#include "static/cameras.h"
#include "static/particle.h"
#include "static/character_effects.h"

static inline BOOL loadBenchAnim(void);

typedef struct _VecXYZ {
    f32 x, y, z;
} VecXYZ;

// STRUCTS BEGIN
typedef struct AramEntry {
    /* 0x0000 */ u32 _00;
    /* 0x0004 */ u32 size;
    /* 0x0008 */ u32 _08;
    /* 0x000C */ u32 _0C;
} AramEntry; // size: 0x10

typedef struct JointPair {
    /* 0x0000 */ u16 a;
    /* 0x0002 */ u16 b;
} JointPair; // size: 0x4

typedef struct ModelJoint {
    /* 0x0000 */ u8 _0000[0xEC - 0x0];
    /* 0x00EC */ MtxPtr mtx;
} ModelJoint; // size: 0xF0

typedef struct ModelData {
    /* 0x0000 */ u8 _0000[0x18 - 0x0];
    /* 0x0018 */ ModelJoint** joints;
} ModelData; // size: 0x1C

typedef struct ModelHandle {
    /* 0x0000 */ ModelData* data;
} ModelHandle; // size: 0x4

typedef struct ModelLink {
    /* 0x0000 */ u8 _0000[0x70 - 0x0];
    /* 0x0070 */ void* _70;
} ModelLink; // size: 0x74

typedef struct ModelTaskSub {
    /* 0x0000 */ u8 _0000[0x10 - 0x0];
    /* 0x0010 */ s16 _10;
    /* 0x0012 */ u8 _0012[0x14 - 0x12];
} ModelTaskSub; // size: 0x14

typedef struct ModelTask {
    /* 0x0000 */ u8 _0000[0xC - 0x0];
    /* 0x000C */ ModelTaskSub* _0C;
    /* 0x0010 */ u8 _0010[0x14 - 0x10];
    /* 0x0014 */ s8 _14;
    /* 0x0015 */ u8 _0015[0x18 - 0x15];
} ModelTask; // size: 0x18

typedef struct ModelLoadReq {
    /* 0x0000 */ u8 _0000[0xC - 0x0];
    /* 0x000C */ ModelTaskSub* _0C;
    /* 0x0010 */ u8 _0010[0x14 - 0x10];
    /* 0x0014 */ u8 _14;
    /* 0x0015 */ u8 _15;
    /* 0x0016 */ u8 _16;
    /* 0x0017 */ u8 _17;
    /* 0x0018 */ u8 _18;
    /* 0x0019 */ u8 _19;
    /* 0x001A */ s8 _1A;
    /* 0x001B */ u8 _1B;
    /* 0x001C */ u8 _1C;
    /* 0x001D */ u8 _1D;
    /* 0x001E */ u8 _001E[0x20 - 0x1E];
} ModelLoadReq; // size: 0x20

extern u8 gFrameBufferIndex;
void DOSetLight(void*);
extern ModelLoadReq* gCurrentTask;
void ACTApplySkin(ModelNode* node);
void LITAlloc(LITObj** light);
void LITInitAttn(LITObj* light, f32 a0, f32 a1, f32 a2, f32 k0, f32 k1, f32 k2);
void LITInitPos(LITObj* light, f32 x, f32 y, f32 z);
void LITInitColor(LITObj* light, GXColor color);
void LITClearAmbientOverride(void);
void ModelUpdateBowserJrBones(ModelActor* actor, ModelSlot* slot);
void ModelUpdateGoombaParts(ModelActor* actor);
#ifdef __MWERKS__
void ModelUpdatePeteyMontyParts(ModelActor* actor, ModelSlot* slot); // passes an argument the function ignores
#else
void ModelUpdatePeteyMontyParts(ModelActor* actor);
#define ModelUpdatePeteyMontyParts(actor, slot) ModelUpdatePeteyMontyParts(actor)
#endif
void ApplyMotionFadeAlpha(ModelActor* actor, ModelSlot* slot);
struct DODisplayObj* ACTSetBoneGeo(ModelNode* node, u16 joint, ModelNode* src, u16 bone);
ModelTable* ActorObjectInitTable(u16 count);
void ActorObjectCreate(ModelTable* table, u16 slot, u16 id, ActorLayout* layout, ANIMBank* bank, sHdr* skin);
void convertTextureHeader(void* tex);
void LITInitDir(LITObj* light, f32 nx, f32 ny, f32 nz);
void LITXForm(LITObj* light, Mtx view);
void minigamesGXStuff(void);
void ActorObjectDrawAll(ModelTable* table, MtxPtr view);
void ActorObjectDraw(ModelSlot* slot, MtxPtr view);
void DOSetTevHook(void* callback);
void DOClearTevHook(void);
void LoadActorLayout(void* layout);
void convertGeometryAndSknHeader(void* geo, void* skn);
void haveActLayoutPointToGeoHeader(void* layout, void* geo);
void GEOSetTexPalette(void* geo, void* tex);
void SmallActorSlotInit(ModelTable* group, u16 slot, s16 id, void* layout);
void ACTSetAnimTime(ModelNode* node, f32 time);
void ACTSetAnimSpeed(ModelNode* node, f32 speed);
void ACTSetAnimFlag(ModelNode* node, u8 arg1);
void ACTSetBoneMirrorTable(ModelNode* node, u16* arg1);
void ActorObjectUpdateBones(ModelSlot* slot);
u8 ACTCullTest(s32 idx, ModelNode* node, Mtx m);
void LITSetAmbientOverride(s32 id, GXColor color);
void ActorObjectSetDrawArgs(ModelSlot* slot, u8 count, ...);
void ACTTransformByBoneMtx(ModelNode* node, u16 joint, Vec* out);
void ACTGetBonePosition(ModelNode* node, u16 joint, Vec* out);
void ActorSlotInit(ModelSlot* slot, s32 id, u16 idx, void* layout, void* anim, void* skn);
void ACTAppendBoneToDrawList(ModelNode* node, u16 joint);
void ACTSetBoneFlags(ModelNode* node, u16 joint, s32 arg2);
void ACTSetCullBone(ModelNode* node, u16 joint);
void ACTSetAnimBlendRate(ModelNode* node, f32 weight);
#ifdef __MWERKS__
f32 ACTGetBoneAnimTimeLeft(ModelNode* node, u16 joint, ModelTable* table); // passes an argument the function ignores
#else
f32 ACTGetBoneAnimTimeLeft(ModelNode* node, u16 joint);
#define ACTGetBoneAnimTimeLeft(node, joint, table) ACTGetBoneAnimTimeLeft(node, joint)
#endif
#ifdef __MWERKS__
f32 ACTGetAnimTime(ModelNode* node, ModelTable* table); // passes an argument the function ignores
#else
f32 ACTGetAnimTime(ModelNode* node);
#define ACTGetAnimTime(node, table) ACTGetAnimTime(node)
#endif
void AllocActorBuffers(s32 count);
ModelTable* AllocSmallActorBuffers(void);
void DOSetLightMapHook(s32 arg0);
void ACTGetBoneMtx(Actor* actor, u16 boneIndex, Mtx m);
void ActorObjectUpdateAll(ModelTable* table, MtxPtr view);
s32 InstallBoneCallback(ModelActor* actor, ModelSlot* slot);
s32 InstallObjectUpdateCallback(ModelActor* actor, ModelSlot* slot);
s32 ModelHideBowserJrAltBone(ModelActor* actor, ModelSlot* slot);
s32 BoneInstallFlipCallback(ModelActor* actor, ModelSlot* slot);
s32 ModelBindCharExtraParts(ModelActor* actor, ModelSlot* slot);
s32 BoneCallbackNone(ModelActor* actor, ModelSlot* slot);
void* StartFadeTask(ModelActor* actor, ModelSlot* slot);
s32 SetShyGuyBoneFlips(ModelActor* actor, ModelSlot* slot);

extern AramEntry lbl_800F1D78[];
extern AramEntry lbl_800F71D8[];
extern AramEntry lbl_800F5D98[];

ModelSub2C lbl_80118220[13];

// MWCC emits these uninitialized globals in reverse declaration order.
u8 lbl_803CBC3C[4];
u8 lbl_803CBC34[8];
void** lbl_803CBC30;
u8 lbl_803CBC2C;
s32 lbl_803CBC28;
void* lbl_803CBC24;
ModelPose* lbl_803CBC20;
ModelSub2C* lbl_803CBC1C;
ModelActor* lbl_803CBC18;
u8 lbl_803CBC15;
u8 lbl_803CBC14;
ModelSub2C* lbl_803CBC10;
u8 lbl_803CBC0C;
void* lbl_803CBC08;
u8 lbl_803CBC04;
void* lbl_803CBC00;
u8 lbl_803CBBFD;
u8 lbl_803CBBFC;
u8 lbl_803CBBFB;
u8 lbl_803CBBFA;
u8 lbl_803CBBF9;
u8 lbl_803CBBF8;
void (*lbl_803CBBF4)(void);
u32 lbl_803CBBF0;

AramEntry* lbl_803CB790 = lbl_800F1D78;
AramEntry* lbl_803CB794 = lbl_800F71D8;
JointPair lbl_803CB798[2] = { { 0x4A, 0x4B }, { 0xFFFF, 0 } };
JointPair lbl_803CB7A0[2] = { { 0x2F, 0x34 }, { 0xFFFF, 0 } };
AramEntry* lbl_803CB7A8 = lbl_800F5D98;
void (*gModelFrameCallbacks[2])(MtxPtr view, s32, u32) = { 0 };
u8 lbl_803CB7B4[8] = { 0x13, 0x19, 0x14, 0x1A, 0x4A, 0x4B, 0x3C, 0x3D };
f32 lbl_803CB7BC = 2.0f;
u8 lbl_803CB7C0 = 0x20;
u8 lbl_803CB7C1 = 0xFF;
u8 lbl_803CB7C2 = 1;
u8 lbl_803CB7C4[4] = { 0, 1, 2, 3 };

static u8 lbl_800EE800[0x110] = {
    0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01,
    0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01,
    0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01,
    0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x00, 0x00, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01,
    0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01,
    0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01,
    0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01,
    0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01,
    0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01,
    0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01,
    0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01,
    0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01,
    0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01,
    0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01,
    0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01,
    0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01,
    0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01,
};
AramEntry lbl_800EE910[2] = {
    { 0x0000040B, 0x40093FF8, 0x0E581000, 0x0005F484 },
    { 0x0000040B, 0x40095BB8, 0x0E5E0800, 0x0006053C },
};
u32 lbl_800EE930[4] = {
    0x0000040B, 0x40001640, 0x08EB4800, 0x00000C38,
};
u32 lbl_800EE940[8] = {
    0x0000040B, 0x400B2D00, 0x08EB5800, 0x0006A948, 0x00000000, 0x00000686, 0x08F20800, 0x00000688,
};
static JointPair lbl_800EE960[14] = {
    0x0016, 0x0010, 0x0017, 0x0011, 0x0018, 0x0012, 0x0019, 0x0013, 0x001A, 0x0014, 0x001B, 0x0015,
    0x0020, 0x001C, 0x0021, 0x001D, 0x0022, 0x001E, 0x0023, 0x001F, 0x0026, 0x0025, 0x0028, 0x0027,
    0x003D, 0x003C, 0xFFFF, 0x0000,
};
static JointPair lbl_800EE998[6] = {
    0x002F, 0x0034, 0x0030, 0x0035, 0x0031, 0x0036, 0x0032, 0x0037, 0x0033, 0x0038, 0xFFFF, 0x0000,
};
static JointPair lbl_800EE9B0[7] = {
    0x0041, 0x0047, 0x0042, 0x0048, 0x0043, 0x0049, 0x0044, 0x004A, 0x0045, 0x004B, 0x0046, 0x004C,
    0xFFFF, 0x0000,
};
u16 lbl_800EE9CC[70] = {
    0x0000, 0x0001, 0x0002, 0x0003, 0x0004, 0x0005, 0x0006, 0x0007, 0x0008, 0x0009, 0x000E, 0x000F,
    0x000D, 0x000C, 0x000B, 0x000A, 0x0016, 0x0017, 0x0018, 0x0019, 0x001A, 0x001B, 0x0010, 0x0011,
    0x0012, 0x0013, 0x0014, 0x0015, 0x0020, 0x0021, 0x0022, 0x0023, 0x001C, 0x001D, 0x001E, 0x001F,
    0x0024, 0x0026, 0x0025, 0x0028, 0x0027, 0x0029, 0x002A, 0x002B, 0x002C, 0x002D, 0x002E, 0x002F,
    0x0030, 0x0031, 0x0032, 0x0033, 0x0034, 0x0035, 0x0036, 0x0037, 0x0038, 0x0039, 0x003A, 0x003B,
    0x003D, 0x003C, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
};
u8 lbl_800EEA58[0x54] = {
    0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x00, 0x0E,
    0x0F, 0x10, 0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0x17, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x01, 0x00, 0x00, 0x00, 0x01, 0x01, 0x01, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x01, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x01, 0x01, 0x00, 0x00,
};
s16 lbl_800EEAAC[54] = {
    0x0000, 0x0006, 0x000C, 0x0012, 0x0018, 0x001E, 0x0024, 0x002A, 0x0030, 0x0036, 0x003C, 0x0042,
    0x0048, 0x004E, 0x0054, 0x005A, 0x0060, 0x0066, 0x006C, 0x0072, 0x0078, 0x007E, 0x0084, 0x008A,
    0x0090, 0x0096, 0x009C, 0x00A2, 0x00A8, 0x00AE, 0x00B4, 0x00BA, 0x00C0, 0x00C6, 0x00CC, 0x00D2,
    0x00D8, 0x00DE, 0x00E4, 0x00EA, 0x00F0, 0x00F6, 0x00FC, 0x0102, 0x0108, 0x010E, 0x0114, 0x011A,
    0x0120, 0x0126, 0x012C, 0x0132, 0x0138, 0x013E,
};
s16 lbl_800EEB18[54] = {
    0x0000, 0x0001, 0x0002, 0x0003, 0x0004, 0x0005, 0x0006, 0x0007, 0x0008, 0x0009, 0x000A, 0x000B,
    0x000C, 0x000D, 0xFFFF, 0x000E, 0xFFFF, 0x000F, 0x0010, 0x0011, 0x0012, 0x0013, 0x0013, 0x0013,
    0x0014, 0x0014, 0x0014, 0x0015, 0x0016, 0x000D, 0x000D, 0x000D, 0x000D, 0x0017, 0x0017, 0x0017,
    0x0017, 0xFFFF, 0xFFFF, 0x0019, 0x001A, 0x001B, 0x000C, 0x0012, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF,
    0x001C, 0x001C, 0x001C, 0x001C, 0x0015, 0x0015,
};

static inline int getActorJoint(ModelActor* actor, int i) {
    if (actor != NULL) {
        return actor->joints[i];
    }
    return 0xFFFF;
}

static inline Vec setSlotJoints(u16 slot, u16 a, u16 b) {
    Vec v;
    ModelTable* table = gModelSystem._0060;
    ModelNode* node = table->slots[slot].node;

    ACTGetBonePosition(node, node->joint, &v);
    table->slots[slot]._64 = a;
    table->slots[slot]._66 = b;
    return v;
}

// .text:0x8001FDD4 size:0x2C
void ActorEntryApplyLight(ModelSlot* slot) {
    if (slot->lights[0] != NULL) {
        DOSetLight(slot->lights[0]);
    }
}

// .text:0x8001FC4C size:0x188
void ModelBuildBoneMirror(ModelActor* actor) {
    JointPair* list;
    JointPair* pairs;
    s32 i;
    u16 a;
    u16 b;

    for (i = 0; i < 120; i++) {
        actor->_72[i] = i;
    }
    i = 0;
    do {
        a = actor->joints[lbl_800EE960[i].a];
        b = actor->joints[lbl_800EE960[i].b];
        if (a != 0xFFFF && b != 0xFFFF) {
            actor->_72[a] = b;
            actor->_72[b] = a;
        }
    } while (lbl_800EE960[++i].a != 0xFFFF);
    switch (actor->_252) {
    case CHAR_ID_PARATROOPA_RED:
    case CHAR_ID_PARATROOPA_GREEN:
        list = lbl_803CB798;
        break;
    case CHAR_ID_PARAGOOMBA:
        list = lbl_800EE998;
        break;
    case CHAR_ID_BIRDO:
        list = lbl_803CB7A0;
        break;
    case CHAR_ID_SHYGUY_RED:
    case CHAR_ID_SHYGUY_BLUE:
    case CHAR_ID_SHYGUY_YELLOW:
    case CHAR_ID_SHYGUY_GREEN:
    case CHAR_ID_SHYGUY_BLACK:
        list = lbl_800EE9B0;
        break;
    default:
        list = NULL;
        break;
    }
    if (list != NULL) {
        u16 a;
        u16 b;

        for (pairs = list; pairs->a != 0xFFFF; pairs++) {
            a = actor->joints[pairs->a];
            b = actor->joints[pairs->b];
            if (a != 0xFFFF && b != 0xFFFF) {
                actor->_72[a] = b;
                actor->_72[b] = a;
            }
        }
    }
}

static inline void setSlotAnimation(ModelSlot* slot, ANIMBank* bank, u16 seq, f32 speed) {
    slot->anim = bank;
    slot->seqNum = seq;
    slot->time = 0.0f;
    slot->_58 = 1;
    slot->_5A = slot->_59 = bank != NULL;
    slot->_60 = speed;
}

// .text:0x8001F8A4 size:0x3A8
void ModelBuildSharedProps(void) {
    void* geo;
    void* tex;
    int i;
    int idx;
    void* layout;
    ModelSlot* slot;
    u8 type;

    for (i = 0; i < 24; i++) {
        idx = i * 3;
        layout = gModelSystem.files[idx + 0];
        geo = gModelSystem.files[idx + 1];
        tex = gModelSystem.files[idx + 2];
        LoadActorLayout(layout);
        convertGeometryAndSknHeader(geo, NULL);
        haveActLayoutPointToGeoHeader(layout, geo);
        // Models 10 and 11 share a texture header.
        if (i == 11) {
            tex = gModelSystem.files[32];
        } else {
            convertTextureHeader(tex);
        }
        GEOSetTexPalette(geo, tex);
    }
    ANIMGet(gModelSystem.files[72]);
    AnimHdr_Relocate(gModelSystem.files[76]);
    gModelSystem.anim0.hdr = gModelSystem.files[77];
    AnimInst_Init(gModelSystem.files[76], &gModelSystem.anim0);
    AnimInst_SetClip(&gModelSystem.anim0, 0, 0);
    AnimHdr_Relocate(gModelSystem.files[78]);
    gModelSystem.anim1.hdr = gModelSystem.files[79];
    AnimInst_Init(gModelSystem.files[78], &gModelSystem.anim1);
    AnimInst_SetClip(&gModelSystem.anim1, 0, 0);

    // The 25 slots use 24 models. Slots 0 and 14 share the first model.
    gModelSystem._0064 = ActorObjectInitTable(25);
    for (i = 0; i < 25; i++) {
        idx = lbl_800EEA58[i] * 3;
        layout = gModelSystem.files[idx];
        if (lbl_800EEA58[i] < 16) {
            ActorObjectCreate(gModelSystem._0064, i, i, layout, NULL, NULL);
        } else {
            ActorObjectCreate(gModelSystem._0064, i, i, layout, gModelSystem.files[72], NULL);
            slot = &gModelSystem._0064->slots[i];
            setSlotAnimation(slot, slot->anim, 0, 0.0f);
            ACTSetAnimation((Actor*)slot->node, slot->anim, NULL, slot->seqNum, 0.0f, slot->_60);
            ACTSetAnimFlag(slot->node, 0);
        }
        type = lbl_800EEA58[i];
        if (type == 0 || type == 4 || (u8)(type - 7) <= 3 || (u8)(type - 12) <= 6 || type == 19) {
            ActorObjectSetDrawArgs(&gModelSystem._0064->slots[i], 4, gModelSystem.lights[0], gModelSystem.lights[1],
                        gModelSystem.lights[2], gModelSystem.lights[3]);
        } else {
            ActorObjectSetDrawArgs(&gModelSystem._0064->slots[i], 0, 0, 0, 0);
        }
        CTRLSetTranslation(&gModelSystem._0064->slots[i].ctrl, 0.0f, 0.0f, 0.0f);
        CTRLSetRotation(&gModelSystem._0064->slots[i].ctrl, 0.0f, 0.0f, 0.0f);
        if (i == 5) {
            AnimHdr_Bind(gModelSystem.anim0.file, (struct Model*)&gModelSystem._0064->slots[i]);
        } else if (i == 6) {
            AnimHdr_Bind(gModelSystem.anim1.file, (struct Model*)&gModelSystem._0064->slots[i]);
        }
    }

    gModelSystem._2D90 = _OSAllocFromHeap(32, 25 * sizeof(ModelEntry28));
    for (i = 0; i < 25; i++) {
        gModelSystem._2D90[i]._04 = 0.0f;
        gModelSystem._2D90[i]._08 = 0.0f;
        gModelSystem._2D90[i]._0C = 0.0f;
        gModelSystem._2D90[i]._10 = 0.0f;
        gModelSystem._2D90[i]._14 = 0.0f;
        gModelSystem._2D90[i]._18 = 0.0f;
        gModelSystem._2D90[i]._26 = 0;
        gModelSystem._2D90[i].cb = NULL;
    }
}

// .text:0x8001F5E8 size:0x2BC
void ModelBuildMinigameProps(void) {
    void* layout;
    void* geo;
    void* tex;
    s32 count;
    int i;
    void** files;
    s32 j;

    gModelSystem._3078 = 30;
    count = gModelSystem._3078;
    files = gModelSystem._2DA0;
    for (i = 0; i < ARRAY_SIZE(gModelSystem._2DA0); i++) {
        files[i] = (u8*)gModelSystem._2D9C + gModelSystem._2D9C[i];
    }
    // Each model uses one layout, geometry and texture triplet.
    for (i = 0; i < ARRAY_SIZE(gModelSystem._2DA0) / 3; i++) {
        layout = files[i * 3 + 0];
        geo = files[i * 3 + 1];
        tex = files[i * 3 + 2];
        LoadActorLayout(layout);
        convertGeometryAndSknHeader(geo, NULL);
        haveActLayoutPointToGeoHeader(layout, geo);
        convertTextureHeader(tex);
        GEOSetTexPalette(geo, tex);
    }
    gModelSystem._0068 = ActorObjectInitTable(30);
    for (i = 0; i < 30; i++) {
        ActorObjectCreate(gModelSystem._0068, i, i, files[0], NULL, NULL);
        ActorObjectSetDrawArgs(&gModelSystem._0068->slots[i], 4, gModelSystem.lights[0], gModelSystem.lights[1],
                    gModelSystem.lights[2], gModelSystem.lights[3]);
        CTRLSetTranslation(&gModelSystem._0068->slots[i].ctrl, 0.0f, 0.0f, 0.0f);
        CTRLSetRotation(&gModelSystem._0068->slots[i].ctrl, 0.0f, 0.0f, 0.0f);
    }
    gModelSystem._2D94 = _OSAllocFromHeap(32, count * sizeof(ModelEntry28));
    for (j = 0; j < count; j++) {
        gModelSystem._2D94[j]._04 = 0.0f;
        gModelSystem._2D94[j]._08 = 0.0f;
        gModelSystem._2D94[j]._0C = 0.0f;
        gModelSystem._2D94[j]._10 = 0.0f;
        gModelSystem._2D94[j]._14 = 0.0f;
        gModelSystem._2D94[j]._18 = 0.0f;
        gModelSystem._2D94[j]._26 = 0;
        gModelSystem._2D94[j].cb = NULL;
    }
}

// .text:0x8001F4C0 size:0x128
void ModelResetSceneActors(void) {
    int i;

    for (i = 0; i < 13; i++) {
        ModelActor* a = &gModelSystem.actorData[i];
        a->_25C = 0;
        a->_25D = 0;
        a->_4C = 0.5f;
        a->_60 = 0;
        a->_62 = 0;
        a->_64 = 0;
        a->_6A = 0;
        a->_25E = 1;
        a->_268 = 0;
        a->_273 = 0;
        a->_274 = 0;
        a->_278 = 0;
        a->_5C = 0;
        a->pos.x = 0.0f;
        a->pos.y = 0.0f;
        a->pos.z = 0.0f;
        a->_40.x = 0.0f;
        a->_40.y = 0.0f;
        a->_40.z = 0.0f;
        a->_70 = -1;
    }
    for (i = 0; i < 13; i++) {
        if (gModelSystem.actors[i] != NULL) {
            gModelSystem.actors[i]->_25C = 1;
        }
    }
    for (i = 0; i < 25; i++) {
        gModelSystem._2D90[i]._26 = 0;
        gModelSystem._2D90[i]._04 = 0.0f;
        gModelSystem._2D90[i]._08 = 0.0f;
        gModelSystem._2D90[i]._0C = 0.0f;
        gModelSystem._2D90[i]._10 = 0.0f;
        gModelSystem._2D90[i]._14 = 0.0f;
        gModelSystem._2D90[i]._18 = 0.0f;
    }
    gModelSystem._3078 = 0;
}

// .text:0x8001F228 size:0x298
void ModelSystemReset(void) {
    s32 i;
    s32 j;
    int k;

    gModelSystem._307A = 0;
    gModelSystem._04 = NULL;
    gModelSystem._08 = NULL;
    for (i = 0; i < 21; i++) {
        gModelSystem._0C[i] = NULL;
    }
    gModelSystem._0060 = NULL;
    gModelSystem._0064 = NULL;
    gModelSystem._0068 = NULL;
    gModelSystem._006C = NULL;
    gModelSystem._70 = 0;
    for (i = 0; i < 13; i++) {
        gModelSystem.actorData[i]._25C = 0;
        gModelSystem.actors[i] = NULL;
    }
    gModelSystem.files = NULL;
    gModelSystem._2C88 = NULL;
    gModelSystem._2C8C = NULL;
    // The four spans start five pointers apart and overlap inside rowPtrs.
    for (j = 0; j < 16; j++) {
        gModelSystem.bufs[j] = NULL;
        for (k = 0; k < 4; k++) {
            void** row = &gModelSystem.rowPtrs[k * 5];
            row[j] = NULL;
        }
    }
    for (j = 0; j < 13; j++) {
        gModelSystem._2D6A[j] = -1;
    }
    gModelSystem._2D90 = NULL;
    gModelSystem._2D94 = NULL;
    gModelSystem._2D98 = NULL;
    gModelSystem._2D9C = NULL;
    gModelSystem._307C = 0;
    gModelSystem._3085 = 0;
    gModelSystem._308C = NULL;
    gModelSystem._3087 = 0;
    gModelSystem._3086 = 0;
    DrawShadows(0);
}

// .text:0x8001F16C size:0xBC
void ModelRenderEnabledSlots(void) {
    struct {
        int i;
        ModelTable* table;
    } cursor;
    ModelSlot* slot;

    if (gModelSystem._307A != 0 && gModelSystem._307A != 3) {
        cursor.i = 0;
        cursor.table = gModelSystem._0060;
        for (; cursor.i < cursor.table->count; cursor.i++) {
            if (gModelSystem.actors[cursor.i] != NULL) {
                slot = &gModelSystem._0060->slots[gModelSystem.actors[cursor.i]->_255];
                if (slot->node != NULL && slot->_6C != 0) {
                    ACTApplySkin(slot->node);
                }
            }
        }
    }
}

static inline void drawSceneCallback(s32 cam, s32 pass) {
    if (gModelFrameCallbacks[!gFrameBufferIndex] != NULL) {
        gModelFrameCallbacks[!gFrameBufferIndex](GetCameraSnapshot(cam)->view, pass, 1);
    }
}

static inline void drawSceneCallbackLast(s32 cam) {
    if (gModelFrameCallbacks[!gFrameBufferIndex] != NULL) {
        gModelFrameCallbacks[!gFrameBufferIndex](GetCameraSnapshot(cam)->view, 1, 1);
        gModelFrameCallbacks[!gFrameBufferIndex] = NULL;
    }
}

static inline void drawExtraModels(void) {
    u16 i;
    ModelSlot* slot;

    GXSetZMode(GX_TRUE, GX_LEQUAL, GX_TRUE);
    GXSetCullMode(GX_CULL_BACK);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
    for (i = 0; i < gModelSystem._0068->count; i++) {
        slot = &gModelSystem._0068->slots[i];
        if (slot->node != NULL && gModelSystem._0068->slots[i]._6C != 0) {
            if (gModelSystem._2D94[i].cb != NULL) {
                gModelSystem._2D94[i].cb(i);
            }
            ActorObjectDraw(slot, GetCameraSnapshot(0)->view);
        }
    }
}

static inline void drawMinigameOverlay(void) {
    ParticleSetView(GetCameraSnapshot(GetCurrentCamera())->view);
    minigamesGXStuff();
}

static inline void updateSceneLights(void) {
    Vec dir;
    LightPos* light;
    int j;

    light = lbl_80367318;
    if (gModelSystem._3085 != 0) {
        LITSetAmbientOverride(lbl_800F7478[g_d_GameSettings._54].ambient.a != 0, lbl_800F7478[g_d_GameSettings._54].ambient);
        for (j = 0; j < 4; j++) {
            LITInitAttn(gModelSystem.lights[j], 1.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f);
            LITInitPos(gModelSystem.lights[j], light[j].pos.x, light[j].pos.y, light[j].pos.z);
            LITInitColor(gModelSystem.lights[j], light[j].color);
            dir.x = light[j].pos.x;
            dir.y = light[j].pos.y;
            dir.z = light[j].pos.z;
            PSVECNormalize(&dir, &dir);
            LITInitDir(gModelSystem.lights[j], dir.x, dir.y, dir.z);
            LITXForm(gModelSystem.lights[j], GetCameraSnapshot(0)->view);
        }
    }
}

// .text:0x8001E784 size:0x9E8
void ModelDrawAllViews(void) {
    s32 i;

    GXSetCurrentGXThread();
    if (gModelSystem._307A != 0) {
        updateSceneLights();
        i = GetNumScreenViews() - 1;
        do {
            SetCurrentCamera(i);
            if (gModelSystem._307A == 3) {
                drawSceneCallback(i, 0);
                drawSceneCallbackLast(i);
                if (gModelSystem._3078 != 0) {
                    drawExtraModels();
                }
                if (gModelSystem._307E != 0) {
                    drawMinigameOverlay();
                }
            } else if (gModelSystem._307A == 5) {
                DrawSlotViewsCopy();
            } else if (gModelSystem._307A == 2) {
                GXSetZCompLoc(GX_FALSE);
                ModelDrawEntry(gModelSystem._0060, i, GetCameraSnapshot(i)->view);
            } else if (gModelSystem._307A == 4) {
                ModelDrawEntry(gModelSystem._0060, i, GetCameraSnapshot(i)->view);
                if (gModelSystem._3078 != 0) {
                    drawExtraModels();
                }
                drawMinigameOverlay();
            } else if (gModelSystem._307A != 0) {
                drawSceneCallback(i, 0);
                if (gModelSystem._307C != 0) {
                    ModelDrawEntry(gModelSystem._0060, i, GetCameraSnapshot(i)->view);
                    ActorObjectDrawAll(gModelSystem._0064, GetCameraSnapshot(i)->view);
                    if (gModelSystem._3078 != 0) {
                        drawExtraModels();
                    }
                    if (gModelSystem._3074 != NULL) {
                        gModelSystem._3074(GetCameraSnapshot(i)->view);
                        gModelSystem._3074 = NULL;
                    }
                }
                drawSceneCallbackLast(i);
                if (gModelSystem._307E != 0) {
                    drawMinigameOverlay();
                }
            }
        } while (i-- != 0);
        GXSetScissor(0, 0, 640, 448);
    } else {
        if (gModelSystem._3088 != 0 && gModelSystem._307E != 0) {
            drawSceneCallback(0, 0);
            drawSceneCallbackLast(0);
        }
        drawMinigameOverlay();
    }
}

// .text:0x8001E488 size:0x2FC
void DrawSlotViewsCopy(void) {
    Mtx44 proj;
    ModelActor* actor;
    ModelSlot* slot;
    f32 x;
    f32 y;
    int i;

    GXSetZMode(GX_TRUE, GX_LEQUAL, GX_TRUE);
    GXSetCullMode(GX_CULL_BACK);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
    for (i = 0; i < gModelSystem._0060->count; i++) {
        actor = gModelSystem.actors[i];
        if (actor != NULL) {
            slot = &gModelSystem._0060->slots[i];
            if (slot->node != NULL && slot->_6C != 0) {
                x = actor->pos.x / 1280.0f;
                y = actor->pos.y / 1280.0f;
                C_MTXFrustum(proj, -0.175f + y, 0.175f + y, 0.25f + x, -0.25f + x, 1.0f, 512.0f);
                GXSetProjection(proj, GX_PERSPECTIVE);
                ModelSlotDrawLit(slot, 0, GetCameraSnapshot(0)->view);
            }
        }
    }
}

// .text:0x8001E474 size:0x14
void ClearModelFrameCallbacks(void) {
    gModelFrameCallbacks[0] = NULL;
    gModelFrameCallbacks[1] = NULL;
}

// .text:0x8001E460 size:0x14
void SetModelFrameCallback(void (*draw)(MtxPtr view, s32, u32)) {
    gModelFrameCallbacks[gFrameBufferIndex] = draw;
}

// .text:0x8001E0D8 size:0x388
void ModelDrawEntry(ModelTable* table, int lod, MtxPtr camera) {
    Mtx m;
    GXColor ambient;
    ModelActor* actor;
    ModelSlot* slot;
    u16 i;
    u8 alpha;

    alpha = 0xFF;
    ambient = lbl_800F7478[g_d_GameSettings._54].ambient;
    GXSetZMode(GX_TRUE, GX_LEQUAL, GX_TRUE);
    GXSetCullMode(GX_CULL_BACK);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
    for (i = 0; i < table->count; i++) {
        actor = gModelSystem.actors[i];
        if (actor != NULL && actor->_25D != 2) {
            slot = &gModelSystem._0060->slots[actor->_255];
            if (slot->node != NULL && slot->_6C != 0) {
                if (alpha != actor->_277) {
                    alpha = actor->_277;
                    if (255 - alpha != 0) {
                        ambient.a = alpha;
                        if (alpha == 0) {
                            continue;
                        }
                        LITSetAmbientOverride(1, ambient);
                    } else {
                        LITSetAmbientOverride(1, lbl_800F7478[g_d_GameSettings._54].ambient);
                    }
                }
                PSMTXTrans(m, actor->pos.x, actor->pos.y, actor->pos.z);
                PSMTXConcat(camera, m, m);
                DOSetTevHook(actor->_5C);
                lbl_803CBC18 = actor;
                ModelSlotDrawLit(slot, lod, m);
            }
        }
    }
    DOClearTevHook();
}

// .text:0x8001DEA4 size:0x234
void ModelSlotDrawLit(ModelSlot* slot, int lod, MtxPtr camera) {
    ModelNode* node;

    node = slot->node;
    if (slot->callback != NULL) {
        slot->callback(slot);
    }
    switch (slot->numLights) {
    case 0:
        ModelObjRenderPass(node, lod, camera, 0);
        break;
    case 1:
        ModelObjRenderPass(node, lod, camera, 1, slot->lights[0]);
        break;
    case 2:
        ModelObjRenderPass(node, lod, camera, 2, slot->lights[0], slot->lights[1]);
        break;
    case 3:
        ModelObjRenderPass(node, lod, camera, 3, slot->lights[0], slot->lights[1], slot->lights[2]);
        break;
    case 4:
        ModelObjRenderPass(node, lod, camera, 4, slot->lights[0], slot->lights[1], slot->lights[2], slot->lights[3]);
        break;
    case 5:
        ModelObjRenderPass(node, lod, camera, 5, slot->lights[0], slot->lights[1], slot->lights[2], slot->lights[3], slot->lights[4]);
        break;
    case 6:
        ModelObjRenderPass(node, lod, camera, 6, slot->lights[0], slot->lights[1], slot->lights[2], slot->lights[3], slot->lights[4], slot->lights[5]);
        break;
    case 7:
        ModelObjRenderPass(node, lod, camera, 7, slot->lights[0], slot->lights[1], slot->lights[2], slot->lights[3], slot->lights[4], slot->lights[5], slot->lights[6]);
        break;
    case 8:
        ModelObjRenderPass(node, lod, camera, 8, slot->lights[0], slot->lights[1], slot->lights[2], slot->lights[3], slot->lights[4], slot->lights[5], slot->lights[6], slot->lights[7]);
        break;
    }
}

// .text:0x8001DD58 size:0x14C
void ModelObjRenderPass(ModelNode* node, int lod, MtxPtr camera, u8 numLights, ...) {
    va_list list;
    ModelNode* child;

    if (node->flags & (1 << (lod * 3))) {
        if (node->dispObj != NULL) {
            GXInvalidateVtxCache();
            va_start(list, numLights);
            if (node->_7C != NULL) {
                DOVARender(node->dispObj, camera, numLights, &list);
            } else {
                DOVARenderSkin(node->dispObj, camera, node->skinMtx, node->skinInvMtx, numLights, &list);
            }
        }
        for (child = node->child; child != NULL; child = child->next) {
            if (child->dispObj != NULL) {
                DOSetWorldMatrix(child->dispObj, child->mtx);
            }
            va_start(list, numLights);
            DOVARender(child->dispObj, camera, numLights, &list);
        }
    }
}

// .text:0x8001DB74 size:0x1E4
void ModelListUpdateAnims(ModelTable* table) {
    Mtx m;
    ModelSlot* slot;
    u16 i;
    int shift;
    MtxPtr view;
    u16 j;
    ModelActor* actor;
    ModelNode* node;
    u8 mask;

    for (i = 0; i < table->count; i++) {
        actor = gModelSystem.actors[i];
        if (actor != NULL && actor->_25D != 0) {
            slot = &gModelSystem._0060->slots[actor->_255];
            if (slot->node != NULL) {
                if (slot->_58) {
                    ACTSetAnimation((Actor*)slot->node, slot->anim, NULL, slot->seqNum, 0.0f, slot->_60);
                }
                if (slot->_59) {
                    ACTSetAnimTime(slot->node, slot->time);
                }
                if (slot->_5A) {
                    ACTSetAnimSpeed(slot->node, slot->speed);
                }
                if (slot->_5B & 2) {
                    ACTSetAnimFlag(slot->node, slot->_5B & 1);
                }
                ACTSetBoneMirrorTable(slot->node, slot->_68);
                if (slot->_6C) {
                    ActorObjectUpdateBones(slot);
                }
                for (j = 0; j < GetNumScreenViews(); j++) {
                    view = GetCameraSnapshot(j)->view;
                    shift = j * 3;
                    mask = ~(3 << shift);
                    if (gModelSystem._307A == 5) {
                        slot->node->flags = 1;
                    } else {
                        PSMTXTrans(m, actor->pos.x, actor->pos.y, actor->pos.z);
                        PSMTXConcat(view, m, m);
                        node = slot->node;
                        node->flags = (node->flags & mask) | (ACTCullTest(j, node, m) << shift);
                    }
                }
                slot->_58 = 0;
                slot->_59 = 0;
                slot->_5A = 0;
                slot->_5B &= 1;
            }
        }
    }
}

static inline void updateActorControl(ModelActor* actor) {
    f32 scale;
    AnimSub* sub1;
    AnimSub* sub0;
    AnimSub* sub;
    ModelSlot* slot;

    slot = &gModelSystem._0060->slots[actor->_255];
    if (actor->_2C != NULL) {
        sub = &actor->_2C->state.sub;
    } else {
        sub = NULL;
    }
    if (actor->_30 != NULL) {
        sub0 = &actor->_30->parts[0].state.sub;
        sub1 = &actor->_30->parts[1].state.sub;
    } else {
        sub0 = NULL;
        sub1 = NULL;
    }
    slot->_6C = actor->_25D;
    CTRLSetRotation(&slot->ctrl, 57.295776f * actor->_40.x, 57.295776f * actor->_40.y, 57.295776f * actor->_40.z);
    scale = charSizeMultipliers[actor->_252][gModelSystem._307A == 5];
    CTRLSetScale(&slot->ctrl, scale, scale, scale);
    if (lbl_803CBC3C[0] != 0) {
        slot->speed = 0.0f;
        slot->_5A = 1;
        if (sub != NULL) {
            sub->active = 0;
        }
        if (sub0 != NULL) {
            sub0->active = 0;
        }
        if (sub1 != NULL) {
            sub1->active = 0;
        }
    } else if (actor->_26F != 0) {
        slot->speed = 0.0f;
        slot->_5A = 1;
        actor->_26F = 0;
        if (sub != NULL) {
            sub->active = 0;
        }
        if (sub0 != NULL) {
            sub0->active = 0;
        }
        if (sub1 != NULL) {
            sub1->active = 0;
        }
    } else {
        slot->speed = actor->_4C;
        slot->_5A = 1;
        if (sub != NULL) {
            sub->speed = actor->_4C;
        }
        if (sub0 != NULL) {
            sub0->speed = actor->_4C;
        }
        if (sub1 != NULL) {
            sub1->speed = actor->_4C;
        }
        if (sub != NULL) {
            sub->active = 1;
        }
        if (sub0 != NULL) {
            sub0->active = 1;
        }
        if (sub1 != NULL) {
            sub1->active = 1;
        }
    }
}

static inline void updateActorNodes(void) {
    ModelSlot* slot;
    int i;
    ModelActor* actor;

    for (i = 0; i < 13; i++) {
        actor = gModelSystem.actors[i];
        if (actor == NULL) {
            continue;
        }
        slot = &gModelSystem._0060->slots[actor->_255];
        switch (actor->_252) {
        case CHAR_ID_BOWSERJR:
            ModelUpdateBowserJrBones(actor, slot);
            break;
        case CHAR_ID_GOOMBA:
        case CHAR_ID_PARAGOOMBA:
            ModelUpdateGoombaParts(actor);
            break;
        case CHAR_ID_PETEY:
            slot->node->_99 = 1;
            /* fall through */
        case CHAR_ID_MONTY:
            ModelUpdatePeteyMontyParts(actor, slot);
            break;
        case CHAR_ID_BOO:
        case CHAR_ID_KINGBOO:
            ApplyMotionFadeAlpha(actor, slot);
            break;
        case CHAR_ID_YOSHI:
        case CHAR_ID_WARIO:
        case CHAR_ID_KOOPA_GREEN:
        case CHAR_ID_NOKI_BLUE:
        case CHAR_ID_NOKI_RED:
        case CHAR_ID_NOKI_GREEN:
        case CHAR_ID_KOOPA_RED:
            slot->node->_99 = 1;
            break;
        case CHAR_ID_PARATROOPA_RED:
        case CHAR_ID_PARATROOPA_GREEN:
            if (actor->_62 == 64) {
                slot->node->_99 = 0;
            } else {
                slot->node->_99 = 1;
            }
            break;
        }
    }
}

static inline void applyActorAnimations(Vec* v, ModelActor* actor) {
    Mtx m;
    ModelSlot* slot;
    ModelSlot* partSlot;
    ModelPose* pose;
    ModelPose* pose2;

    slot = &gModelSystem._0060->slots[actor->_255];
    if (!(slot->node->flags & 9)) {
        return;
    }
    if (slot->node != NULL) {
        Actor* node = (Actor*)slot->node;

        v->x = v->y = v->z = 0.0f;
        ACTGetBoneMtx(node, node->_84, m);
        PSMTXTransApply(m, m, actor->pos.x, actor->pos.y, actor->pos.z);
        PSMTXMultVec(m, v, v);
        AddShadowBoundsPoint(*v);
    }
    if (actor->_2C != NULL) {
        AnimApplyKeys((struct Model*)slot, actor->_2C->state.file, (struct AnimSub*)&actor->_2C->state.sub, -1);
    }
    pose = actor->_30;
    if (pose != NULL && pose->parts[0].state.hdr != NULL && pose->parts[1].state.hdr != NULL && pose->_CC != 0) {
        if (actor->_62 >= 58 && actor->_62 <= 60 && actor->_25B == 0) {
            slot = &gModelSystem._013C->slots[pose->parts[0].modelSlot];
            AnimApplyKeys((struct Model*)slot, pose->parts[0].state.file, (struct AnimSub*)&pose->parts[1].state.sub, PickPoseAnimation(actor, 0));
            pose2 = actor->_30;
            partSlot = &gModelSystem._013C->slots[pose2->parts[1].modelSlot];
            AnimApplyKeys((struct Model*)partSlot, pose->parts[1].state.file, (struct AnimSub*)&pose2->parts[0].state.sub, PickPoseAnimation(actor, 1));
        } else {
            slot = &gModelSystem._013C->slots[pose->parts[0].modelSlot];
            AnimApplyKeys((struct Model*)slot, pose->parts[0].state.file, (struct AnimSub*)&pose->parts[0].state.sub, PickPoseAnimation(actor, 1));
            pose2 = actor->_30;
            partSlot = &gModelSystem._013C->slots[pose2->parts[1].modelSlot];
            AnimApplyKeys((struct Model*)partSlot, pose2->parts[1].state.file, (struct AnimSub*)&pose2->parts[1].state.sub, PickPoseAnimation(actor, 0));
        }
    }
}

// .text:0x8001D2D4 size:0x8A0
void ModelSystemUpdate(void) {
    u32 done;
    Vec v;
    ModelEntry28* e;
    int i;
    ModelActor* model;
    ModelActor* actor;
    ModelPose* pose;
    int j;

    if (gModelSystem._307A != 0 && gModelSystem._307C != 0) {
        if (gSystem._28 != 0) {
            lbl_803CBC3C[0] = 1;
        }
        ModelSlotsDispatchEvents(&done);
        updateActorNodes();
        for (j = 0; j < gModelSystem._0060->count; j++) {
            gModelSystem._0060->slots[j]._6C = 0;
        }
        for (i = 0; i < 13; i++) {
            actor = gModelSystem.actors[i];
            if (actor == NULL) {
                continue;
            }
            updateActorControl(actor);
            if (actor->_68 != 0) {
                if (actor->_2C != NULL) {
                    AnimCursor_Advance((struct AnimSub*)&actor->_2C->state.sub);
                }
                pose = actor->_30;
                if (pose != NULL && pose->parts[0].state.hdr != NULL && pose->parts[1].state.hdr != NULL && pose->_CC != 0) {
                    AnimCursor_Advance((struct AnimSub*)&pose->parts[0].state.sub);
                    AnimCursor_Advance((struct AnimSub*)&actor->_30->parts[1].state.sub);
                }
            }
        }
        ModelListUpdateAnims(gModelSystem._0060);
        for (i = 0; i < 13; i++) {
            model = gModelSystem.actors[i];
            if (model == NULL || model->_25D == 0) {
                continue;
            }
            applyActorAnimations(&v, model);
        }
        if (gModelSystem._307A == 2) {
            lbl_803CBC3C[0] = 0;
            return;
        }
        lbl_803CBC3C[0] = 0;
        if (gModelSystem._2D90 != NULL) {
            if (gModelSystem._2D90[5]._26 != 0) {
                AnimCursor_Advance((struct AnimSub*)&gModelSystem.anim0.sub);
                AnimApplyKeys((struct Model*)&gModelSystem._0064->slots[5], gModelSystem.anim0.file, (struct AnimSub*)&gModelSystem.anim0.sub, -1);
            }
            if (gModelSystem._2D90[6]._26 != 0) {
                AnimCursor_Advance((struct AnimSub*)&gModelSystem.anim1.sub);
                AnimApplyKeys((struct Model*)&gModelSystem._0064->slots[6], gModelSystem.anim1.file, (struct AnimSub*)&gModelSystem.anim1.sub, -1);
            }
            for (i = 0; i < 25; i++) {
                e = &gModelSystem._2D90[i];
                if (i == 4) {
                    e->_26 = 0;
                    gModelSystem._0064->slots[i]._6C = e->_26;
                }
                gModelSystem._0064->slots[i]._6C = e->_26 & 1;
                if (e->_26 != 0) {
                    CTRLSetTranslation(&gModelSystem._0064->slots[i].ctrl, e->_04, e->_08, e->_0C);
                    CTRLSetRotation(&gModelSystem._0064->slots[i].ctrl, 57.295776f * e->_10, 57.295776f * e->_14, 57.295776f * e->_18);
                }
            }
            ActorObjectUpdateAll(gModelSystem._0064, GetCameraSnapshot(0)->view);
        }
        if (gModelSystem._3078 != 0) {
            for (i = 0; i < gModelSystem._3078; i++) {
                e = &gModelSystem._2D94[i];
                gModelSystem._0068->slots[i]._6C = e->_26 & 1;
                if (e->_26 != 0) {
                    CTRLSetTranslation(&gModelSystem._0068->slots[i].ctrl, e->_04, e->_08, e->_0C);
                    CTRLSetRotation(&gModelSystem._0068->slots[i].ctrl, 57.295776f * e->_10, 57.295776f * e->_14, 57.295776f * e->_18);
                }
            }
            ActorObjectUpdateAll(gModelSystem._0068, GetCameraSnapshot(0)->view);
        }
        if (gModelSystem._3070 != NULL) {
            gModelSystem._3070(GetCameraSnapshot(0)->view);
            gModelSystem._3070 = NULL;
        }
    }
}

static inline ModelNode* partModel(ModelPose* pose, int part) {
    if (part & 1) {
        return gModelSystem._013C->slots[pose->parts[1].modelSlot].node;
    } else {
        return gModelSystem._013C->slots[pose->parts[0].modelSlot].node;
    }
}

// .text:0x8001D180 size:0x154
void ModelSetPartVisible(int idx, int part, BOOL restore) {
    ModelPose* pose;
    ModelActor* actor = gModelSystem.actors[idx];
    ModelNode** p;
    ModelNode* model;
    int n;
    ModelNode* src;
    int joint;
    ModelNode* bone;
    int k;

    if (actor != NULL) {
        joint = gModelSystem.actors[idx]->joints[lbl_803CB7B4[part]];
    } else {
        joint = 0xFFFF;
    }
    if (joint == 0xFFFF) {
        return;
    }
    k = 0;
    do {
        model = actor->models[k];
        if (!restore) {
            if (model != NULL) {
                ModelNode* hidden = model->bones[joint];
                if (hidden != NULL) {
                    hidden->dispObj = NULL;
                }
            }
        } else if (lbl_800EEAAC[actor->_252] >= 0 && (pose = actor->_30) != NULL) {
            bone = model->bones[joint];
            src = partModel(pose, part);
            if (src == NULL) {
                return;
            }
            p = &src->bones[n = src->numBones];
            do {
                p--;
                n--;
                if ((*p)->dispObj != NULL) {
                    bone->dispObj = (*p)->dispObj;
                    return;
                }
            } while (n != 0);
            return;
        }
    } while (k-- != 0);
}

// .text:0x8001D148 size:0x38
void ModelSetSharedPropScale(s32 idx, f32 x, f32 y, f32 z) {
    CTRLSetScale(&gModelSystem._0064->slots[idx].ctrl, x, y, z);
}

// .text:0x8001D110 size:0x38
void ModelSetScaleXYZ(s32 idx, f32 x, f32 y, f32 z) {
    CTRLSetScale(&gModelSystem._0068->slots[idx].ctrl, x, y, z);
}

// .text:0x8001D0D0 size:0x40
void ModelSetScale(s32 idx, f32 scale) {
    CTRLSetScale(&gModelSystem._0068->slots[idx].ctrl, scale, scale, scale);
}

// .text:0x8001D074 size:0x5C
void ModelSetCastShadow(s32 idx, BOOL on) {
    ModelActor* actor = gModelSystem.actors[idx];
    ModelNode* node;

    if (actor != NULL) {
        node = gModelSystem._0060->slots[actor->_255].node;
        if (on) {
            node->flags |= 4;
        } else {
            node->flags &= 0xFB;
        }
    }
}

// .text:0x8001CE74 size:0x200
void ModelListBindLights(void) {
    int i;

    ModelAllocSceneLights();
    if (gModelSystem._006C != NULL) {
        for (i = 0; i < gModelSystem._006C->count; i++) {
            ActorObjectSetDrawArgs(&gModelSystem._006C->slots[i], 4, gModelSystem.lights[0], gModelSystem.lights[1],
                        gModelSystem.lights[2], gModelSystem.lights[3]);
        }
    }
}

// .text:0x8001CCC8 size:0x1AC
void ModelAllocSceneLights(void) {
    LightPos* lights = lbl_80367318;
    int id;
    int i;

    gModelSystem._3085 = 4;
    if (g_d_GameSettings.GameModeSelected == GAME_TYPE_MINIGAMES) {
        id = g_d_GameSettings.StadiumID + 7;
    } else {
        id = g_d_GameSettings.StadiumID;
    }
    ModelApplyLightSet((u8)id);
    LITClearAmbientOverride();
    if (lbl_800F7478[g_d_GameSettings._54].ambient.a != 0) {
        LITSetAmbientOverride(1, lbl_800F7478[g_d_GameSettings._54].ambient);
    }
    for (i = 0; i < 4; i++) {
        LITAlloc(&gModelSystem.lights[i]);
        LITInitAttn(gModelSystem.lights[i], 1.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f);
        LITInitPos(gModelSystem.lights[i], lights[i].pos.x, lights[i].pos.y, lights[i].pos.z);
        LITInitColor(gModelSystem.lights[i], lights[i].color);
    }
}

// .text:0x8001CBD4 size:0xF4
void ModelSelectLightSet(void) {
    int id;

    if (g_d_GameSettings.GameModeSelected == GAME_TYPE_MINIGAMES) {
        id = g_d_GameSettings.StadiumID + 7;
    } else {
        id = g_d_GameSettings.StadiumID;
    }
    ModelApplyLightSet((u8)id);
}

static inline void updateLightDir(void) {
    Vec pos;
    Vec dir;

    pos.x = lbl_80367318[0].pos.x;
    pos.y = lbl_80367318[0].pos.y;
    pos.z = lbl_80367318[0].pos.z;
    PSVECNormalize(&pos, &pos);
    dir = pos;
    ShadowSetLightDir(0, &dir);
}

// .text:0x8001CB10 size:0xC4
void ModelSetLightDirs(LightDesc* desc, s32 count) {
    int i;

    for (i = 0; i < count; i++) {
        LightPolarToWorld(&desc[i], &lbl_80367318[i]);
    }
    updateLightDir();
}

// .text:0x8001CA40 size:0xD0
void ModelApplyLightSet(int set) {
    u8 id = set;

    g_d_GameSettings._54 = id;
    ModelSetLightDirs(lbl_800F7478[id].lights, 4);
}

// .text:0x8001C920 size:0x120
BOOL ModelLoadPitcherAnimStep(int id) {
    int idx;

    if (lbl_803CBC3C[1] == 0) {
        if (gDvdSys.transfer.idle != 1) {
            goto fail;
        }
        lbl_803CBC3C[1] = 1;
    }
    if (lbl_803CBC3C[1] == 1) {
        if (g_d_GameSettings.minigamesEnabled || g_d_GameSettings.GameModeSelected == GAME_TYPE_PRACTICE) {
            idx = id * 19 + 18;
        } else {
            idx = id * 19 + 5;
        }
        ARAMTransfer(&lbl_803CB790[idx], gModelSystem._2CE4, 0, 0);
        lbl_803CBC3C[1] = 2;
    } else if (lbl_803CBC3C[1] == 2 && gDvdSys.transfer.idle == 1) {
        ANIMGet(gModelSystem._2CE4);
        if (gModelSystem.actors[0]->anims[3] == NULL) {
            gModelSystem.actors[0]->anims[3] = gModelSystem._2CE4;
        }
        return TRUE;
    }
fail:
    lbl_803CBC3C[0] = 0;
    return FALSE;
}

// .text:0x8001C67C size:0x2A4
int ModelLoadCharacterAnimStep(int charId, int idx) {
    ModelSlot* slot;
    Actor* actor;
    struct ANIMPipe* pipe;
    int i;
    int n;

    if (lbl_803CBC3C[2] == 0) {
        if (gDvdSys.transfer.idle != 1) {
            return FALSE;
        }
        slot = &gModelSystem._0064->slots[4];
        actor = (Actor*)slot->node;
        pipe = actor->boneArray[0]->animPipe;
        if (pipe != NULL && pipe->currentTrack != NULL) {
            for (i = 0; i < actor->totalBones; i++) {
                ACTSetBoneTrack(actor->boneArray[i], NULL, 0.0f, actor->_8C < 1.0f);
            }
            slot->_58 = 0;
            slot->_59 = 0;
            slot->_5A = 0;
            slot->_60 = 0.0f;
        }
        lbl_803CBC3C[2] = 1;
    }
    if (lbl_803CBC3C[2] == 1) {
        if (g_d_GameSettings.minigamesEnabled) {
            if (g_d_GameSettings.GameModeSelected == GAME_TYPE_MINIGAMES) {
                n = charId * 19 + 9;
            } else {
                n = charId * 19 + 2;
            }
            ARAMTransfer(&lbl_803CB790[n], gModelSystem.rows[0]._0C, 0, 0);
        } else {
            if (charId == gModelSystem._2D50) {
                memcpy(gModelSystem.bufs[0], gModelSystem._2D48, gModelSystem._2D4C);
                goto load;
            }
            if (g_d_GameSettings.GameModeSelected == GAME_TYPE_PRACTICE) {
                n = charId * 19 + 10;
            } else {
                n = charId * 19 + 2;
            }
            ARAMTransfer(&lbl_803CB790[n], gModelSystem.bufs[0], 0, 0);
        }
        lbl_803CBC3C[2] = 2;
    } else if (lbl_803CBC3C[2] == 2 && gDvdSys.transfer.idle == 1) {
        if (g_d_GameSettings.minigamesEnabled) {
            ANIMGet(gModelSystem.rows[0]._0C);
            if (gModelSystem.actors[idx]->anims[0] == NULL) {
                gModelSystem.actors[idx]->anims[0] = gModelSystem.rows[0]._0C;
            }
        } else {
        load:
            ANIMGet(gModelSystem.bufs[0]);
            if (gModelSystem.actors[idx]->anims[0] == NULL) {
                gModelSystem.actors[idx]->anims[0] = gModelSystem.bufs[0];
            }
        }
        gModelSystem._2D68 = charId;
        return TRUE;
    }
    lbl_803CBC3C[0] = 0;
    return FALSE;
}

// .text:0x8001C588 size:0xF4
BOOL ModelLoadCatcherAnimStep(int id) {
    if (lbl_803CBC3C[3] == 0) {
        if (gDvdSys.transfer.idle != 1) {
            goto fail;
        }
        lbl_803CBC3C[3] = 1;
    }
    if (lbl_803CBC3C[3] == 1) {
        ARAMTransfer(&lbl_803CB790[id * 19 + 6], gModelSystem._2CE8, 0, 0);
        lbl_803CBC3C[3] = 2;
    } else if (lbl_803CBC3C[3] == 2 && gDvdSys.transfer.idle == 1) {
        ANIMGet(gModelSystem._2CE8);
        if (gModelSystem.actors[1]->anims[4] == NULL) {
            gModelSystem.actors[1]->anims[4] = gModelSystem._2CE8;
        }
        return TRUE;
    }
fail:
    lbl_803CBC3C[0] = 0;
    return FALSE;
}

// .text:0x8001C528 size:0x60
void ModelResetMotionState(void) {
    int i;

    for (i = 0; i < 13; i++) {
        gModelSystem.actorData[i]._60 = -1;
        gModelSystem.actorData[i]._62 = -1;
        gModelSystem.actorData[i]._64 = -1;
        gModelSystem.actorData[i]._66 = -1;
        gModelSystem.actorData[i]._68 = 0;
        gModelSystem.actorData[i]._6A = 0;
        gModelSystem.actorData[i]._25E = 1;
        gModelSystem.actorData[i].loop = 0;
        gModelSystem.actorData[i].noRoot = 0;
        gModelSystem.actorData[i]._268 = 0;
        gModelSystem.actorData[i].blend = 0;
        gModelSystem.actorData[i].nextBlend = 0;
        gModelSystem.actorData[i].queuedBlend = 0;
        gModelSystem.actorData[i]._26F = 0;
    }
}

// .text:0x8001C234 size:0x2F4
void ModelSlotsDispatchEvents(u32* done) {
    ModelActor* actor;
    f32 frames;
    f32 end;
    int i;
    int joint;

    *done = 0;
    for (i = 0; i < 13; i++) {
        actor = gModelSystem.actors[i];
        if (actor == NULL || actor->_25D == 0) {
            continue;
        }
        if (actor->_6A < 600 && gSystem._28 == 0 && lbl_803CBC3C[0] == 0 && actor->_26F == 0) {
            actor->_6A++;
        }
        end = 1.0f;
        joint = getActorJoint(gModelSystem.actors[i], 4);
        if (joint != 0xFFFF) {
            end = ACTGetBoneAnimTimeLeft(gModelSystem._0060->slots[actor->_255].node, joint, gModelSystem._0060);
        }
        actor->_68 = end / actor->_4C;
        if (actor->_70 >= 0) {
            actor->_68 = actor->_70;
        }
        actor->_70 = -1;
        if (actor->_25E == 1 || (actor->_25E == 2 && actor->_68 == 0 && actor->_6A > 1) || actor->_62 == -1) {
            *done |= 1 << i;
            if (actor->_64 >= 0) {
                frames = actor->_6C;
                if (g_d_GameSettings.minigamesEnabled && g_d_GameSettings._06 == 2) {
                    ModelPlayClip(i, actor->_64, actor->nextLoop, actor->nextNoRoot, actor->_6C, actor->nextMirror, actor->nextBlend);
                } else {
                    ModelPlayClipNoPoseSort(i, actor->_64, actor->nextLoop, actor->nextNoRoot, actor->_6C, actor->nextMirror, actor->nextBlend);
                }
                actor->_60 = actor->_62;
                actor->_62 = actor->_64;
                actor->_64 = -1;
                actor->loop = actor->nextLoop;
                actor->noRoot = actor->nextNoRoot;
                actor->mirror = actor->nextMirror;
                actor->blend = actor->nextBlend;
                actor->_26C = actor->_26D;
                actor->_6A = 0;
                if (actor->_66 >= 0) {
                    actor->_64 = actor->_66;
                    actor->_6C = actor->_6E;
                    actor->nextLoop = actor->queuedLoop;
                    actor->nextNoRoot = actor->queuedNoRoot;
                    actor->_25E = 2;
                    actor->nextMirror = actor->queuedMirror;
                    actor->nextBlend = actor->queuedBlend;
                    actor->_26D = actor->_26E;
                    actor->_66 = -1;
                    continue;
                }
            } else {
                frames = 0.0f;
            }
            actor->_25E = 0;
        } else {
            frames = ACTGetAnimTime(gModelSystem._0060->slots[actor->_255].node, gModelSystem._0060);
        }
        if (lbl_803CBC3C[0] == 0) {
            ModelDispatchEvent(actor, actor->_62, StadiumImpactFxKind(g_d_GameSettings.StadiumID, actor->_275), frames);
        }
    }
}

// .text:0x8001BE50 size:0x3E4
void ModelPlayClipNoPoseSort(int idx, int anim, u8 loop, u8 noRoot, s16 frame, u8 mirror, u8 blend) {
    ModelActor* actor = gModelSystem.actors[idx];
    ModelSlot* slot;
    int set;
    ANIMBank* bank;
    f32 speed = 0.0f;
    int seq;
    if (gModelSystem.actors[idx] == NULL) {
        return;
    }
    slot = ModelGetActorRef(actor);
    if (blend != 0) {
        speed = 1.0f / blend;
    }
    if (actor->_26C == 0) {
        ACTSetBoneFlags(actor->models[0], getActorJoint(actor, 4), 0xD);
    } else {
        ACTSetBoneFlags(actor->models[0], getActorJoint(actor, 4), 1);
        ACTSetBoneFlags(slot->node, gModelSystem.actors[idx] != NULL ? gModelSystem.actors[idx]->joints[4] : 0xFFFF, 1);
        ACTSetAnimBlendRate(slot->node, 0.125f);
        slot->node->_8C = 0.0f;
    }
    if (anim >= 0) {
        if (anim < 45) {
            seq = anim;
            set = 2;
        } else if (anim < 61) {
            seq = anim - 45;
            set = 1;
        } else if (anim < 63) {
            seq = anim - 61;
            set = 4;
        } else if (anim < 75) {
            seq = anim - 63;
            set = 3;
        } else if (anim < 105) {
            seq = anim - 75;
            set = 0;
        } else {
            set = 5;
            seq = anim - 105;
        }
    }
    bank = actor->anims[set];
    if (bank != NULL) {
        if (seq >= bank->numSequences) {
            return;
        }
        if (seq < 0) {
            return;
        }
        setSlotAnimation(slot, bank, seq, speed);
    }
    if (actor->_2C != NULL) {
        AnimInst_SetClip(&actor->_2C->state, set, seq);
    }
    if (actor->_30 != NULL && actor->_30->_CC != 0) {
        AnimInst_SetClip(&actor->_30->parts[1].state, set, seq);
        AnimInst_SetClip(&actor->_30->parts[0].state, set, seq);
    }
    if (loop) {
        slot->_5B = 3;
    } else {
        slot->_5B = 2;
    }
    slot->time = frame * actor->_4C;
    slot->_59 = 1;
    ModelSetRootJoints(idx, noRoot);
    ModelSetMirrored(idx, mirror);
    actor->_268 = noRoot;
}

// .text:0x8001BA44 size:0x40C
void ModelPlayClip(int idx, int anim, u8 loop, u8 noRoot, s16 frame, u8 mirror, u8 blend) {
    ModelActor* actor = gModelSystem.actors[idx];
    ModelSlot* slot;
    int set;
    ANIMBank* bank;
    f32 speed = 0.0f;
    int seq;
    BOOL found;
    if (actor == NULL) {
        return;
    }
    slot = ModelGetActorRef(actor);
    if (blend != 0) {
        speed = 1.0f / blend;
    }
    if (actor->_26C == 0) {
        ACTSetBoneFlags(actor->models[0], getActorJoint(gModelSystem.actors[idx], 4), 0xD);
    } else {
        ACTSetBoneFlags(actor->models[0], getActorJoint(gModelSystem.actors[idx], 4), 1);
        ACTSetBoneFlags(slot->node, gModelSystem.actors[idx] != NULL ? gModelSystem.actors[idx]->joints[4] : 0xFFFF, 1);
        ACTSetAnimBlendRate(slot->node, 0.125f);
        slot->node->_8C = 0.0f;
    }
    if (anim < 0) {
        found = FALSE;
    } else {
        if (anim < 45) {
            seq = anim;
            set = 2;
        } else if (anim < 61) {
            seq = anim - 45;
            set = 1;
        } else if (anim < 63) {
            seq = anim - 61;
            set = 4;
        } else if (anim < 75) {
            seq = anim - 63;
            set = 3;
        } else if (anim < 105) {
            seq = anim - 75;
            set = 0;
        } else {
            set = 5;
            seq = anim - 105;
        }
        found = TRUE;
    }
    if (found) {
        bank = actor->anims[set];
        if (bank != NULL) {
            if (seq >= bank->numSequences) {
                return;
            }
            if (seq < 0) {
                return;
            }
            setSlotAnimation(slot, bank, seq, speed);
        }
    } else {
        slot->anim = NULL;
        slot->seqNum = 0;
        slot->time = 0.0f;
        slot->_58 = 1;
        slot->_59 = 0;
        slot->_5A = 0;
        slot->_60 = 0.0f;
        return;
    }
    if (actor->_2C != NULL) {
        AnimInst_SetClip(&actor->_2C->state, set, seq);
    }
    if (actor->_30 != NULL) {
        SortPlayerAnimSets(actor, set, seq);
    }
    if (loop) {
        slot->_5B = 3;
    } else {
        slot->_5B = 2;
    }
    slot->time = frame * actor->_4C;
    slot->_59 = 1;
    ModelSetRootJoints(idx, noRoot);
    ModelSetMirrored(idx, mirror);
    actor->_268 = noRoot;
}

// .text:0x8001B990 size:0xB4
void AnimateCharacter(s32 idx, int anim, int a, u8 mode, int b, int c, int d, int e) {
    ModelActor* actor = gModelSystem.actors[idx];

    if (actor == NULL) {
        return;
    }
    if (mode == 1 && actor->_62 == anim) {
        return;
    }
    if (mode == 3) {
        mode = 1;
    }
    actor->_64 = anim;
    actor->_6C = c;
    actor->nextLoop = a;
    actor->_25E = mode;
    actor->nextNoRoot = b;
    actor->nextMirror = d;
    actor->_26D = 0;
    if (e == -1) {
        actor->nextBlend = 5;
    } else {
        actor->nextBlend = e;
    }
    actor->_66 = -1;
    if ((anim >= 0x3F && anim < 0x4B) || (anim >= 0x4B && anim < 0x69)) {
        gModelSystem.actors[idx]->_26D = 1;
    }
}

// .text:0x8001B918 size:0x78
void QueueCharacterAnimation(s32 idx, int anim, int a, int b, int c, int d, int e) {
    ModelActor* actor = gModelSystem.actors[idx];

    actor->_66 = anim;
    actor->_6E = c;
    actor->queuedLoop = a;
    actor->queuedNoRoot = b;
    actor->queuedMirror = d;
    actor->_26E = 0;
    if (e == -1) {
        actor->queuedBlend = 5;
    } else {
        actor->queuedBlend = e;
    }
    if ((anim >= 0x3F && anim < 0x4B) || (anim >= 0x4B && anim < 0x69)) {
        gModelSystem.actors[idx]->_26E = 1;
    }
}

// .text:0x8001B80C size:0x10C
BOOL getAnimRelatedCoordinates(int idx, int joint, VecXYZ* out) {
    Vec v;
    ModelActor* actor = gModelSystem.actors[idx];
    ModelSlot* slot;
    int j;

    if (actor == NULL) {
        return FALSE;
    }
    j = getActorJoint(actor, joint);
    if (j == 0xFFFF) {
        out->x = 0.0f;
        out->y = 0.0f;
        out->z = 0.0f;
        return FALSE;
    }
    slot = &gModelSystem._0060->slots[actor->_255];
    ACTGetBonePosition(slot->node, j, &v);
    out->x = v.x;
    out->y = v.y;
    out->z = v.z;
    out->x = out->x + actor->pos.x;
    out->y = out->y + actor->pos.y;
    out->z = out->z + actor->pos.z;
    return TRUE;
}

// .text:0x8001B728 size:0xE4
BOOL ModelPartTransformPoint(int idx, int joint, Vec* out) {
    ModelActor* actor = gModelSystem.actors[idx];
    ModelSlot* slot;
    int j;

    if (actor == NULL) {
        return FALSE;
    }
    j = getActorJoint(actor, joint);
    if (j == 0xFFFF) {
        return FALSE;
    }
    slot = &gModelSystem._0060->slots[actor->_255];
    ACTTransformByBoneMtx(slot->node, j, out);
    out->x = out->x + actor->pos.x;
    out->y = out->y + actor->pos.y;
    out->z = out->z + actor->pos.z;
    return TRUE;
}

// .text:0x8001B5EC size:0x13C
void ModelSetRootJoints(int idx, BOOL alt) {
    ModelActor* actor = gModelSystem.actors[idx];

    if (actor != NULL) {
        int slot = actor->_255;
        if (!alt) {
            setSlotJoints(slot, getActorJoint(actor, 0), getActorJoint(actor, 4));
        } else {
            setSlotJoints(slot, getActorJoint(actor, 0), getActorJoint(actor, 0));
        }
    }
}

// .text:0x8001B4D8 size:0x114
void ModelApplyRootOffset(int idx, BOOL apply) {
    ModelActor* actor = gModelSystem.actors[idx];
    Vec d;

    if (actor != NULL) {
        int slot = actor->_255;
        if (apply && actor->_268 == 0) {
            d = setSlotJoints(slot, getActorJoint(actor, 0), getActorJoint(actor, 0));
            actor->pos.x = actor->pos.x + d.x;
            actor->pos.y = actor->pos.y + d.y;
            actor->pos.z = actor->pos.z + d.z;
            actor->_268 = 1;
        }
    }
}

// .text:0x8001B35C size:0x17C
int ModelGetJointHeightSteps(int idx, int side) {
    Vec v;
    ModelActor* actor = gModelSystem.actors[idx];
    ModelSlot* slot;
    int jointIdx = 1;
    int steps = 0;
    int j;
    f32 y;
    f32 d;
    f32 t;

    if (actor == NULL) {
        return 0;
    }
    switch (side) {
    case 1:
        jointIdx = 2;
        break;
    case 0:
        jointIdx = 3;
        break;
    case 2:
        jointIdx = 1;
        break;
    }
    if (actor != NULL) {
        j = getActorJoint(actor, jointIdx);
        if (j == 0xFFFF) {
            y = 0.0f;
        } else {
            slot = &gModelSystem._0060->slots[actor->_255];
            ACTGetBonePosition(slot->node, j, &v);
            y = v.y;
            y += actor->pos.y;
        }
    }
    d = y - actor->pos.y;
    if (d < 0.0f && d >= -30.0f) {
        steps = 1;
        t = -0.5f;
        while (1) {
            if (d > t) {
                break;
            }
            t -= 0.5f;
            steps++;
        }
    } else if (d >= 0.5f && d < 30.0f) {
        t = 0.5f;
        while (1) {
            if (d < t) {
                break;
            }
            t += 0.5f;
            steps--;
        }
    }
    return steps;
}

// .text:0x8001B308 size:0x54
void ModelSetMirrored(int idx, BOOL on) {
    ModelActor* actor = gModelSystem.actors[idx];
    ModelSlot* slot;

    if (actor != NULL) {
        slot = &gModelSystem._0060->slots[actor->_255];
        if (!on) {
            slot->_68 = NULL;
        } else {
            slot->_68 = actor->_72;
        }
    }
}

// .text:0x8001B2D0 size:0x38
void ReplaySaveModelSlots(void) {
    memcpy(lbl_8036C4FC, gModelSystem.actorData, sizeof(gModelSystem.actorData));
}

// .text:0x8001B224 size:0xAC
void ReplayRestoreModelSlots(void) {
    int i;
    ModelActor* actor;

    memcpy(gModelSystem.actorData, lbl_8036C4FC, sizeof(gModelSystem.actorData));
    for (i = 0; i < 13; i++) {
        actor = gModelSystem.actors[i];
        if (actor != NULL && (actor->_25D != 0 || i <= 8)) {
            ModelPlayClipNoPoseSort(i, actor->_62, actor->loop, actor->noRoot, actor->_6A + 1, actor->mirror, 0);
        }
    }
}

// .text:0x8001B214 size:0x10
void ModelSetFrameHook(void (*callback)(void)) {
    gModelSystem._308C = callback;
}

// .text:0x8001B200 size:0x14
void ModelClearFrameHook(void) {
    gModelSystem._308C = NULL;
}

// .text:0x8001AF98 size:0x268
void ModelRenderShadowMap(void) {
    ShadowCamera shadow;
    f32 proj[7];
    f32 viewport[6];
    Vec dir;
    Vec light;
    CameraView* cam;
    u32 left;
    u32 top;
    u32 width;
    u32 height;
    BOOL alt = g_d_GameSettings.GameModeSelected == GAME_TYPE_TOY_FIELD;

    if (gModelSystem._3087 != 0 && GetShadowsOff() == 0) {
        DrawShadows(gModelSystem._3086);
    } else {
        DrawShadows(0);
        return;
    }
    GXGetProjectionv(proj);
    GXGetViewportv(viewport);
    GXGetScissor(&left, &top, &width, &height);
    ShadowSetUpVectorFlipped(alt);
    if (alt) {
        cam = GetCameraSnapshot(GetCurrentCamera());
        PSVECSubtract(&cam->eye, &cam->target, &dir);
        dir.y = 2.0f * -dir.y;
        if (PSVECMag(&dir)) {
            PSVECNormalize(&dir, &dir);
            light = dir;
            ShadowSetLightDir(0, &light);
        }
    } else {
        DOSetLightMapHook(0);
    }
    if (GetDrawShadows()) {
        shadow.eye = GetCameraSnapshot(0)->eye;
        shadow.target = GetCameraSnapshot(0)->target;
        shadow.up = GetCameraSnapshot(0)->Up;
        PSMTXCopy(GetCameraSnapshot(0)->view, shadow.view);
        ShadowBeginPass(gModelSystem._0060, &shadow);
        ShadowSetDrawCallback(ModelDrawShadowDecal);
        ShadowDrawCasters(gModelSystem._0060);
        if (gModelSystem._308C != NULL) {
            gModelSystem._308C();
        }
        if (alt) {
            ShadowCaptureToUITexture();
        } else {
            ShadowCopyTexture();
        }
    }
    if (lbl_803CBBF4 != NULL) {
        lbl_803CBBF4();
        lbl_803CBBF4 = NULL;
    }
    GXSetScissor(left, top, width, height);
    GXSetViewport(viewport[0], viewport[1], viewport[2], viewport[3], viewport[4], viewport[5]);
    GXSetProjectionv(proj);
    GXInvalidateTexAll();
}

static u8 scaledIntensity(f32 factor, u8 intensity);

// .text:0x8001AB10 size:0x488
void ModelDrawShadowDecal(void* model, MtxPtr view) {
    ModelNode* node;
    ModelActor* actor;
    BOOL alt;
    Mtx mv;
    Mtx trans;
    GXColor color;
    f32 y;
    f32 t;
    u8 c;

    alt = g_d_GameSettings.GameModeSelected == GAME_TYPE_TOY_FIELD;
    actor = &gModelSystem.actorData[((ModelSlot*)model)->actorIdx];
    if (actor->_25D == 3) {
        y = actor->pos.y;
        if (y < 0.0f) {
            y = -y;
        }
        t = (lbl_803CB7BC - y) / lbl_803CB7BC;
        if (t > 1.0f) {
            t = 1.0f;
        } else if (t < 0.0f) {
            t = 0.0f;
        }
        color.r = color.g = color.b = scaledIntensity(t, DecalGetShadowLevel());
        color.a = 0xFF;
    } else if (actor->_25D != 1 || actor->_277 == 0) {
        return;
    } else {
        color.r = color.g = color.b = DecalGetShadowLevel();
        color.a = actor->_277;
    }
    GXSetChanMatColor(GX_COLOR0A0, color);
    if (alt) {
        PSMTXTrans(trans, actor->pos.x, actor->pos.y, actor->pos.z);
    } else {
        PSMTXTrans(trans, actor->pos.x, actor->pos.y, actor->pos.z);
    }
    if (!alt) {
        ModelSlot* slot = model;

        PSMTXConcat(view, trans, mv);
        for (node = slot->node->child; node != NULL; node = node->next) {
            if (node->dispObj != NULL) {
                DOSetWorldMatrix(node->dispObj, node->mtx);
                DrawDecalModel((struct Model*)node->dispObj, mv, 1);
            }
        }
        node = slot->node;
        if (node->dispObj != NULL) {
            if (node->_7C != NULL) {
                DrawDecalModel((struct Model*)node->dispObj, mv, 0);
            } else {
                DOVARenderSkin(node->dispObj, view, node->skinMtx, node->skinInvMtx, 0, NULL);
            }
        }
        c = DecalGetShadowLevel();
        color.r = color.g = color.b = c;
        color.a = 0xFF;
        GXSetChanMatColor(GX_COLOR0A0, color);
        return;
    }
    color.r = color.g = color.b = lbl_803CB7C1;
    color.a = lbl_803CB7C0;
    LITSetAmbientOverride(1, color);
    PSMTXConcat(view, trans, mv);
    ModelSlotDrawLit(model, 0, mv);
}

// .text:0x8001AAF0 size:0x20
void ModelShadowDecalSetup(struct ModelTable** table, struct ShadowState* state) {
    DecalSetupGX();
}

// .text:0x8001AAA4 size:0x4C
void ModelStartSceneLoadTask(void) {
    ModelTask* task;

    task = InsertQueue(ModelSceneLoadTask, 0);
    task->_14 = 0;
    task->_0C->_10 = 0;
    gModelSystem._3082 = 0;
    lbl_803CBBF0 = 0;
}

static inline void relocateWorkFiles(void) {
    void** base = gModelSystem.files;
    s32 i;

    for (i = 0; i < 80; i++) {
        gModelSystem.files[i] = (u8*)base + (u32)base[i];
    }
}

// .text:0x8001A6B0 size:0x3F4
void ModelSceneLoadTask(void) {
    ModelLoadReq* req = gCurrentTask;
    ModelLoadReq* task;
    Vec light;
    Vec dir;
    f32 len;

    if (gModelSystem._3082 != 0) {
        return;
    }
    switch (req->_14) {
    case 0:
        gModelSystem._2D77 = 0;
        gModelSystem._2D7B = 0;
        gModelSystem._2D7C = 0;
        gModelSystem._2D7A = 0;
        req->_16 = 0;
        req->_18 = 0;
        req->_14 = 1;
        break;
    case 1:
        if (ModelsLoadStep(g_d_GameSettings.home_AwaySetting ^ 1)) {
            req->_14 = 2;
        }
        break;
    case 2:
        task = InsertQueue(ModelLoadSharedPropsTask, 0);
        task->_14 = 0;
        task->_16 = 0;
        task->_17 = 0xFF;
        gModelSystem._307B = 1;
        req->_14++;
        break;
    case 3:
        if (gModelSystem._307B == 0) {
            req->_14 = 6;
        }
        break;
    case 6:
        dir.x = -lbl_80367318[0].pos.x;
        dir.y = -lbl_80367318[0].pos.y;
        dir.z = -lbl_80367318[0].pos.z;
        len = dolsqrtf2(dir.x * dir.x + dir.y * dir.y + dir.z * dir.z);
        gModelSystem._3087 = 1;
        dir.x /= len;
        dir.y /= len;
        dir.z /= len;
        SetShadowsOff(0);
        gModelSystem._3086 = 1;
        DrawShadows(1);
        light = dir;
        ShadowSetLightDir(0, &light);
        ShadowSetSetupCallback(ModelShadowDecalSetup);
        ShadowSetDrawCallback(ModelDrawShadowDecal);
        relocateWorkFiles();
        gModelSystem._3082 = 0;
        gModelSystem._307C = 0;
        gModelSystem._307D = 0;
        ModelBuildSharedProps();
        req->_14++;
        break;
    case 7:
        ModelResetSceneActors();
        req->_14++;
        break;
    case 8:
        gModelSystem._307C = 1;
        req->_0C->_10 = 1;
        RemoveQueue();
        break;
    }
}

static inline void initModelActorSlot(s32 slot) {
    gModelSystem.actorData[slot]._255 = slot;
    gModelSystem.actors[slot] = NULL;
    gModelSystem._2D6A[slot] = -1;
    gModelSystem.actorData[slot]._257 = -1;
}

// Only the fifth flag is set here. The count for other flag combinations is inferred.
static inline void initFaceAnimBuffers(s32 a, s32 b, s32 c, s32 d, s32 e) {
    s32 count;
    u32 max;
    u32 size;
    int idx;
    void** p;
    s32 j;

    lbl_803CBC34[0] = a;
    lbl_803CBC34[1] = b;
    lbl_803CBC34[2] = c;
    lbl_803CBC34[3] = d;
    lbl_803CBC34[4] = e;

    count = a + b + c + d + e;
    for (j = count; j < 13; j++) {
        lbl_80118220[j]._61 = -2;
    }
    if (count != 0) {
        max = 0;
        for (j = 0; j < 54; j++) {
            idx = lbl_800EEB18[j];
            if (idx >= 0) {
                size = lbl_803CB794[idx].size & 0x0FFFFFFF;
                if (max < size) {
                    max = size;
                }
            }
        }
        size = (max + 31) & ~31;
        p = _OSAllocFromHeap(32, size * count);
        lbl_803CBC30 = p;
        for (j = 0; j < count; j++) {
            lbl_80118220[j].files = (void**)((u8*)p + size * j);
            lbl_80118220[j].charId = lbl_80118220[j]._61 = -1;
        }
    }
}

// .text:0x8001A3FC size:0x2B4
void SetupModelsAllSlots(int mode) {
    int i;
    s32 k;

    ModelAllocGameBuffers(mode);
    initFaceAnimBuffers(0, 0, 0, 0, 1);
    ModelAllocRosterBuffers(mode);
    gModelSystem._013C = AllocSmallActorBuffers();
    SizeSharedModelBuffer(mode);
    AllocActorBuffers(13);

    k = 0;
    for (i = 0; i < 9; i++, k++) {
        initModelActorSlot(k);
    }
    for (i = 0; i < 4; i++, k++) {
        initModelActorSlot(k);
    }

    for (k = 0; k < 9; k++) {
        gModelSystem._2D7F[k] = -1;
    }
    for (i = 0; i < 4; i++) {
        gModelSystem._2D89[i] = -1;
    }
}

// .text:0x8001A25C size:0x1A0
void MinigameSetupLights(void* arg) {
    LightPos* lights = lbl_80367318;
    ModelTask* task;
    int i;

    task = InsertQueue(MinigameModelsLoadTask, 0);
    task->_14 = 0;
    task->_0C->_10 = 0;
    for (i = 0; i < 4; i++) {
        LightPolarToWorld(&lbl_800F7478[g_d_GameSettings._54].lights[i], &lbl_80367318[i]);
    }
    LITClearAmbientOverride();
    if (lbl_800F7478[g_d_GameSettings._54].ambient.a != 0) {
        LITSetAmbientOverride(1, lbl_800F7478[g_d_GameSettings._54].ambient);
    }
    for (i = 0; i < 4; i++) {
        LITAlloc(&gModelSystem.lights[i]);
        LITInitAttn(gModelSystem.lights[i], 1.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f);
        LITInitPos(gModelSystem.lights[i], lights[i].pos.x, lights[i].pos.y, lights[i].pos.z);
        LITInitColor(gModelSystem.lights[i], lights[i].color);
    }
    if (gModelSystem._006C != NULL) {
        for (i = 0; i < gModelSystem._006C->count; i++) {
            ActorObjectSetDrawArgs(&gModelSystem._006C->slots[i], 4, gModelSystem.lights[0], gModelSystem.lights[1], gModelSystem.lights[2], gModelSystem.lights[3]);
        }
    }
}

static inline void initPlayerModels(int count) {
    s32 i;
    u32 max;
    u32 size;
    int idx;
    void** p;
    int j;

    for (j = count; j < 13; j++) {
        lbl_80118220[j]._61 = -1;
    }
    max = 0;
    for (j = 0; j < 54; j++) {
        idx = lbl_800EEB18[j];
        if (idx >= 0) {
            size = lbl_803CB794[idx].size & 0x0FFFFFFF;
            if (max < size) {
                max = size;
            }
        }
    }
    size = (max + 31) & ~31;
    p = _OSAllocFromHeap(32, size * count);
    lbl_803CBC30 = p;
    for (j = 0; j < count; j++) {
        lbl_80118220[j].files = (void**)((u8*)p + size * j);
        lbl_80118220[j]._61 = -1;
        lbl_80118220[j].charId = -1;
    }
    ModelAllocPlayerBuffers(count);
    gModelSystem._013C = AllocSmallActorBuffers();
    for (j = 0; j < count; j++) {
        initModelActorSlot(j);
    }
    for (i = 0; i < 9; i++) {
        gModelSystem._2D7F[i] = -1;
    }
    for (j = 0; j < count; j++) {
        gModelSystem._2D89[j] = -1;
    }
}

// .text:0x80019C00 size:0x65C
void MinigameModelsLoadTask(void) {
    ModelLoadReq* req = gCurrentTask;
    ModelLoadReq* task;
    Vec light;
    Vec dir;
    f32 len;

    switch (req->_14) {
    case 0:
        ModelAllocMinigameBuffers();
        AllocActorBuffers(((g_d_GameSettings.GameModeSelected == GAME_TYPE_TOY_FIELD) + 1) * 4);
        initPlayerModels(4);
        gModelSystem._2D77 = 0;
        gModelSystem._2D7B = 0;
        gModelSystem._2D7C = 0;
        req->_14++;
        break;
    case 1:
        task = InsertQueue(ModelLoadSharedPropsTask, 0);
        task->_14 = 0;
        task->_16 = 0;
        task->_17 = 0xFF;
        gModelSystem._307B = 1;
        req->_14++;
        break;
    case 2:
        if (gModelSystem._307B == 0) {
            if (g_d_GameSettings.GameModeSelected == GAME_TYPE_TOY_FIELD) {
                req->_14++;
            } else {
                req->_14 = 5;
            }
        }
        break;
    case 3:
        gModelSystem.rows[8].buf = ARAMTransfer(lbl_800EE930, NULL, 0, 0);
        req->_14++;
        break;
    case 4:
        if (gDvdSys.transfer.idle == 1) {
            req->_14++;
        }
        break;
    case 5:
        dir.x = -lbl_80367318[0].pos.x;
        dir.y = -lbl_80367318[0].pos.y;
        dir.z = -lbl_80367318[0].pos.z;
        len = dolsqrtf2(dir.x * dir.x + dir.y * dir.y + dir.z * dir.z);
        gModelSystem._3087 = 1;
        dir.x /= len;
        dir.y /= len;
        dir.z /= len;
        SetShadowsOff(0);
        gModelSystem._3086 = 1;
        DrawShadows(1);
        light = dir;
        ShadowSetLightDir(0, &light);
        ShadowSetSetupCallback(ModelShadowDecalSetup);
        ShadowSetDrawCallback(ModelDrawShadowDecal);
        relocateWorkFiles();
        gModelSystem._307C = 0;
        gModelSystem._307D = 0;
        gModelSystem._3082 = 0;
        ModelBuildSharedProps();
        req->_14++;
        break;
    case 6:
        ModelResetSceneActors();
        if (g_d_GameSettings.GameModeSelected == GAME_TYPE_TOY_FIELD) {
            ModelBuildMinigameProps();
        }
        req->_14++;
        break;
    default:
        gModelSystem._2D7D = 1;
        gModelSystem._307C = 1;
        RemoveQueue();
        break;
    }
}

// .text:0x80019A60 size:0x1A0
void PracticeSetupLights(void* arg) {
    LightPos* lights = lbl_80367318;
    ModelTask* task;
    int i;

    task = InsertQueue(PracticeModelsLoadTask, 0);
    task->_14 = 0;
    task->_0C->_10 = 0;
    for (i = 0; i < 4; i++) {
        LightPolarToWorld(&lbl_800F7478[g_d_GameSettings._54].lights[i], &lbl_80367318[i]);
    }
    LITClearAmbientOverride();
    if (lbl_800F7478[g_d_GameSettings._54].ambient.a != 0) {
        LITSetAmbientOverride(1, lbl_800F7478[g_d_GameSettings._54].ambient);
    }
    for (i = 0; i < 4; i++) {
        LITAlloc(&gModelSystem.lights[i]);
        LITInitAttn(gModelSystem.lights[i], 1.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f);
        LITInitPos(gModelSystem.lights[i], lights[i].pos.x, lights[i].pos.y, lights[i].pos.z);
        LITInitColor(gModelSystem.lights[i], lights[i].color);
    }
    if (gModelSystem._006C != NULL) {
        for (i = 0; i < gModelSystem._006C->count; i++) {
            ActorObjectSetDrawArgs(&gModelSystem._006C->slots[i], 4, gModelSystem.lights[0], gModelSystem.lights[1], gModelSystem.lights[2], gModelSystem.lights[3]);
        }
    }
}

// .text:0x800196D8 size:0x388
void PracticeModelsLoadTask(void) {
    ModelLoadReq* req = gCurrentTask;
    ModelLoadReq* task;
    Vec light;
    Vec dir;
    f32 len;

    switch (req->_14) {
    case 0:
        task = InsertQueue(ModelLoadSharedPropsTask, 0);
        task->_14 = 0;
        task->_16 = 0;
        task->_17 = 0xFF;
        gModelSystem._307B = 1;
        req->_14++;
        break;
    case 1:
        if (gModelSystem._307B == 0) {
            req->_14++;
        }
        break;
    case 2:
        dir.x = -lbl_80367318[0].pos.x;
        dir.y = -lbl_80367318[0].pos.y;
        dir.z = -lbl_80367318[0].pos.z;
        len = dolsqrtf2(dir.x * dir.x + dir.y * dir.y + dir.z * dir.z);
        gModelSystem._3087 = 1;
        dir.x /= len;
        dir.y /= len;
        dir.z /= len;
        SetShadowsOff(0);
        gModelSystem._3086 = 1;
        DrawShadows(1);
        light = dir;
        ShadowSetLightDir(0, &light);
        ShadowSetSetupCallback(ModelShadowDecalSetup);
        ShadowSetDrawCallback(ModelDrawShadowDecal);
        relocateWorkFiles();
        gModelSystem._307C = 0;
        gModelSystem._307D = 0;
        gModelSystem._3082 = 0;
        ModelBuildSharedProps();
        req->_14++;
        break;
    default:
        ModelResetSceneActors();
        gModelSystem._2D7D = 1;
        gModelSystem._307C = 1;
        RemoveQueue();
        break;
    }
}

// .text:0x80018DEC size:0x8EC
void SizeSharedModelBuffer(int mode) {
    u32 max3 = 0;
    u32 max4 = 0;
    u32 max5 = 0;
    u32 max6 = 0;
    u32 max7 = 0;
    u32 max8 = 0;
    u32 size;
    u32 total;
    AramEntry* e;
    s32 i;
    s32 k;
    u8* p;

    if (mode == 2) {
        for (i = 0; i < 54; i++) {
            e = &lbl_803CB790[i * 19];
            size = e[10].size & 0x0FFFFFFF;
            if (max3 < size) {
                max3 = size;
            }
            size = e[11].size & 0x0FFFFFFF;
            if (max4 < size) {
                max4 = size;
            }
            size = e[18].size & 0x0FFFFFFF;
            if (max6 < size) {
                max6 = size;
            }
            size = e[4].size & 0x0FFFFFFF;
            if (max8 < size) {
                max8 = size;
            }
        }
        for (k = 1; k < 9; k++) {
            e = &lbl_803CB790[inMemRoster[0][k].stats.CharID * 19];
            size = e[4].size & 0x0FFFFFFF;
            if (max5 < size) {
                max5 = size;
            }
            size = e[6].size & 0x0FFFFFFF;
            if (max7 < size) {
                max7 = size;
            }
        }
    } else if (mode == 0) {
        for (i = 0; i < 2; i++) {
            for (k = 0; k < 9; k++) {
                e = &lbl_803CB790[inMemRoster[i][k].stats.CharID * 19];
                size = e[2].size & 0x0FFFFFFF;
                if (max3 < size) {
                    max3 = size;
                }
                size = e[3].size & 0x0FFFFFFF;
                if (max4 < size) {
                    max4 = size;
                }
                size = e[4].size & 0x0FFFFFFF;
                if (max5 < size) {
                    max5 = size;
                }
                size = e[5].size & 0x0FFFFFFF;
                if (max6 < size) {
                    max6 = size;
                }
                size = e[6].size & 0x0FFFFFFF;
                if (max7 < size) {
                    max7 = size;
                }
            }
        }
    } else {
        for (k = 0; k < 54; k++) {
            e = &lbl_803CB790[k * 19];
            size = e[2].size & 0x0FFFFFFF;
            if (max3 < size) {
                max3 = size;
            }
            size = e[3].size & 0x0FFFFFFF;
            if (max4 < size) {
                max4 = size;
            }
            size = e[4].size & 0x0FFFFFFF;
            if (max5 < size) {
                max5 = size;
            }
            size = e[5].size & 0x0FFFFFFF;
            if (max6 < size) {
                max6 = size;
            }
            size = e[6].size & 0x0FFFFFFF;
            if (max7 < size) {
                max7 = size;
            }
        }
    }
    max3 = (max3 + 31) & ~31;
    gModelSystem._2C90 = max3;
    max4 = (max4 + 31) & ~31;
    gModelSystem._2C94 = max4;
    max6 = (max6 + 31) & ~31;
    gModelSystem._2C9C = max6;
    max7 = (max7 + 31) & ~31;
    gModelSystem._2CA0 = max7;
    max5 = (max5 + 31) & ~31;
    gModelSystem._2C98 = max5;
    max8 = (max8 + 31) & ~31;
    if (mode == 2) {
        total = max3 + max4 * 4 + max5 * 8 + max8 + max6 + max7;
        total += max3;
        gModelSystem._2C88 = _OSAllocFromHeap(32, total);
    } else {
        total = max3 + max4 * 4 + max5 * 9 + max6 + max7;
        total += max3;
        gModelSystem._2C88 = _OSAllocFromHeap(32, total);
    }
    gModelSystem._2D60 = total;
    p = gModelSystem._2C88;
    for (i = 16; i > 15; i--) {
        gModelSystem.bufs[i - 1] = p;
        p += max7;
    }
    for (; i > 14; i--) {
        gModelSystem.bufs[i - 1] = p;
        p += max6;
    }
    if (mode == 2) {
        for (; i > 6; i--) {
            gModelSystem.bufs[i - 1] = p;
            p += max5;
        }
        gModelSystem.bufs[--i] = p;
        p += max8;
    } else {
        for (; i > 5; i--) {
            gModelSystem.bufs[i - 1] = p;
            p += max5;
        }
    }
    for (; i > 1; i--) {
        gModelSystem.bufs[i - 1] = p;
        p += max4;
    }
    for (; i > 0; i--) {
        gModelSystem.bufs[i - 1] = p;
        p += max3;
    }
    gModelSystem._2D48 = p;
    gModelSystem._2D4C = max3;
    gModelSystem._2D50 = -1;
    gModelSystem._2D52 = 0;
    for (i = 0; i < 13; i++) {
        gModelSystem.actorData[i].anims[0] = NULL;
        gModelSystem.actorData[i].anims[3] = NULL;
        gModelSystem.actorData[i].anims[4] = NULL;
        gModelSystem.actorData[i].anims[1] = NULL;
        gModelSystem.actorData[i].anims[2] = NULL;
        gModelSystem.actorData[i].anims[5] = NULL;
    }
    gModelSystem._2D68 = -1;
}

// .text:0x80018B74 size:0x278
void ModelAllocSharedBuffers(void) {
    u32 sizeA;
    u32 sizeB;
    u32 sizeC;
    u32 sizeD;
    u32 sizeE;
    u32 size;
    AramEntry* entry;
    u8* p;
    int i;

    sizeE = 0;
    sizeB = 0;
    sizeD = 0;
    sizeC = 0;
    sizeA = 0;
    for (i = 0; i < 54; i++) {
        entry = &lbl_803CB790[i * 19];
        if (g_d_GameSettings.GameModeSelected == GAME_TYPE_MINIGAMES) {
            size = entry[13].size & 0x0FFFFFFF;
            if (sizeA < size) {
                sizeA = size;
            }
        } else {
            size = entry[4].size & 0x0FFFFFFF;
            if (sizeA < size) {
                sizeA = size;
            }
        }
        if (g_d_GameSettings.GameModeSelected == GAME_TYPE_TOY_FIELD) {
            size = entry[14].size & 0x0FFFFFFF;
            if (sizeB < size) {
                sizeB = size;
            }
        } else {
            size = entry[12].size & 0x0FFFFFFF;
            if (sizeB < size) {
                sizeB = size;
            }
        }
        size = entry[18].size & 0x0FFFFFFF;
        if (sizeC < size) {
            sizeC = size;
        }
        if (g_d_GameSettings.GameModeSelected == GAME_TYPE_MINIGAMES) {
            size = entry[9].size & 0x0FFFFFFF;
            if (sizeD < size) {
                sizeD = size;
            }
        } else {
            size = entry[2].size & 0x0FFFFFFF;
            if (sizeD < size) {
                sizeD = size;
            }
        }
        size = entry[16].size & 0x0FFFFFFF;
        if (sizeE < size) {
            sizeE = size;
        }
    }
    sizeA = (sizeA + 0x1F) & ~0x1F;
    sizeB = (sizeB + 0x1F) & ~0x1F;
    sizeC = (sizeC + 0x1F) & ~0x1F;
    sizeE = (sizeE + 0x1F) & ~0x1F;
    gModelSystem._2C98 = sizeA;
    sizeD = (sizeD + 0x1F) & ~0x1F;
    gModelSystem._2C94 = sizeB;
    // Only row zero stores the extra animation buffer.
    size = sizeD + (sizeA + sizeB + sizeC + sizeE) * 4;
    gModelSystem._2C9C = sizeC;
    gModelSystem._2C90 = sizeD;
    gModelSystem.bufSize = sizeE;
    gModelSystem._2D60 = size;
    gModelSystem._2C88 = _OSAllocFromHeap(32, size);
    p = gModelSystem._2C88;
    for (i = 0; i < 4; i++) {
        gModelSystem.rows[i]._00 = p;
        p += sizeA;
        gModelSystem.rows[i]._04 = p;
        p += sizeB;
        gModelSystem.rows[i]._08 = p;
        p += sizeC;
        if (i == 0) {
            gModelSystem.rows[i]._0C = p;
            p += sizeD;
        } else {
            gModelSystem.rows[i]._0C = gModelSystem.rows[0]._0C;
        }
        gModelSystem.rows[i].buf = p;
        p += sizeE;
        gModelSystem.actorData[i].anims[0] = NULL;
        gModelSystem.actorData[i].anims[3] = NULL;
        gModelSystem.actorData[i].anims[4] = NULL;
        gModelSystem.actorData[i].anims[1] = NULL;
        gModelSystem.actorData[i].anims[2] = NULL;
        gModelSystem.actorData[i].anims[5] = NULL;
    }
    gModelSystem._2D68 = -1;
}

// .text:0x80018B38 size:0x3C
void ModelFreeSceneBuffer(void) {
    HeapFreeLow(gModelSystem._2C88);
    gModelSystem._2D68 = -1;
}

// .text:0x800189E4 size:0x154
void ModelAllocMinigameAnimBuffer(void) {
    u32 max = 0;
    u32 size;
    u8* buf;
    u8* p;
    int i;

    for (i = 0; i < 54; i++) {
        size = lbl_803CB790[i * 19 + 15].size & 0x0FFFFFFF;
        if (max < size) {
            max = size;
        }
    }
    size = (max + 31) & ~31;
    gModelSystem.bufSize = size;
    buf = _OSAllocFromHeap(32, size * 4);
    p = buf + size;
    gModelSystem._2D10 = p;
    p += size;
    gModelSystem._2D24 = p;
    p += size;
    gModelSystem._2C88 = buf;
    gModelSystem._2CFC = buf;
    gModelSystem.actorData[0].anims[5] = NULL;
    gModelSystem.actorData[1].anims[5] = NULL;
    gModelSystem.actorData[2].anims[5] = NULL;
    gModelSystem._2D38 = p;
    gModelSystem.actorData[3].anims[5] = NULL;
}

// .text:0x800189B8 size:0x2C
void ModelFreeSceneBufferOnly(void) {
    HeapFreeLow(gModelSystem._2C88);
}

// .text:0x800188C0 size:0xF8
void ModelLoadSharedPropsTask(void) {
    ModelLoadReq* req = gCurrentTask;

    switch (req->_14) {
    case 0:
        if (g_d_GameSettings.GameModeSelected == GAME_TYPE_TOY_FIELD) {
            gModelSystem.files = ARAMTransfer(&lbl_800EE910[1], 0, 0, 0);
        } else {
            gModelSystem.files = ARAMTransfer(&lbl_800EE910[0], 0, 0, 0);
        }
        req->_14++;
        break;
    case 1:
        if (gDvdSys.transfer.idle == 1) {
            req->_14++;
        }
        break;
    case 2:
        gModelSystem._307B = 0;
        RemoveQueue();
        break;
    }
}

// .text:0x80018270 size:0x650
void ModelAllocGameBuffers(int mode) {
    u32 maxA = 0;
    u32 maxB = 0;
    u8* p;
    s32 i;
    s32 size;
    s32 k;
    u32 entry;

    if (mode == 2) {
        p = _OSAllocFromHeap(32, 0x13E80);
        gModelSystem._2C8C = p;
        gModelSystem.actorData[0]._08 = p;
        for (i = 1; i < 9; i++) {
            gModelSystem.actorData[i]._08 = _OSAllocFromHeap(32, 0x12C40);
        }
        for (k = 0; k < 54; k++) {
            size = lbl_803CB790[k * 19].size & 0x0FFFFFFF;
            if (maxA < size) {
                maxA = size;
            }
        }
        maxA = (maxA + 31) & ~31;
        size = maxA * 4 + 0x13E80;
        p = _OSAllocFromHeap(32, size);
        gModelSystem._2D64 = size;
        gModelSystem.actorData[9]._08 = p;
        for (k = 10; k < 13; k++) {
            p += maxA;
            gModelSystem.actorData[k]._08 = p;
        }
        p += maxA;
        gModelSystem._2D3C = p;
        gModelSystem._2D40 = 0x13E80;
        gModelSystem._2D44 = -1;
        gModelSystem._2D46 = 0;
    } else {
        if (mode == 0) {
            for (i = 0; i < 2; i++) {
                for (k = 0; k < 9; k++) {
                    size = lbl_803CB790[inMemRoster[i][k].stats.CharID * 19].size & 0x0FFFFFFF;
                    if (maxA < size) {
                        maxA = size;
                    }
                }
            }
            for (i = 0; i < 2; i++) {
                for (k = 0; k < 9; k++) {
                    entry = inMemRoster[i][k].stats.CharID * 19 + 1;
                    size = lbl_803CB790[entry].size & 0x0FFFFFFF;
                    if (maxB < size) {
                        maxB = size;
                    }
                }
            }
        } else {
            for (k = 0; k < 54; k++) {
                size = lbl_803CB790[k * 19].size & 0x0FFFFFFF;
                if (maxA < size) {
                    maxA = size;
                }
            }
            for (k = 0; k < 54; k++) {
                entry = k * 19 + 1;
                size = lbl_803CB790[entry].size & 0x0FFFFFFF;
                if (maxB < size) {
                    maxB = size;
                }
            }
        }
        maxA = (maxA + 31) & ~31;
        maxB = (maxB + 31) & ~31;
        size = maxB * 9;
        size += maxA * 4;
        size += maxA;
        size += maxB;
        p = _OSAllocFromHeap(32, size);
        gModelSystem._2C8C = p;
        gModelSystem._2D64 = size;
        for (i = 0; i < 9; i++) {
            gModelSystem.actorData[i]._08 = p;
            p += maxB;
        }
        for (k = 9; k < 13; k++) {
            gModelSystem.actorData[k]._08 = p;
            p += maxA;
        }
        gModelSystem._2D54 = p;
        gModelSystem._2D58 = maxA;
        gModelSystem._2D5C = -1;
        gModelSystem._2D5E = 0;
        p += maxA;
        gModelSystem._2D3C = p;
        gModelSystem._2D40 = maxB;
        gModelSystem._2D44 = -1;
        gModelSystem._2D46 = 0;
    }
    for (i = 0; i < 13; i++) {
        gModelSystem.actorData[i]._2C = NULL;
        gModelSystem.actorData[i]._30 = NULL;
    }
}

// .text:0x80018024 size:0x24C
void ModelAllocMinigameBuffers(void) {
    u32 maxA = 0;
    s32 i;
    u32 maxB = 0;
    u32 size;
    u32 sizeA;
    u32 sizeB;
    u32 mode;
    u8* p;
    u32 entry;

    for (i = 0; i < 54; i++) {
        entry = i * 19;
        size = lbl_803CB790[entry].size & 0x0FFFFFFF;
        if (maxA < size) {
            maxA = size;
        }
        entry++;
        size = lbl_803CB790[entry].size & 0x0FFFFFFF;
        if (maxB < size) {
            maxB = size;
        }
    }
    sizeA = (maxA + 31) & ~31;
    gModelSystem._2D64 = sizeA;
    sizeB = (maxB + 31) & ~31;
    if (g_d_GameSettings.GameModeSelected == GAME_TYPE_TOY_FIELD) {
        gModelSystem._2C8C = _OSAllocFromHeap(32, (sizeA + sizeB) * 4);
    } else {
        gModelSystem._2C8C = _OSAllocFromHeap(32, sizeA * 4);
    }

    p = gModelSystem._2C8C;
    i = 0;
    mode = g_d_GameSettings.GameModeSelected;
    if (mode == 6U) {
        for (; i < 4; i++) {
            gModelSystem.actorData[i]._08 = p;
            p += sizeA;
            gModelSystem.actorData[i]._2C = NULL;
            gModelSystem.actorData[i]._30 = NULL;
            gModelSystem.actorData[i]._0C = p;
            p += sizeB;
            gModelSystem.actorData[i + 4]._2C = NULL;
            gModelSystem.actorData[i + 4]._30 = NULL;
        }
    } else {
        for (; i < 4; i++) {
            gModelSystem.actorData[i]._08 = p;
            p += sizeA;
            gModelSystem.actorData[i]._2C = NULL;
            gModelSystem.actorData[i]._30 = NULL;
        }
    }
}

// .text:0x80017DBC size:0x268
void ModelSlotSetupHandBones(ModelActor* actor, s32 idx) {
    ModelSlot* slot = &gModelSystem._0060->slots[idx];
    s32 id;

    id = actor->joints[19];
    ACTAppendBoneToDrawList(slot->node, id);
    id = actor->joints[25];
    ACTAppendBoneToDrawList(slot->node, id);
    id = actor->joints[36];
    ACTAppendBoneToDrawList(slot->node, id);
    id = actor->joints[3];
    if (id != 0xFFFF) {
        ACTSetBoneFlags(actor->models[0], id, 0xD);
    }
    id = actor->joints[3];
    if (id != 0xFFFF) {
        ACTSetBoneGeo(slot->node, id, NULL, 0);
        slot->node->bones[(u16)id]->_136 = 1;
    }
    id = actor->joints[2];
    if (id != 0xFFFF) {
        ACTSetBoneGeo(slot->node, id, NULL, 0);
        slot->node->bones[(u16)id]->_136 = 1;
    }
    id = actor->joints[1];
    if (id != 0xFFFF) {
        ACTSetBoneGeo(slot->node, id, NULL, 0);
        slot->node->bones[(u16)id]->_136 = 1;
    }
    id = actor->joints[36];
    if (id != 0xFFFF) {
        ACTSetBoneGeo(slot->node, id, NULL, 0);
    }
    id = actor->joints[46];
    if (id != 0xFFFF) {
        ACTSetBoneGeo(slot->node, id, NULL, 0);
        slot->node->bones[(u16)id]->_136 = 1;
    }
    ACTSetCullBone(slot->node, actor->joints[4]);
    switch (actor->_252) {
    case CHAR_ID_DK:
        InstallBoneCallback(actor, slot);
        break;
    case CHAR_ID_MAGIKOOPA_BLUE:
    case CHAR_ID_MAGIKOOPA_RED:
    case CHAR_ID_MAGIKOOPA_GREEN:
    case CHAR_ID_MAGIKOOPA_YELLOW:
        InstallObjectUpdateCallback(actor, slot);
        break;
    case CHAR_ID_BOWSERJR:
        ModelHideBowserJrAltBone(actor, slot);
        break;
    case CHAR_ID_PARATROOPA_RED:
    case CHAR_ID_PARATROOPA_GREEN:
        BoneInstallFlipCallback(actor, slot);
        break;
    case CHAR_ID_PETEY:
        slot->node->_99 = 1;
        ModelBindCharExtraParts(actor, slot);
        break;
    case CHAR_ID_PARAGOOMBA:
        BoneCallbackNone(actor, slot);
    case CHAR_ID_MONTY:
    case CHAR_ID_GOOMBA:
        ModelBindCharExtraParts(actor, slot);
        break;
    case CHAR_ID_BOO:
    case CHAR_ID_KINGBOO:
        StartFadeTask(actor, slot);
        break;
    case CHAR_ID_SHYGUY_RED:
    case CHAR_ID_SHYGUY_BLUE:
    case CHAR_ID_SHYGUY_YELLOW:
    case CHAR_ID_SHYGUY_GREEN:
    case CHAR_ID_SHYGUY_BLACK:
        SetShyGuyBoneFlips(actor, slot);
        break;
    }
}

// .text:0x80017D28 size:0x94
void ModelSetupToyFieldAltActor(ModelActor* src) {
    s32 idx = src->_255 + 4;
    ModelActor* actor;

    actor = &gModelSystem.actorData[idx];
    actor->_252 = src->_252;
    actor->_254 = src->_254;
    actor->_255 = idx;
    actor->_25C = 1;
    actor->_25D = 0;
    actor->_30 = src->_30;
    actor->_25A = src->_25A;
    actor->_25B = src->_25B;
    actor->_08 = src->_0C;
    ModelSlotBindResource(actor, idx, 0, ActorEntryApplyLight);
}

// .text:0x80017814 size:0x514
void ModelSlotBindResource(ModelActor* actor, s32 idx, s32 kind, void (*callback)(ModelSlot*)) {
    u32* base = (u32*)actor->_08;
    ModelSlot* slot = &gModelSystem._0060->slots[idx];
    ActorLayout* layout;
    void* geo;
    void* skn;
    void* tex;
    void* anim;
    u16 count;
    s32 id;
    u16 bone;
    int i;

    for (i = 0; i < 5; i++) {
        if (((u32*)actor->_08)[i] == 0) {
            break;
        }
        ((u32*)actor->_08)[i] = (u32)base + base[i];
    }
    tex = ((void**)actor->_08)[0];
    convertTextureHeader(tex);
    if (((void**)actor->_08)[1] != NULL) {
        layout = ((void**)actor->_08)[1];
        geo = ((void**)actor->_08)[2];
        skn = ((void**)actor->_08)[3];
        LoadActorLayout(layout);
        convertGeometryAndSknHeader(geo, skn);
        haveActLayoutPointToGeoHeader(layout, geo);
        GEOSetTexPalette(geo, tex);
    } else {
        return;
    }
    if (kind < 9) {
        anim = actor->anims[2];
    } else {
        anim = actor->anims[1];
    }
    ActorSlotInit(slot, actor->_255, idx, layout, anim, skn);
    if (((void**)actor->_08)[4] != NULL) {
        AnimHdr_Relocate(((void**)actor->_08)[4]);
        AnimHdr_Bind(((void**)actor->_08)[4], (struct Model*)slot);
    }
    count = slot->node->numBones;
    memset(actor->joints, 0xFF, sizeof(actor->joints));
    for (i = 0; i < count; i++) {
        bone = slot->node->bones[i]->id;
        if (bone != 0xFFFF) {
            actor->joints[bone] = i;
        }
    }
    id = actor->joints[19];
    ACTAppendBoneToDrawList(slot->node, id);
    id = actor->joints[25];
    ACTAppendBoneToDrawList(slot->node, id);
    id = actor->joints[36];
    ACTAppendBoneToDrawList(slot->node, id);
    actor->models[0] = slot->node;
    id = actor->joints[3];
    if (id != 0xFFFF) {
        ACTSetBoneFlags(actor->models[0], id, 0xD);
    }
    ActorObjectSetDrawArgs(slot, 4, gModelSystem.lights[0], gModelSystem.lights[1], gModelSystem.lights[2], gModelSystem.lights[3]);
    CTRLSetTranslation(&slot->ctrl, 0.0f, 0.0f, 0.0f);
    CTRLSetRotation(&slot->ctrl, 0.0f, 0.0f, 0.0f);
    slot->speed = 0.5f;
    slot->_5A = 1;
    id = actor->joints[3];
    if (id != 0xFFFF) {
        ACTSetBoneGeo(slot->node, id, NULL, 0);
        slot->node->bones[(u16)id]->_136 = 1;
    }
    id = actor->joints[2];
    if (id != 0xFFFF) {
        ACTSetBoneGeo(slot->node, id, NULL, 0);
        slot->node->bones[(u16)id]->_136 = 1;
    }
    id = actor->joints[1];
    if (id != 0xFFFF) {
        ACTSetBoneGeo(slot->node, id, NULL, 0);
        slot->node->bones[(u16)id]->_136 = 1;
    }
    id = actor->joints[36];
    if (id != 0xFFFF) {
        ACTSetBoneGeo(slot->node, id, NULL, 0);
    }
    id = actor->joints[46];
    if (id != 0xFFFF) {
        ACTSetBoneGeo(slot->node, id, NULL, 0);
        slot->node->bones[(u16)id]->_136 = 1;
    }
    ACTSetCullBone(slot->node, actor->joints[4]);
    ModelBuildBoneMirror(actor);
    slot->callback = callback;
    actor->_60 = -1;
    actor->_62 = -1;
    actor->_64 = -1;
    actor->_66 = -1;
    actor->_68 = -1;
    actor->_6A = -1;
    actor->_6C = -1;
    actor->_6E = -1;
    actor->_25D = 0;
    actor->_25E = 0;
    actor->loop = 0;
    actor->nextLoop = 0;
    actor->queuedLoop = 0;
    actor->noRoot = 0;
    actor->nextNoRoot = 0;
    actor->queuedNoRoot = 0;
    actor->mirror = 0;
    actor->nextMirror = 0;
    actor->queuedMirror = 0;
    actor->_268 = 0;
    actor->blend = 0;
    actor->nextBlend = 0;
    actor->queuedBlend = 0;
    actor->_26C = 0;
    actor->_26D = 0;
    actor->_26E = 0;
    actor->_270 = 0;
    actor->_271 = 0;
    actor->_272 = 0;
    actor->_273 = 0;
    actor->_277 = 0xFF;
    switch (actor->_252) {
    case CHAR_ID_DK:
        InstallBoneCallback(actor, slot);
        break;
    case CHAR_ID_MAGIKOOPA_BLUE:
    case CHAR_ID_MAGIKOOPA_RED:
    case CHAR_ID_MAGIKOOPA_GREEN:
    case CHAR_ID_MAGIKOOPA_YELLOW:
        InstallObjectUpdateCallback(actor, slot);
        break;
    case CHAR_ID_BOWSERJR:
        ModelHideBowserJrAltBone(actor, slot);
        break;
    case CHAR_ID_KOOPA_GREEN:
    case CHAR_ID_PIANTA_BLUE:
    case CHAR_ID_PIANTA_RED:
    case CHAR_ID_PIANTA_YELLOW:
    case CHAR_ID_KOOPA_RED:
        slot->node->_99 = 1;
        break;
    case CHAR_ID_NOKI_BLUE:
    case CHAR_ID_NOKI_RED:
    case CHAR_ID_NOKI_GREEN:
        slot->node->_99 = 1;
        break;
    case CHAR_ID_PARATROOPA_RED:
    case CHAR_ID_PARATROOPA_GREEN:
        BoneInstallFlipCallback(actor, slot);
        break;
    case CHAR_ID_PETEY:
        slot->node->_99 = 1;
        ModelBindCharExtraParts(actor, slot);
        break;
    case CHAR_ID_PARAGOOMBA:
        BoneCallbackNone(actor, slot);
    case CHAR_ID_MONTY:
    case CHAR_ID_GOOMBA:
        ModelBindCharExtraParts(actor, slot);
        break;
    case CHAR_ID_BOO:
    case CHAR_ID_KINGBOO:
        StartFadeTask(actor, slot);
        break;
    case CHAR_ID_SHYGUY_RED:
    case CHAR_ID_SHYGUY_BLUE:
    case CHAR_ID_SHYGUY_YELLOW:
    case CHAR_ID_SHYGUY_GREEN:
    case CHAR_ID_SHYGUY_BLACK:
        SetShyGuyBoneFlips(actor, slot);
        break;
    }
}

// .text:0x800177B4 size:0x60
void ModelCharLoadTask(void) {
    ModelLoadReq* req = gCurrentTask;

    if (ModelCharLoadStep(&req->_14, req->_1C, req->_16, req->_19, req->_1A, req->_1B, req->_15, req->_1D) != 0) {
        gModelSystem._2D77 = 2;
        RemoveQueue();
    }
}

// .text:0x8001758C size:0x228
s32 ModelCharLoadStep(u8* state, s32 idx, u8 kind, u8 team, u8 player, u8 arg5, u8 arg6, u8 arg7) {
    ModelActor* actor = &gModelSystem.actorData[idx];
    s32 entry;
    CharacterStats* roster;

    switch (*state) {
    case 0:
        if (gDvdSys.transfer.idle == 1) {
            actor->_25C = 1;
            actor->_256 = team;
            actor->_257 = player;
            actor->_254 = arg6;
            actor->_252 = kind;
            actor->_258 = arg5;
            actor->_259 = arg7;
            entry = actor->_252 * 19;
            roster = &inMemRoster[team][player];
            actor->_25A = roster->stats.FieldingArm;
            actor->_25B = roster->stats.BattingStance;
            actor->_278 = (u8)(arg6 == 9);
            if (arg7 == 0) {
                entry++;
            }
            if (actor->_278 && arg7 == 1 && gModelSystem._2D5C == kind) {
                memcpy(actor->_08, gModelSystem._2D54, gModelSystem._2D58);
                goto load;
            }
            if (arg6 >= 10 && arg6 <= 12 && arg7 == 0 && gModelSystem._2D44 == kind) {
                memcpy(actor->_08, gModelSystem._2D3C, gModelSystem._2D40);
                goto load;
            }
            if (arg7 == 0 || LoadQueueRequest(actor->_252, actor->_08) == NULL) {
                ARAMTransfer(&lbl_803CB790[entry], actor->_08, 0, 0);
            }
            *state = 1;
        }
        break;
    case 1:
        if (gLoadQueue._1E8 == 0 && gDvdSys.transfer.idle == 1) {
        load:
            ModelSlotBindResource(actor, actor->_255, arg6, ActorEntryApplyLight);
            return 1;
        }
        break;
    }
    return 0;
}

// .text:0x80017340 size:0x24C
BOOL ModelLoadRunnerAnimStep(int idx) {
    ModelActor* actor = &gModelSystem.actorData[idx];
    BOOL found[4];
    ModelActor* other;
    int j;
    int i;
    int entry;
    int index;

    if (gModelSystem._2D8D == 0) {
        found[0] = FALSE;
        found[1] = FALSE;
        found[2] = FALSE;
        found[3] = FALSE;
        for (i = 0; i < 4; i++) {
            index = i + 9;
            for (j = 0; j < 4; j++) {
                other = gModelSystem.actors[index];
                if (other != NULL) {
                    if (actor->_252 == gModelSystem._2D89[j]) {
                        actor->anims[1] = gModelSystem._2CB0[j];
                        return TRUE;
                    }
                    if (other->_252 == gModelSystem._2D89[j]) {
                        found[j] = TRUE;
                        break;
                    }
                }
            }
        }
        for (j = 0; j < 4; j++) {
            if (!found[j]) {
                gModelSystem._2D89[j] = -1;
            }
        }
        for (j = 0; j < 4; j++) {
            if (gModelSystem._2D89[j] < 0) {
                break;
            }
        }
        gModelSystem._2D89[j] = actor->_252;
        actor->anims[1] = gModelSystem._2CB0[j];
        if (g_d_GameSettings.GameModeSelected == GAME_TYPE_PRACTICE) {
            entry = actor->_252 * 19 + 11;
        } else {
            entry = actor->_252 * 19 + 3;
        }
        ARAMTransfer(&lbl_803CB790[entry], actor->anims[1], 0, 0);
        gModelSystem._2D8D = 1;
    } else if (gDvdSys.transfer.idle == 1) {
        ANIMGet(actor->anims[1]);
        return TRUE;
    }
    return FALSE;
}

// .text:0x80017098 size:0x2A8
BOOL ModelStartCharLoad(int team, int player, int arg2, int slot, int arg4, int arg5) {
    ModelLoadReq* req;
    ModelActor* actor;
    BOOL same;
    int i;
    int j;

    if (arg5 >= 0) {
        req = InsertQueue(ModelCharLoadTask, 0);
        i = slot;
    } else {
        for (i = 0; i < 13; i++) {
            same = FALSE;
            if (gModelSystem.actorData[i]._252 == inMemRoster[team][player].stats.CharID &&
                gModelSystem.actorData[i]._25A == inMemRoster[team][player].stats.FieldingArm &&
                gModelSystem.actorData[i]._25B == inMemRoster[team][player].stats.BattingStance &&
                gModelSystem.actorData[i]._257 == (s8)player) {
                same = TRUE;
            }
            if (gModelSystem.actorData[i]._256 == team && same && gModelSystem.actorData[i]._258 == arg2 && gModelSystem.actorData[i]._259 == arg4) {
                gModelSystem._2D77 = 0;
                gModelSystem._2D6A[i] = slot;
                gModelSystem._2D79 = i;
                actor = &gModelSystem.actorData[i];
                gModelSystem.actorData[i]._254 = slot;
                for (j = 0; j < 13; j++) {
                    if (gModelSystem.actors[j] == actor) {
                        gModelSystem.actors[j] = NULL;
                        break;
                    }
                }
                gModelSystem.actors[slot] = actor;
                return TRUE;
            }
        }
        req = InsertQueue(ModelCharLoadTask, 0);
        if (slot >= 9) {
            for (i = 9; i < 13; i++) {
                if (gModelSystem._2D6A[i] < 0) {
                    break;
                }
            }
        } else {
            for (i = 0; i < 13; i++) {
                if (gModelSystem._2D6A[i] < 0) {
                    break;
                }
            }
        }
    }
    req->_14 = 0;
    req->_1C = i;
    req->_19 = team;
    req->_1A = player;
    req->_1B = arg2;
    req->_15 = slot;
    req->_1D = arg4;
    if (arg5 < 0) {
        req->_16 = inMemRoster[team][player].stats.CharID;
    } else {
        req->_16 = arg5;
    }
    gModelSystem._2D6A[i] = slot;
    gModelSystem._2D77 = 1;
    gModelSystem._2D79 = i;
    return FALSE;
}

// .text:0x80016F7C size:0x11C
BOOL ModelLoadMinigameAnimsStep(void) {
    ModelActor* src;
    ModelActor* dst;
    int i;

    if (gModelSystem._2D8E == 0) {
        gModelSystem._2D8E = 1;
        gModelSystem._2D8D = 0;
        gModelSystem._2D88 = 0;
    }
    while (TRUE) {
        if (ModelLoadActorAnimsStep(&gModelSystem.actorData[gModelSystem._2D88])) {
            if (g_d_GameSettings.GameModeSelected == GAME_TYPE_TOY_FIELD) {
                src = &gModelSystem.actorData[gModelSystem._2D88];
                dst = &gModelSystem.actorData[gModelSystem._2D88 + 4];
                for (i = 0; i < 7; i++) {
                    dst->anims[i] = src->anims[i];
                }
            }
            gModelSystem._2D88++;
            if (gModelSystem._2D88 >= 4) {
                return TRUE;
            }
        } else {
            return FALSE;
        }
    }
}

// .text:0x80016B60 size:0x41C
BOOL ModelLoadActorAnimsStep(ModelActor* actor) {
    int entry;

    if (gModelSystem._2D8D == 0) {
        gModelSystem._2D8D = 1;
    }
    if (gModelSystem._2D8D == 1) {
        actor->anims[2] = gModelSystem.rows[actor->_255]._00;
        if (g_d_GameSettings.GameModeSelected == GAME_TYPE_MINIGAMES) {
            entry = actor->_252 * 19 + 13;
        } else {
            entry = actor->_252 * 19 + 4;
        }
        ARAMTransfer(&lbl_803CB790[entry], actor->anims[2], 0, 0);
        gModelSystem._2D8D = 2;
    } else if (gModelSystem._2D8D == 2) {
        if (gDvdSys.transfer.idle == 1) {
            ANIMGet(actor->anims[2]);
            gModelSystem._2D8D = 3;
        }
    } else if (gModelSystem._2D8D == 3) {
        actor->anims[1] = gModelSystem.rows[actor->_255]._04;
        if (g_d_GameSettings.GameModeSelected == GAME_TYPE_PRACTICE) {
            entry = actor->_252 * 19 + 11;
        } else if (g_d_GameSettings.GameModeSelected == GAME_TYPE_TOY_FIELD) {
            entry = actor->_252 * 19 + 14;
        } else {
            entry = actor->_252 * 19 + 12;
        }
        ARAMTransfer(&lbl_803CB790[entry], actor->anims[1], 0, 0);
        gModelSystem._2D8D = 4;
    } else if (gModelSystem._2D8D == 4) {
        if (gDvdSys.transfer.idle == 1) {
            ANIMGet(actor->anims[1]);
            gModelSystem._2D8D = 5;
        }
    } else if (gModelSystem._2D8D == 5) {
        actor->anims[3] = gModelSystem.rows[actor->_255]._08;
        if (g_d_GameSettings.minigamesEnabled != 0 || g_d_GameSettings.GameModeSelected == GAME_TYPE_PRACTICE) {
            entry = actor->_252 * 19 + 18;
        } else {
            entry = actor->_252 * 19 + 5;
        }
        ARAMTransfer(&lbl_803CB790[entry], actor->anims[3], 0, 0);
        gModelSystem._2D8D = 6;
    } else if (gModelSystem._2D8D == 6) {
        if (gDvdSys.transfer.idle == 1) {
            ANIMGet(actor->anims[3]);
            actor->anims[0] = gModelSystem.rows[0]._0C;
            gModelSystem._2D8D = 9;
        }
    } else if (gModelSystem._2D8D == 7) {
        actor->anims[0] = gModelSystem.rows[actor->_255]._0C;
        if (g_d_GameSettings.GameModeSelected == GAME_TYPE_MINIGAMES) {
            entry = actor->_252 * 19 + 9;
        } else if (g_d_GameSettings.GameModeSelected == GAME_TYPE_PRACTICE) {
            entry = actor->_252 * 19 + 10;
        } else {
            entry = actor->_252 * 19 + 2;
        }
        ARAMTransfer(&lbl_803CB790[entry], actor->anims[0], 0, 0);
        gModelSystem._2D8D = 8;
    } else if (gModelSystem._2D8D == 8) {
        if (gDvdSys.transfer.idle == 1) {
            ANIMGet(actor->anims[0]);
            gModelSystem._2D8D = 9;
        }
    } else if (gModelSystem._2D8D == 9) {
        actor->anims[5] = gModelSystem.rows[actor->_255].buf;
        ARAMTransfer(&lbl_803CB790[actor->_252 * 19 + 16], actor->anims[5], 0, 0);
        gModelSystem._2D8D = 10;
    } else if (gModelSystem._2D8D == 10) {
        if (gDvdSys.transfer.idle == 1) {
            ANIMGet(actor->anims[5]);
            gModelSystem._2D8D = 0;
            return TRUE;
        }
    }
    return FALSE;
}

static inline BOOL loadUmpireAnim(int idx) {
    ModelActor* actor = &gModelSystem.actorData[idx];

    if (gModelSystem._2D8D == 0) {
        gModelSystem._2D8D = 1;
        gModelSystem._2D7F[idx] = actor->_252;
        actor->anims[5] = gModelSystem.bufs[4];
        ARAMTransfer(&lbl_803CB790[actor->_252 * 19 + 17], actor->anims[5], 0, 0);
    } else if (gDvdSys.transfer.idle == 1) {
        ANIMGet(actor->anims[5]);
        return TRUE;
    }
    return FALSE;
}

static inline BOOL loadPlayerAnim(int idx) {
    ModelActor* actor = &gModelSystem.actorData[idx];

    if (gModelSystem._2D8D == 0) {
        gModelSystem._2D8D = 1;
        gModelSystem._2D7F[idx] = actor->_252;
        if (g_d_GameSettings.GameModeSelected == GAME_TYPE_PRACTICE) {
            actor->anims[5] = gModelSystem.bufs[0];
            LoadQueueCharAnimFile(actor->_252, actor->anims[5]);
        } else if (idx >= 9) {
            actor->anims[5] = gModelSystem.bufs[0];
            ARAMTransfer(&lbl_803CB790[actor->_252 * 19 + 16], actor->anims[5], 0, 0);
        } else {
            actor->anims[5] = gModelSystem.rows[idx].buf;
            LoadQueueCharAnimFile(actor->_252, actor->anims[5]);
        }
    } else if (gDvdSys.transfer.idle == 1) {
        ANIMGet(actor->anims[5]);
        return TRUE;
    }
    return FALSE;
}

// Slot zero uses an offset local to the caller. The indexed slot uses one local to loadFaceAnim.
static inline u8 loadFaceAnimWithOffset(u8 charId, int idx, int slot, u32* actorOffset) {
    s16 id = lbl_800EEB18[charId];

    if (id == -1 || (*actorOffset = idx * sizeof(ModelActor),
                     ((void**)gModelSystem.actorData[idx]._08)[4] == NULL)) {
        gModelSystem.actorData[idx]._2C = NULL;
        return TRUE;
    }
    if (lbl_803CBBFA == 0) {
        LoadQueueFaceAnimFile(id, lbl_80118220[slot].files);
        lbl_803CBBFA = 1;
    }
    if (gDvdSys.transfer.idle == 1) {
        lbl_80118220[slot].charId = charId;
        lbl_80118220[slot]._61 = idx;
        lbl_80118220[slot].state.hdr = (AnimHdr*)lbl_80118220[slot].files;
        AnimInst_Init(((void**)gModelSystem.actorData[idx]._08)[4], &lbl_80118220[slot].state);
        ((ModelActor*)((u8*)&gModelSystem.actorData + *actorOffset))->_2C = &lbl_80118220[slot];
        lbl_803CBBFA = 0;
        return TRUE;
    }
    return FALSE;
}

static inline u8 loadFaceAnim(u8 charId, int idx) {
    u32 offset;

    return loadFaceAnimWithOffset(charId, idx, idx, &offset);
}

// .text:0x80016710 size:0x450
BOOL ModelLoadPickedCharStep(int charId, int idx) {
    u32 actorOffset;

    if (gModelSystem._2D77 == 6) {
        return TRUE;
    }
    if (gModelSystem._2D77 == 1) {
        return FALSE;
    }
    if (gModelSystem._2D77 == 2) {
        gModelSystem.actors[idx] = &gModelSystem.actorData[idx];
        gModelSystem._2D8D = 0;
        gModelSystem._2D77 = 3;
    }
    if (gModelSystem._2D77 == 3) {
        if (!loadPlayerAnim(idx)) {
            return FALSE;
        }
        gModelSystem._2D77 = 4;
    }
    if (gModelSystem._2D77 == 4) {
        if (g_d_GameSettings.GameModeSelected == GAME_TYPE_PRACTICE) {
            if (!loadFaceAnimWithOffset(charId, idx, 0, &actorOffset)) {
                return FALSE;
            }
        } else if (!loadFaceAnim(charId, idx)) {
            return FALSE;
        }
        gModelSystem._2D77 = 5;
    }
    if (gModelSystem._2D77 == 5) {
        if (g_d_GameSettings.GameModeSelected == GAME_TYPE_PRACTICE) {
            if (!LoadPlayerSlotModelBuffer(&gModelSystem.actorData[idx])) {
                return FALSE;
            }
        } else if (!LoadPlayerModelBuffers(&gModelSystem.actorData[idx])) {
            return FALSE;
        }
        return TRUE;
    }
    ModelStartCharLoad(0, 0, 0, idx, 1, charId);
    return FALSE;
}

// .text:0x80016344 size:0x3CC
BOOL ModelLoadSingleCharStep(int charId, int idx, u8 flag, int player) {
    u32 actorOffset;

    if (gModelSystem._2D77 == 6) {
        return TRUE;
    }
    if (gModelSystem._2D77 == 1) {
        return FALSE;
    }
    if (gModelSystem._2D77 == 2) {
        gModelSystem.actors[idx] = &gModelSystem.actorData[idx];
        gModelSystem.actors[idx]->_25A = flag;
        gModelSystem.actors[idx]->_25B = flag;
        gModelSystem._2D8D = 0;
        gModelSystem._2D77 = 3;
    }
    if (gModelSystem._2D77 == 3) {
        if (idx == 12) {
            if (!loadUmpireAnim(idx)) {
                return FALSE;
            }
        } else if (!loadPlayerAnim(idx)) {
            return FALSE;
        }
        gModelSystem._2D77 = 4;
    }
    if (gModelSystem._2D77 == 4) {
        if (!loadFaceAnimWithOffset(charId, idx, 0, &actorOffset)) {
            return FALSE;
        }
        gModelSystem._2D77 = 5;
    }
    if (gModelSystem._2D77 == 5) {
        if (!LoadPlayerSlotModelBuffer(&gModelSystem.actorData[idx])) {
            return FALSE;
        }
        gModelSystem._2D77 = 0;
        return TRUE;
    }
    ModelStartCharLoad(0, player, 1, idx, 1, charId);
    return FALSE;
}

// Both bench paths use this loader. One passes the selected slot by value.
// The other records the slot in its caller when it resets the animation.
#define DEFINE_FACE_LOADER(name, arg, initial, slot)                            \
static inline u8 name(ModelActor* actor, u8 charId, int idx, arg) {             \
    s16 id;                                                                     \
    ModelSub2C* sub;                                                            \
                                                                                \
    lbl_80118220[initial].state._59 = 0;                                        \
    id = lbl_800EEB18[charId];                                                  \
    if (id == -1 || ((void**)actor->_08)[4] == NULL) {                          \
        actor->_2C = NULL;                                                      \
        return TRUE;                                                            \
    }                                                                           \
    if (lbl_803CBBFA == 0) {                                                    \
        LoadQueueFaceAnimFile(id, lbl_80118220[slot].files);                              \
        lbl_803CBBFA = 1;                                                       \
    }                                                                           \
    if (gDvdSys.transfer.idle == 1) {                                      \
        sub = &lbl_80118220[slot];                                              \
        sub->charId = charId;                                                   \
        sub->_61 = idx;                                                         \
        sub->state.hdr = (AnimHdr*)sub->files;                                  \
        AnimInst_Init(((void**)actor->_08)[4], &sub->state);                      \
        actor->_2C = sub;                                                       \
        lbl_803CBBFA = 0;                                                       \
        return TRUE;                                                            \
    }                                                                           \
    return FALSE;                                                               \
}

DEFINE_FACE_LOADER(loadFaceAnimAt, s32 n, n, n)
DEFINE_FACE_LOADER(loadFaceAnimSlot, s32* slot, *slot = lbl_803CBC28, *slot)

#undef DEFINE_FACE_LOADER

#define DEFINE_FACE_LOOKUP(name, args, load)                                                    \
static inline u8 name args {                                                                    \
    u8 ready;                                                                                   \
    u8 charId = actor->_252;                                                                    \
    ModelSub2C* sub;                                                                            \
    int i;                                                                                      \
                                                                                                \
    if (lbl_803CBBF9 == 0) {                                                                    \
        for (i = 0; lbl_80118220[i]._61 != -2; i++) {                                           \
            if (charId == lbl_80118220[i].charId && lbl_80118220[i]._61 == -1) {                \
                sub = &lbl_80118220[i];                                                         \
                actor->_2C = sub;                                                               \
                sub->charId = charId;                                                           \
                sub->_61 = idx;                                                                 \
                sub->state.file = ((void**)actor->_08)[4];                                      \
                ready = TRUE;                                                                   \
                goto done;                                                                      \
            }                                                                                   \
        }                                                                                       \
        lbl_803CBBF9 = 1;                                                                       \
        for (i = 0; lbl_80118220[i]._61 != -2; i++) {                                           \
            if (lbl_80118220[i]._61 == -1) {                                                    \
                break;                                                                          \
            }                                                                                   \
        }                                                                                       \
        lbl_803CBC28 = i;                                                                       \
    }                                                                                           \
    if (load) {                                                                                 \
        lbl_803CBBF9 = 0;                                                                       \
        ready = TRUE;                                                                           \
    } else {                                                                                    \
        ready = FALSE;                                                                          \
    }                                                                                           \
done:                                                                                           \
    return ready;                                                                               \
}

DEFINE_FACE_LOOKUP(findFaceAnim, (ModelActor* actor, u8 idx),
                   loadFaceAnimAt(actor, charId, idx, lbl_803CBC28))
DEFINE_FACE_LOOKUP(findFaceAnimSlot, (u8 idx, ModelActor* actor, s32* slot),
                   loadFaceAnimSlot(actor, charId, idx, slot))

#undef DEFINE_FACE_LOOKUP

static inline void prepareBenchFaces(void) {
    if (lbl_803CB7C2 != 0) {
        lbl_803CB7C2 = 0;
        if (lbl_803CBC34[0] != 0) {
            lbl_803CBC2C = 0;
            lbl_803CBBF8 = 9;
        } else {
            if (lbl_803CBC34[1] != 0) {
                lbl_803CBC2C = 0;
                lbl_803CBBF8++;
            }
            if (lbl_803CBC34[2] != 0) {
                lbl_803CBBF8++;
                if (lbl_803CBC34[1] == 0) {
                    lbl_803CBC2C = 1;
                }
            }
        }
    }
}

static inline u8 loadBenchFaceSlot(s32* slot) {
    prepareBenchFaces();
    if (lbl_803CBBF8 == 0) {
        return TRUE;
    }
    if (findFaceAnimSlot(lbl_803CBBF0 + lbl_803CBC2C, gModelSystem.actors[lbl_803CBBF0 + lbl_803CBC2C], slot)) {
        lbl_803CBBF0++;
    }
    if (lbl_803CBBF8 == lbl_803CBBF0) {
        lbl_803CBBF0 = 0;
        return TRUE;
    }
    return FALSE;
}

static inline u8 loadBenchFaces(ModelActor** active) {
    u8 idx;

    prepareBenchFaces();
    if (lbl_803CBBF8 == 0) {
        return TRUE;
    }
    *active = gModelSystem.actors[lbl_803CBBF0 + lbl_803CBC2C];
    idx = lbl_803CBBF0 + lbl_803CBC2C;
    if (findFaceAnim(*active, idx)) {
        lbl_803CBBF0++;
    }
    if (lbl_803CBBF8 == lbl_803CBBF0) {
        lbl_803CBBF0 = 0;
        return TRUE;
    }
    return FALSE;
}

static inline u8 loadBenchPoses(void) {
    if (LoadPlayerSlotModelBuffer(gModelSystem.actors[lbl_803CBBF0])) {
        lbl_803CBBF0++;
    }
    if (lbl_803CBBF0 == 9) {
        lbl_803CBBF0 = 0;
        return TRUE;
    }
    return FALSE;
}

// .text:0x8001594C size:0x9F8
BOOL ModelsLoadStep(int team) {
    s32 slot;
    ModelActor* actor;
    int i;
    int j;

    if (gModelSystem._2D77 == 1) {
        return FALSE;
    }
    if (gModelSystem._2D77 == 2) {
        gModelSystem.actors[gModelSystem._2D7B] = &gModelSystem.actorData[gModelSystem._2D79];
        gModelSystem._2D77 = 0;
        gModelSystem._2D7B++;
    }
    if (gModelSystem._2D7B == 9) {
        gModelSystem._2D8E = 0;
        gModelSystem._2D7B = 10;
    }
    if (gModelSystem._2D7C == 0) {
        if (gModelSystem._2D7B == 10) {
            if (!ModelLoadTeamAnimSet2Step(team)) {
                return FALSE;
            }
            gModelSystem._2D7B = 11;
        }
        if (gModelSystem._2D7B == 11) {
            if (!loadBenchFaceSlot(&slot)) {
                return FALSE;
            }
            gModelSystem._2D7B = 12;
        }
        if (gModelSystem._2D7B == 12) {
            if (!loadBenchPoses()) {
                return FALSE;
            }
            return TRUE;
        }
    } else {
        if (gModelSystem._2D7B == 10) {
            if (!ModelLoadTeamEndGameAnimsStep(team)) {
                return FALSE;
            }
            gModelSystem._2D7B = 11;
        }
        if (gModelSystem._2D7B == 11) {
            if (!loadBenchFaces(&actor)) {
                return FALSE;
            }
            gModelSystem._2D7B = 12;
        }
        if (gModelSystem._2D7B == 12) {
            if (!loadBenchPoses()) {
                return FALSE;
            }
            return TRUE;
        }
    }
    for (i = 0; i < 9; i++) {
        if (gModelSystem.actors[i] != NULL) {
            for (j = 0; j < 9; j++) {
                if (gModelSystem.actors[i]->_252 == inMemRoster[team][lbl_80354720[team][j].rosterIndex].stats.CharID) {
                    break;
                }
            }
            if (j >= 9) {
                ModelRelease(i);
            }
        }
    }
    for (i = 0; i < 9; i++) {
        if ((s8)gModelSystem._2D7B == lbl_80354720[team][i].position) {
            break;
        }
    }
    if (ModelStartCharLoad(team, i, 0, gModelSystem._2D7B, 0, -1)) {
        gModelSystem._2D77 = 2;
    }
    return FALSE;
}

// .text:0x80015468 size:0x4E4
BOOL ModelLoadTeamAnimSet2Step(int team) {
    if (gModelSystem._2D8E == 0) {
        BOOL found[9];
        int j;
        int i;
        s32 k;

        gModelSystem._2D8E = 1;
        gModelSystem._2D88 = -1;
        for (k = 0; k < 9; k++) {
            found[k] = FALSE;
        }
        for (i = 0; i <= 8; i++) {
            for (j = 0; j < 9; j++) {
                if (gModelSystem.actors[i] != NULL && gModelSystem.actors[i]->_252 == gModelSystem._2D7F[j]) {
                    found[j] = TRUE;
                    break;
                }
            }
        }
        for (j = 0; j < 9; j++) {
            if (!found[j]) {
                gModelSystem._2D7F[j] = -1;
            }
        }
    }
    if (gModelSystem._2D8E == 1) {
        int j;
        int i;

        for (i = 0; i <= 8; i++) {
            for (j = 0; j < 9; j++) {
                if (gModelSystem.actors[i]->_252 == gModelSystem._2D7F[j]) {
                    gModelSystem.actors[i]->anims[2] = gModelSystem.bufs[j + 5];
                    break;
                }
            }
            if (j >= 9) {
                gModelSystem._2D8D = 0;
                gModelSystem._2D8E = 2;
                gModelSystem._2D88 = i;
                break;
            }
        }
        if (i > 8) {
            return TRUE;
        }
    }
    if (gModelSystem._2D8E == 2 && loadBenchAnim()) {
        gModelSystem._2D8E = 1;
    }
    return FALSE;
}

// .text:0x8001500C size:0x45C
BOOL ModelLoadRunnerStep(int team, int player, int idx) {
    BOOL result;

    if (gModelSystem._2D77 == 1) {
        return FALSE;
    }
    if (gModelSystem._2D77 == 2) {
        gModelSystem.actors[idx] = &gModelSystem.actorData[gModelSystem._2D79];
        gModelSystem._2D8D = 0;
        gModelSystem._2D77 = 3;
    }
    if (gModelSystem._2D77 == 3) {
        if (ModelLoadRunnerAnimStep(gModelSystem._2D79)) {
            if (gModelSystem._2D78 != 0 && gModelSystem.actors[idx]->_2C != NULL) {
                if (gModelSystem.actors[idx]->_30 == NULL) {
                    gModelSystem._2D77 = 5;
                    return FALSE;
                }
                gModelSystem._2D77 = 0;
                return TRUE;
            }
            if (lbl_803CBC34[3] != 0) {
                gModelSystem._2D77 = 4;
            } else if (lbl_803CBC34[4] != 0 && idx == 9) {
                gModelSystem._2D77 = 4;
            } else {
                gModelSystem._2D77 = 5;
            }
        } else {
            return FALSE;
        }
    }
    if (gModelSystem._2D77 == 4) {
        if (findFaceAnim(gModelSystem.actors[idx], idx)) {
            if (gModelSystem._2D78 != 0 && gModelSystem.actors[idx]->_30 != NULL) {
                gModelSystem._2D77 = 0;
                return TRUE;
            }
            gModelSystem._2D77 = 5;
        } else {
            return FALSE;
        }
    }
    if (gModelSystem._2D77 == 5) {
        if (LoadPlayerSlotModelBuffer(gModelSystem.actors[idx])) {
            gModelSystem._2D77 = 0;
            return TRUE;
        }
        return FALSE;
    }
    if (idx == 9) {
        gModelSystem._2D78 = ModelStartCharLoad(team, player, 1, idx, 1, -1);
    } else {
        gModelSystem._2D78 = ModelStartCharLoad(team, player, 1, idx, 0, -1);
    }
    result = gModelSystem._2D78;
    if (gModelSystem._2D78 != 0) {
        if (idx == 9) {
            gModelSystem._2D77 = 2;
            return FALSE;
        }
        if (gModelSystem.actors[idx]->_30 == NULL) {
            gModelSystem._2D77 = 5;
            return FALSE;
        }
    }
    return result;
}

// .text:0x80014F40 size:0xCC
BOOL ModelPreloadRunnerModelStep(int id) {
    if (id < 0) {
        return TRUE;
    }
    if (gModelSystem._2D46 <= 1) {
        int idx = id * 19 + 1;
        if ((s8)gDvdSys.transfer.idle != 1) {
            gModelSystem._2D46 = 1;
            return FALSE;
        }
        ARAMTransfer(&lbl_803CB790[idx], gModelSystem._2D3C, 0, 0);
        gModelSystem._2D46 = 2;
    } else if (gDvdSys.transfer.idle == 1) {
        gModelSystem._2D44 = id;
        gModelSystem._2D46 = 0;
        return TRUE;
    }
    return FALSE;
}

// .text:0x80014E50 size:0xF0
BOOL ModelPreloadBatterModelStep(int id) {
    if (id < 0) {
        return TRUE;
    }
    if (gModelSystem._2D5E <= 1) {
        int idx = id * 19;
        if (gDvdSys.transfer.idle != 1) {
            gModelSystem._2D5E = 1;
            return FALSE;
        }
        if (LoadQueueRequest(id, gModelSystem._2D54) == NULL) {
            ARAMTransfer(&lbl_803CB790[idx], gModelSystem._2D54, 0, 0);
        }
        gModelSystem._2D5E = 2;
    } else if (gLoadQueue._1E8 == 0 && gDvdSys.transfer.idle == 1) {
        gModelSystem._2D5C = id;
        gModelSystem._2D5E = 0;
        return TRUE;
    }
    return FALSE;
}

// .text:0x80014D4C size:0x104
BOOL ModelPreloadBatterAnimStep(int id) {
    int idx;

    if (id < 0) {
        return TRUE;
    }
    if (gModelSystem._2D50 == id) {
        return TRUE;
    }
    if (gModelSystem._2D52 <= 1) {
        if (g_d_GameSettings.GameModeSelected == GAME_TYPE_PRACTICE) {
            idx = id * 19 + 10;
        } else {
            idx = id * 19 + 2;
        }
        if (gDvdSys.transfer.idle != 1) {
            gModelSystem._2D52 = 1;
            return FALSE;
        }
        ARAMTransfer(&lbl_803CB790[idx], gModelSystem._2D48, 0, 0);
        gModelSystem._2D52 = 2;
    } else if (gDvdSys.transfer.idle == 1) {
        gModelSystem._2D50 = id;
        gModelSystem._2D52 = 0;
        return TRUE;
    }
    return FALSE;
}

static inline BOOL loadBenchAnim(void) {
    ModelActor* actor = &gModelSystem.actorData[gModelSystem.actors[gModelSystem._2D88]->_255];
    int i;

    if (gModelSystem._2D8D == 0) {
        for (i = 0; i < 9; i++) {
            if (gModelSystem._2D7F[i] < 0) {
                break;
            }
        }
        gModelSystem._2D7F[i] = actor->_252;
        if (gModelSystem._2D7C == 0) {
            actor->anims[2] = gModelSystem.bufs[i + 5];
            ARAMTransfer(&lbl_803CB790[actor->_252 * 19 + 4], actor->anims[2], 0, 0);
        } else {
            actor->anims[5] = gModelSystem.bufs[i + 5];
            ARAMTransfer(&lbl_803CB790[actor->_252 * 19 + 17], actor->anims[5], 0, 0);
        }
        gModelSystem._2D8D = 1;
    } else if (gDvdSys.transfer.idle == 1) {
        if (gModelSystem._2D7C == 0) {
            ANIMGet(actor->anims[2]);
        } else {
            ANIMGet(actor->anims[5]);
        }
        return TRUE;
    }
    return FALSE;
}

// .text:0x80014A18 size:0x334
BOOL ModelLoadTeamEndGameAnimsStep(int team) {
    int j;
    int i;
    s32 k;

    if (gModelSystem._2D8E == 0) {
        gModelSystem._2D8E = 1;
        gModelSystem._2D88 = -1;
        for (k = 0; k < 9; k++) {
            gModelSystem._2D7F[k] = -1;
        }
    }
    if (gModelSystem._2D8E == 1) {
        for (i = 0; i <= 8; i++) {
            for (j = 0; j < 9; j++) {
                if (gModelSystem.actors[i]->_252 == gModelSystem._2D7F[j]) {
                    gModelSystem.actors[i]->anims[5] = gModelSystem.bufs[j + 5];
                    break;
                }
            }
            if (j >= 9) {
                gModelSystem._2D8D = 0;
                gModelSystem._2D8E = 2;
                gModelSystem._2D88 = i;
                break;
            }
        }
        if (i > 8) {
            return TRUE;
        }
    }
    if (gModelSystem._2D8E == 2 && loadBenchAnim()) {
        gModelSystem._2D8E = 1;
    }
    return FALSE;
}

// .text:0x80014990 size:0x88
void ModelSlotInitAnimInst(s32 idx, void* file, void* hdr) {
    ModelActor* actor;
    ModelSub2C* sub;

    if (idx < 0 || idx >= 13 || (actor = gModelSystem.actors[idx]) == NULL) {
        return;
    }
    sub = &lbl_80118220[idx];
    actor->_2C = sub;
    sub->charId = actor->_252;
    sub->_61 = actor->_254;
    sub->state.hdr = hdr;
    sub->state.file = file;
    AnimInst_Init(file, &sub->state);
}

// .text:0x800145F8 size:0x398
void ModelAllocRosterBuffers(BOOL all) {
    u32 size;
    s16 idx;
    u32 t;
    u32 max = 0;
    int p;
    int k;
    u32 i;

    if (!all) {
        for (t = 0; t < 2; t++) {
            for (p = 0; p < 9; p++) {
                idx = lbl_800EEAAC[inMemRoster[t][p].stats.CharID];
                if (idx >= 0) {
                    for (k = 0; k < 6; k++) {
                        size = lbl_803CB7A8[idx + k].size & 0x0FFFFFFF;
                        if (max < size) {
                            max = size;
                        }
                    }
                }
            }
        }
    } else {
        for (i = 0; i < 54; i++) {
            idx = lbl_800EEAAC[i];
            if (idx >= 0) {
                for (k = 0; k < 6; k++) {
                    size = lbl_803CB7A8[idx + k].size & 0x0FFFFFFF;
                    if (max < size) {
                        max = size;
                    }
                }
            }
        }
    }
    size = (max + 31) & ~31;
    lbl_803CBC24 = _OSAllocFromHeap(32, size * 26);
    for (i = 0; i < 13; i++) {
        gModelSystem.poses[i].parts[0].files = (void**)((u8*)lbl_803CBC24 + size * (i * 2));
        gModelSystem.poses[i].parts[1].files = (void**)((u8*)lbl_803CBC24 + size * (i * 2 + 1));
    }
    for (i = 0; i < 13; i++) {
        gModelSystem.poses[i]._CF = -1;
        gModelSystem.poses[i]._D1 = -1;
        gModelSystem.poses[i]._D0 = -1;
        gModelSystem.poses[i]._CD = 0xFF;
        gModelSystem.poses[i]._CE = 0xFF;
        gModelSystem.poses[i].tex = NULL;
        gModelSystem.poses[i]._CC = 0;
        gModelSystem.poses[i].parts[0].modelSlot = i * 2;
        gModelSystem.poses[i].parts[1].modelSlot = i * 2 + 1;
    }
}

// .text:0x80014204 size:0x3F4
void ModelAllocPlayerBuffers(s32 count) {
    s32 max = 0;
    s32 size;
    s32 i;
    int j;
    int k;

    for (i = 0, j = 0; i < 54; i++) {
        if (lbl_800EEAAC[i] >= 0) {
            for (k = 0; k < 6; k++) {
                size = lbl_803CB7A8[j * 6 + k].size & 0x0FFFFFFF;
                if (max < size) {
                    max = size;
                }
            }
            j++;
        }
    }
    max = (max + 31) & ~31;
    lbl_803CBC24 = _OSAllocFromHeap(32, count * (max * 6));
    for (i = 0; i < count * 3; i++) {
        gModelSystem.poses[i].parts[0].files = (void**)((u8*)lbl_803CBC24 + max * (i * 2));
        gModelSystem.poses[i].parts[1].files = (void**)((u8*)lbl_803CBC24 + max * (i * 2 + 1));
    }
    for (i = 0; i < count * 3; i++) {
        gModelSystem.poses[i]._D0 = -1;
        gModelSystem.poses[i]._D1 = -1;
        gModelSystem.poses[i]._CF = -1;
        gModelSystem.poses[i]._CE = 0xFF;
        gModelSystem.poses[i]._CD = 0xFF;
        gModelSystem.poses[i].tex = NULL;
        gModelSystem.poses[i]._CC = 0;
        gModelSystem.poses[i].parts[0].modelSlot = i * 2;
        gModelSystem.poses[i].parts[1].modelSlot = i * 2 + 1;
    }
}

static inline void restorePartDispObj(int idx, int part) {
    ModelActor* actor = gModelSystem.actors[idx];
    ModelPose* pose;
    ModelNode** p;
    ModelNode* model;
    int n;
    ModelNode* src;
    int joint;
    ModelNode* bone;
    int k;

    if (actor != NULL) {
        joint = gModelSystem.actors[idx]->joints[lbl_803CB7B4[part]];
    } else {
        joint = 0xFFFF;
    }
    if (joint == 0xFFFF) {
        return;
    }
    k = 0;
    do {
        model = actor->models[k];
        if (lbl_800EEAAC[actor->_252] >= 0 && actor->_30 != NULL) {
            pose = actor->_30;
            bone = model->bones[joint];
            src = partModel(pose, part);
            if (src == NULL) {
                return;
            }
            p = &src->bones[n = src->numBones];
            do {
                p--;
                n--;
                if ((*p)->dispObj != NULL) {
                    bone->dispObj = (*p)->dispObj;
                    return;
                }
            } while (n != 0);
            return;
        }
    } while (k-- != 0);
}

static inline void relocateFiles(ModelSub2C* sub) {
    if (sub->files[0] != NULL) {
        sub->files[0] = (u8*)sub->files + (u32)sub->files[0];
    }
    if (sub->files[1] != NULL) {
        sub->files[1] = (u8*)sub->files + (u32)sub->files[1];
    }
    if (sub->files[2] != NULL) {
        sub->files[2] = (u8*)sub->files + (u32)sub->files[2];
    }
    if (sub->files[3] != NULL) {
        sub->files[3] = (u8*)sub->files + (u32)sub->files[3];
    }
}

// The pose loop reads the layout index directly and keeps the table address for the other files.
// Expand in both callers to preserve the local register order in FixupAnimSetActor.
#define SETUP_MODEL_PART(sub, tex, layoutIdx, idx)                          \
    do {                                                                    \
        void* layout;                                                       \
        void* geo;                                                          \
        ModelSlot* slot;                                                    \
                                                                            \
        slot = &gModelSystem._013C->slots[(sub)->modelSlot];                \
        layout = (sub)->files[(layoutIdx)];                                 \
        geo = (sub)->files[(idx)[1]];                                       \
        LoadActorLayout(layout);                                            \
        convertGeometryAndSknHeader(geo, NULL);                             \
        haveActLayoutPointToGeoHeader(layout, geo);                         \
        GEOSetTexPalette(geo, (tex));                                            \
        SmallActorSlotInit(gModelSystem._013C, (sub)->modelSlot,                   \
                    (sub)->modelSlot, layout);                              \
        if ((sub)->files[2] != NULL) {                                      \
            AnimHdr_Relocate((sub)->files[(idx)[2]]);                            \
            AnimHdr_Bind((sub)->files[(idx)[2]], (struct Model*)slot);       \
        }                                                                   \
        (sub)->state.hdr = (sub)->files[(idx)[3]];                          \
        AnimInst_Init((sub)->files[(idx)[2]], &(sub)->state);                 \
    } while (0)

// The part selectors run in reverse order. Each pair of files starts at 0, 2 or 4.
static inline u8 loadPosePart(ModelPose* pose, u8 other, BOOL first, BOOL has, void* tex, u8* indices) {
    ModelSub2C* sub;
    int type;
    u8 same = first == has;

    if (lbl_803CBC0C == 0 && gDvdSys.transfer.idle == 1) {
        int base = 1 - other;
        if (first && other != pose->_CD) {
            type = 3 - other;
        } else if ((s32)same != 0) {
            type = 5 - other;
        } else {
            type = base;
        }
        if (other) {
            lbl_803CBC1C = &pose->parts[0];
        } else {
            lbl_803CBC1C = &pose->parts[1];
        }
        lbl_803CBC0C = 1;
        LoadQueueCharModelFiles(pose->_CF, type, lbl_803CBC1C->files);
    }
    if (gLoadQueue._1E8 == 0) {
        sub = lbl_803CBC1C;
        lbl_803CBC0C = 0;
        relocateFiles(sub);
        SETUP_MODEL_PART(sub, tex, lbl_803CB7C4[0], indices);
        lbl_803CBC1C = NULL;
        return TRUE;
    }
    return FALSE;
}

// .text:0x80013680 size:0xB84
u8 LoadPlayerSlotModelBuffer(ModelActor* actor) {
    int team = actor->_252;
    int idx = actor->_254;
    void* tex;
    u8 i;
    u8 j;
    u8 k;
    BOOL first;
    u8* indices;
    u8 has;
    int flag;

    if (lbl_803CBBFB == 0) {
        lbl_803CBBFB = 1;
        tex = lbl_803CBC00 = *(void**)actor->_08;
        for (i = 0; i < 13; i++) {
            if (gModelSystem.poses[i]._CF == team && gModelSystem.poses[i]._CD == actor->_25A &&
                gModelSystem.poses[i]._CE == actor->_25B && gModelSystem.poses[i]._D0 == -1 &&
                gModelSystem.poses[i].tex == tex &&
                ((actor->_254 < 9 && gModelSystem.poses[i]._D1 < 9) ||
                 (actor->_254 >= 9 && gModelSystem.poses[i]._D1 >= 9))) {
                gModelSystem.poses[i]._D0 = idx;
                actor->_30 = &gModelSystem.poses[i];
                actor->_30->_CC = 1;
                restorePartDispObj(actor->_254, 0);
                restorePartDispObj(actor->_254, 1);
                lbl_803CBBFD = 0;
                lbl_803CBBFC = 0;
                lbl_803CBBFB = 0;
                lbl_803CBC00 = NULL;
                return TRUE;
            }
        }
        if (lbl_803CBBFC == 0 && lbl_803CBBFD == 0) {
            for (i = 0; i < 13; i++) {
                if (gModelSystem.poses[i]._D0 == actor->_254 && gModelSystem.poses[i]._D0 < 9) {
                    gModelSystem.poses[i]._D0 = -1;
                    break;
                }
            }
            for (i = 0; i < 13; i++) {
                if (gModelSystem.poses[i]._D0 == -1) {
                    lbl_803CBC20 = &gModelSystem.poses[i];
                    lbl_803CBC20->tex = tex;
                    gModelSystem.poses[i]._CF = team;
                    gModelSystem.poses[i]._D1 = gModelSystem.poses[i]._D0;
                    gModelSystem.poses[i]._D0 = idx;
                    gModelSystem.poses[i]._CD = actor->_25A;
                    gModelSystem.poses[i]._CE = actor->_25B;
                    break;
                }
            }
            if (i == 13) {
                for (j = 0; j < 13; j++) {
                    lbl_803CBC20 = &gModelSystem.poses[j];
                    for (k = 0; k < 13; k++) {
                        if (gModelSystem.actors[k] != NULL && lbl_803CBC20->_CF == gModelSystem.actors[k]->_252) {
                            break;
                        }
                    }
                    if (k == 13) {
                        lbl_803CBC20->tex = lbl_803CBC00;
                        gModelSystem.poses[j]._CF = team;
                        gModelSystem.poses[j]._D1 = gModelSystem.poses[j]._D0;
                        gModelSystem.poses[j]._D0 = idx;
                        gModelSystem.poses[j]._CD = actor->_25A;
                        gModelSystem.poses[j]._CE = actor->_25B;
                        break;
                    }
                }
            }
        }
        lbl_803CBC20->parts[1].state._59 = 0;
        lbl_803CBC20->parts[0].state._59 = 0;
    }
    if (lbl_803CBBFB != 0) {
        if (idx < 9) {
            flag = actor->_25A;
        } else {
            flag = actor->_25B;
        }
        indices = lbl_803CB7C4;
        has = flag != 0;
        first = idx < 9;
        for (;;) {
            if (lbl_803CBBFC == 0) {
                if (!loadPosePart(lbl_803CBC20, 0, first, has, lbl_803CBC00, indices)) {
                    break;
                }
                lbl_803CBBFC = 1;
            } else {
                if (lbl_803CBBFD == 0 && loadPosePart(lbl_803CBC20, 1, first, has, lbl_803CBC00, indices)) {
                    lbl_803CBBFD = 1;
                }
                break;
            }
        }
        if (lbl_803CBBFC != 0 && lbl_803CBBFD != 0) {
            actor->_30 = lbl_803CBC20;
            restorePartDispObj(actor->_254, 0);
            restorePartDispObj(actor->_254, 1);
            actor->_30->_CC = 1;
            lbl_803CBC20 = NULL;
            lbl_803CBBFB = 0;
            lbl_803CBBFD = 0;
            lbl_803CBBFC = 0;
            lbl_803CBC00 = NULL;
            return TRUE;
        }
    }
    return FALSE;
}

// .text:0x80012B90 size:0xAF0
// Each pose takes three steps. Set up its slots, then wait for both parts.
u8 LoadPlayerModelBuffers(ModelActor* actor) {
    int team = actor->_252;
    int idx = actor->_254;
    ModelPose* pose;
    int group;
    int slot;

    if (lbl_803CBC04 < 3) {
        pose = &gModelSystem.poses[idx * 3];
    } else if (lbl_803CBC04 < 6) {
        pose = &gModelSystem.poses[idx * 3 + 1];
    } else if (lbl_803CBC04 < 9) {
        pose = &gModelSystem.poses[idx * 3 + 2];
    }
    switch (lbl_803CBC04) {
    case 0:
    case 3:
    case 6:
        lbl_803CBC08 = pose->tex = *(void**)actor->_08;
        pose->_CF = team;
        if (lbl_803CBC04 == 0) {
            pose->_D1 = pose->_D0;
            pose->_D0 = actor->_254;
        } else {
            pose->_D1 = 9;
            pose->_D0 = 9;
        }
        pose->_CD = actor->_25A;
        pose->_CE = actor->_25B;
        pose->_CC = 1;
        slot = idx * 3;
        group = lbl_803CBC04 / 3;
        slot = group + slot;
        lbl_803CBC04++;
        pose->parts[0].modelSlot = slot * 2;
        pose->parts[1].modelSlot = slot * 2 + 1;
        break;
    case 1:
    case 2:
        if (loadPosePart(pose, !pose->_CD, TRUE, FALSE, lbl_803CBC08, lbl_803CB7C4)) {
            pose->_CD = !pose->_CD;
            lbl_803CBC04++;
        }
        break;
    case 4:
        if (loadPosePart(pose, 0, FALSE, TRUE, lbl_803CBC08, lbl_803CB7C4)) {
            lbl_803CBC04 = 5;
        }
        break;
    case 5:
        if (loadPosePart(pose, 1, FALSE, TRUE, lbl_803CBC08, lbl_803CB7C4)) {
            lbl_803CBC04 = 6;
        }
        break;
    case 7:
        if (loadPosePart(pose, 0, FALSE, FALSE, lbl_803CBC08, lbl_803CB7C4)) {
            lbl_803CBC04 = 8;
        }
        break;
    case 8:
        if (loadPosePart(pose, 1, FALSE, FALSE, lbl_803CBC08, lbl_803CB7C4)) {
            actor->_30 = &gModelSystem.poses[idx * 3];
            lbl_803CBC04 = 0;
            lbl_803CBC08 = NULL;
            return TRUE;
        }
        break;
    }
    return FALSE;
}

static inline void setupLoadedPart(ModelActor* actor) {
    ModelSub2C* sub;
    void* tex;
    int i;

    sub = lbl_803CBC10;
    tex = actor->_30->tex;
    for (i = 0; i < 4; i++) {
        if (sub->files[i] != NULL) {
            sub->files[i] = (u8*)sub->files + (u32)sub->files[i];
        }
    }
    FixupAnimSetActor(sub, tex, lbl_803CB7C4);
}

// .text:0x800127F8 size:0x398
u8 LoadModel(ModelActor* actor) {
    ModelPose* pose;

    if (actor == NULL) {
        OSPanic("model.c", 8934, " Character Data None \n");
        return FALSE;
    }
    pose = actor->_30;
    if (pose == NULL) {
        OSPanic("model.c", 8938, " Character Parts Data None \n");
        return FALSE;
    }
    if (lbl_803CBC14 == 0 && gDvdSys.transfer.idle == 1) {
        if (pose->_CD != 0) {
            lbl_803CBC10 = &pose->parts[1];
            LoadQueueCharModelFiles(actor->_30->_CF, 5, lbl_803CBC10->files);
            lbl_803CBC15 = 1;
        } else {
            lbl_803CBC10 = &pose->parts[0];
            LoadQueueCharModelFiles(actor->_30->_CF, 0, lbl_803CBC10->files);
            lbl_803CBC15 = 0;
        }
        lbl_803CBC14 = 1;
    }
    if (gLoadQueue._1E8 == 0) {
        setupLoadedPart(actor);
        restorePartDispObj(actor->_254, lbl_803CBC15);
        lbl_803CBC14 = 0;
        lbl_803CBC10 = NULL;
        return TRUE;
    }
    return FALSE;
}

// .text:0x800126EC size:0x10C
void FixupAnimSetActor(ModelSub2C* sub, void* tex, u8* idx) {
    SETUP_MODEL_PART(sub, tex, idx[0], idx);
}

#undef SETUP_MODEL_PART

static inline void copyPart(ModelSub2C* dst, ModelSub2C* src) {
    dst->files = src->files;
    dst->modelSlot = src->modelSlot;
    dst->state.hdr = src->state.hdr;
    dst->state.clips = src->state.clips;
    dst->state.sets = src->state.sets;
    dst->state.file = src->state.file;
    dst->state.current = src->state.current;
    memcpy(&dst->state.sub, &src->state.sub, sizeof(dst->state.sub));
    memcpy(dst->state.setPtrs, src->state.setPtrs, sizeof(dst->state.setPtrs));
}

static inline void stashPart(ModelSub2C* tmp, ModelSub2C* src) {
    copyPart(&tmp[src->modelSlot % 6], src);
}

// .text:0x80011CA8 size:0xA44
BOOL SortPlayerAnimSets(ModelActor* actor, int set, int seq) {
    ModelSub2C tmp[6];
    u8 used[6] = { 0, 0, 0, 0, 0, 0 };
    int idx = actor->_254;
    int a;
    int b;
    int k;
    int n;

    stashPart(tmp, &gModelSystem.poses[idx * 3].parts[0]);
    stashPart(tmp, &gModelSystem.poses[idx * 3].parts[1]);
    stashPart(tmp, &gModelSystem.poses[idx * 3 + 1].parts[0]);
    stashPart(tmp, &gModelSystem.poses[idx * 3 + 1].parts[1]);
    stashPart(tmp, &gModelSystem.poses[idx * 3 + 2].parts[0]);
    stashPart(tmp, &gModelSystem.poses[idx * 3 + 2].parts[1]);
    if ((u32)(set - 2) > 2) {
        if (actor->_25B) {
            a = 2;
            b = 3;
        } else {
            a = 4;
            b = 5;
        }
    } else if (actor->_25A) {
        a = 4;
        b = 1;
    } else {
        a = 0;
        b = 3;
    }
    copyPart(&actor->_30->parts[0], &tmp[a]);
    copyPart(&actor->_30->parts[1], &tmp[b]);
    used[a] = 1;
    used[b] = 1;
    n = 0;
    for (k = 0; k < 6; k++) {
        if (!used[k]) {
            switch (n) {
            case 0:
                copyPart(&gModelSystem.poses[idx * 3 + 1].parts[0], &tmp[k]);
                break;
            case 1:
                copyPart(&gModelSystem.poses[idx * 3 + 1].parts[1], &tmp[k]);
                break;
            case 2:
                copyPart(&gModelSystem.poses[idx * 3 + 2].parts[0], &tmp[k]);
                break;
            case 3:
                copyPart(&gModelSystem.poses[idx * 3 + 2].parts[1], &tmp[k]);
                break;
            }
            n++;
        }
    }
    restorePartDispObj(actor->_254, 0);
    restorePartDispObj(actor->_254, 1);
    AnimInst_SetClip(&actor->_30->parts[0].state, set, seq);
    AnimInst_SetClip(&actor->_30->parts[1].state, set, seq);
    return TRUE;
}

// .text:0x80011BE4 size:0xC4
void ModelRelease(int idx) {
    ModelSub2C* sub;
    ModelPose* pose;
    int i;

    if (gModelSystem.actors[idx] != NULL) {
        sub = gModelSystem.actors[idx]->_2C;
        if (sub != NULL) {
            sub->_61 = -1;
            sub->state.current = -2;
            gModelSystem.actors[idx]->_2C = NULL;
        }
        pose = gModelSystem.actors[idx]->_30;
        if (pose != NULL) {
            pose->_D1 = pose->_D0;
            pose->_D0 = -1;
            pose->parts[0].state.current = -2;
            pose->parts[1].state.current = -2;
            gModelSystem.actors[idx]->_30 = NULL;
        }
        gModelSystem.actors[idx]->_25C = 0;
    }
    gModelSystem.actors[idx] = NULL;
    for (i = 0; i < 13; i++) {
        if (gModelSystem._2D6A[i] == idx) {
            gModelSystem._2D6A[i] = -1;
        }
    }
}

// .text:0x80011B64 size:0x80
void ModelSlotReleaseAnims(s32 idx) {
    ModelSub2C* sub;
    ModelPose* pose;

    if (gModelSystem.actors[idx] != NULL) {
        sub = gModelSystem.actors[idx]->_2C;
        if (sub != NULL) {
            sub->_61 = -1;
            sub->state.current = -2;
            gModelSystem.actors[idx]->_2C = NULL;
        }
        pose = gModelSystem.actors[idx]->_30;
        if (pose != NULL) {
            pose->_D1 = pose->_D0;
            pose->_D0 = -1;
            pose->parts[0].state.current = -2;
            pose->parts[1].state.current = -2;
            gModelSystem.actors[idx]->_30 = NULL;
        }
    }
}

// .text:0x80011A60 size:0x104
void ModelReleaseExtraSlotAnims(void) {
    ModelSub2C* sub;
    ModelPose* pose;
    int i;
    int j;
    int idx;

    for (i = 0; i < 4; i++) {
        idx = i + 9;
        if (gModelSystem.actors[idx] != NULL) {
            sub = gModelSystem.actors[idx]->_2C;
            if (sub != NULL && gModelSystem.actors[idx]->_254 == idx) {
                sub->_61 = -1;
                sub->state.current = -2;
                gModelSystem.actors[idx]->_2C = NULL;
            }
        }
        if (gModelSystem.actors[idx] != NULL) {
            pose = gModelSystem.actors[idx]->_30;
            if (pose != NULL && gModelSystem.actors[idx]->_254 == idx) {
                pose->_D1 = pose->_D0;
                pose->_D0 = -1;
                pose->parts[0].state.current = -2;
                pose->parts[1].state.current = -2;
                gModelSystem.actors[idx]->_30 = NULL;
            }
        }
        if (gModelSystem.actors[idx] != NULL) {
            gModelSystem.actors[idx]->_25C = 0;
            gModelSystem.actors[idx] = NULL;
        }
        for (j = 0; j < 13; j++) {
            if (gModelSystem._2D6A[j] == idx) {
                gModelSystem._2D6A[j] = -1;
            }
        }
    }
}

// .text:0x8001196C size:0xF4
void ModelReleaseFieldingActors(void) {
    ModelSub2C* sub;
    ModelPose* pose;
    int i;
    int j;

    for (i = 0; i < 9; i++) {
        if (gModelSystem.actors[i] != NULL) {
            sub = gModelSystem.actors[i]->_2C;
            if (sub != NULL && gModelSystem.actors[i]->_254 == i) {
                sub->_61 = -1;
                sub->state.current = -2;
                gModelSystem.actors[i]->_2C = NULL;
            }
        }
        if (gModelSystem.actors[i] != NULL) {
            pose = gModelSystem.actors[i]->_30;
            if (pose != NULL && gModelSystem.actors[i]->_254 == i) {
                pose->_D1 = gModelSystem.actors[i]->_30->_D0;
                pose->_D0 = -1;
                pose->parts[0].state.current = -2;
                pose->parts[1].state.current = -2;
                gModelSystem.actors[i]->_30 = NULL;
            }
        }
        gModelSystem.actors[i]->_25C = 0;
        gModelSystem.actors[i] = NULL;
        for (j = 0; j < 13; j++) {
            if (gModelSystem._2D6A[j] == i) {
                gModelSystem._2D6A[j] = -1;
            }
        }
    }
}

// Deferred inlining places the unsigned conversion constant before the load errors.
static u8 scaledIntensity(f32 factor, u8 intensity) {
    return factor * intensity;
}

static inline void inverseScaledMatrix(Mtx src, Mtx dst) {
    Mtx scale = { { 1.0f, 0.0f, 0.0f, 0.0f }, { 0.0f, 1.0714285f, 0.0f, 0.0f }, { 0.0f, 0.0f, 1.0f, 0.0f } };

    PSMTXConcat(scale, src, dst);
    dst[0][3] = 0.0f;
    dst[1][3] = 0.0f;
    dst[2][3] = 0.0f;
    PSMTXInverse(dst, dst);
}

// .text:0x800118AC size:0xC0
MtxPtr ViewMtxBillboard(Mtx src, Mtx dst) {
    inverseScaledMatrix(src, dst);
    return dst;
}

// .text:0x800117CC size:0xE0
void ViewMtxBillboardAt(Mtx pos, Mtx src, Mtx dst) {
    Mtx m;

    inverseScaledMatrix(src, m);
    m[0][3] = pos[0][3];
    m[1][3] = pos[1][3];
    m[2][3] = pos[2][3];
    PSMTXCopy(m, dst);
}

// .text:0x800116DC size:0xF0
void ModelJointBillboard(ModelHandle* model, Mtx src, u16 joint) {
    Mtx m;
    MtxPtr dst;

    inverseScaledMatrix(src, m);
    dst = model->data->joints[joint]->mtx;
    m[0][3] = dst[0][3];
    m[1][3] = dst[1][3];
    m[2][3] = dst[2][3];
    PSMTXCopy(m, dst);
}

// .text:0x80011640 size:0x9C
void ViewMtxApplyAspect(Mtx src, Mtx dst) {
    Mtx scale = { { 1.0f, 0.0f, 0.0f, 0.0f }, { 0.0f, 0.93333334f, 0.0f, 0.0f }, { 0.0f, 0.0f, 1.0f, 0.0f } };

    PSMTXConcat(scale, src, dst);
}

// .text:0x80011604 size:0x3C
void ModelSlotSetTevHook(s8 idx, void* hook) {
    ModelActor* actor;

    if (idx < 0 || idx >= 13) {
        return;
    }
    actor = gModelSystem.actors[idx];
    if (actor != NULL) {
        actor->_5C = hook;
    }
}

// .text:0x800115C8 size:0x3C
void ModelSlotClearTevHook(s8 idx) {
    ModelActor* actor;

    if (idx >= 0 && idx < 13) {
        actor = gModelSystem.actors[idx];
        if (actor != NULL) {
            actor->_5C = 0;
        }
    }
}

// .text:0x80011578 size:0x50
void ModelClearAllTevHooks(void) {
    int i;

    for (i = 0; i < 13; i++) {
        ModelSlotClearTevHook(i);
    }
}

// .text:0x80011570 size:0x8
ModelActor* ModelGetDrawingActor(void) {
    return lbl_803CBC18;
}

// .text:0x80011468 size:0x108
void ModelUpdateCharacterEffects(void) {
    ModelActor* actor;
    ModelSlot* slot;
    int i;

    for (i = 0; i < 13; i++) {
        actor = gModelSystem.actors[i];
        if (actor != NULL) {
            slot = &gModelSystem._0060->slots[actor->_255];
            switch (actor->_252) {
            case CHAR_ID_BOWSERJR:
                ModelUpdateBowserJrBones(actor, slot);
                break;
            case CHAR_ID_GOOMBA:
            case CHAR_ID_PARAGOOMBA:
                ModelUpdateGoombaParts(actor);
                break;
            case CHAR_ID_PETEY:
                slot->node->_99 = 1;
            case CHAR_ID_MONTY:
                ModelUpdatePeteyMontyParts(actor, slot);
                break;
            case CHAR_ID_BOO:
            case CHAR_ID_KINGBOO:
                ApplyMotionFadeAlpha(actor, slot);
                break;
            case CHAR_ID_YOSHI:
            case CHAR_ID_WARIO:
            case CHAR_ID_KOOPA_GREEN:
            case CHAR_ID_NOKI_BLUE:
            case CHAR_ID_NOKI_RED:
            case CHAR_ID_NOKI_GREEN:
            case CHAR_ID_KOOPA_RED:
                slot->node->_99 = 1;
                break;
            case CHAR_ID_PARATROOPA_RED:
            case CHAR_ID_PARATROOPA_GREEN:
                if (actor->_62 == 0x40) {
                    slot->node->_99 = 0;
                } else {
                    slot->node->_99 = 1;
                }
                break;
            }
        }
    }
}

// .text:0x80011358 size:0x110
void ModelSetPlayerBoneGeo(int idx, int part) {
    ModelActor* actor;
    ModelSlot* slot;
    ModelNode* src;
    u16 joint;
    u16 n;
    int k;

    if (idx < 0 || idx >= 13) {
        return;
    }
    actor = gModelSystem.actors[idx];
    if (actor == NULL || gModelSystem._0060 == NULL || gModelSystem._0064 == NULL) {
        return;
    }
    joint = actor->joints[36];
    if (joint == 0xFFFF) {
        return;
    }
    if (part < 0 || part >= 5) {
        part = 4;
    }
    slot = &gModelSystem._0060->slots[actor->_255];
    if (part == 4) {
        ACTSetBoneGeo(slot->node, joint, NULL, 0);
        return;
    }
    src = gModelSystem._0064->slots[part + 21].node;
    for (k = 0, n = src->numBones; k < n; k++) {
        if (src->bones[k]->dispObj != NULL) {
            ACTSetBoneGeo(slot->node, joint, src, k);
            return;
        }
    }
}

// .text:0x800111FC size:0x15C
ModelActor* ModelSwitchToyFieldActor(ModelActor* actor, BOOL alt) {
    ModelActor* target;
    int slot;

    if (g_d_GameSettings.GameModeSelected != GAME_TYPE_TOY_FIELD) {
        return actor;
    }
    slot = actor->_255 % 4;
    gModelSystem.actorData[slot + 4]._25D = 0;
    gModelSystem.actorData[slot]._25D = 0;
    target = gModelSystem.actors[slot] = &gModelSystem.actorData[slot + 4 * (alt != 0)];
    if (target->_255 != actor->_255) {
        ModelPlayClip(slot, actor->_62, actor->loop, actor->noRoot, 0, actor->mirror, actor->blend);
        target->_64 = actor->_64;
        target->_6C = actor->_6C;
        target->_25E = actor->_25E;
        target->nextLoop = actor->nextLoop;
        target->nextNoRoot = actor->nextNoRoot;
        target->nextMirror = actor->nextMirror;
        target->nextBlend = actor->nextBlend;
        target->_26D = actor->_26D;
        target->_66 = actor->_66;
        target->_6E = actor->_6E;
        target->queuedLoop = actor->queuedLoop;
        target->queuedNoRoot = actor->queuedNoRoot;
        target->queuedMirror = actor->queuedMirror;
        target->queuedBlend = actor->queuedBlend;
        target->_26E = actor->_26E;
    }
    return target;
}

// .text:0x800111D8 size:0x24
ModelSlot* ModelGetActorRef(ModelActor* actor) {
    return &gModelSystem._0060->slots[actor->_255];
}
