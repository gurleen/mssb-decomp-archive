#include "static/anim.h"
#include "static/anim_state.h"
#include "Dolphin/os.h"
#include "Dolphin/mtx.h"
#include "static/UnknownHomes_Static.h"
#include "string.h"

typedef struct AnimRange {
    /* 0x0 */ u16 start;
    /* 0x2 */ u16 count; // 0 ends the list
} AnimRange;

typedef struct AnimItem {
    /* 0x00 */ u8 _00[0x4];
    /* 0x04 */ u8 entry; // AnimEntry.index it animates
    /* 0x05 */ u8 second : 1; // only on the second pass
    /* 0x05 */ u8 type : 7;   // AnimEntry.type
    /* 0x06 */ u8 elemCount;
    /* 0x07 */ u8 elemSize;
    /* 0x08 */ AnimRange* ranges;
    /* 0x0C */ void* ptrs[1]; // AnimGroup.ptrCount of them, one per clip
} AnimItem;

typedef struct AnimGroup {
    /* 0x0 */ u16 ptrCount;
    /* 0x2 */ u16 itemCount;
    /* 0x4 */ s32 itemSize;
    /* 0x8 */ AnimItem* items;
} AnimGroup; // size: 0xC

// Binds animation data to one value of a model: AnimHdr_Bind resolves target and saves its value
typedef struct AnimEntry {
    /* 0x0 */ u16 index;
    /* 0x2 */ u8 type; // low 7 bits
    /* 0x3 */ u8 _03;  // high nibble: subtype
    /* 0x4 */ u32* target;
    /* 0x8 */ u32 saved;
    /* 0xC */ void* _0C;
} AnimEntry; // size: 0x10

typedef struct ModelNode {
    /* 0x00 */ u32* _00;
    /* 0x04 */ u32* _04;
    /* 0x08 */ u8* _08; // 0x10-byte elements
    /* 0x0C */ u32* _0C;
} ModelNode;

typedef struct ModelNodeRef {
    /* 0x0 */ ModelNode* node;
    /* 0x4 */ u8 _04[4];
} ModelNodeRef; // size: 0x8

typedef struct ModelRoot {
    /* 0x00 */ u8 _00[0x10];
    /* 0x10 */ ModelNodeRef* nodes;
} ModelRoot;

typedef struct ModelSkin {
    /* 0x00 */ u8 _00[0x8];
    /* 0x08 */ u8* _08;
    /* 0x0C */ u8* _0C;
    /* 0x10 */ u8* mats; // 0x44-byte elements
} ModelSkin;

typedef struct ModelData {
    /* 0x00 */ u8 _00[0x10];
    /* 0x10 */ ModelRoot* root;
    /* 0x14 */ u8 _14[0x7C - 0x14];
    /* 0x7C */ ModelSkin* skin;
} ModelData;

typedef struct Model {
    /* 0x00 */ ModelData* data;
} Model;

// A file loaded from disc: its pointers are offsets from the start until AnimHdr_Relocate relocates them
typedef struct AnimFile {
    /* 0x00 */ u16 _00;
    /* 0x02 */ u16 groupCount;
    /* 0x04 */ u16 entryCount;
    /* 0x06 */ u16 _06;
    /* 0x08 */ AnimGroup* groups;
    /* 0x0C */ AnimEntry* entries;
    /* 0x10 */ struct Model* model;
} AnimFile;

#define RELOCATE(base, ptr) ((void*)((u32)(base) + (u32)(ptr)))

// Default blend track, clip zero at full weight on frames 0 and 100.
AnimKey lbl_803CB7E8[2] = { { 0x00006400 }, { 0x00646400 } };
AnimClip lbl_803CB7F0 = { 100, 2, lbl_803CB7E8 };

static inline void AnimSub_Init(AnimSub* sub)
{
    if (sub != NULL) {
        sub->frame = 0.0f;
        sub->speed = 0.5f;
        sub->_08 = 1;
        sub->clipIndex = 0;
        sub->key = 0;
        sub->loops = -1;
        sub->_10 = 1;
        sub->_14 = 0;
    }
}

static inline void AnimSub_Set11_1(AnimSub* sub, u8 value)
{
    if (sub != NULL) {
        sub->_11_1 = value;
    }
}

extern u8 gFrameBufferIndex;
s32 lbl_803CBC68;

