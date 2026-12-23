#ifndef __STATIC_SPANI_ENUMS_H_
#define __STATIC_SPANI_ENUMS_H_

// SpaniObj._68: how SpaniDrawAll steps the animation time _5C (16.16 frames) by _60
typedef enum _SPANI_PLAY_MODE {
    /* 0x0 */ SPANI_PLAY_MODE_STOP = 0,
    /* 0x1 */ SPANI_PLAY_MODE_FORWARD = 1,
    /* 0x4 */ SPANI_PLAY_MODE_REVERSE = 4,
} SPANI_PLAY_MODE;

// SpaniObj._54 bits; a slot with _54 == 0 is free
typedef enum _SPANI_FLAG {
    /* 0x1 */ SPANI_FLAG_IN_USE = 1,
    /* 0x2 */ SPANI_FLAG_VISIBLE = 2,
    /* 0x4 */ SPANI_FLAG_TEXT = 4,
} SPANI_FLAG;

// SpaniDesc._00
typedef enum _SPANI_DESC_KIND {
    /* 0x0 */ SPANI_DESC_KIND_SPRITE = 0,
    /* 0x1 */ SPANI_DESC_KIND_TEXT = 1,
    /* 0x3 */ SPANI_DESC_KIND_END = 3, // ends the descriptor list
} SPANI_DESC_KIND;

// SpaniDesc._10: SlotObjCreate turns these two into an invisible object; other values are a visible SPANI_PLAY_MODE
typedef enum _SPANI_DESC_PLAY {
    /* 0x2 */ SPANI_DESC_PLAY_HIDDEN_STOP = 2,
    /* 0x3 */ SPANI_DESC_PLAY_HIDDEN_FORWARD = 3,
} SPANI_DESC_PLAY;

#endif // !__STATIC_SPANI_ENUMS_H_
