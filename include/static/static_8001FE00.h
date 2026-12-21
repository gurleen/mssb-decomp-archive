#ifndef __STATIC_STATIC_8001FE00_H_
#define __STATIC_STATIC_8001FE00_H_

#include "mssbTypes.h"

typedef struct SceneChoice {
    /* 0x0 */ s8 stadium;
    /* 0x1 */ s8 weight;
    /* 0x2 */ s8 weightSeen;
} SceneChoice; // size: 0x3

extern SceneChoice lbl_800E86BC[17];

void fn_8001FE00(struct SceneTask* task);
s16 calledWhenStartingMatch(void);
BOOL fn_80020218(void);
void fn_8002024C(void);
BOOL fn_80020278(s32 id);
BOOL fn_80020388(void);
void fn_800203E0(u8 scene, s8 arg1);
void changeScene(u8 scene, s16 arg1);
void fn_8002059C(void);
void fn_80020624(void);
void fn_800206FC(void);
void fn_80021064(void);

#endif // !__STATIC_STATIC_8001FE00_H_
