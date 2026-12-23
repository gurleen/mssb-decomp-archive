#ifndef __GAME_CUTSCENE_H_
#define __GAME_CUTSCENE_H_

#include "mssbTypes.h"
#include "Dolphin/vec.h"

void ScreenCrossfadeTask(void);
void ScreenFreezeFrameTask(void);
BOOL SelectStarChanceVsScene(void);
BOOL IsCutsceneCaptainAnimDone(int unused);
BOOL IsCutsceneActorAnimDone(int i);
void CutsceneResetForHalfInning(void);
void fn_3_22944(void);
void CutsceneClearShownFlags(void);
BOOL IsPlayerTeamAhead(void);
int GetScoringThreatBatterControl(void);
void fn_3_22C10(void);
void GameTickChampionship(void);
void GameTickScript6BCutscene(void);
void GameTickStarChanceVs(void);
void GameTickHomerunLap(void);
void GameTickHomerunEnd(void);
void GameTickBatterCelebration(void);
void CutsceneAdvanceFrame(void);
void CutsceneEnd(void);
void CutsceneUpdateActors(void);
void CutsceneSpawnFielderActor(int id);
void CutsceneSpawnActor(int id, BOOL queue);
void CutsceneBegin(u8 mode);
void CutsceneClearActors(void);
void fn_3_24F20(void);
void CutsceneLoadCueScript(int idx);
void CutsceneResetForMatch(void);

typedef struct CutsceneCueEntry {
    /* 0x00 */ Vec _00;
    /* 0x0C */ f32 _0C;
    /* 0x10 */ s16 _10;
    /* 0x12 */ s16 _12;
    /* 0x14 */ u8 _14;
    /* 0x15 */ u8 _15;
    /* 0x16 */ u8 _16;
    /* 0x17 */ u8 _17;
    /* 0x18 */ u8 _18;
    /* 0x19 */ u8 _19;
} CutsceneCueEntry; // size: 0x1C

#endif // !__GAME_CUTSCENE_H_
