#ifndef __CHALLENGE_SOUND_TEST_H_
#define __CHALLENGE_SOUND_TEST_H_

#include "mssbTypes.h"

struct List02A8;
struct ListEntry02A8;

void SndTestStartLoad(s32 index, s32 (*callback)(u8* arg0));
void SndTestLoadTask(void);
void ListCursorMove(struct List02A8* list, s32 dir);
void ListCursorWalkPage(struct List02A8* list);
void ListCursorInit(struct List02A8* list, struct ListEntry02A8* entries, s32 count, s32 page);
char* PathBaseName(char* path);
void SndTestReset(void);
void SndTestEnter(void);
void SndTestMenu(void);
void SndTrainingSeTest(void);
void SndTrainingSeTestLoad(void);
void fn_1_A714(void);
BOOL SndTestPopGroups(void);
s32 SndSeTestPushExtraGroup(u8* arg0);
s32 SndTestPushChallengeGroup49(u8* arg0);
s32 SndSurroundTestPushGroup(u8* arg0);
s32 SndTrainingSeTestPushGroups(u8* arg0);
s32 SndSeTestPushGroup(u8* arg0);
s32 SndVoiceTest2PushGroup(u8* arg0);
s32 SndVoiceTestPushGroup(u8* arg0);
void SndSurroundTest(void);
void SndSurroundTestLoad(void);
void SndSeTest(void);
void SndSeTestLoad(void);
void SndVoiceTest2(void);
void SndVoiceTest2Load(void);
void SndTestStopVoice(s16 vid);
s32 SndTestStartVoice(s16 fx);
void SndVoiceTest(void);
void SndVoiceTestLoad(void);
void SndTestExit(void);

#endif // !__CHALLENGE_SOUND_TEST_H_
