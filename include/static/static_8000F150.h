#ifndef __STATIC_STATIC_8000F150_H_
#define __STATIC_STATIC_8000F150_H_

#include "mssbTypes.h"
#include "static/text_state.h"
#include "Dolphin/mtx.h"

typedef struct TextModelSet {
    /* 0x00 */ u8 _00[0x14];
    /* 0x14 */ u16 first;
    /* 0x16 */ u16 count;
} TextModelSet;

void fn_8000F150(void* arg);
void DrawDvdErrorScreen(s32 arg0);
void somethingSetTexturePointer(void);
void TextSetPadMask(s32 a, s32 b, s32 c, s32 d);
void TextDrawForSprite(struct TextModel* model, BOOL active);
void TextReleaseTaskRefs(struct TextModelSet* set);
s32 TextCreateForObject(struct TextModelSet* set, s32 i, u16 arg2, s32 font, s32 str, BOOL flag);
s32 TextMeasureWidth(s32 i);
void TextSetStringArgs(s32 i, s16 a, s16 b, s16 c, s16 d);
void TextSetNumberArgs(s32 i, s16 a, s16 b, s16 c, s16 d);
void TextSetRevealSpeed(s32 i, s32 mode, s32 arg2);
void TextSetString(s32 i, s32 font, s32 str);
void TextClearAllSlots(void);
void TextClearSlot(s32 i);
s32 TextCreate(s32 font, s32 str, s16 x, s16 y, s32 group, s32 arg5, u8 arg6);
void TextDrawGlyph(s32 x, s32 y, u16 s, u16 t, u16 w, u32 color, s32 font, MtxPtr mtx);
void DrawText(s32 i);
void DrawTextOnCondition(s32 group);
void fn_80010FA0(void);
void TextLoadTextures(void);
void TextInit(void);

#endif // !__STATIC_STATIC_8000F150_H_
