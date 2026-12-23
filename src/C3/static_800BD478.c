#include "C3/static_800BD478.h"
#include "C3/act.h"
#include "C3/actorAnim.h"
#include "static/static_800ACF14.h"
#include "string.h"

extern void OSReport(const char* msg, ...);

extern void fn_800BC824(struct DODisplayObj* dispObj, GXTexObj* texObj);
extern struct { u8 _00[8]; GXTexObj* _08; }* GetShadowState(void);

static inline void DrawSlot(ActorSlot* slot, MtxPtr camera) {
    Actor* actor = slot->actor;

    if (slot->_08 != NULL) {
        slot->_08(slot);
    }
    switch (slot->_6D) {
    case 0:
        fn_800B3A78(actor, camera, 0);
        break;
    case 1:
        fn_800B3A78(actor, camera, 1, slot->_70[0]);
        break;
    case 2:
        fn_800B3A78(actor, camera, 2, slot->_70[0], slot->_70[1]);
        break;
    case 3:
        fn_800B3A78(actor, camera, 3, slot->_70[0], slot->_70[1], slot->_70[2]);
        break;
    case 4:
        fn_800B3A78(actor, camera, 4, slot->_70[0], slot->_70[1], slot->_70[2], slot->_70[3]);
        break;
    case 5:
        fn_800B3A78(actor, camera, 5, slot->_70[0], slot->_70[1], slot->_70[2], slot->_70[3], slot->_70[4]);
        break;
    case 6:
        fn_800B3A78(actor, camera, 6, slot->_70[0], slot->_70[1], slot->_70[2], slot->_70[3], slot->_70[4], slot->_70[5]);
        break;
    case 7:
        fn_800B3A78(actor, camera, 7, slot->_70[0], slot->_70[1], slot->_70[2], slot->_70[3], slot->_70[4], slot->_70[5], slot->_70[6]);
        break;
    case 8:
        fn_800B3A78(actor, camera, 8, slot->_70[0], slot->_70[1], slot->_70[2], slot->_70[3], slot->_70[4], slot->_70[5], slot->_70[6], slot->_70[7]);
        break;
    }
}

static inline void ApplySlotControl(ActorSlot* slot) {
    Actor* actor = slot->actor;

    memcpy(&slot->actor->worldControl, &slot->control, sizeof(Control));
    ACTSetBoneRange(slot->actor, slot->_64, slot->_66);
    AnimateActorBones(actor);
    ACTBuildBoneRange(actor);
    fn_800B313C(actor);
}

// .text:0x800BD478 size:0xD0
void fn_800BD478(Actor** actor, ActorLayoutBones* layout) {
    struct DODisplayObj* dispObj;
    s32 i;
    s32 j;

    for (i = 0; i < layout->layout.totalBones; i++) {
        if (layout->bones[i].pad16 & 0x18) {
            for (j = 0; j < (*actor)->totalBones; j++) {
                if (layout->bones[i].boneID == (*actor)->boneArray[j]->boneID) {
                    if (layout->bones[i].geoFileID != 0xFFFF) {
                        dispObj = (*actor)->boneArray[j]->dispObj;
                        if (dispObj != NULL) {
                            fn_800BC824(dispObj, GetShadowState()->_08);
                        }
                    }
                    break;
                }
            }
        }
    }
}

// .text:0x800BD548 size:0x128
void ActorObjectSetDrawArgs(ActorSlot* slot, u8 count, ...) {
    va_list args;
    s32 value;
    s32 i;

    slot->_6D = count;
    va_start(args, count);
    for (i = 1; i <= count; i++) {
        value = va_arg(args, s32);
        switch (i) {
        case 1:
            slot->_70[0] = value;
            break;
        case 2:
            slot->_70[1] = value;
            break;
        case 3:
            slot->_70[2] = value;
            break;
        case 4:
            slot->_70[3] = value;
            break;
        case 5:
            slot->_70[4] = value;
            break;
        case 6:
            slot->_70[5] = value;
            break;
        case 7:
            slot->_70[6] = value;
            break;
        case 8:
            slot->_70[7] = value;
            break;
        }
    }
    va_end(args);
}

// .text:0x800BD670 size:0x254
void ActorObjectDrawAll(ActorGroup* group, MtxPtr camera) {
    struct {
        ActorSlot* slot;
        u16 i;
    } cursor;

    GXSetZMode(GX_TRUE, GX_LEQUAL, GX_TRUE);
    GXSetCullMode(GX_CULL_BACK);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
    for (cursor.i = 0; cursor.i < group->count; cursor.i++) {
        cursor.slot = &group->slots[cursor.i];
        if (group->slots[cursor.i].actor != NULL && group->slots[cursor.i]._6C) {
            DrawSlot(cursor.slot, camera);
        }
    }
}

