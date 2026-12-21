#ifndef MENUS_LINEUP_LABELS_H
#define MENUS_LINEUP_LABELS_H

#include "mssbTypes.h"

typedef struct LineupMenuLabels {
    /* 0x000 */ char battingOrder[2][32];
    /* 0x040 */ char _040[2][32];
    /* 0x080 */ char handedness[4][4];
    /* 0x090 */ char toggle[2][32];
    /* 0x0D0 */ char debugOptions[5][32];
    /* 0x170 */ char players[8][32];
    /* 0x270 */ u32 _270[8];
    /* 0x290 */ s16 _290[12];
} LineupMenuLabels; // size: 0x2A8

#define LINEUP_MENU_LABELS { \
        { "BAT FIRST", "BAT LAST" }, \
        { "FL", "PC" }, \
        { "RR", "RL", "LR", "LL" }, \
        { "OFF", "ON" }, \
        { "SELECT DEBUG MENU", "HIDE CHARA SET", "STAR PLAYER SET", "KOOPA STA FLAG SET", "CHALLE LEVEL FREE SET" }, \
        { "1P >", "COM1>", "2P >", "COM2>", "3P >", "COM3>", "4P >", "COM4>" }, \
        { 0xFF0F, 0x880F, 0x0FFF, 0x088F, 0xF0FF, 0x808F, 0xF00F, 0x800F }, \
        { 0, 4, 10, 6, 2, 9, 1, 5, 11, 17, 3, 19 }, \
    }

#endif
