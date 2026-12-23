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
#include "static/static_80021188.h"
#include "static/static_8003A2EC.h"
#include "static/anim.h"
#include "static/static_80021AC8.h"
#include "static/static_80023B90.h"
#include "static/dvd_work.h"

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

typedef struct ModelCamera {
    /* 0x0000 */ u8 _0000[0x40 - 0x0];
    /* 0x0040 */ Mtx view;
    /* 0x0070 */ Vec eye;
    /* 0x007C */ Vec target;
    /* 0x0088 */ Vec up;
} ModelCamera; // size: 0x94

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

extern u8 lbl_803CBBC0;
void DOSetLight(void*);
extern ModelLoadReq* lbl_803CC1B8;
void ACTApplySkin(ModelNode* node);
void LITAlloc(LITObj** light);
void LITInitAttn(LITObj* light, f32 a0, f32 a1, f32 a2, f32 k0, f32 k1, f32 k2);
void LITInitPos(LITObj* light, f32 x, f32 y, f32 z);
void LITInitColor(LITObj* light, GXColor color);
void LITClearAmbientOverride(void);
void fn_8004B6EC(ModelActor* actor, ModelSlot* slot);
void fn_8004B7F4(ModelActor* actor);
void fn_8004BAEC(ModelActor* actor, ModelSlot* slot);
void fn_8005240C(ModelActor* actor, ModelSlot* slot);
void ACTSetBoneGeo(ModelNode* node, u16 joint, ModelNode* src, u16 bone);
ModelTable* ActorObjectInitTable(u16 count);
void ActorObjectCreate(ModelTable* table, u16 slot, u16 id, ActorLayout* layout, ANIMBank* bank, sHdr* skin);
void convertTextureHeader(void* tex);
void GXSetCurrentGXThread(void);
void LITInitDir(LITObj* light, f32 nx, f32 ny, f32 nz);
void LITXForm(LITObj* light, Mtx view);
void SetCurrentCamera(s32 idx);
s32 GetCurrentCamera(void);
void ParticleSetView(Mtx m);
void minigamesGXStuff(void);
void ActorObjectDrawAll(ModelTable* table, MtxPtr view);
void ActorObjectDraw(ModelSlot* slot, MtxPtr view);
void DOSetTevHook(s32 arg0);
void DOClearTevHook(void);
void LoadActorLayout(void* layout);
void convertGeometryAndSknHeader(void* geo, void* skn);
void haveActLayoutPointToGeoHeader(void* layout, void* geo);
void GEOSetTexPalette(void* geo, void* tex);
void SmallActorSlotInit(ModelTable* group, u16 slot, s16 id, void* layout);
void ACTSetAnimTime(ModelNode* node, f32 time);
void ACTSetAnimSpeed(ModelNode* node, f32 speed);
void ACTSetAnimFlag(ModelNode* node, u8 arg1);
void Set_FUN_800b2b6c(ModelNode* node, u16* arg1);
void ActorObjectUpdateBones(ModelSlot* slot);
s32 GetNumScreenViews(void);
ModelCamera* GetCameraSnapshot(s32 idx);
u8 ACTCullTest(s32 idx, ModelNode* node, Mtx m);
void LITSetAmbientOverride(s32 id, GXColor color);
void ActorObjectSetDrawArgs(ModelSlot* slot, u8 count, ...);
void ACTTransformByBoneMtx(ModelNode* node, u16 joint, Vec* out);
void ACTGetBonePosition(ModelNode* node, u16 joint, Vec* out);
void ActorSlotInit(ModelSlot* slot, s32 id, u16 idx, void* layout, void* anim, void* skn);
void ACTAppendBoneToDrawList(ModelNode* node, u16 joint);
void ACTSetBoneFlags(ModelNode* node, u16 joint, s32 arg2);
void ACTSetCullBone(ModelNode* node, u16 joint);
void fn_800B2B4C(ModelNode* node, f32 weight);
f32 ACTGetBoneAnimTimeLeft(ModelNode* node, u16 joint, ModelTable* table);
f32 ACTGetAnimTime(ModelNode* node, ModelTable* table);
void ModelDispatchEvent(ModelActor* actor, s16 anim, s32 arg2, f32 frames);
s32 StadiumImpactFxKind(u8 stadium, u8 arg1);
void AllocActorBuffers(s32 count);
ModelTable* AllocSmallActorBuffers(void);
void DOSetLightMapHook(s32 arg0);
void ACTGetBoneMtx(Actor* actor, u16 boneIndex, Mtx m);
void ActorObjectUpdateAll(ModelTable* table, MtxPtr view);
s32 InstallBoneCallback(ModelActor* actor, ModelSlot* slot);
s32 InstallObjectUpdateCallback(ModelActor* actor, ModelSlot* slot);
s32 fn_8004B7B4(ModelActor* actor, ModelSlot* slot);
s32 BoneInstallFlipCallback(ModelActor* actor, ModelSlot* slot);
s32 ModelBindCharExtraParts(ModelActor* actor, ModelSlot* slot);
s32 BoneCallbackNone(ModelActor* actor, ModelSlot* slot);
void* StartFadeTask(ModelActor* actor, ModelSlot* slot);
s32 MarkOddLetterItems(ModelActor* actor, ModelSlot* slot);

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
void (*lbl_803CB7AC[2])(MtxPtr view, s32, u32) = { 0 };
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
    ModelTable* table = lbl_8036E548._0060;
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
    case 20:
    case 43:
        list = lbl_803CB798;
        break;
    case 41:
        list = lbl_800EE998;
        break;
    case 17:
        list = lbl_803CB7A0;
        break;
    case 16:
    case 44:
    case 45:
    case 46:
    case 47:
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
        layout = lbl_8036E548.files[idx + 0];
        geo = lbl_8036E548.files[idx + 1];
        tex = lbl_8036E548.files[idx + 2];
        LoadActorLayout(layout);
        convertGeometryAndSknHeader(geo, NULL);
        haveActLayoutPointToGeoHeader(layout, geo);
        // Models 10 and 11 share a texture header.
        if (i == 11) {
            tex = lbl_8036E548.files[32];
        } else {
            convertTextureHeader(tex);
        }
        GEOSetTexPalette(geo, tex);
    }
    ANIMGet(lbl_8036E548.files[72]);
    AnimHdr_Relocate(lbl_8036E548.files[76]);
    lbl_8036E548.anim0.hdr = lbl_8036E548.files[77];
    AnimInst_Init(lbl_8036E548.files[76], &lbl_8036E548.anim0);
    AnimInst_SetClip(&lbl_8036E548.anim0, 0, 0);
    AnimHdr_Relocate(lbl_8036E548.files[78]);
    lbl_8036E548.anim1.hdr = lbl_8036E548.files[79];
    AnimInst_Init(lbl_8036E548.files[78], &lbl_8036E548.anim1);
    AnimInst_SetClip(&lbl_8036E548.anim1, 0, 0);

    // The 25 slots use 24 models. Slots 0 and 14 share the first model.
    lbl_8036E548._0064 = ActorObjectInitTable(25);
    for (i = 0; i < 25; i++) {
        idx = lbl_800EEA58[i] * 3;
        layout = lbl_8036E548.files[idx];
        if (lbl_800EEA58[i] < 16) {
            ActorObjectCreate(lbl_8036E548._0064, i, i, layout, NULL, NULL);
        } else {
            ActorObjectCreate(lbl_8036E548._0064, i, i, layout, lbl_8036E548.files[72], NULL);
            slot = &lbl_8036E548._0064->slots[i];
            setSlotAnimation(slot, slot->anim, 0, 0.0f);
            ACTSetAnimation((Actor*)slot->node, slot->anim, NULL, slot->seqNum, 0.0f, slot->_60);
            ACTSetAnimFlag(slot->node, 0);
        }
        type = lbl_800EEA58[i];
        if (type == 0 || type == 4 || (u8)(type - 7) <= 3 || (u8)(type - 12) <= 6 || type == 19) {
            ActorObjectSetDrawArgs(&lbl_8036E548._0064->slots[i], 4, lbl_8036E548.lights[0], lbl_8036E548.lights[1],
                        lbl_8036E548.lights[2], lbl_8036E548.lights[3]);
        } else {
            ActorObjectSetDrawArgs(&lbl_8036E548._0064->slots[i], 0, 0, 0, 0);
        }
        CTRLSetTranslation(&lbl_8036E548._0064->slots[i].ctrl, 0.0f, 0.0f, 0.0f);
        CTRLSetRotation(&lbl_8036E548._0064->slots[i].ctrl, 0.0f, 0.0f, 0.0f);
        if (i == 5) {
            AnimHdr_Bind(lbl_8036E548.anim0.file, (struct Model*)&lbl_8036E548._0064->slots[i]);
        } else if (i == 6) {
            AnimHdr_Bind(lbl_8036E548.anim1.file, (struct Model*)&lbl_8036E548._0064->slots[i]);
        }
    }

    lbl_8036E548._2D90 = _OSAllocFromHeap(32, 25 * sizeof(ModelEntry28));
    for (i = 0; i < 25; i++) {
        lbl_8036E548._2D90[i]._04 = 0.0f;
        lbl_8036E548._2D90[i]._08 = 0.0f;
        lbl_8036E548._2D90[i]._0C = 0.0f;
        lbl_8036E548._2D90[i]._10 = 0.0f;
        lbl_8036E548._2D90[i]._14 = 0.0f;
        lbl_8036E548._2D90[i]._18 = 0.0f;
        lbl_8036E548._2D90[i]._26 = 0;
        lbl_8036E548._2D90[i].cb = NULL;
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

    lbl_8036E548._3078 = 30;
    count = lbl_8036E548._3078;
    files = lbl_8036E548._2DA0;
    for (i = 0; i < ARRAY_SIZE(lbl_8036E548._2DA0); i++) {
        files[i] = (u8*)lbl_8036E548._2D9C + lbl_8036E548._2D9C[i];
    }
    // Each model uses one layout, geometry and texture triplet.
    for (i = 0; i < ARRAY_SIZE(lbl_8036E548._2DA0) / 3; i++) {
        layout = files[i * 3 + 0];
        geo = files[i * 3 + 1];
        tex = files[i * 3 + 2];
        LoadActorLayout(layout);
        convertGeometryAndSknHeader(geo, NULL);
        haveActLayoutPointToGeoHeader(layout, geo);
        convertTextureHeader(tex);
        GEOSetTexPalette(geo, tex);
    }
    lbl_8036E548._0068 = ActorObjectInitTable(30);
    for (i = 0; i < 30; i++) {
        ActorObjectCreate(lbl_8036E548._0068, i, i, files[0], NULL, NULL);
        ActorObjectSetDrawArgs(&lbl_8036E548._0068->slots[i], 4, lbl_8036E548.lights[0], lbl_8036E548.lights[1],
                    lbl_8036E548.lights[2], lbl_8036E548.lights[3]);
        CTRLSetTranslation(&lbl_8036E548._0068->slots[i].ctrl, 0.0f, 0.0f, 0.0f);
        CTRLSetRotation(&lbl_8036E548._0068->slots[i].ctrl, 0.0f, 0.0f, 0.0f);
    }
    lbl_8036E548._2D94 = _OSAllocFromHeap(32, count * sizeof(ModelEntry28));
    for (j = 0; j < count; j++) {
        lbl_8036E548._2D94[j]._04 = 0.0f;
        lbl_8036E548._2D94[j]._08 = 0.0f;
        lbl_8036E548._2D94[j]._0C = 0.0f;
        lbl_8036E548._2D94[j]._10 = 0.0f;
        lbl_8036E548._2D94[j]._14 = 0.0f;
        lbl_8036E548._2D94[j]._18 = 0.0f;
        lbl_8036E548._2D94[j]._26 = 0;
        lbl_8036E548._2D94[j].cb = NULL;
    }
}

// .text:0x8001F4C0 size:0x128
void challengeMapMaybe(void) {
    int i;

    for (i = 0; i < 13; i++) {
        ModelActor* a = &lbl_8036E548.actorData[i];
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
        if (lbl_8036E548.actors[i] != NULL) {
            lbl_8036E548.actors[i]->_25C = 1;
        }
    }
    for (i = 0; i < 25; i++) {
        lbl_8036E548._2D90[i]._26 = 0;
        lbl_8036E548._2D90[i]._04 = 0.0f;
        lbl_8036E548._2D90[i]._08 = 0.0f;
        lbl_8036E548._2D90[i]._0C = 0.0f;
        lbl_8036E548._2D90[i]._10 = 0.0f;
        lbl_8036E548._2D90[i]._14 = 0.0f;
        lbl_8036E548._2D90[i]._18 = 0.0f;
    }
    lbl_8036E548._3078 = 0;
}