static inline int AnimSub_Get11_1(AnimSub* sub)
{
    if (sub != NULL) {
        return sub->_11_1 & (1 << (gFrameBufferIndex != 0));
    }
    return 0;
}

static inline int AnimSub_Get11_3(AnimSub* sub)
{
    if (sub != NULL) {
        return sub->_11_3 & (1 << (gFrameBufferIndex != 0));
    }
    return 0;
}

static inline void AnimSub_Clear11_1(AnimSub* sub)
{
    if (sub != NULL) {
        sub->_11_1 = sub->_11_1 & (1 << (gFrameBufferIndex == 0));
    }
}

static inline void AnimSub_Clear11_3(AnimSub* sub)
{
    if (sub != NULL) {
        sub->_11_3 = sub->_11_3 & (1 << (gFrameBufferIndex == 0));
    }
}

static inline void AnimSub_Set11_3(AnimSub* sub, u8 value)
{
    if (sub != NULL) {
        sub->_11_3 = value;
    }
}

// .text:0x80025FFC size:0x134
void AnimInst_Init(void* file, AnimState* state)
{
    AnimSub* sub;
    u32 i;

    if (file == NULL || state == NULL) {
        return;
    }
    if (state->hdr == NULL) {
        return;
    }
    state->file = file;
    state->hdr->clips = RELOCATE(state->hdr, state->hdr->clips);
    state->hdr->sets = RELOCATE(state->hdr, state->hdr->sets);
    state->clips = state->hdr->clips;
    for (i = 0; i < state->hdr->clipCount; i++) {
        state->clips[i] = RELOCATE(state->hdr, state->clips[i]);
    }
    state->sets = state->hdr->sets;
    for (i = 0; i < state->hdr->setCount; i++) {
        state->sets[i] = RELOCATE(state->hdr, state->sets[i]);
        state->setPtrs[i] = state->sets[i];
    }
    sub = &state->sub;
    AnimSub_Init(sub);
    sub->clips[0] = lbl_803CB7F0;
    state->current = -0x80;
    state->_59 = 1;
}

static inline void AnimSub_SetClip(AnimSub* sub, AnimState* state, s8 clip)
{
    if ((sub->active = (clip > -1)) != 0) {
        AnimClipSrc* src = state->clips[clip];
        sub->clipIndex = 0;
        sub->clips[0].length = src->length;
        sub->clips[0].keyCount = src->keyCount;
        sub->clips[0].keys = (AnimKey*)(src + 1);
    } else {
        sub->clips[0] = lbl_803CB7F0;
    }
}

// .text:0x80025EEC size:0x110
void AnimInst_SetClip(AnimState* state, int set, int index)
{
    AnimSub* sub = &state->sub;
    s8 clip = state->setPtrs[set][index];

    if (state->current == -0x80 || clip != state->current) {
        AnimSub_SetClip(sub, state, clip);
        AnimSub_Init(sub);
        AnimSub_Set11_1(sub, 3);
        AnimSub_Set11_3(sub, 3);
        state->current = clip;
    }
}

// .text:0x80025DDC size:0x110
void AnimHdr_Relocate(AnimFile* file)
{
    AnimItem* item;
    AnimGroup* group;
    int i;
    int j;
    int k;

    file->model = NULL;
    if (file->entries != NULL) {
        file->entries = RELOCATE(file, file->entries);
    }
    if (file->groups != NULL) {
        file->groups = RELOCATE(file, file->groups);
    }
    if (file->groups != NULL) {
        for (i = 0; i < file->groupCount; i++) {
            group = &file->groups[i];
            group->items = RELOCATE(file, group->items);
            item = group->items;
            for (j = 0; j < group->itemCount; j++) {
                item->ranges = RELOCATE(file, item->ranges);
                for (k = 0; k < group->ptrCount; k++) {
                    item->ptrs[k] = RELOCATE(file, item->ptrs[k]);
                }
                item = (AnimItem*)((u8*)item + group->itemSize);
            }
        }
    }
    if (file->entries != NULL) {
        for (i = 0; i < file->entryCount; i++) {
            file->entries[i]._0C = RELOCATE(file, file->entries[i]._0C);
        }
    }
}

