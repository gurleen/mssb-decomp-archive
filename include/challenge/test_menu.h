#ifndef __CHALLENGE_TEST_MENU_H_
#define __CHALLENGE_TEST_MENU_H_

#include "mssbTypes.h"

struct ANIMBank;
struct Model0010;
struct Draw0010;

void AnimGetThunk(struct ANIMBank* bank);
void RelocateModelRes(struct Model0010* model);
void RelocateModelResCopy(struct Model0010* model);
void RelocateOffsetTable(u32* base, s32 count);
void FileStreamCheckTask(void);
void TestMenuWaitStreamCheck(void);
void TestMenuStartStreamCheck(void);
void fn_1_5E8(void);
void DrawColorTestQuads(void);
void DrawGroundGrid(s32 arg0, s32 arg1, f32 arg2);
void SetDirectDrawMode(s32 arg0, s32 arg1, s32 arg2);
void _epilog(void);
void _unresolved(void);
void _prolog(void);
void TestMenuStart(void);
void TestMenuReset(void);
void DrawBackdropQuad(struct Draw0010* draw);
void BackdropQuadTask(void);
void BackdropQuadConvert(void);
void BackdropQuadLoad(void);
void TestMenu(void);
void TestMenuWaitChild(void);

#endif // !__CHALLENGE_TEST_MENU_H_
