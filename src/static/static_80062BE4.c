#include "static/static_80062BE4.h"
#include "static/scene.h"
#include "static/UnknownHomes_Static.h"
#include "static/particle.h"
#include "static/static_8004AC00.h"
#include "C3/skinning.h"

typedef struct StreakParams {
    /* 0x00 */ s32 _00;
    /* 0x04 */ s32 _04[19];
} StreakParams; // size: 0x50

typedef struct FxBones {
    /* 0x000 */ u8 _000[0x162];
    /* 0x162 */ u16 bones[1];
} FxBones;

typedef struct FxActor {
    /* 0x000 */ u8 _000[0x252];
    /* 0x252 */ s8 _252;
    /* 0x253 */ u8 _253;
    /* 0x254 */ s8 _254;
} FxActor;

extern struct {
    /* 0x0000 */ u8 _0000[0x2C50];
    /* 0x2C50 */ FxBones* fielders[13];
} lbl_8036E548;

extern s32 lbl_803CBD0C;
StreakParams lbl_80108B90 = {
    0, { 24, 30, 25, 1, 8, 10, 4000, 5000, 10000, 12000, 30000, 40000, 50000, 60000, 100, 100, 50000, 50000, -1 },
};
u16 lbl_80108BE0[8] = { 7, 8, 4, 5, 6, 0xFFFF, 0, 0 };
s8 lbl_80108BF0[5][0x36] = {
    {
        11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11,
        11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11,
        11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11,
    },
    {
        11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11,
        11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11,
        11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11,
    },
    {
        11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11,
        11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11,
        11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11,
    },
    {
        11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11,
        11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11,
        11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11,
    },
    {
        11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11,
        11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11,
        11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11, 11,
    },
};

// .text:0x80063010 size:0x18
s32 InstallObjectUpdateCallback(void* arg0, Actor** owner) {
    (*owner)->_94 = fn_80062F38;
    return 0;
}

// .text:0x80062F38 size:0xD8
BOOL fn_80062F38(sBone* bone, sBone* other, MtxPtr m, f32 weight) {
    switch (bone->boneID) {
    case 0x46:
        CTRLInterpolate(&other->animationCtrl, &other->_A4, &other->animationCtrl, weight);
        CTRLBuildMatrix_Flip(&other->animationCtrl, m, 0);
        return 1;
    case 0x4A:
        CTRLInterpolate(&other->animationCtrl, &other->_A4, &other->animationCtrl, weight);
        CTRLBuildMatrix_Flip(&other->animationCtrl, m, 0);
        return 1;
    case 0x4C:
        CTRLInterpolate(&other->animationCtrl, &other->_A4, &other->animationCtrl, weight);
        CTRLBuildMatrix_Flip(&other->animationCtrl, m, 0);
        return 1;
    }
    return 0;
}

// .text:0x80062ED4 size:0x64
s32 MarkOddLetterItems(void* arg0, Actor** model) {
    Actor* desc = *model;
    s32 i;

    for (i = 0; i < desc->totalBones; i++) {
        switch (desc->boneArray[i]->boneID) {
        case 0x41:
        case 0x43:
        case 0x45:
        case 0x47:
        case 0x49:
        case 0x4B:
            desc->boneArray[i]->_137 = 2;
            break;
        }
    }
    return 0;
}

// .text:0x80062E6C size:0x68
void fn_80062E6C(void* actor, s32 a, s32 b, f32 t) {
    s32 row = a - 0x28;

    if (lbl_80366158._28 != 1) {
        ModelRunEventHandler(lbl_80108BF0[row][((FxActor*)actor)->_252], actor, a, b, t);
    }
}

static inline int getFielderBone(s8 slot, u16 id) {
    if (lbl_8036E548.fielders[slot] != NULL) {
        return lbl_8036E548.fielders[slot]->bones[id];
    }
    return 0xFFFF;
}

// .text:0x80062D94 size:0xD8
void fn_80062D94(void* actor, s32 a, s32 b, f32 t) {
    s32 i;

    if (lbl_80366158._28 != 1) {
        u16* id;

        i = 0;
        while (*(id = &lbl_80108BE0[i]) != 0xFFFF && getFielderBone(((FxActor*)actor)->_254, *id) == 0xFFFF) {
            i++;
        }
        if (lbl_80108BE0[i] != 0xFFFF) {
            lbl_80108B90._00 = lbl_803CBD0C;
            ParticleSpawnJointBeam(lbl_80108BE0[i], ((FxActor*)actor)->_254, -1, &lbl_80108B90);
        }
    }
}

// .text:0x80062C60 size:0x134
void fn_80062C60(void* actor, s32 a, s32 b, f32 t) {
    if (lbl_80366158._28 != 1) {
        if (0.5f == t) {
            fn_80062D94(actor, a, b, t);
        }
        fn_8006C3F8(actor, a, b, t);
    }
}

// .text:0x80062C24 size:0x3C
void fn_80062C24(Vec* pos) {
    if (lbl_80366158._28 != 1 && pos != NULL) {
        fn_80032284(pos);
    }
}

// .text:0x80062BE4 size:0x40
void fn_80062BE4(Vec* pos) {
    if (lbl_80366158._28 != 1) {
        lbl_80108B90._00 = lbl_803CBD0C;
        ParticleSpawnBeamAt(pos, &lbl_80108B90);
    }
}