// .text:0x80025C58 size:0x184
void AnimHdr_Bind(AnimFile* file, Model* model)
{
    struct {
        u32* defTarget;
        u32 defValue;
        u8* mats;
        ModelSkin* skin;
        ModelRoot* root;
    } info;
    u32 value;
    AnimEntry* entry;
    int i;
    u32 sub;
    int type;
    u32* target;

    if (file->entries == NULL) {
        return;
    }
    file->model = model;
    info.skin = model->data->skin;
    info.root = model->data->root;
    if (info.skin == NULL) {
        info.defValue = 0;
        info.mats = NULL;
    } else {
        if (info.skin->_08 != NULL) {
            info.defTarget = (u32*)(info.skin->_08 + 0x30);
            info.defValue = *info.defTarget;
        } else if (info.skin->_0C != NULL) {
            info.defTarget = (u32*)(info.skin->_0C + 0x60);
            info.defValue = *info.defTarget;
        } else {
            info.defTarget = NULL;
            info.defValue = 0;
        }
        info.mats = info.skin->mats;
    }
    entry = file->entries;
    for (i = 0; i < file->entryCount; i++) {
        sub = (entry->_03 >> 4) & 0xF;
        type = entry->type & 0x7F;
        switch (type) {
        case 0:
            target = (u32*)(info.mats + entry->index * 0x44 + 0x30);
            value = *target;
            break;
        case 1:
            if (sub == 6) {
                target = info.defTarget;
                value = info.defValue;
            } else {
                target = info.root->nodes[entry->index].node->_00;
                value = *target;
            }
            break;
        case 2:
            target = info.root->nodes[entry->index].node->_0C;
            value = *target;
            break;
        case 3:
            target = info.root->nodes[entry->index].node->_04;
            value = *target;
            break;
        case 4:
        case 5:
        case 6:
        case 7:
            target = (u32*)(info.root->nodes[entry->index].node->_08 + (type - 4) * 0x10);
            value = *target;
            break;
        }
        entry->target = target;
        entry->saved = value;
        entry++;
    }
}

enum {
    ANIM_COPY_A,
    ANIM_COPY_B,
    ANIM_BLEND,
};

// Each component keeps its bit position while the fractional part is discarded.
#define BLEND_NIBBLE(mask) ((int)((*packedA & (mask)) * (1.0f - w) + (*packedB & (mask)) * w) & (mask))

