#ifndef __MENUS_MENU_ENUMS_H_
#define __MENUS_MENU_ENUMS_H_

// Menu grid cell item->_04 (MenuItem0A58, MenuItem0AB0). 0, 2 and 5 are requests from GridCellRequestedState; the
// rest are the cell callback's own progress. Other requested values differ in meaning between callbacks.
typedef enum _MENU_CELL_STATE {
    /* 0x00 */ MENU_CELL_STATE_RESET = 0,      // hide, then HIDDEN
    /* 0x02 */ MENU_CELL_STATE_SHOW = 2,       // make visible and play forward
    /* 0x03 */ MENU_CELL_STATE_SHOWING = 3,    // waiting for the intro to reach its stop frame
    /* 0x05 */ MENU_CELL_STATE_CLOSE = 5,      // play in reverse
    /* 0x06 */ MENU_CELL_STATE_CLOSING = 6,    // waiting for the reverse playback to reach frame 0
    /* 0x07 */ MENU_CELL_STATE_CLOSE_DONE = 7, // clear the visible flag
    /* 0x25 */ MENU_CELL_STATE_SHOWN = 0x25,
    /* 0x26 */ MENU_CELL_STATE_HIDDEN = 0x26,
} MENU_CELL_STATE;

// FadeParams.mode (boot_screens.c): which screen BootFadeDraw draws
typedef enum _BOOT_FADE_MODE {
    /* 0x0 */ BOOT_FADE_MODE_BACKGROUND_PROMPT,
    /* 0x1 */ BOOT_FADE_MODE_RED_TINTED_LOGO,
    /* 0x2 */ BOOT_FADE_MODE_CENTERED_TEXTURE,
    /* 0x3 */ BOOT_FADE_MODE_MASKED_LOGO,
    /* 0x4 */ BOOT_FADE_MODE_BLACK,
} BOOT_FADE_MODE;

// Options menu lbl_2_bss_1033C._2 (and _4, the previous row): selected row
typedef enum _OPTIONS_ROW {
    /* 0x0 */ OPTIONS_ROW_MUSIC,
    /* 0x1 */ OPTIONS_ROW_SOUND, // skipped while music is off
    /* 0x2 */ OPTIONS_ROW_VIBRATION,
} OPTIONS_ROW;

// lbl_2_bss_1033C._6 (music) and ._8 (vibration)
typedef enum _OPTIONS_SWITCH {
    /* 0x0 */ OPTIONS_SWITCH_OFF,
    /* 0x1 */ OPTIONS_SWITCH_ON,
} OPTIONS_SWITCH;

// lbl_2_bss_1033C._7 and gSoundSystem.outputMode
typedef enum _OPTIONS_SOUND_MODE {
    /* 0x0 */ OPTIONS_SOUND_MODE_MONAURAL,
    /* 0x1 */ OPTIONS_SOUND_MODE_STEREO,
    /* 0x2 */ OPTIONS_SOUND_MODE_SURROUND,
} OPTIONS_SOUND_MODE;

// gPadStep.step[0] values the options panel task acts on
typedef enum _OPTIONS_PANEL_STEP {
    /* 0x59 */ OPTIONS_PANEL_STEP_OPEN = 0x59,
    /* 0x5A */ OPTIONS_PANEL_STEP_CLOSE = 0x5A,
    /* 0x5B */ OPTIONS_PANEL_STEP_CHANGE = 0x5B, // row or value changed, by lbl_2_bss_1033C._B
    /* 0x5C */ OPTIONS_PANEL_STEP_TOGGLE_EDIT = 0x5C,
} OPTIONS_PANEL_STEP;

#endif // !__MENUS_MENU_ENUMS_H_
