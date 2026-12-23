#ifndef __STATIC_SCREEN_FADE_H_
#define __STATIC_SCREEN_FADE_H_

#include "mssbTypes.h"

struct SceneTask;

typedef struct SceneChoice {
    /* 0x0 */ s8 stadium;
    /* 0x1 */ s8 weight;
    /* 0x2 */ s8 weightSeen;
} SceneChoice; // size: 0x3

extern SceneChoice lbl_800E86BC[17];

void ScreenFadeDraw(struct SceneTask* task);
s16 calledWhenStartingMatch(void);
BOOL ScreenFadeUsesTexture(void);
void ScreenFadeFreeTexture(void);
BOOL ScreenFadeLoadTexture(s32 id);
BOOL ScreenFadeLoadStadiumSprite(void);
void changeSceneQuick(u8 scene, s8 arg1);
void changeScene(u8 scene, s16 arg1);
void ScreenFadeEnd(void);
void ScreenFadeCreateSprite(void);
void ScreenFadeTask(void);
void ResetFadeTask(void);

#endif // !__STATIC_SCREEN_FADE_H_