// .text:0x80024FA4 size:0xCB4
// Blends the current and next key's clips into the model's arrays and flushes them.
void AnimApplyKeys(Model* model, AnimFile* file, AnimSub* anim, int clipOverride)
{
    struct {
        ModelSkin* skin;
        ModelRoot* root;
        u8* defData;
        u8* mats;
        u32 flushSize;
        int weightA8;
        int weightB8;
        int weightA16;
        int weightB16;
        s8* dst8;
        s16* srcA16;
        s16* srcB16;
        int index16;
    } info;
    u16* packedA;
    u16* packedB;
    int r;
    int k;
    int c;
    int start;
    int count;
    int size;
    AnimEntry* found;
    AnimItem* item;
    u8* srcA;
    u8* srcB;
    u8* dst;
    int srcOffset;
    int e;
    f32 t0;
    f32 t1;
    f32 ease0;
    f32 ease1;
    f32 w;
    f32 t;
    int clipA;
    int clipB;
    int g;
    int j;
    int mode;
    AnimGroup* group;
    u8 last = 0;
    AnimClip* clip = &anim->clips[anim->clipIndex];

    if (file == NULL || file->entries == NULL) {
        return;
    }
    if (AnimSub_Get11_1(anim) == 0 && AnimSub_Get11_3(anim) == 0) {
        return;
    }
    if (anim->key == clip->keyCount || (last = clip->keys[anim->key + 1].blend.last)) {
        if (AnimSub_Get11_3(anim) == 0) {
            return;
        }
    }

    info.skin = model->data->skin;
    info.root = model->data->root;
    if (info.skin == NULL) {
        info.defData = NULL;
        info.mats = NULL;
    } else {
        if (info.skin->_08 != NULL) {
            info.defData = *(u8**)(info.skin->_08 + 0x30);
        } else if (info.skin->_0C != NULL) {
            info.defData = *(u8**)(info.skin->_0C + 0x60);
        } else {
            info.defData = NULL;
        }
        info.mats = info.skin->mats;
    }

    t0 = clip->keys[anim->key].f.frame;
    if (anim->key + 1 == clip->keyCount) {
        t1 = 0.0f;
        last = 1;
    } else {
        t1 = clip->keys[anim->key + 1].f.frame;
    }
    if (last) {
        mode = ANIM_COPY_A;
    } else {
        if (clip->keys[anim->key].blend.useEase) {
            ease0 = 1.0f - clip->keys[anim->key].blend.ease / 100.0f;
        } else {
            ease0 = 0.0f;
        }
        if (clip->keys[anim->key + 1].blend.useEase) {
            ease1 = clip->keys[anim->key + 1].blend.ease / 100.0f;
        } else {
            ease1 = 1.0f;
        }
        if (anim->frame == t0) {
            w = ease0;
            mode = ANIM_COPY_A;
        } else if (anim->frame == t1) {
            w = ease1;
            mode = ANIM_COPY_B;
        } else {
            mode = ANIM_BLEND;
            t = (anim->frame - t0) / (t1 - t0);
            w = t * (ease1 - ease0) + ease0;
        }
        if (w != 1.0f && w != 0.0f) {
            mode = ANIM_BLEND;
        }
        info.weightA8 = 16777216.0f * (1.0f - w);
        info.weightB8 = 0x1000000 - info.weightA8;
        info.weightA16 = 65536.0f * (1.0f - w);
        info.weightB16 = 0x10000 - info.weightA16;
    }

    if (clip->keys[anim->key].blend.useOverride && clipOverride != -1) {
        clipA = clipOverride;
    } else {
        clipA = clip->keys[anim->key].blend.clip;
    }
    if (last) {
        clipB = clipA;
    } else if (clip->keys[anim->key + 1].blend.useOverride && clipOverride != -1) {
        clipB = clipOverride;
    } else {
        clipB = clip->keys[anim->key + 1].blend.clip;
    }

    for (g = 0; g < file->groupCount; g++) {
        group = &file->groups[g];
        item = group->items;
        e = 0;

        for (j = 0; j < group->itemCount; j++) {
            u32 second;
            void* flushData;
            u32 stride;
            u32 subtype;
            int type;

            if (AnimSub_Get11_1(anim) == 0 ||
                ((second = item->second) && AnimSub_Get11_3(anim) == 0)) {
                item = (AnimItem*)((u8*)item + group->itemSize);
                continue;
            }

            found = NULL;
            do {
                if (item->entry == file->entries[e].index && item->type == (file->entries[e].type & 0x7FU)) {
                    found = &file->entries[e];
                    break;
                }
                e++;
            } while (e < file->entryCount);
            if (found == NULL) {
                break;
            }

            count = item->elemCount;
            size = item->elemSize;
            // The high bit selects the buffer at 0xC. The saved pointer lives at 0x8.
            dst = *(u8**)((u8*)found + ((found->type >> 5) & 4) + 8);
            srcOffset = 0;
            srcA = item->ptrs[clipA];
            srcB = item->ptrs[clipB];

            if (second || last || mode == ANIM_COPY_A) {
                for (r = 0; item->ranges[r].count != 0; r++) {
                    int n;
                    start = item->ranges[r].start;
                    n = item->ranges[r].count * (size * count);
                    memcpy(dst + start * (size * count), srcA + srcOffset, n);
                    srcOffset += n;
                }
            } else {
                switch (mode) {
                case ANIM_COPY_B: {
                    for (r = 0; item->ranges[r].count != 0; r++) {
                        int n;
                        start = item->ranges[r].start;
                        n = item->ranges[r].count * (size * count);
                        memcpy(dst + start * (size * count), srcB + srcOffset, n);
                        srcOffset += n;
                    }
                    break;
                }
                case ANIM_BLEND:
                    if (item->type == 3U) {
                        for (r = 0; item->ranges[r].count != 0; r++) {
                            start = item->ranges[r].start;
                            for (k = 0; k < item->ranges[r].count; k++) {
                                packedA = (u16*)(srcA + srcOffset);
                                packedB = (u16*)(srcB + srcOffset);
                                ((u16*)dst)[count * (start + k)] = BLEND_NIBBLE(0xF);
                                ((u16*)dst)[count * (start + k)] |= BLEND_NIBBLE(0xF0);
                                ((u16*)dst)[count * (start + k)] |= BLEND_NIBBLE(0xF00);
                                ((u16*)dst)[count * (start + k)] |= BLEND_NIBBLE(0xF000);
                                srcOffset += size * count;
                            }
                        }
                    } else if (size == 1) {
                        for (r = 0; item->ranges[r].count != 0; r++) {
                            start = item->ranges[r].start;
                            for (k = 0; k < item->ranges[r].count; k++) {
                                info.dst8 = (s8*)(dst + (start + k) * (count * size));
                                for (c = count; c > 0; c--) {
                                    *info.dst8++ =
                                        (info.weightA8 * srcA[srcOffset] + info.weightB8 * srcB[srcOffset] +
                                         (lbl_803CBC68 << 24)) / 0x1000000;
                                    srcOffset += size;
                                }
                            }
                        }
                    } else if (size == 2) {
                        for (r = 0; item->ranges[r].count != 0; r++) {
                            start = item->ranges[r].start;
                            for (k = 0; k < item->ranges[r].count; k++) {
                                info.srcB16 = (s16*)(srcB + srcOffset);
                                info.srcA16 = (s16*)(srcA + srcOffset);
                                info.index16 = count * (start + k);
                                for (c = count; c > 0; c--) {
                                    srcOffset += size;
                                    ((s16*)dst)[info.index16++] =
                                        (info.weightA16 * *info.srcA16 + info.weightB16 * *info.srcB16 +
                                         (lbl_803CBC68 << 16)) / 0x10000;
                                    info.srcB16++;
                                    info.srcA16++;
                                }
                            }
                        }
                    }
                    break;
                }
            }

            subtype = (found->_03 >> 4) & 0xF;
            type = found->type & 0x7F;
            stride = subtype * (found->_03 & 0xF);
            item = (AnimItem*)((u8*)item + group->itemSize);
            switch (type) {
            case 0:
                flushData = *(void**)(info.mats + found->index * 0x44 + 0x30);
                info.flushSize = stride * *(u16*)(info.mats + found->index * 0x44 + 0x42);
                break;
            case 1:
                if (subtype == 6) {
                    flushData = info.defData;
                } else {
                    flushData = *(void**)info.root->nodes[found->index].node->_00;
                }
                info.flushSize = stride * ((u16*)info.root->nodes[found->index].node->_00)[2];
                break;
            case 2:
                flushData = *(void**)info.root->nodes[found->index].node->_0C;
                info.flushSize = stride * ((u16*)info.root->nodes[found->index].node->_0C)[2];
                break;
            case 3:
                flushData = *(void**)info.root->nodes[found->index].node->_04;
                info.flushSize = stride * ((u16*)info.root->nodes[found->index].node->_04)[2];
                break;
            case 4:
            case 5:
            case 6:
            case 7:
                flushData = *(void**)(info.root->nodes[found->index].node->_08 + (type - 4) * 0x10);
                info.flushSize = stride * *(u16*)(info.root->nodes[found->index].node->_08 + (type - 4) * 0x10 + 4);
                break;
            }
            DCFlushRangeNoSync(flushData, info.flushSize);
        }
    }
    AnimSub_Clear11_1(anim);
    AnimSub_Clear11_3(anim);
}