// .text:0x8001F228 size:0x298
void ModelSystemReset(void) {
    s32 i;
    s32 j;
    int k;

    lbl_8036E548._307A = 0;
    lbl_8036E548._04 = NULL;
    lbl_8036E548._08 = NULL;
    for (i = 0; i < 21; i++) {
        lbl_8036E548._0C[i] = NULL;
    }
    lbl_8036E548._0060 = NULL;
    lbl_8036E548._0064 = NULL;
    lbl_8036E548._0068 = NULL;
    lbl_8036E548._006C = NULL;
    lbl_8036E548._70 = 0;
    for (i = 0; i < 13; i++) {
        lbl_8036E548.actorData[i]._25C = 0;
        lbl_8036E548.actors[i] = NULL;
    }
    lbl_8036E548.files = NULL;
    lbl_8036E548._2C88 = NULL;
    lbl_8036E548._2C8C = NULL;
    // The four spans start five pointers apart and overlap inside rowPtrs.
    for (j = 0; j < 16; j++) {
        lbl_8036E548.bufs[j] = NULL;
        for (k = 0; k < 4; k++) {
            void** row = &lbl_8036E548.rowPtrs[k * 5];
            row[j] = NULL;
        }
    }
    for (j = 0; j < 13; j++) {
        lbl_8036E548._2D6A[j] = -1;
    }
    lbl_8036E548._2D90 = NULL;
    lbl_8036E548._2D94 = NULL;
    lbl_8036E548._2D98 = NULL;
    lbl_8036E548._2D9C = NULL;
    lbl_8036E548._307C = 0;
    lbl_8036E548._3085 = 0;
    lbl_8036E548._308C = NULL;
    lbl_8036E548._3087 = 0;
    lbl_8036E548._3086 = 0;
    DrawShadows(0);
}

// .text:0x8001F16C size:0xBC
void ModelRenderEnabledSlots(void) {
    struct {
        int i;
        ModelTable* table;
    } cursor;
    ModelSlot* slot;

    if (lbl_8036E548._307A != 0 && lbl_8036E548._307A != 3) {
        cursor.i = 0;
        cursor.table = lbl_8036E548._0060;
        for (; cursor.i < cursor.table->count; cursor.i++) {
            if (lbl_8036E548.actors[cursor.i] != NULL) {
                slot = &lbl_8036E548._0060->slots[lbl_8036E548.actors[cursor.i]->_255];
                if (slot->node != NULL && slot->_6C != 0) {
                    ACTApplySkin(slot->node);
                }
            }
        }
    }
}

static inline void drawSceneCallback(s32 cam, s32 pass) {
    if (lbl_803CB7AC[!lbl_803CBBC0] != NULL) {
        lbl_803CB7AC[!lbl_803CBBC0](GetCameraSnapshot(cam)->view, pass, 1);
    }
}

static inline void drawSceneCallbackLast(s32 cam) {
    if (lbl_803CB7AC[!lbl_803CBBC0] != NULL) {
        lbl_803CB7AC[!lbl_803CBBC0](GetCameraSnapshot(cam)->view, 1, 1);
        lbl_803CB7AC[!lbl_803CBBC0] = NULL;
    }
}

