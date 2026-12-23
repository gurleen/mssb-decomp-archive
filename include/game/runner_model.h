#ifndef __GAME_RUNNER_MODEL_H_
#define __GAME_RUNNER_MODEL_H_

#include "mssbTypes.h"

void HideSceneEffect4(void);
void fn_3_6C428(void);
void HideSceneEffect4AndClearId(void);
void HideRunnerModels(void);
void fn_3_6C4CC(void);
void UpdateRunnerModels(void);

// Partial view of a character model actor.
typedef struct CharacterModelActor {
    /* 0x00 */ u8 _000[0x34];
    /* 0x34 */ f32 _034;
    /* 0x38 */ f32 _038;
    /* 0x3C */ f32 _03C;
    /* 0x40 */ f32 _040;
    /* 0x44 */ f32 _044;
    /* 0x48 */ f32 _048;
    /* 0x4C */ u8 _04C[0x252 - 0x4C];
    /* 0x252 */ s8 _252;
    /* 0x253 */ u8 _253[0x25A - 0x253];
    /* 0x25A */ s8 _25A;
    /* 0x25B */ s8 _25B;
    /* 0x25C */ u8 _25C;
    /* 0x25D */ u8 _25D;
    /* 0x25E */ u8 _25E[0x275 - 0x25E];
    /* 0x275 */ u8 _275;
    /* 0x276 */ u8 _276[0x278 - 0x276];
    /* 0x278 */ u8 _278;
} CharacterModelActor; // size: 0x27C (partial)

#endif // !__GAME_RUNNER_MODEL_H_