// .text:0x800BD8C4 size:0x160
void ActorObjectUpdateAll(ActorGroup* group, MtxPtr camera) {
    u16 i;

    for (i = 0; i < group->count; i++) {
        if (group->slots[i].actor != NULL) {
            ActorSlot* slot = &group->slots[i];

            if (slot->_58) {
                ACTSetAnimation(slot->actor, slot->bank, NULL, slot->_0E, 0.0f, slot->_60);
            }
            if (slot->_59) {
                ACTSetAnimTime(slot->actor, slot->_5C);
            }
            if (slot->_5A) {
                ACTSetAnimSpeed(slot->actor, slot->_54);
            }
            if (slot->_5B & 2) {
                ACTSetAnimFlag(slot->actor, slot->_5B & 1);
            }
            Set_FUN_800b2b6c(slot->actor, slot->_68);
            if (group->slots[i]._6C) {
                ApplySlotControl(&group->slots[i]);
            }
            group->slots[i].actor->_98 = (group->slots[i].actor->_98 & 0xFC) | ACTCullTest(0, group->slots[i].actor, camera);
            group->slots[i]._58 = 0;
            group->slots[i]._59 = 0;
            group->slots[i]._5A = 0;
            group->slots[i]._5B &= 1;
        }
    }
}

// .text:0x800BDA24 size:0x70
void ActorObjectUpdateBones(ActorSlot* slot) {
    Actor* actor = slot->actor;

    memcpy(&slot->actor->worldControl, &slot->control, sizeof(Control));
    ACTSetBoneRange(slot->actor, slot->_64, slot->_66);
    AnimateActorBones(actor);
    ACTBuildBoneRange(actor);
    fn_800B313C(actor);
}

// .text:0x800BDA94 size:0x1F4
void ActorObjectDraw(ActorSlot* slot, MtxPtr camera) {
    DrawSlot(slot, camera);
}

// .text:0x800BDC88 size:0xEC
void ActorObjectCreate(ActorGroup* group, u16 index, s16 arg2, ActorLayout* layout, ANIMBank* bank, sHdr* skin) {
    ACTGetFromLayout(&group->slots[index].actor, layout, (s32)index);
    ACTSetSkinFile(group->slots[index].actor, skin);
    group->slots[index]._0E = 0;
    group->slots[index]._54 = 1.0f;
    group->slots[index]._64 = 0;
    group->slots[index]._66 = 0;
    group->slots[index]._68 = NULL;
    group->slots[index]._6D = 0;
    group->slots[index]._70[0] = 0;
    group->slots[index]._70[1] = 0;
    group->slots[index]._70[2] = 0;
    group->slots[index]._70[3] = 0;
    group->slots[index]._70[4] = 0;
    group->slots[index]._70[5] = 0;
    group->slots[index]._70[6] = 0;
    group->slots[index]._70[7] = 0;
    group->slots[index]._0C = arg2;
    group->slots[index]._6C = 1;
    if (bank != NULL) {
        group->slots[index].bank = bank;
        group->slots[index]._58 = 1;
        group->slots[index]._5A = 1;
        group->slots[index]._59 = 1;
        group->slots[index]._60 = 0.0f;
        if (group->slots[index].actor != NULL) {
            group->slots[index].actor->_99 = 0;
        }
    }
    group->slots[index]._08 = 0;
}

// .text:0x800BDD74 size:0x118
ActorGroup* ActorObjectInitTable(u16 count) {
    ActorGroup* group;
    u16 i;

    if (count == 0) {
        OSReport("Warning : ActorObjectInitTable関数が引数0で呼ばれました。テーブルは作成されずにリターンします。\n");
        return NULL;
    }
    group = _OSAllocFromHeap(0x20, count * sizeof(ActorSlot) + 0x34);
    group->count = count;
    PSMTXIdentity(group->mtx);
    for (i = 0; i < group->count; i++) {
        group->slots[i].actor = NULL;
        group->slots[i].bank = NULL;
        group->slots[i]._08 = 0;
        group->slots[i]._0E = 0;
        group->slots[i]._54 = 1.0f;
        group->slots[i]._5C = 0.0f;
        group->slots[i]._60 = 0.0f;
        group->slots[i]._64 = 0;
        group->slots[i]._66 = 0;
        group->slots[i]._68 = NULL;
        group->slots[i]._6D = 0;
        group->slots[i]._70[0] = 0;
        group->slots[i]._70[1] = 0;
        group->slots[i]._70[2] = 0;
        group->slots[i]._70[3] = 0;
        group->slots[i]._70[4] = 0;
        group->slots[i]._70[5] = 0;
        group->slots[i]._70[6] = 0;
        group->slots[i]._70[7] = 0;
        group->slots[i]._0C = 0;
        group->slots[i]._6C = 0;
        group->slots[i]._58 = 0;
        group->slots[i]._5A = 0;
        group->slots[i]._59 = 0;
        group->slots[i]._5B = 1;
        group->slots[i].control.type = 0;
        group->slots[i]._0C = i;
    }
    return group;
}