static inline void drawExtraModels(void) {
    u16 i;
    ModelSlot* slot;

    GXSetZMode(GX_TRUE, GX_LEQUAL, GX_TRUE);
    GXSetCullMode(GX_CULL_BACK);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
    for (i = 0; i < lbl_8036E548._0068->count; i++) {
        slot = &lbl_8036E548._0068->slots[i];
        if (slot->node != NULL && lbl_8036E548._0068->slots[i]._6C != 0) {
            if (lbl_8036E548._2D94[i].cb != NULL) {
                lbl_8036E548._2D94[i].cb(i);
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
    if (lbl_8036E548._3085 != 0) {
        LITSetAmbientOverride(lbl_800F7478[g_d_GameSettings._54].ambient.a != 0, lbl_800F7478[g_d_GameSettings._54].ambient);
        for (j = 0; j < 4; j++) {
            LITInitAttn(lbl_8036E548.lights[j], 1.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f);
            LITInitPos(lbl_8036E548.lights[j], light[j].pos.x, light[j].pos.y, light[j].pos.z);
            LITInitColor(lbl_8036E548.lights[j], light[j].color);
            dir.x = light[j].pos.x;
            dir.y = light[j].pos.y;
            dir.z = light[j].pos.z;
            PSVECNormalize(&dir, &dir);
            LITInitDir(lbl_8036E548.lights[j], dir.x, dir.y, dir.z);
            LITXForm(lbl_8036E548.lights[j], GetCameraSnapshot(0)->view);
        }
    }
}

// .text:0x8001E784 size:0x9E8
void ModelDrawAllViews(void) {
    s32 i;

    GXSetCurrentGXThread();
    if (lbl_8036E548._307A != 0) {
        updateSceneLights();
        i = GetNumScreenViews() - 1;
        do {
            SetCurrentCamera(i);
            if (lbl_8036E548._307A == 3) {
                drawSceneCallback(i, 0);
                drawSceneCallbackLast(i);
                if (lbl_8036E548._3078 != 0) {
                    drawExtraModels();
                }
                if (lbl_8036E548._307E != 0) {
                    drawMinigameOverlay();
                }
            } else if (lbl_8036E548._307A == 5) {
                DrawSlotViewsCopy();
            } else if (lbl_8036E548._307A == 2) {
                GXSetZCompLoc(GX_FALSE);
                ModelDrawEntry(lbl_8036E548._0060, i, GetCameraSnapshot(i)->view);
            } else if (lbl_8036E548._307A == 4) {
                ModelDrawEntry(lbl_8036E548._0060, i, GetCameraSnapshot(i)->view);
                if (lbl_8036E548._3078 != 0) {
                    drawExtraModels();
                }
                drawMinigameOverlay();
            } else if (lbl_8036E548._307A != 0) {
                drawSceneCallback(i, 0);
                if (lbl_8036E548._307C != 0) {
                    ModelDrawEntry(lbl_8036E548._0060, i, GetCameraSnapshot(i)->view);
                    ActorObjectDrawAll(lbl_8036E548._0064, GetCameraSnapshot(i)->view);
                    if (lbl_8036E548._3078 != 0) {
                        drawExtraModels();
                    }
                    if (lbl_8036E548._3074 != NULL) {
                        lbl_8036E548._3074(GetCameraSnapshot(i)->view);
                        lbl_8036E548._3074 = NULL;
                    }
                }
                drawSceneCallbackLast(i);
                if (lbl_8036E548._307E != 0) {
                    drawMinigameOverlay();
                }
            }
        } while (i-- != 0);
        GXSetScissor(0, 0, 640, 448);
    } else {
        if (lbl_8036E548._3088 != 0 && lbl_8036E548._307E != 0) {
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
    for (i = 0; i < lbl_8036E548._0060->count; i++) {
        actor = lbl_8036E548.actors[i];
        if (actor != NULL) {
            slot = &lbl_8036E548._0060->slots[i];
            if (slot->node != NULL && slot->_6C != 0) {
                x = actor->pos.x / 1280.0f;
                y = actor->pos.y / 1280.0f;
                C_MTXFrustum(proj, -0.175f + y, 0.175f + y, 0.25f + x, -0.25f + x, 1.0f, 512.0f);
                GXSetProjection(proj, GX_PERSPECTIVE);
                fn_8001DEA4(slot, 0, GetCameraSnapshot(0)->view);
            }
        }
    }
}

// .text:0x8001E474 size:0x14
void ClearModelFrameCallbacks(void) {
    lbl_803CB7AC[0] = NULL;
    lbl_803CB7AC[1] = NULL;
}

// .text:0x8001E460 size:0x14
void SetModelFrameCallback(void (*draw)(MtxPtr view, s32, u32)) {
    lbl_803CB7AC[lbl_803CBBC0] = draw;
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
        actor = lbl_8036E548.actors[i];
        if (actor != NULL && actor->_25D != 2) {
            slot = &lbl_8036E548._0060->slots[actor->_255];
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
                fn_8001DEA4(slot, lod, m);
            }
        }
    }
    DOClearTevHook();
}

// .text:0x8001DEA4 size:0x234
void fn_8001DEA4(ModelSlot* slot, int lod, MtxPtr camera) {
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
        actor = lbl_8036E548.actors[i];
        if (actor != NULL && actor->_25D != 0) {
            slot = &lbl_8036E548._0060->slots[actor->_255];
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
                Set_FUN_800b2b6c(slot->node, slot->_68);
                if (slot->_6C) {
                    ActorObjectUpdateBones(slot);
                }
                for (j = 0; j < GetNumScreenViews(); j++) {
                    view = GetCameraSnapshot(j)->view;
                    shift = j * 3;
                    mask = ~(3 << shift);
                    if (lbl_8036E548._307A == 5) {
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

    slot = &lbl_8036E548._0060->slots[actor->_255];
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
    scale = charSizeMultipliers[actor->_252][lbl_8036E548._307A == 5];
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
        actor = lbl_8036E548.actors[i];
        if (actor == NULL) {
            continue;
        }
        slot = &lbl_8036E548._0060->slots[actor->_255];
        switch (actor->_252) {
        case 19:
            fn_8004B6EC(actor, slot);
            break;
        case 40:
        case 41:
            fn_8004B7F4(actor);
            break;
        case 38:
            slot->node->_99 = 1;
            /* fall through */
        case 18:
            fn_8004BAEC(actor, slot);
            break;
        case 14:
        case 37:
            fn_8005240C(actor, slot);
            break;
        case 6:
        case 10:
        case 12:
        case 24:
        case 25:
        case 26:
        case 42:
            slot->node->_99 = 1;
            break;
        case 20:
        case 43:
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

    slot = &lbl_8036E548._0060->slots[actor->_255];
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
            slot = &lbl_8036E548._013C->slots[pose->parts[0].modelSlot];
            AnimApplyKeys((struct Model*)slot, pose->parts[0].state.file, (struct AnimSub*)&pose->parts[1].state.sub, PickPoseAnimation(actor, 0));
            pose2 = actor->_30;
            partSlot = &lbl_8036E548._013C->slots[pose2->parts[1].modelSlot];
            AnimApplyKeys((struct Model*)partSlot, pose->parts[1].state.file, (struct AnimSub*)&pose2->parts[0].state.sub, PickPoseAnimation(actor, 1));
        } else {
            slot = &lbl_8036E548._013C->slots[pose->parts[0].modelSlot];
            AnimApplyKeys((struct Model*)slot, pose->parts[0].state.file, (struct AnimSub*)&pose->parts[0].state.sub, PickPoseAnimation(actor, 1));
            pose2 = actor->_30;
            partSlot = &lbl_8036E548._013C->slots[pose2->parts[1].modelSlot];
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

    if (lbl_8036E548._307A != 0 && lbl_8036E548._307C != 0) {
        if (lbl_80366158._28 != 0) {
            lbl_803CBC3C[0] = 1;
        }
        ModelSlotsDispatchEvents(&done);
        updateActorNodes();
        for (j = 0; j < lbl_8036E548._0060->count; j++) {
            lbl_8036E548._0060->slots[j]._6C = 0;
        }
        for (i = 0; i < 13; i++) {
            actor = lbl_8036E548.actors[i];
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
        ModelListUpdateAnims(lbl_8036E548._0060);
        for (i = 0; i < 13; i++) {
            model = lbl_8036E548.actors[i];
            if (model == NULL || model->_25D == 0) {
                continue;
            }
            applyActorAnimations(&v, model);
        }
        if (lbl_8036E548._307A == 2) {
            lbl_803CBC3C[0] = 0;
            return;
        }
        lbl_803CBC3C[0] = 0;
        if (lbl_8036E548._2D90 != NULL) {
            if (lbl_8036E548._2D90[5]._26 != 0) {
                AnimCursor_Advance((struct AnimSub*)&lbl_8036E548.anim0.sub);
                AnimApplyKeys((struct Model*)&lbl_8036E548._0064->slots[5], lbl_8036E548.anim0.file, (struct AnimSub*)&lbl_8036E548.anim0.sub, -1);
            }
            if (lbl_8036E548._2D90[6]._26 != 0) {
                AnimCursor_Advance((struct AnimSub*)&lbl_8036E548.anim1.sub);
                AnimApplyKeys((struct Model*)&lbl_8036E548._0064->slots[6], lbl_8036E548.anim1.file, (struct AnimSub*)&lbl_8036E548.anim1.sub, -1);
            }
            for (i = 0; i < 25; i++) {
                e = &lbl_8036E548._2D90[i];
                if (i == 4) {
                    e->_26 = 0;
                    lbl_8036E548._0064->slots[i]._6C = e->_26;
                }
                lbl_8036E548._0064->slots[i]._6C = e->_26 & 1;
                if (e->_26 != 0) {
                    CTRLSetTranslation(&lbl_8036E548._0064->slots[i].ctrl, e->_04, e->_08, e->_0C);
                    CTRLSetRotation(&lbl_8036E548._0064->slots[i].ctrl, 57.295776f * e->_10, 57.295776f * e->_14, 57.295776f * e->_18);
                }
            }
            ActorObjectUpdateAll(lbl_8036E548._0064, GetCameraSnapshot(0)->view);
        }
        if (lbl_8036E548._3078 != 0) {
            for (i = 0; i < lbl_8036E548._3078; i++) {
                e = &lbl_8036E548._2D94[i];
                lbl_8036E548._0068->slots[i]._6C = e->_26 & 1;
                if (e->_26 != 0) {
                    CTRLSetTranslation(&lbl_8036E548._0068->slots[i].ctrl, e->_04, e->_08, e->_0C);
                    CTRLSetRotation(&lbl_8036E548._0068->slots[i].ctrl, 57.295776f * e->_10, 57.295776f * e->_14, 57.295776f * e->_18);
                }
            }
            ActorObjectUpdateAll(lbl_8036E548._0068, GetCameraSnapshot(0)->view);
        }
        if (lbl_8036E548._3070 != NULL) {
            lbl_8036E548._3070(GetCameraSnapshot(0)->view);
            lbl_8036E548._3070 = NULL;
        }
    }
}

static inline ModelNode* partModel(ModelPose* pose, int part) {
    if (part & 1) {
        return lbl_8036E548._013C->slots[pose->parts[1].modelSlot].node;
    } else {
        return lbl_8036E548._013C->slots[pose->parts[0].modelSlot].node;
    }
}

// .text:0x8001D180 size:0x154
void ModelSetPartVisible(int idx, int part, BOOL restore) {
    ModelPose* pose;
    ModelActor* actor = lbl_8036E548.actors[idx];
    ModelNode** p;
    ModelNode* model;
    int n;
    ModelNode* src;
    int joint;
    ModelNode* bone;
    int k;

    if (actor != NULL) {
        joint = lbl_8036E548.actors[idx]->joints[lbl_803CB7B4[part]];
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
void fn_8001D148(s32 idx, f32 x, f32 y, f32 z) {
    CTRLSetScale(&lbl_8036E548._0064->slots[idx].ctrl, x, y, z);
}

// .text:0x8001D110 size:0x38
void fn_8001D110(s32 idx, f32 x, f32 y, f32 z) {
    CTRLSetScale(&lbl_8036E548._0068->slots[idx].ctrl, x, y, z);
}

// .text:0x8001D0D0 size:0x40
void ModelSetScale(s32 idx, f32 scale) {
    CTRLSetScale(&lbl_8036E548._0068->slots[idx].ctrl, scale, scale, scale);
}

// .text:0x8001D074 size:0x5C
void ModelSetCastShadow(s32 idx, BOOL on) {
    ModelActor* actor = lbl_8036E548.actors[idx];
    ModelNode* node;

    if (actor != NULL) {
        node = lbl_8036E548._0060->slots[actor->_255].node;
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
    if (lbl_8036E548._006C != NULL) {
        for (i = 0; i < lbl_8036E548._006C->count; i++) {
            ActorObjectSetDrawArgs(&lbl_8036E548._006C->slots[i], 4, lbl_8036E548.lights[0], lbl_8036E548.lights[1],
                        lbl_8036E548.lights[2], lbl_8036E548.lights[3]);
        }
    }
}

// .text:0x8001CCC8 size:0x1AC
void ModelAllocSceneLights(void) {
    LightPos* lights = lbl_80367318;
    int id;
    int i;

    lbl_8036E548._3085 = 4;
    if (g_d_GameSettings.GameModeSelected == 7) {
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
        LITAlloc(&lbl_8036E548.lights[i]);
        LITInitAttn(lbl_8036E548.lights[i], 1.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f);
        LITInitPos(lbl_8036E548.lights[i], lights[i].pos.x, lights[i].pos.y, lights[i].pos.z);
        LITInitColor(lbl_8036E548.lights[i], lights[i].color);
    }
}

// .text:0x8001CBD4 size:0xF4
void ModelSelectLightSet(void) {
    int id;

    if (g_d_GameSettings.GameModeSelected == 7) {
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
BOOL fn_8001C920(int id) {
    int idx;

    if (lbl_803CBC3C[1] == 0) {
        if (lbl_803C6CF8.transfer.idle != 1) {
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
        ARAMTransfer(&lbl_803CB790[idx], lbl_8036E548._2CE4, 0, 0);
        lbl_803CBC3C[1] = 2;
    } else if (lbl_803CBC3C[1] == 2 && lbl_803C6CF8.transfer.idle == 1) {
        ANIMGet(lbl_8036E548._2CE4);
        if (lbl_8036E548.actors[0]->anims[3] == NULL) {
            lbl_8036E548.actors[0]->anims[3] = lbl_8036E548._2CE4;
        }
        return TRUE;
    }
fail:
    lbl_803CBC3C[0] = 0;
    return FALSE;
}

// .text:0x8001C67C size:0x2A4
int fn_8001C67C_animation(int charId, int idx) {
    ModelSlot* slot;
    Actor* actor;
    struct ANIMPipe* pipe;
    int i;
    int n;

    if (lbl_803CBC3C[2] == 0) {
        if (lbl_803C6CF8.transfer.idle != 1) {
            return FALSE;
        }
        slot = &lbl_8036E548._0064->slots[4];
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
            if (g_d_GameSettings.GameModeSelected == 7) {
                n = charId * 19 + 9;
            } else {
                n = charId * 19 + 2;
            }
            ARAMTransfer(&lbl_803CB790[n], lbl_8036E548.rows[0]._0C, 0, 0);
        } else {
            if (charId == lbl_8036E548._2D50) {
                memcpy(lbl_8036E548.bufs[0], lbl_8036E548._2D48, lbl_8036E548._2D4C);
                goto load;
            }
            if (g_d_GameSettings.GameModeSelected == GAME_TYPE_PRACTICE) {
                n = charId * 19 + 10;
            } else {
                n = charId * 19 + 2;
            }
            ARAMTransfer(&lbl_803CB790[n], lbl_8036E548.bufs[0], 0, 0);
        }
        lbl_803CBC3C[2] = 2;
    } else if (lbl_803CBC3C[2] == 2 && lbl_803C6CF8.transfer.idle == 1) {
        if (g_d_GameSettings.minigamesEnabled) {
            ANIMGet(lbl_8036E548.rows[0]._0C);
            if (lbl_8036E548.actors[idx]->anims[0] == NULL) {
                lbl_8036E548.actors[idx]->anims[0] = lbl_8036E548.rows[0]._0C;
            }
        } else {
        load:
            ANIMGet(lbl_8036E548.bufs[0]);
            if (lbl_8036E548.actors[idx]->anims[0] == NULL) {
                lbl_8036E548.actors[idx]->anims[0] = lbl_8036E548.bufs[0];
            }
        }
        lbl_8036E548._2D68 = charId;
        return TRUE;
    }
    lbl_803CBC3C[0] = 0;
    return FALSE;
}

// .text:0x8001C588 size:0xF4
BOOL fn_8001C588(int id) {
    if (lbl_803CBC3C[3] == 0) {
        if (lbl_803C6CF8.transfer.idle != 1) {
            goto fail;
        }
        lbl_803CBC3C[3] = 1;
    }
    if (lbl_803CBC3C[3] == 1) {
        ARAMTransfer(&lbl_803CB790[id * 19 + 6], lbl_8036E548._2CE8, 0, 0);
        lbl_803CBC3C[3] = 2;
    } else if (lbl_803CBC3C[3] == 2 && lbl_803C6CF8.transfer.idle == 1) {
        ANIMGet(lbl_8036E548._2CE8);
        if (lbl_8036E548.actors[1]->anims[4] == NULL) {
            lbl_8036E548.actors[1]->anims[4] = lbl_8036E548._2CE8;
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
        lbl_8036E548.actorData[i]._60 = -1;
        lbl_8036E548.actorData[i]._62 = -1;
        lbl_8036E548.actorData[i]._64 = -1;
        lbl_8036E548.actorData[i]._66 = -1;
        lbl_8036E548.actorData[i]._68 = 0;
        lbl_8036E548.actorData[i]._6A = 0;
        lbl_8036E548.actorData[i]._25E = 1;
        lbl_8036E548.actorData[i].loop = 0;
        lbl_8036E548.actorData[i].noRoot = 0;
        lbl_8036E548.actorData[i]._268 = 0;
        lbl_8036E548.actorData[i].blend = 0;
        lbl_8036E548.actorData[i].nextBlend = 0;
        lbl_8036E548.actorData[i].queuedBlend = 0;
        lbl_8036E548.actorData[i]._26F = 0;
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
        actor = lbl_8036E548.actors[i];
        if (actor == NULL || actor->_25D == 0) {
            continue;
        }
        if (actor->_6A < 600 && lbl_80366158._28 == 0 && lbl_803CBC3C[0] == 0 && actor->_26F == 0) {
            actor->_6A++;
        }
        end = 1.0f;
        joint = getActorJoint(lbl_8036E548.actors[i], 4);
        if (joint != 0xFFFF) {
            end = ACTGetBoneAnimTimeLeft(lbl_8036E548._0060->slots[actor->_255].node, joint, lbl_8036E548._0060);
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
                    fn_8001BE50(i, actor->_64, actor->nextLoop, actor->nextNoRoot, actor->_6C, actor->nextMirror, actor->nextBlend);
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
            frames = ACTGetAnimTime(lbl_8036E548._0060->slots[actor->_255].node, lbl_8036E548._0060);
        }
        if (lbl_803CBC3C[0] == 0) {
            ModelDispatchEvent(actor, actor->_62, StadiumImpactFxKind(g_d_GameSettings.StadiumID, actor->_275), frames);
        }
    }
}

// .text:0x8001BE50 size:0x3E4
void fn_8001BE50(int idx, int anim, u8 loop, u8 noRoot, s16 frame, u8 mirror, u8 blend) {
    ModelActor* actor = lbl_8036E548.actors[idx];
    ModelSlot* slot;
    int set;
    ANIMBank* bank;
    f32 speed = 0.0f;
    int seq;
    if (lbl_8036E548.actors[idx] == NULL) {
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
        ACTSetBoneFlags(slot->node, lbl_8036E548.actors[idx] != NULL ? lbl_8036E548.actors[idx]->joints[4] : 0xFFFF, 1);
        fn_800B2B4C(slot->node, 0.125f);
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
    fn_8001B5EC(idx, noRoot);
    fn_8001B308(idx, mirror);
    actor->_268 = noRoot;
}

// .text:0x8001BA44 size:0x40C
void ModelPlayClip(int idx, int anim, u8 loop, u8 noRoot, s16 frame, u8 mirror, u8 blend) {
    ModelActor* actor = lbl_8036E548.actors[idx];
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
        ACTSetBoneFlags(actor->models[0], getActorJoint(lbl_8036E548.actors[idx], 4), 0xD);
    } else {
        ACTSetBoneFlags(actor->models[0], getActorJoint(lbl_8036E548.actors[idx], 4), 1);
        ACTSetBoneFlags(slot->node, lbl_8036E548.actors[idx] != NULL ? lbl_8036E548.actors[idx]->joints[4] : 0xFFFF, 1);
        fn_800B2B4C(slot->node, 0.125f);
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
    fn_8001B5EC(idx, noRoot);
    fn_8001B308(idx, mirror);
    actor->_268 = noRoot;
}

// .text:0x8001B990 size:0xB4
void AnimateCharacter(s32 idx, int anim, int a, u8 mode, int b, int c, int d, int e) {
    ModelActor* actor = lbl_8036E548.actors[idx];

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
        lbl_8036E548.actors[idx]->_26D = 1;
    }
}

// .text:0x8001B918 size:0x78
void QueueCharacterAnimation(s32 idx, int anim, int a, int b, int c, int d, int e) {
    ModelActor* actor = lbl_8036E548.actors[idx];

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
        lbl_8036E548.actors[idx]->_26E = 1;
    }
}

// .text:0x8001B80C size:0x10C
BOOL getAnimRelatedCoordinates(int idx, int joint, VecXYZ* out) {
    Vec v;
    ModelActor* actor = lbl_8036E548.actors[idx];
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
    slot = &lbl_8036E548._0060->slots[actor->_255];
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
    ModelActor* actor = lbl_8036E548.actors[idx];
    ModelSlot* slot;
    int j;

    if (actor == NULL) {
        return FALSE;
    }
    j = getActorJoint(actor, joint);
    if (j == 0xFFFF) {
        return FALSE;
    }
    slot = &lbl_8036E548._0060->slots[actor->_255];
    ACTTransformByBoneMtx(slot->node, j, out);
    out->x = out->x + actor->pos.x;
    out->y = out->y + actor->pos.y;
    out->z = out->z + actor->pos.z;
    return TRUE;
}

// .text:0x8001B5EC size:0x13C
void fn_8001B5EC(int idx, BOOL alt) {
    ModelActor* actor = lbl_8036E548.actors[idx];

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
    ModelActor* actor = lbl_8036E548.actors[idx];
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
int fn_8001B35C(int idx, int side) {
    Vec v;
    ModelActor* actor = lbl_8036E548.actors[idx];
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
            slot = &lbl_8036E548._0060->slots[actor->_255];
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
void fn_8001B308(int idx, BOOL on) {
    ModelActor* actor = lbl_8036E548.actors[idx];
    ModelSlot* slot;

    if (actor != NULL) {
        slot = &lbl_8036E548._0060->slots[actor->_255];
        if (!on) {
            slot->_68 = NULL;
        } else {
            slot->_68 = actor->_72;
        }
    }
}

// .text:0x8001B2D0 size:0x38
void ReplaySaveModelSlots(void) {
    memcpy(lbl_8036C4FC, lbl_8036E548.actorData, sizeof(lbl_8036E548.actorData));
}

// .text:0x8001B224 size:0xAC
void ReplayRestoreModelSlots(void) {
    int i;
    ModelActor* actor;

    memcpy(lbl_8036E548.actorData, lbl_8036C4FC, sizeof(lbl_8036E548.actorData));
    for (i = 0; i < 13; i++) {
        actor = lbl_8036E548.actors[i];
        if (actor != NULL && (actor->_25D != 0 || i <= 8)) {
            fn_8001BE50(i, actor->_62, actor->loop, actor->noRoot, actor->_6A + 1, actor->mirror, 0);
        }
    }
}

// .text:0x8001B214 size:0x10
void ModelSetFrameHook(void (*callback)(void)) {
    lbl_8036E548._308C = callback;
}

// .text:0x8001B200 size:0x14
void ModelClearFrameHook(void) {
    lbl_8036E548._308C = NULL;
}

// .text:0x8001AF98 size:0x268
void ModelRenderShadowMap(void) {
    ShadowCamera shadow;
    f32 proj[7];
    f32 viewport[6];
    Vec dir;
    Vec light;
    ModelCamera* cam;
    u32 left;
    u32 top;
    u32 width;
    u32 height;
    BOOL alt = g_d_GameSettings.GameModeSelected == 6;

    if (lbl_8036E548._3087 != 0 && GetShadowsOff() == 0) {
        DrawShadows(lbl_8036E548._3086);
    } else {
        DrawShadows(0);
        return;
    }
    GXGetProjectionv(proj);
    GXGetViewportv(viewport);
    GXGetScissor(&left, &top, &width, &height);
    fn_800BEC00(alt);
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
        shadow.up = GetCameraSnapshot(0)->up;
        PSMTXCopy(GetCameraSnapshot(0)->view, shadow.view);
        ShadowBeginPass(lbl_8036E548._0060, &shadow);
        ShadowSetDrawCallback(ModelDrawShadowDecal);
        ShadowDrawCasters(lbl_8036E548._0060);
        if (lbl_8036E548._308C != NULL) {
            lbl_8036E548._308C();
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

    alt = g_d_GameSettings.GameModeSelected == 6;
    actor = &lbl_8036E548.actorData[((ModelSlot*)model)->actorIdx];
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
    fn_8001DEA4(model, 0, mv);
}

// .text:0x8001AAF0 size:0x20
void ModelShadowDecalSetup(struct ModelTable** table, struct ShadowState* state) {
    DecalSetupGX();
}

// .text:0x8001AAA4 size:0x4C
void fn_8001AAA4(void) {
    ModelTask* task;

    task = fn_800B0A5C_insertQueue(challengeMapRelated, 0);
    task->_14 = 0;
    task->_0C->_10 = 0;
    lbl_8036E548._3082 = 0;
    lbl_803CBBF0 = 0;
}

static inline void relocateWorkFiles(void) {
    void** base = lbl_8036E548.files;
    s32 i;

    for (i = 0; i < 80; i++) {
        lbl_8036E548.files[i] = (u8*)base + (u32)base[i];
    }
}

// .text:0x8001A6B0 size:0x3F4
void challengeMapRelated(void) {
    ModelLoadReq* req = lbl_803CC1B8;
    ModelLoadReq* task;
    Vec light;
    Vec dir;
    f32 len;

    if (lbl_8036E548._3082 != 0) {
        return;
    }
    switch (req->_14) {
    case 0:
        lbl_8036E548._2D77 = 0;
        lbl_8036E548._2D7B = 0;
        lbl_8036E548._2D7C = 0;
        lbl_8036E548._2D7A = 0;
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
        task = fn_800B0A5C_insertQueue(ModelLoadSharedPropsTask, 0);
        task->_14 = 0;
        task->_16 = 0;
        task->_17 = 0xFF;
        lbl_8036E548._307B = 1;
        req->_14++;
        break;
    case 3:
        if (lbl_8036E548._307B == 0) {
            req->_14 = 6;
        }
        break;
    case 6:
        dir.x = -lbl_80367318[0].pos.x;
        dir.y = -lbl_80367318[0].pos.y;
        dir.z = -lbl_80367318[0].pos.z;
        len = dolsqrtf2(dir.x * dir.x + dir.y * dir.y + dir.z * dir.z);
        lbl_8036E548._3087 = 1;
        dir.x /= len;
        dir.y /= len;
        dir.z /= len;
        SetShadowsOff(0);
        lbl_8036E548._3086 = 1;
        DrawShadows(1);
        light = dir;
        ShadowSetLightDir(0, &light);
        ShadowSetSetupCallback(ModelShadowDecalSetup);
        ShadowSetDrawCallback(ModelDrawShadowDecal);
        relocateWorkFiles();
        lbl_8036E548._3082 = 0;
        lbl_8036E548._307C = 0;
        lbl_8036E548._307D = 0;
        ModelBuildSharedProps();
        req->_14++;
        break;
    case 7:
        challengeMapMaybe();
        req->_14++;
        break;
    case 8:
        lbl_8036E548._307C = 1;
        req->_0C->_10 = 1;
        fn_800B0A14_removeQueue();
        break;
    }
}

static inline void initModelActorSlot(s32 slot) {
    lbl_8036E548.actorData[slot]._255 = slot;
    lbl_8036E548.actors[slot] = NULL;
    lbl_8036E548._2D6A[slot] = -1;
    lbl_8036E548.actorData[slot]._257 = -1;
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
    lbl_8036E548._013C = AllocSmallActorBuffers();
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
        lbl_8036E548._2D7F[k] = -1;
    }
    for (i = 0; i < 4; i++) {
        lbl_8036E548._2D89[i] = -1;
    }
}

// .text:0x8001A25C size:0x1A0
void MinigameSetupLights(void* arg) {
    LightPos* lights = lbl_80367318;
    ModelTask* task;
    int i;

    task = fn_800B0A5C_insertQueue(MinigameModelsLoadTask, 0);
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
        LITAlloc(&lbl_8036E548.lights[i]);
        LITInitAttn(lbl_8036E548.lights[i], 1.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f);
        LITInitPos(lbl_8036E548.lights[i], lights[i].pos.x, lights[i].pos.y, lights[i].pos.z);
        LITInitColor(lbl_8036E548.lights[i], lights[i].color);
    }
    if (lbl_8036E548._006C != NULL) {
        for (i = 0; i < lbl_8036E548._006C->count; i++) {
            ActorObjectSetDrawArgs(&lbl_8036E548._006C->slots[i], 4, lbl_8036E548.lights[0], lbl_8036E548.lights[1], lbl_8036E548.lights[2], lbl_8036E548.lights[3]);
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
    lbl_8036E548._013C = AllocSmallActorBuffers();
    for (j = 0; j < count; j++) {
        initModelActorSlot(j);
    }
    for (i = 0; i < 9; i++) {
        lbl_8036E548._2D7F[i] = -1;
    }
    for (j = 0; j < count; j++) {
        lbl_8036E548._2D89[j] = -1;
    }
}

// .text:0x80019C00 size:0x65C
void MinigameModelsLoadTask(void) {
    ModelLoadReq* req = lbl_803CC1B8;
    ModelLoadReq* task;
    Vec light;
    Vec dir;
    f32 len;

    switch (req->_14) {
    case 0:
        ModelAllocMinigameBuffers();
        AllocActorBuffers(((g_d_GameSettings.GameModeSelected == 6) + 1) * 4);
        initPlayerModels(4);
        lbl_8036E548._2D77 = 0;
        lbl_8036E548._2D7B = 0;
        lbl_8036E548._2D7C = 0;
        req->_14++;
        break;
    case 1:
        task = fn_800B0A5C_insertQueue(ModelLoadSharedPropsTask, 0);
        task->_14 = 0;
        task->_16 = 0;
        task->_17 = 0xFF;
        lbl_8036E548._307B = 1;
        req->_14++;
        break;
    case 2:
        if (lbl_8036E548._307B == 0) {
            if (g_d_GameSettings.GameModeSelected == 6) {
                req->_14++;
            } else {
                req->_14 = 5;
            }
        }
        break;
    case 3:
        lbl_8036E548.rows[8].buf = ARAMTransfer(lbl_800EE930, NULL, 0, 0);
        req->_14++;
        break;
    case 4:
        if (lbl_803C6CF8.transfer.idle == 1) {
            req->_14++;
        }
        break;
    case 5:
        dir.x = -lbl_80367318[0].pos.x;
        dir.y = -lbl_80367318[0].pos.y;
        dir.z = -lbl_80367318[0].pos.z;
        len = dolsqrtf2(dir.x * dir.x + dir.y * dir.y + dir.z * dir.z);
        lbl_8036E548._3087 = 1;
        dir.x /= len;
        dir.y /= len;
        dir.z /= len;
        SetShadowsOff(0);
        lbl_8036E548._3086 = 1;
        DrawShadows(1);
        light = dir;
        ShadowSetLightDir(0, &light);
        ShadowSetSetupCallback(ModelShadowDecalSetup);
        ShadowSetDrawCallback(ModelDrawShadowDecal);
        relocateWorkFiles();
        lbl_8036E548._307C = 0;
        lbl_8036E548._307D = 0;
        lbl_8036E548._3082 = 0;
        ModelBuildSharedProps();
        req->_14++;
        break;
    case 6:
        challengeMapMaybe();
        if (g_d_GameSettings.GameModeSelected == 6) {
            ModelBuildMinigameProps();
        }
        req->_14++;
        break;
    default:
        lbl_8036E548._2D7D = 1;
        lbl_8036E548._307C = 1;
        fn_800B0A14_removeQueue();
        break;
    }
}

// .text:0x80019A60 size:0x1A0
void PracticeSetupLights(void* arg) {
    LightPos* lights = lbl_80367318;
    ModelTask* task;
    int i;

    task = fn_800B0A5C_insertQueue(PracticeModelsLoadTask, 0);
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
        LITAlloc(&lbl_8036E548.lights[i]);
        LITInitAttn(lbl_8036E548.lights[i], 1.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f);
        LITInitPos(lbl_8036E548.lights[i], lights[i].pos.x, lights[i].pos.y, lights[i].pos.z);
        LITInitColor(lbl_8036E548.lights[i], lights[i].color);
    }
    if (lbl_8036E548._006C != NULL) {
        for (i = 0; i < lbl_8036E548._006C->count; i++) {
            ActorObjectSetDrawArgs(&lbl_8036E548._006C->slots[i], 4, lbl_8036E548.lights[0], lbl_8036E548.lights[1], lbl_8036E548.lights[2], lbl_8036E548.lights[3]);
        }
    }
}

// .text:0x800196D8 size:0x388
void PracticeModelsLoadTask(void) {
    ModelLoadReq* req = lbl_803CC1B8;
    ModelLoadReq* task;
    Vec light;
    Vec dir;
    f32 len;

    switch (req->_14) {
    case 0:
        task = fn_800B0A5C_insertQueue(ModelLoadSharedPropsTask, 0);
        task->_14 = 0;
        task->_16 = 0;
        task->_17 = 0xFF;
        lbl_8036E548._307B = 1;
        req->_14++;
        break;
    case 1:
        if (lbl_8036E548._307B == 0) {
            req->_14++;
        }
        break;
    case 2:
        dir.x = -lbl_80367318[0].pos.x;
        dir.y = -lbl_80367318[0].pos.y;
        dir.z = -lbl_80367318[0].pos.z;
        len = dolsqrtf2(dir.x * dir.x + dir.y * dir.y + dir.z * dir.z);
        lbl_8036E548._3087 = 1;
        dir.x /= len;
        dir.y /= len;
        dir.z /= len;
        SetShadowsOff(0);
        lbl_8036E548._3086 = 1;
        DrawShadows(1);
        light = dir;
        ShadowSetLightDir(0, &light);
        ShadowSetSetupCallback(ModelShadowDecalSetup);
        ShadowSetDrawCallback(ModelDrawShadowDecal);
        relocateWorkFiles();
        lbl_8036E548._307C = 0;
        lbl_8036E548._307D = 0;
        lbl_8036E548._3082 = 0;
        ModelBuildSharedProps();
        req->_14++;
        break;
    default:
        challengeMapMaybe();
        lbl_8036E548._2D7D = 1;
        lbl_8036E548._307C = 1;
        fn_800B0A14_removeQueue();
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
    lbl_8036E548._2C90 = max3;
    max4 = (max4 + 31) & ~31;
    lbl_8036E548._2C94 = max4;
    max6 = (max6 + 31) & ~31;
    lbl_8036E548._2C9C = max6;
    max7 = (max7 + 31) & ~31;
    lbl_8036E548._2CA0 = max7;
    max5 = (max5 + 31) & ~31;
    lbl_8036E548._2C98 = max5;
    max8 = (max8 + 31) & ~31;
    if (mode == 2) {
        total = max3 + max4 * 4 + max5 * 8 + max8 + max6 + max7;
        total += max3;
        lbl_8036E548._2C88 = _OSAllocFromHeap(32, total);
    } else {
        total = max3 + max4 * 4 + max5 * 9 + max6 + max7;
        total += max3;
        lbl_8036E548._2C88 = _OSAllocFromHeap(32, total);
    }
    lbl_8036E548._2D60 = total;
    p = lbl_8036E548._2C88;
    for (i = 16; i > 15; i--) {
        lbl_8036E548.bufs[i - 1] = p;
        p += max7;
    }
    for (; i > 14; i--) {
        lbl_8036E548.bufs[i - 1] = p;
        p += max6;
    }
    if (mode == 2) {
        for (; i > 6; i--) {
            lbl_8036E548.bufs[i - 1] = p;
            p += max5;
        }
        lbl_8036E548.bufs[--i] = p;
        p += max8;
    } else {
        for (; i > 5; i--) {
            lbl_8036E548.bufs[i - 1] = p;
            p += max5;
        }
    }
    for (; i > 1; i--) {
        lbl_8036E548.bufs[i - 1] = p;
        p += max4;
    }
    for (; i > 0; i--) {
        lbl_8036E548.bufs[i - 1] = p;
        p += max3;
    }
    lbl_8036E548._2D48 = p;
    lbl_8036E548._2D4C = max3;
    lbl_8036E548._2D50 = -1;
    lbl_8036E548._2D52 = 0;
    for (i = 0; i < 13; i++) {
        lbl_8036E548.actorData[i].anims[0] = NULL;
        lbl_8036E548.actorData[i].anims[3] = NULL;
        lbl_8036E548.actorData[i].anims[4] = NULL;
        lbl_8036E548.actorData[i].anims[1] = NULL;
        lbl_8036E548.actorData[i].anims[2] = NULL;
        lbl_8036E548.actorData[i].anims[5] = NULL;
    }
    lbl_8036E548._2D68 = -1;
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
        if (g_d_GameSettings.GameModeSelected == 7) {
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
        if (g_d_GameSettings.GameModeSelected == 6) {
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
        if (g_d_GameSettings.GameModeSelected == 7) {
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
    lbl_8036E548._2C98 = sizeA;
    sizeD = (sizeD + 0x1F) & ~0x1F;
    lbl_8036E548._2C94 = sizeB;
    // Only row zero stores the extra animation buffer.
    size = sizeD + (sizeA + sizeB + sizeC + sizeE) * 4;
    lbl_8036E548._2C9C = sizeC;
    lbl_8036E548._2C90 = sizeD;
    lbl_8036E548.bufSize = sizeE;
    lbl_8036E548._2D60 = size;
    lbl_8036E548._2C88 = _OSAllocFromHeap(32, size);
    p = lbl_8036E548._2C88;
    for (i = 0; i < 4; i++) {
        lbl_8036E548.rows[i]._00 = p;
        p += sizeA;
        lbl_8036E548.rows[i]._04 = p;
        p += sizeB;
        lbl_8036E548.rows[i]._08 = p;
        p += sizeC;
        if (i == 0) {
            lbl_8036E548.rows[i]._0C = p;
            p += sizeD;
        } else {
            lbl_8036E548.rows[i]._0C = lbl_8036E548.rows[0]._0C;
        }
        lbl_8036E548.rows[i].buf = p;
        p += sizeE;
        lbl_8036E548.actorData[i].anims[0] = NULL;
        lbl_8036E548.actorData[i].anims[3] = NULL;
        lbl_8036E548.actorData[i].anims[4] = NULL;
        lbl_8036E548.actorData[i].anims[1] = NULL;
        lbl_8036E548.actorData[i].anims[2] = NULL;
        lbl_8036E548.actorData[i].anims[5] = NULL;
    }
    lbl_8036E548._2D68 = -1;
}

// .text:0x80018B38 size:0x3C
void ModelFreeSceneBuffer(void) {
    HeapFreeLow(lbl_8036E548._2C88);
    lbl_8036E548._2D68 = -1;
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
    lbl_8036E548.bufSize = size;
    buf = _OSAllocFromHeap(32, size * 4);
    p = buf + size;
    lbl_8036E548._2D10 = p;
    p += size;
    lbl_8036E548._2D24 = p;
    p += size;
    lbl_8036E548._2C88 = buf;
    lbl_8036E548._2CFC = buf;
    lbl_8036E548.actorData[0].anims[5] = NULL;
    lbl_8036E548.actorData[1].anims[5] = NULL;
    lbl_8036E548.actorData[2].anims[5] = NULL;
    lbl_8036E548._2D38 = p;
    lbl_8036E548.actorData[3].anims[5] = NULL;
}

// .text:0x800189B8 size:0x2C
void ModelFreeSceneBufferOnly(void) {
    HeapFreeLow(lbl_8036E548._2C88);
}

// .text:0x800188C0 size:0xF8
void ModelLoadSharedPropsTask(void) {
    ModelLoadReq* req = lbl_803CC1B8;

    switch (req->_14) {
    case 0:
        if (g_d_GameSettings.GameModeSelected == 6) {
            lbl_8036E548.files = ARAMTransfer(&lbl_800EE910[1], 0, 0, 0);
        } else {
            lbl_8036E548.files = ARAMTransfer(&lbl_800EE910[0], 0, 0, 0);
        }
        req->_14++;
        break;
    case 1:
        if (lbl_803C6CF8.transfer.idle == 1) {
            req->_14++;
        }
        break;
    case 2:
        lbl_8036E548._307B = 0;
        fn_800B0A14_removeQueue();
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
        lbl_8036E548._2C8C = p;
        lbl_8036E548.actorData[0]._08 = p;
        for (i = 1; i < 9; i++) {
            lbl_8036E548.actorData[i]._08 = _OSAllocFromHeap(32, 0x12C40);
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
        lbl_8036E548._2D64 = size;
        lbl_8036E548.actorData[9]._08 = p;
        for (k = 10; k < 13; k++) {
            p += maxA;
            lbl_8036E548.actorData[k]._08 = p;
        }
        p += maxA;
        lbl_8036E548._2D3C = p;
        lbl_8036E548._2D40 = 0x13E80;
        lbl_8036E548._2D44 = -1;
        lbl_8036E548._2D46 = 0;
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
        lbl_8036E548._2C8C = p;
        lbl_8036E548._2D64 = size;
        for (i = 0; i < 9; i++) {
            lbl_8036E548.actorData[i]._08 = p;
            p += maxB;
        }
        for (k = 9; k < 13; k++) {
            lbl_8036E548.actorData[k]._08 = p;
            p += maxA;
        }
        lbl_8036E548._2D54 = p;
        lbl_8036E548._2D58 = maxA;
        lbl_8036E548._2D5C = -1;
        lbl_8036E548._2D5E = 0;
        p += maxA;
        lbl_8036E548._2D3C = p;
        lbl_8036E548._2D40 = maxB;
        lbl_8036E548._2D44 = -1;
        lbl_8036E548._2D46 = 0;
    }
    for (i = 0; i < 13; i++) {
        lbl_8036E548.actorData[i]._2C = NULL;
        lbl_8036E548.actorData[i]._30 = NULL;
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
    lbl_8036E548._2D64 = sizeA;
    sizeB = (maxB + 31) & ~31;
    if (g_d_GameSettings.GameModeSelected == 6) {
        lbl_8036E548._2C8C = _OSAllocFromHeap(32, (sizeA + sizeB) * 4);
    } else {
        lbl_8036E548._2C8C = _OSAllocFromHeap(32, sizeA * 4);
    }

    p = lbl_8036E548._2C8C;
    i = 0;
    mode = g_d_GameSettings.GameModeSelected;
    if (mode == 6U) {
        for (; i < 4; i++) {
            lbl_8036E548.actorData[i]._08 = p;
            p += sizeA;
            lbl_8036E548.actorData[i]._2C = NULL;
            lbl_8036E548.actorData[i]._30 = NULL;
            lbl_8036E548.actorData[i]._0C = p;
            p += sizeB;
            lbl_8036E548.actorData[i + 4]._2C = NULL;
            lbl_8036E548.actorData[i + 4]._30 = NULL;
        }
    } else {
        for (; i < 4; i++) {
            lbl_8036E548.actorData[i]._08 = p;
            p += sizeA;
            lbl_8036E548.actorData[i]._2C = NULL;
            lbl_8036E548.actorData[i]._30 = NULL;
        }
    }
}

// .text:0x80017DBC size:0x268
void ModelSlotSetupHandBones(ModelActor* actor, s32 idx) {
    ModelSlot* slot = &lbl_8036E548._0060->slots[idx];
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
    case 2:
        InstallBoneCallback(actor, slot);
        break;
    case 33:
    case 34:
    case 35:
    case 36:
        InstallObjectUpdateCallback(actor, slot);
        break;
    case 19:
        fn_8004B7B4(actor, slot);
        break;
    case 20:
    case 43:
        BoneInstallFlipCallback(actor, slot);
        break;
    case 38:
        slot->node->_99 = 1;
        ModelBindCharExtraParts(actor, slot);
        break;
    case 41:
        BoneCallbackNone(actor, slot);
    case 18:
    case 40:
        ModelBindCharExtraParts(actor, slot);
        break;
    case 14:
    case 37:
        StartFadeTask(actor, slot);
        break;
    case 16:
    case 44:
    case 45:
    case 46:
    case 47:
        MarkOddLetterItems(actor, slot);
        break;
    }
}

// .text:0x80017D28 size:0x94
void fn_80017D28(ModelActor* src) {
    s32 idx = src->_255 + 4;
    ModelActor* actor;

    actor = &lbl_8036E548.actorData[idx];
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
    ModelSlot* slot = &lbl_8036E548._0060->slots[idx];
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
    ActorObjectSetDrawArgs(slot, 4, lbl_8036E548.lights[0], lbl_8036E548.lights[1], lbl_8036E548.lights[2], lbl_8036E548.lights[3]);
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
    case 2:
        InstallBoneCallback(actor, slot);
        break;
    case 33:
    case 34:
    case 35:
    case 36:
        InstallObjectUpdateCallback(actor, slot);
        break;
    case 19:
        fn_8004B7B4(actor, slot);
        break;
    case 12:
    case 21:
    case 22:
    case 23:
    case 42:
        slot->node->_99 = 1;
        break;
    case 24:
    case 25:
    case 26:
        slot->node->_99 = 1;
        break;
    case 20:
    case 43:
        BoneInstallFlipCallback(actor, slot);
        break;
    case 38:
        slot->node->_99 = 1;
        ModelBindCharExtraParts(actor, slot);
        break;
    case 41:
        BoneCallbackNone(actor, slot);
    case 18:
    case 40:
        ModelBindCharExtraParts(actor, slot);
        break;
    case 14:
    case 37:
        StartFadeTask(actor, slot);
        break;
    case 16:
    case 44:
    case 45:
    case 46:
    case 47:
        MarkOddLetterItems(actor, slot);
        break;
    }
}

// .text:0x800177B4 size:0x60
void ModelCharLoadTask(void) {
    ModelLoadReq* req = lbl_803CC1B8;

    if (ModelCharLoadStep(&req->_14, req->_1C, req->_16, req->_19, req->_1A, req->_1B, req->_15, req->_1D) != 0) {
        lbl_8036E548._2D77 = 2;
        fn_800B0A14_removeQueue();
    }
}

// .text:0x8001758C size:0x228
s32 ModelCharLoadStep(u8* state, s32 idx, u8 kind, u8 team, u8 player, u8 arg5, u8 arg6, u8 arg7) {
    ModelActor* actor = &lbl_8036E548.actorData[idx];
    s32 entry;
    CharacterStats* roster;

    switch (*state) {
    case 0:
        if (lbl_803C6CF8.transfer.idle == 1) {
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
            if (actor->_278 && arg7 == 1 && lbl_8036E548._2D5C == kind) {
                memcpy(actor->_08, lbl_8036E548._2D54, lbl_8036E548._2D58);
                goto load;
            }
            if (arg6 >= 10 && arg6 <= 12 && arg7 == 0 && lbl_8036E548._2D44 == kind) {
                memcpy(actor->_08, lbl_8036E548._2D3C, lbl_8036E548._2D40);
                goto load;
            }
            if (arg7 == 0 || LoadQueueRequest(actor->_252, actor->_08) == NULL) {
                ARAMTransfer(&lbl_803CB790[entry], actor->_08, 0, 0);
            }
            *state = 1;
        }
        break;
    case 1:
        if (lbl_803716B8._1E8 == 0 && lbl_803C6CF8.transfer.idle == 1) {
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
    ModelActor* actor = &lbl_8036E548.actorData[idx];
    BOOL found[4];
    ModelActor* other;
    int j;
    int i;
    int entry;
    int index;

    if (lbl_8036E548._2D8D == 0) {
        found[0] = FALSE;
        found[1] = FALSE;
        found[2] = FALSE;
        found[3] = FALSE;
        for (i = 0; i < 4; i++) {
            index = i + 9;
            for (j = 0; j < 4; j++) {
                other = lbl_8036E548.actors[index];
                if (other != NULL) {
                    if (actor->_252 == lbl_8036E548._2D89[j]) {
                        actor->anims[1] = lbl_8036E548._2CB0[j];
                        return TRUE;
                    }
                    if (other->_252 == lbl_8036E548._2D89[j]) {
                        found[j] = TRUE;
                        break;
                    }
                }
            }
        }
        for (j = 0; j < 4; j++) {
            if (!found[j]) {
                lbl_8036E548._2D89[j] = -1;
            }
        }
        for (j = 0; j < 4; j++) {
            if (lbl_8036E548._2D89[j] < 0) {
                break;
            }
        }
        lbl_8036E548._2D89[j] = actor->_252;
        actor->anims[1] = lbl_8036E548._2CB0[j];
        if (g_d_GameSettings.GameModeSelected == GAME_TYPE_PRACTICE) {
            entry = actor->_252 * 19 + 11;
        } else {
            entry = actor->_252 * 19 + 3;
        }
        ARAMTransfer(&lbl_803CB790[entry], actor->anims[1], 0, 0);
        lbl_8036E548._2D8D = 1;
    } else if (lbl_803C6CF8.transfer.idle == 1) {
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
        req = fn_800B0A5C_insertQueue(ModelCharLoadTask, 0);
        i = slot;
    } else {
        for (i = 0; i < 13; i++) {
            same = FALSE;
            if (lbl_8036E548.actorData[i]._252 == inMemRoster[team][player].stats.CharID &&
                lbl_8036E548.actorData[i]._25A == inMemRoster[team][player].stats.FieldingArm &&
                lbl_8036E548.actorData[i]._25B == inMemRoster[team][player].stats.BattingStance &&
                lbl_8036E548.actorData[i]._257 == (s8)player) {
                same = TRUE;
            }
            if (lbl_8036E548.actorData[i]._256 == team && same && lbl_8036E548.actorData[i]._258 == arg2 && lbl_8036E548.actorData[i]._259 == arg4) {
                lbl_8036E548._2D77 = 0;
                lbl_8036E548._2D6A[i] = slot;
                lbl_8036E548._2D79 = i;
                actor = &lbl_8036E548.actorData[i];
                lbl_8036E548.actorData[i]._254 = slot;
                for (j = 0; j < 13; j++) {
                    if (lbl_8036E548.actors[j] == actor) {
                        lbl_8036E548.actors[j] = NULL;
                        break;
                    }
                }
                lbl_8036E548.actors[slot] = actor;
                return TRUE;
            }
        }
        req = fn_800B0A5C_insertQueue(ModelCharLoadTask, 0);
        if (slot >= 9) {
            for (i = 9; i < 13; i++) {
                if (lbl_8036E548._2D6A[i] < 0) {
                    break;
                }
            }
        } else {
            for (i = 0; i < 13; i++) {
                if (lbl_8036E548._2D6A[i] < 0) {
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
    lbl_8036E548._2D6A[i] = slot;
    lbl_8036E548._2D77 = 1;
    lbl_8036E548._2D79 = i;
    return FALSE;
}

// .text:0x80016F7C size:0x11C
BOOL fn_80016F7C(void) {
    ModelActor* src;
    ModelActor* dst;
    int i;

    if (lbl_8036E548._2D8E == 0) {
        lbl_8036E548._2D8E = 1;
        lbl_8036E548._2D8D = 0;
        lbl_8036E548._2D88 = 0;
    }
    while (TRUE) {
        if (fn_80016B60(&lbl_8036E548.actorData[lbl_8036E548._2D88])) {
            if (g_d_GameSettings.GameModeSelected == 6) {
                src = &lbl_8036E548.actorData[lbl_8036E548._2D88];
                dst = &lbl_8036E548.actorData[lbl_8036E548._2D88 + 4];
                for (i = 0; i < 7; i++) {
                    dst->anims[i] = src->anims[i];
                }
            }
            lbl_8036E548._2D88++;
            if (lbl_8036E548._2D88 >= 4) {
                return TRUE;
            }
        } else {
            return FALSE;
        }
    }
}

// .text:0x80016B60 size:0x41C
BOOL fn_80016B60(ModelActor* actor) {
    int entry;

    if (lbl_8036E548._2D8D == 0) {
        lbl_8036E548._2D8D = 1;
    }
    if (lbl_8036E548._2D8D == 1) {
        actor->anims[2] = lbl_8036E548.rows[actor->_255]._00;
        if (g_d_GameSettings.GameModeSelected == 7) {
            entry = actor->_252 * 19 + 13;
        } else {
            entry = actor->_252 * 19 + 4;
        }
        ARAMTransfer(&lbl_803CB790[entry], actor->anims[2], 0, 0);
        lbl_8036E548._2D8D = 2;
    } else if (lbl_8036E548._2D8D == 2) {
        if (lbl_803C6CF8.transfer.idle == 1) {
            ANIMGet(actor->anims[2]);
            lbl_8036E548._2D8D = 3;
        }
    } else if (lbl_8036E548._2D8D == 3) {
        actor->anims[1] = lbl_8036E548.rows[actor->_255]._04;
        if (g_d_GameSettings.GameModeSelected == GAME_TYPE_PRACTICE) {
            entry = actor->_252 * 19 + 11;
        } else if (g_d_GameSettings.GameModeSelected == 6) {
            entry = actor->_252 * 19 + 14;
        } else {
            entry = actor->_252 * 19 + 12;
        }
        ARAMTransfer(&lbl_803CB790[entry], actor->anims[1], 0, 0);
        lbl_8036E548._2D8D = 4;
    } else if (lbl_8036E548._2D8D == 4) {
        if (lbl_803C6CF8.transfer.idle == 1) {
            ANIMGet(actor->anims[1]);
            lbl_8036E548._2D8D = 5;
        }
    } else if (lbl_8036E548._2D8D == 5) {
        actor->anims[3] = lbl_8036E548.rows[actor->_255]._08;
        if (g_d_GameSettings.minigamesEnabled != 0 || g_d_GameSettings.GameModeSelected == GAME_TYPE_PRACTICE) {
            entry = actor->_252 * 19 + 18;
        } else {
            entry = actor->_252 * 19 + 5;
        }
        ARAMTransfer(&lbl_803CB790[entry], actor->anims[3], 0, 0);
        lbl_8036E548._2D8D = 6;
    } else if (lbl_8036E548._2D8D == 6) {
        if (lbl_803C6CF8.transfer.idle == 1) {
            ANIMGet(actor->anims[3]);
            actor->anims[0] = lbl_8036E548.rows[0]._0C;
            lbl_8036E548._2D8D = 9;
        }
    } else if (lbl_8036E548._2D8D == 7) {
        actor->anims[0] = lbl_8036E548.rows[actor->_255]._0C;
        if (g_d_GameSettings.GameModeSelected == 7) {
            entry = actor->_252 * 19 + 9;
        } else if (g_d_GameSettings.GameModeSelected == GAME_TYPE_PRACTICE) {
            entry = actor->_252 * 19 + 10;
        } else {
            entry = actor->_252 * 19 + 2;
        }
        ARAMTransfer(&lbl_803CB790[entry], actor->anims[0], 0, 0);
        lbl_8036E548._2D8D = 8;
    } else if (lbl_8036E548._2D8D == 8) {
        if (lbl_803C6CF8.transfer.idle == 1) {
            ANIMGet(actor->anims[0]);
            lbl_8036E548._2D8D = 9;
        }
    } else if (lbl_8036E548._2D8D == 9) {
        actor->anims[5] = lbl_8036E548.rows[actor->_255].buf;
        ARAMTransfer(&lbl_803CB790[actor->_252 * 19 + 16], actor->anims[5], 0, 0);
        lbl_8036E548._2D8D = 10;
    } else if (lbl_8036E548._2D8D == 10) {
        if (lbl_803C6CF8.transfer.idle == 1) {
            ANIMGet(actor->anims[5]);
            lbl_8036E548._2D8D = 0;
            return TRUE;
        }
    }
    return FALSE;
}

static inline BOOL loadUmpireAnim(int idx) {
    ModelActor* actor = &lbl_8036E548.actorData[idx];

    if (lbl_8036E548._2D8D == 0) {
        lbl_8036E548._2D8D = 1;
        lbl_8036E548._2D7F[idx] = actor->_252;
        actor->anims[5] = lbl_8036E548.bufs[4];
        ARAMTransfer(&lbl_803CB790[actor->_252 * 19 + 17], actor->anims[5], 0, 0);
    } else if (lbl_803C6CF8.transfer.idle == 1) {
        ANIMGet(actor->anims[5]);
        return TRUE;
    }
    return FALSE;
}

static inline BOOL loadPlayerAnim(int idx) {
    ModelActor* actor = &lbl_8036E548.actorData[idx];

    if (lbl_8036E548._2D8D == 0) {
        lbl_8036E548._2D8D = 1;
        lbl_8036E548._2D7F[idx] = actor->_252;
        if (g_d_GameSettings.GameModeSelected == GAME_TYPE_PRACTICE) {
            actor->anims[5] = lbl_8036E548.bufs[0];
            fn_80021BBC(actor->_252, actor->anims[5]);
        } else if (idx >= 9) {
            actor->anims[5] = lbl_8036E548.bufs[0];
            ARAMTransfer(&lbl_803CB790[actor->_252 * 19 + 16], actor->anims[5], 0, 0);
        } else {
            actor->anims[5] = lbl_8036E548.rows[idx].buf;
            fn_80021BBC(actor->_252, actor->anims[5]);
        }
    } else if (lbl_803C6CF8.transfer.idle == 1) {
        ANIMGet(actor->anims[5]);
        return TRUE;
    }
    return FALSE;
}

// Slot zero uses an offset local to the caller. The indexed slot uses one local to loadFaceAnim.
static inline u8 loadFaceAnimWithOffset(u8 charId, int idx, int slot, u32* actorOffset) {
    s16 id = lbl_800EEB18[charId];

    if (id == -1 || (*actorOffset = idx * sizeof(ModelActor),
                     ((void**)lbl_8036E548.actorData[idx]._08)[4] == NULL)) {
        lbl_8036E548.actorData[idx]._2C = NULL;
        return TRUE;
    }
    if (lbl_803CBBFA == 0) {
        fn_80021ADC(id, lbl_80118220[slot].files);
        lbl_803CBBFA = 1;
    }
    if (lbl_803C6CF8.transfer.idle == 1) {
        lbl_80118220[slot].charId = charId;
        lbl_80118220[slot]._61 = idx;
        lbl_80118220[slot].state.hdr = (AnimHdr*)lbl_80118220[slot].files;
        AnimInst_Init(((void**)lbl_8036E548.actorData[idx]._08)[4], &lbl_80118220[slot].state);
        ((ModelActor*)((u8*)&lbl_8036E548.actorData + *actorOffset))->_2C = &lbl_80118220[slot];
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

    if (lbl_8036E548._2D77 == 6) {
        return TRUE;
    }
    if (lbl_8036E548._2D77 == 1) {
        return FALSE;
    }
    if (lbl_8036E548._2D77 == 2) {
        lbl_8036E548.actors[idx] = &lbl_8036E548.actorData[idx];
        lbl_8036E548._2D8D = 0;
        lbl_8036E548._2D77 = 3;
    }
    if (lbl_8036E548._2D77 == 3) {
        if (!loadPlayerAnim(idx)) {
            return FALSE;
        }
        lbl_8036E548._2D77 = 4;
    }
    if (lbl_8036E548._2D77 == 4) {
        if (g_d_GameSettings.GameModeSelected == GAME_TYPE_PRACTICE) {
            if (!loadFaceAnimWithOffset(charId, idx, 0, &actorOffset)) {
                return FALSE;
            }
        } else if (!loadFaceAnim(charId, idx)) {
            return FALSE;
        }
        lbl_8036E548._2D77 = 5;
    }
    if (lbl_8036E548._2D77 == 5) {
        if (g_d_GameSettings.GameModeSelected == GAME_TYPE_PRACTICE) {
            if (!LoadPlayerSlotModelBuffer(&lbl_8036E548.actorData[idx])) {
                return FALSE;
            }
        } else if (!LoadPlayerModelBuffers(&lbl_8036E548.actorData[idx])) {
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

    if (lbl_8036E548._2D77 == 6) {
        return TRUE;
    }
    if (lbl_8036E548._2D77 == 1) {
        return FALSE;
    }
    if (lbl_8036E548._2D77 == 2) {
        lbl_8036E548.actors[idx] = &lbl_8036E548.actorData[idx];
        lbl_8036E548.actors[idx]->_25A = flag;
        lbl_8036E548.actors[idx]->_25B = flag;
        lbl_8036E548._2D8D = 0;
        lbl_8036E548._2D77 = 3;
    }
    if (lbl_8036E548._2D77 == 3) {
        if (idx == 12) {
            if (!loadUmpireAnim(idx)) {
                return FALSE;
            }
        } else if (!loadPlayerAnim(idx)) {
            return FALSE;
        }
        lbl_8036E548._2D77 = 4;
    }
    if (lbl_8036E548._2D77 == 4) {
        if (!loadFaceAnimWithOffset(charId, idx, 0, &actorOffset)) {
            return FALSE;
        }
        lbl_8036E548._2D77 = 5;
    }
    if (lbl_8036E548._2D77 == 5) {
        if (!LoadPlayerSlotModelBuffer(&lbl_8036E548.actorData[idx])) {
            return FALSE;
        }
        lbl_8036E548._2D77 = 0;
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
        fn_80021ADC(id, lbl_80118220[slot].files);                              \
        lbl_803CBBFA = 1;                                                       \
    }                                                                           \
    if (lbl_803C6CF8.transfer.idle == 1) {                                      \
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
    if (findFaceAnimSlot(lbl_803CBBF0 + lbl_803CBC2C, lbl_8036E548.actors[lbl_803CBBF0 + lbl_803CBC2C], slot)) {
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
    *active = lbl_8036E548.actors[lbl_803CBBF0 + lbl_803CBC2C];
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
    if (LoadPlayerSlotModelBuffer(lbl_8036E548.actors[lbl_803CBBF0])) {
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

    if (lbl_8036E548._2D77 == 1) {
        return FALSE;
    }
    if (lbl_8036E548._2D77 == 2) {
        lbl_8036E548.actors[lbl_8036E548._2D7B] = &lbl_8036E548.actorData[lbl_8036E548._2D79];
        lbl_8036E548._2D77 = 0;
        lbl_8036E548._2D7B++;
    }
    if (lbl_8036E548._2D7B == 9) {
        lbl_8036E548._2D8E = 0;
        lbl_8036E548._2D7B = 10;
    }
    if (lbl_8036E548._2D7C == 0) {
        if (lbl_8036E548._2D7B == 10) {
            if (!fn_80015468(team)) {
                return FALSE;
            }
            lbl_8036E548._2D7B = 11;
        }
        if (lbl_8036E548._2D7B == 11) {
            if (!loadBenchFaceSlot(&slot)) {
                return FALSE;
            }
            lbl_8036E548._2D7B = 12;
        }
        if (lbl_8036E548._2D7B == 12) {
            if (!loadBenchPoses()) {
                return FALSE;
            }
            return TRUE;
        }
    } else {
        if (lbl_8036E548._2D7B == 10) {
            if (!fn_80014A18(team)) {
                return FALSE;
            }
            lbl_8036E548._2D7B = 11;
        }
        if (lbl_8036E548._2D7B == 11) {
            if (!loadBenchFaces(&actor)) {
                return FALSE;
            }
            lbl_8036E548._2D7B = 12;
        }
        if (lbl_8036E548._2D7B == 12) {
            if (!loadBenchPoses()) {
                return FALSE;
            }
            return TRUE;
        }
    }
    for (i = 0; i < 9; i++) {
        if (lbl_8036E548.actors[i] != NULL) {
            for (j = 0; j < 9; j++) {
                if (lbl_8036E548.actors[i]->_252 == inMemRoster[team][lbl_80354720[team][j].rosterIndex].stats.CharID) {
                    break;
                }
            }
            if (j >= 9) {
                ModelRelease(i);
            }
        }
    }
    for (i = 0; i < 9; i++) {
        if ((s8)lbl_8036E548._2D7B == lbl_80354720[team][i].position) {
            break;
        }
    }
    if (ModelStartCharLoad(team, i, 0, lbl_8036E548._2D7B, 0, -1)) {
        lbl_8036E548._2D77 = 2;
    }
    return FALSE;
}

// .text:0x80015468 size:0x4E4
BOOL fn_80015468(int team) {
    if (lbl_8036E548._2D8E == 0) {
        BOOL found[9];
        int j;
        int i;
        s32 k;

        lbl_8036E548._2D8E = 1;
        lbl_8036E548._2D88 = -1;
        for (k = 0; k < 9; k++) {
            found[k] = FALSE;
        }
        for (i = 0; i <= 8; i++) {
            for (j = 0; j < 9; j++) {
                if (lbl_8036E548.actors[i] != NULL && lbl_8036E548.actors[i]->_252 == lbl_8036E548._2D7F[j]) {
                    found[j] = TRUE;
                    break;
                }
            }
        }
        for (j = 0; j < 9; j++) {
            if (!found[j]) {
                lbl_8036E548._2D7F[j] = -1;
            }
        }
    }
    if (lbl_8036E548._2D8E == 1) {
        int j;
        int i;

        for (i = 0; i <= 8; i++) {
            for (j = 0; j < 9; j++) {
                if (lbl_8036E548.actors[i]->_252 == lbl_8036E548._2D7F[j]) {
                    lbl_8036E548.actors[i]->anims[2] = lbl_8036E548.bufs[j + 5];
                    break;
                }
            }
            if (j >= 9) {
                lbl_8036E548._2D8D = 0;
                lbl_8036E548._2D8E = 2;
                lbl_8036E548._2D88 = i;
                break;
            }
        }
        if (i > 8) {
            return TRUE;
        }
    }
    if (lbl_8036E548._2D8E == 2 && loadBenchAnim()) {
        lbl_8036E548._2D8E = 1;
    }
    return FALSE;
}

// .text:0x8001500C size:0x45C
BOOL ModelLoadRunnerStep(int team, int player, int idx) {
    BOOL result;

    if (lbl_8036E548._2D77 == 1) {
        return FALSE;
    }
    if (lbl_8036E548._2D77 == 2) {
        lbl_8036E548.actors[idx] = &lbl_8036E548.actorData[lbl_8036E548._2D79];
        lbl_8036E548._2D8D = 0;
        lbl_8036E548._2D77 = 3;
    }
    if (lbl_8036E548._2D77 == 3) {
        if (ModelLoadRunnerAnimStep(lbl_8036E548._2D79)) {
            if (lbl_8036E548._2D78 != 0 && lbl_8036E548.actors[idx]->_2C != NULL) {
                if (lbl_8036E548.actors[idx]->_30 == NULL) {
                    lbl_8036E548._2D77 = 5;
                    return FALSE;
                }
                lbl_8036E548._2D77 = 0;
                return TRUE;
            }
            if (lbl_803CBC34[3] != 0) {
                lbl_8036E548._2D77 = 4;
            } else if (lbl_803CBC34[4] != 0 && idx == 9) {
                lbl_8036E548._2D77 = 4;
            } else {
                lbl_8036E548._2D77 = 5;
            }
        } else {
            return FALSE;
        }
    }
    if (lbl_8036E548._2D77 == 4) {
        if (findFaceAnim(lbl_8036E548.actors[idx], idx)) {
            if (lbl_8036E548._2D78 != 0 && lbl_8036E548.actors[idx]->_30 != NULL) {
                lbl_8036E548._2D77 = 0;
                return TRUE;
            }
            lbl_8036E548._2D77 = 5;
        } else {
            return FALSE;
        }
    }
    if (lbl_8036E548._2D77 == 5) {
        if (LoadPlayerSlotModelBuffer(lbl_8036E548.actors[idx])) {
            lbl_8036E548._2D77 = 0;
            return TRUE;
        }
        return FALSE;
    }
    if (idx == 9) {
        lbl_8036E548._2D78 = ModelStartCharLoad(team, player, 1, idx, 1, -1);
    } else {
        lbl_8036E548._2D78 = ModelStartCharLoad(team, player, 1, idx, 0, -1);
    }
    result = lbl_8036E548._2D78;
    if (lbl_8036E548._2D78 != 0) {
        if (idx == 9) {
            lbl_8036E548._2D77 = 2;
            return FALSE;
        }
        if (lbl_8036E548.actors[idx]->_30 == NULL) {
            lbl_8036E548._2D77 = 5;
            return FALSE;
        }
    }
    return result;
}

// .text:0x80014F40 size:0xCC
BOOL fn_80014F40(int id) {
    if (id < 0) {
        return TRUE;
    }
    if (lbl_8036E548._2D46 <= 1) {
        int idx = id * 19 + 1;
        if ((s8)lbl_803C6CF8.transfer.idle != 1) {
            lbl_8036E548._2D46 = 1;
            return FALSE;
        }
        ARAMTransfer(&lbl_803CB790[idx], lbl_8036E548._2D3C, 0, 0);
        lbl_8036E548._2D46 = 2;
    } else if (lbl_803C6CF8.transfer.idle == 1) {
        lbl_8036E548._2D44 = id;
        lbl_8036E548._2D46 = 0;
        return TRUE;
    }
    return FALSE;
}

// .text:0x80014E50 size:0xF0
BOOL fn_80014E50(int id) {
    if (id < 0) {
        return TRUE;
    }
    if (lbl_8036E548._2D5E <= 1) {
        int idx = id * 19;
        if (lbl_803C6CF8.transfer.idle != 1) {
            lbl_8036E548._2D5E = 1;
            return FALSE;
        }
        if (LoadQueueRequest(id, lbl_8036E548._2D54) == NULL) {
            ARAMTransfer(&lbl_803CB790[idx], lbl_8036E548._2D54, 0, 0);
        }
        lbl_8036E548._2D5E = 2;
    } else if (lbl_803716B8._1E8 == 0 && lbl_803C6CF8.transfer.idle == 1) {
        lbl_8036E548._2D5C = id;
        lbl_8036E548._2D5E = 0;
        return TRUE;
    }
    return FALSE;
}

// .text:0x80014D4C size:0x104
BOOL fn_80014D4C(int id) {
    int idx;

    if (id < 0) {
        return TRUE;
    }
    if (lbl_8036E548._2D50 == id) {
        return TRUE;
    }
    if (lbl_8036E548._2D52 <= 1) {
        if (g_d_GameSettings.GameModeSelected == GAME_TYPE_PRACTICE) {
            idx = id * 19 + 10;
        } else {
            idx = id * 19 + 2;
        }
        if (lbl_803C6CF8.transfer.idle != 1) {
            lbl_8036E548._2D52 = 1;
            return FALSE;
        }
        ARAMTransfer(&lbl_803CB790[idx], lbl_8036E548._2D48, 0, 0);
        lbl_8036E548._2D52 = 2;
    } else if (lbl_803C6CF8.transfer.idle == 1) {
        lbl_8036E548._2D50 = id;
        lbl_8036E548._2D52 = 0;
        return TRUE;
    }
    return FALSE;
}

static inline BOOL loadBenchAnim(void) {
    ModelActor* actor = &lbl_8036E548.actorData[lbl_8036E548.actors[lbl_8036E548._2D88]->_255];
    int i;

    if (lbl_8036E548._2D8D == 0) {
        for (i = 0; i < 9; i++) {
            if (lbl_8036E548._2D7F[i] < 0) {
                break;
            }
        }
        lbl_8036E548._2D7F[i] = actor->_252;
        if (lbl_8036E548._2D7C == 0) {
            actor->anims[2] = lbl_8036E548.bufs[i + 5];
            ARAMTransfer(&lbl_803CB790[actor->_252 * 19 + 4], actor->anims[2], 0, 0);
        } else {
            actor->anims[5] = lbl_8036E548.bufs[i + 5];
            ARAMTransfer(&lbl_803CB790[actor->_252 * 19 + 17], actor->anims[5], 0, 0);
        }
        lbl_8036E548._2D8D = 1;
    } else if (lbl_803C6CF8.transfer.idle == 1) {
        if (lbl_8036E548._2D7C == 0) {
            ANIMGet(actor->anims[2]);
        } else {
            ANIMGet(actor->anims[5]);
        }
        return TRUE;
    }
    return FALSE;
}

// .text:0x80014A18 size:0x334
BOOL fn_80014A18(int team) {
    int j;
    int i;
    s32 k;

    if (lbl_8036E548._2D8E == 0) {
        lbl_8036E548._2D8E = 1;
        lbl_8036E548._2D88 = -1;
        for (k = 0; k < 9; k++) {
            lbl_8036E548._2D7F[k] = -1;
        }
    }
    if (lbl_8036E548._2D8E == 1) {
        for (i = 0; i <= 8; i++) {
            for (j = 0; j < 9; j++) {
                if (lbl_8036E548.actors[i]->_252 == lbl_8036E548._2D7F[j]) {
                    lbl_8036E548.actors[i]->anims[5] = lbl_8036E548.bufs[j + 5];
                    break;
                }
            }
            if (j >= 9) {
                lbl_8036E548._2D8D = 0;
                lbl_8036E548._2D8E = 2;
                lbl_8036E548._2D88 = i;
                break;
            }
        }
        if (i > 8) {
            return TRUE;
        }
    }
    if (lbl_8036E548._2D8E == 2 && loadBenchAnim()) {
        lbl_8036E548._2D8E = 1;
    }
    return FALSE;
}

// .text:0x80014990 size:0x88
void ModelSlotInitAnimInst(s32 idx, void* file, void* hdr) {
    ModelActor* actor;
    ModelSub2C* sub;

    if (idx < 0 || idx >= 13 || (actor = lbl_8036E548.actors[idx]) == NULL) {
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
        lbl_8036E548.poses[i].parts[0].files = (void**)((u8*)lbl_803CBC24 + size * (i * 2));
        lbl_8036E548.poses[i].parts[1].files = (void**)((u8*)lbl_803CBC24 + size * (i * 2 + 1));
    }
    for (i = 0; i < 13; i++) {
        lbl_8036E548.poses[i]._CF = -1;
        lbl_8036E548.poses[i]._D1 = -1;
        lbl_8036E548.poses[i]._D0 = -1;
        lbl_8036E548.poses[i]._CD = 0xFF;
        lbl_8036E548.poses[i]._CE = 0xFF;
        lbl_8036E548.poses[i].tex = NULL;
        lbl_8036E548.poses[i]._CC = 0;
        lbl_8036E548.poses[i].parts[0].modelSlot = i * 2;
        lbl_8036E548.poses[i].parts[1].modelSlot = i * 2 + 1;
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
        lbl_8036E548.poses[i].parts[0].files = (void**)((u8*)lbl_803CBC24 + max * (i * 2));
        lbl_8036E548.poses[i].parts[1].files = (void**)((u8*)lbl_803CBC24 + max * (i * 2 + 1));
    }
    for (i = 0; i < count * 3; i++) {
        lbl_8036E548.poses[i]._D0 = -1;
        lbl_8036E548.poses[i]._D1 = -1;
        lbl_8036E548.poses[i]._CF = -1;
        lbl_8036E548.poses[i]._CE = 0xFF;
        lbl_8036E548.poses[i]._CD = 0xFF;
        lbl_8036E548.poses[i].tex = NULL;
        lbl_8036E548.poses[i]._CC = 0;
        lbl_8036E548.poses[i].parts[0].modelSlot = i * 2;
        lbl_8036E548.poses[i].parts[1].modelSlot = i * 2 + 1;
    }
}

static inline void restorePartDispObj(int idx, int part) {
    ModelActor* actor = lbl_8036E548.actors[idx];
    ModelPose* pose;
    ModelNode** p;
    ModelNode* model;
    int n;
    ModelNode* src;
    int joint;
    ModelNode* bone;
    int k;

    if (actor != NULL) {
        joint = lbl_8036E548.actors[idx]->joints[lbl_803CB7B4[part]];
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
        slot = &lbl_8036E548._013C->slots[(sub)->modelSlot];                \
        layout = (sub)->files[(layoutIdx)];                                 \
        geo = (sub)->files[(idx)[1]];                                       \
        LoadActorLayout(layout);                                            \
        convertGeometryAndSknHeader(geo, NULL);                             \
        haveActLayoutPointToGeoHeader(layout, geo);                         \
        GEOSetTexPalette(geo, (tex));                                            \
        SmallActorSlotInit(lbl_8036E548._013C, (sub)->modelSlot,                   \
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

    if (lbl_803CBC0C == 0 && lbl_803C6CF8.transfer.idle == 1) {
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
    if (lbl_803716B8._1E8 == 0) {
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
            if (lbl_8036E548.poses[i]._CF == team && lbl_8036E548.poses[i]._CD == actor->_25A &&
                lbl_8036E548.poses[i]._CE == actor->_25B && lbl_8036E548.poses[i]._D0 == -1 &&
                lbl_8036E548.poses[i].tex == tex &&
                ((actor->_254 < 9 && lbl_8036E548.poses[i]._D1 < 9) ||
                 (actor->_254 >= 9 && lbl_8036E548.poses[i]._D1 >= 9))) {
                lbl_8036E548.poses[i]._D0 = idx;
                actor->_30 = &lbl_8036E548.poses[i];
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
                if (lbl_8036E548.poses[i]._D0 == actor->_254 && lbl_8036E548.poses[i]._D0 < 9) {
                    lbl_8036E548.poses[i]._D0 = -1;
                    break;
                }
            }
            for (i = 0; i < 13; i++) {
                if (lbl_8036E548.poses[i]._D0 == -1) {
                    lbl_803CBC20 = &lbl_8036E548.poses[i];
                    lbl_803CBC20->tex = tex;
                    lbl_8036E548.poses[i]._CF = team;
                    lbl_8036E548.poses[i]._D1 = lbl_8036E548.poses[i]._D0;
                    lbl_8036E548.poses[i]._D0 = idx;
                    lbl_8036E548.poses[i]._CD = actor->_25A;
                    lbl_8036E548.poses[i]._CE = actor->_25B;
                    break;
                }
            }
            if (i == 13) {
                for (j = 0; j < 13; j++) {
                    lbl_803CBC20 = &lbl_8036E548.poses[j];
                    for (k = 0; k < 13; k++) {
                        if (lbl_8036E548.actors[k] != NULL && lbl_803CBC20->_CF == lbl_8036E548.actors[k]->_252) {
                            break;
                        }
                    }
                    if (k == 13) {
                        lbl_803CBC20->tex = lbl_803CBC00;
                        lbl_8036E548.poses[j]._CF = team;
                        lbl_8036E548.poses[j]._D1 = lbl_8036E548.poses[j]._D0;
                        lbl_8036E548.poses[j]._D0 = idx;
                        lbl_8036E548.poses[j]._CD = actor->_25A;
                        lbl_8036E548.poses[j]._CE = actor->_25B;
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
        pose = &lbl_8036E548.poses[idx * 3];
    } else if (lbl_803CBC04 < 6) {
        pose = &lbl_8036E548.poses[idx * 3 + 1];
    } else if (lbl_803CBC04 < 9) {
        pose = &lbl_8036E548.poses[idx * 3 + 2];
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
            actor->_30 = &lbl_8036E548.poses[idx * 3];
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
    if (lbl_803CBC14 == 0 && lbl_803C6CF8.transfer.idle == 1) {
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
    if (lbl_803716B8._1E8 == 0) {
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

    stashPart(tmp, &lbl_8036E548.poses[idx * 3].parts[0]);
    stashPart(tmp, &lbl_8036E548.poses[idx * 3].parts[1]);
    stashPart(tmp, &lbl_8036E548.poses[idx * 3 + 1].parts[0]);
    stashPart(tmp, &lbl_8036E548.poses[idx * 3 + 1].parts[1]);
    stashPart(tmp, &lbl_8036E548.poses[idx * 3 + 2].parts[0]);
    stashPart(tmp, &lbl_8036E548.poses[idx * 3 + 2].parts[1]);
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
                copyPart(&lbl_8036E548.poses[idx * 3 + 1].parts[0], &tmp[k]);
                break;
            case 1:
                copyPart(&lbl_8036E548.poses[idx * 3 + 1].parts[1], &tmp[k]);
                break;
            case 2:
                copyPart(&lbl_8036E548.poses[idx * 3 + 2].parts[0], &tmp[k]);
                break;
            case 3:
                copyPart(&lbl_8036E548.poses[idx * 3 + 2].parts[1], &tmp[k]);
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

    if (lbl_8036E548.actors[idx] != NULL) {
        sub = lbl_8036E548.actors[idx]->_2C;
        if (sub != NULL) {
            sub->_61 = -1;
            sub->state.current = -2;
            lbl_8036E548.actors[idx]->_2C = NULL;
        }
        pose = lbl_8036E548.actors[idx]->_30;
        if (pose != NULL) {
            pose->_D1 = pose->_D0;
            pose->_D0 = -1;
            pose->parts[0].state.current = -2;
            pose->parts[1].state.current = -2;
            lbl_8036E548.actors[idx]->_30 = NULL;
        }
        lbl_8036E548.actors[idx]->_25C = 0;
    }
    lbl_8036E548.actors[idx] = NULL;
    for (i = 0; i < 13; i++) {
        if (lbl_8036E548._2D6A[i] == idx) {
            lbl_8036E548._2D6A[i] = -1;
        }
    }
}

// .text:0x80011B64 size:0x80
void ModelSlotReleaseAnims(s32 idx) {
    ModelSub2C* sub;
    ModelPose* pose;

    if (lbl_8036E548.actors[idx] != NULL) {
        sub = lbl_8036E548.actors[idx]->_2C;
        if (sub != NULL) {
            sub->_61 = -1;
            sub->state.current = -2;
            lbl_8036E548.actors[idx]->_2C = NULL;
        }
        pose = lbl_8036E548.actors[idx]->_30;
        if (pose != NULL) {
            pose->_D1 = pose->_D0;
            pose->_D0 = -1;
            pose->parts[0].state.current = -2;
            pose->parts[1].state.current = -2;
            lbl_8036E548.actors[idx]->_30 = NULL;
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
        if (lbl_8036E548.actors[idx] != NULL) {
            sub = lbl_8036E548.actors[idx]->_2C;
            if (sub != NULL && lbl_8036E548.actors[idx]->_254 == idx) {
                sub->_61 = -1;
                sub->state.current = -2;
                lbl_8036E548.actors[idx]->_2C = NULL;
            }
        }
        if (lbl_8036E548.actors[idx] != NULL) {
            pose = lbl_8036E548.actors[idx]->_30;
            if (pose != NULL && lbl_8036E548.actors[idx]->_254 == idx) {
                pose->_D1 = pose->_D0;
                pose->_D0 = -1;
                pose->parts[0].state.current = -2;
                pose->parts[1].state.current = -2;
                lbl_8036E548.actors[idx]->_30 = NULL;
            }
        }
        if (lbl_8036E548.actors[idx] != NULL) {
            lbl_8036E548.actors[idx]->_25C = 0;
            lbl_8036E548.actors[idx] = NULL;
        }
        for (j = 0; j < 13; j++) {
            if (lbl_8036E548._2D6A[j] == idx) {
                lbl_8036E548._2D6A[j] = -1;
            }
        }
    }
}

// .text:0x8001196C size:0xF4
void fn_8001196C(void) {
    ModelSub2C* sub;
    ModelPose* pose;
    int i;
    int j;

    for (i = 0; i < 9; i++) {
        if (lbl_8036E548.actors[i] != NULL) {
            sub = lbl_8036E548.actors[i]->_2C;
            if (sub != NULL && lbl_8036E548.actors[i]->_254 == i) {
                sub->_61 = -1;
                sub->state.current = -2;
                lbl_8036E548.actors[i]->_2C = NULL;
            }
        }
        if (lbl_8036E548.actors[i] != NULL) {
            pose = lbl_8036E548.actors[i]->_30;
            if (pose != NULL && lbl_8036E548.actors[i]->_254 == i) {
                pose->_D1 = lbl_8036E548.actors[i]->_30->_D0;
                pose->_D0 = -1;
                pose->parts[0].state.current = -2;
                pose->parts[1].state.current = -2;
                lbl_8036E548.actors[i]->_30 = NULL;
            }
        }
        lbl_8036E548.actors[i]->_25C = 0;
        lbl_8036E548.actors[i] = NULL;
        for (j = 0; j < 13; j++) {
            if (lbl_8036E548._2D6A[j] == i) {
                lbl_8036E548._2D6A[j] = -1;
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
void ModelSlotSetTevHook(s8 idx, s32 value) {
    ModelActor* actor;

    if (idx < 0 || idx >= 13) {
        return;
    }
    actor = lbl_8036E548.actors[idx];
    if (actor != NULL) {
        actor->_5C = value;
    }
}

// .text:0x800115C8 size:0x3C
void ModelSlotClearTevHook(s8 idx) {
    ModelActor* actor;

    if (idx >= 0 && idx < 13) {
        actor = lbl_8036E548.actors[idx];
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
ModelActor* fn_80011570(void) {
    return lbl_803CBC18;
}

// .text:0x80011468 size:0x108
void fn_80011468(void) {
    ModelActor* actor;
    ModelSlot* slot;
    int i;

    for (i = 0; i < 13; i++) {
        actor = lbl_8036E548.actors[i];
        if (actor != NULL) {
            slot = &lbl_8036E548._0060->slots[actor->_255];
            switch (actor->_252) {
            case 19:
                fn_8004B6EC(actor, slot);
                break;
            case 40:
            case 41:
                fn_8004B7F4(actor);
                break;
            case 38:
                slot->node->_99 = 1;
            case 18:
                fn_8004BAEC(actor, slot);
                break;
            case 14:
            case 37:
                fn_8005240C(actor, slot);
                break;
            case 6:
            case 10:
            case 12:
            case 24:
            case 25:
            case 26:
            case 42:
                slot->node->_99 = 1;
                break;
            case 20:
            case 43:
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
    actor = lbl_8036E548.actors[idx];
    if (actor == NULL || lbl_8036E548._0060 == NULL || lbl_8036E548._0064 == NULL) {
        return;
    }
    joint = actor->joints[36];
    if (joint == 0xFFFF) {
        return;
    }
    if (part < 0 || part >= 5) {
        part = 4;
    }
    slot = &lbl_8036E548._0060->slots[actor->_255];
    if (part == 4) {
        ACTSetBoneGeo(slot->node, joint, NULL, 0);
        return;
    }
    src = lbl_8036E548._0064->slots[part + 21].node;
    for (k = 0, n = src->numBones; k < n; k++) {
        if (src->bones[k]->dispObj != NULL) {
            ACTSetBoneGeo(slot->node, joint, src, k);
            return;
        }
    }
}

// .text:0x800111FC size:0x15C
ModelActor* fn_800111FC(ModelActor* actor, BOOL alt) {
    ModelActor* target;
    int slot;

    if (g_d_GameSettings.GameModeSelected != GAME_TYPE_TOY_FIELD) {
        return actor;
    }
    slot = actor->_255 % 4;
    lbl_8036E548.actorData[slot + 4]._25D = 0;
    lbl_8036E548.actorData[slot]._25D = 0;
    target = lbl_8036E548.actors[slot] = &lbl_8036E548.actorData[slot + 4 * (alt != 0)];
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
    return &lbl_8036E548._0060->slots[actor->_255];
}
