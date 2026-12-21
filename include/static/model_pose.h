#ifndef __STATIC_MODEL_POSE_H_
#define __STATIC_MODEL_POSE_H_

#include "static/anim_state.h"

typedef struct ModelSub2C {
    /* 0x0000 */ void** files;
    /* 0x0004 */ AnimState state;
    union {
        /* 0x0060 */ u8 modelSlot;
        /* 0x0060 */ s8 charId; // -1 when no face animation is loaded
    };
    /* 0x0061 */ s8 _61;
    /* 0x0062 */ u8 _0062[0x64 - 0x62];
} ModelSub2C; // size: 0x64

typedef struct ModelPose {
    /* 0x0000 */ ModelSub2C parts[2];
    /* 0x00C8 */ void* tex;
    /* 0x00CC */ u8 _CC;
    /* 0x00CD */ u8 _CD;
    /* 0x00CE */ u8 _CE;
    /* 0x00CF */ s8 _CF;
    /* 0x00D0 */ s8 _D0;
    /* 0x00D1 */ s8 _D1;
    /* 0x00D2 */ u8 _00D2[0xD4 - 0xD2];
} ModelPose; // size: 0xD4

#endif // !__STATIC_MODEL_POSE_H_
