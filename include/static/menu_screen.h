#ifndef __STATIC_MENU_SCREEN_H_
#define __STATIC_MENU_SCREEN_H_

#include "mssbTypes.h"

typedef struct MenuScreen {
    /* 0x00 */ u16 _00;
    /* 0x02 */ u16 _02;
    /* 0x04 */ u16 _04;
    /* 0x06 */ u16 _06;
    /* 0x08 */ u16 frame;
    /* 0x0A */ u16 textBegin; // 0xFFFF if the screen has no text
    /* 0x0C */ u16 textEnd;   // exclusive
    /* 0x0E */ u16 _0E;
} MenuScreen; // size: 0x10

typedef struct MenuScreenState {
    /* 0x00 */ u8 _00;
    /* 0x01 */ u8 _01;
    /* 0x02 */ u8 _02;
    /* 0x03 */ u8 _03;
    /* 0x04 */ u8 _04;
    /* 0x05 */ u8 _05;
    /* 0x06 */ u8 _06;
    /* 0x07 */ u8 _07;
    /* 0x08 */ u8 _08;
    /* 0x09 */ u8 _09;
    /* 0x0A */ s8 _0A[10];
    /* 0x14 */ u8 _14;
    /* 0x15 */ u8 _15;
    /* 0x16 */ u8 _16[10];
    /* 0x20 */ u8 _20;
    /* 0x21 */ u8 _21;
    /* 0x22 */ u8 _22;
    /* 0x23 */ u8 _23;
    /* 0x24 */ u8 _24;
    /* 0x25 */ u8 _25;
    /* 0x26 */ u8 _26;
    /* 0x27 */ u8 _27;
} MenuScreenState; // size: 0x28

extern MenuScreen gScreenBannerTable[93];
extern MenuScreenState gScreenBanner;

#endif // !__STATIC_MENU_SCREEN_H_