#undef BLEND_NIBBLE

// .text:0x80024DB0 size:0x1F4
int AnimCursor_Advance(AnimSub* anim)
{
    AnimClip* clip = &anim->clips[anim->clipIndex];
    u32 atStart;
    u16 key;
    int ended;

    if (anim->loops == 0) {
        return 0;
    }
    if (!anim->active) {
        return 0;
    }
    atStart = 0.0f == anim->frame;
    key = anim->key;
    anim->frame += anim->speed;
    AnimSub_Set11_1(anim, 3);
    ended = anim->frame >= clip->length;
    if (ended) {
        if (anim->loops > 0) {
            anim->loops--;
        }
        if (anim->loops != 0) {
            anim->frame -= clip->length;
            anim->key = clip->keyCount;
            do {
                anim->key--;
            } while (clip->keys[anim->key].f.frame > anim->frame);
        } else {
            anim->frame = clip->length;
        }
    } else if (anim->key < clip->keyCount - 1) {
        while (anim->frame >= clip->keys[anim->key + 1].f.frame) {
            anim->key++;
        }
    }
    if (atStart || key != anim->key) {
        AnimSub_Set11_3(anim, 3);
    }
    return ended;
}

// .text:0x80024D2C size:0x84
u32 AnimCursor_KeyFlags(AnimSub* anim)
{
    AnimClip* track = &anim->clips[anim->clipIndex];
    int i = track->keyCount;

    while (i-- != 0) {
        if (track->keys[i].f.frame <= anim->frame) {
            return track->keys[i].raw & 0xF0000000;
        }
    }
    return 0;
}
