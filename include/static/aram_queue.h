#ifndef __STATIC_ARAM_QUEUE_H_
#define __STATIC_ARAM_QUEUE_H_

#include "mssbTypes.h"

typedef void (*AramCallback)(void* file, void* dst, void* user);

typedef struct AramRequest {
    /* 0x00 */ void* file;
    /* 0x04 */ void* dst;
    /* 0x08 */ s32 _08;
    /* 0x0C */ s32 _0C;
    /* 0x10 */ AramCallback callback;
    /* 0x14 */ void* user;
} AramRequest; // size: 0x18

// The queue of ARAM transfers, also used by the model loader
typedef struct AramQueue {
    /* 0x000 */ AramRequest current;
    /* 0x018 */ AramRequest queue[18];
    /* 0x1C8 */ s8 head;
    /* 0x1C9 */ s8 tail;
    /* 0x1CA */ s8 busy;
    /* 0x1CC */ void* _1CC;
    /* 0x1D0 */ void* _1D0;
    /* 0x1D4 */ s32 aramBase;
    union {
        /* 0x1D8 */ s32* aramTables[4];
        struct {
            /* 0x1D8 */ s32* _1D8;
            /* 0x1DC */ s32* _1DC;
            /* 0x1E0 */ s32* _1E0;
            /* 0x1E4 */ s32* _1E4;
        };
    };
    /* 0x1E8 */ u8 _1E8;
    /* 0x1E9 */ u8 _1E9;
    /* 0x1EA */ u8 _1EA;
    /* 0x1EB */ u8 _1EB[0x55C - 0x1EB];
    /* 0x55C */ u32 _55C;
} AramQueue; // size: 0x560

extern AramQueue lbl_803716B8;

#endif // !__STATIC_ARAM_QUEUE_H_
