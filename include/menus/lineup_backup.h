#ifndef MENUS_LINEUP_BACKUP_H
#define MENUS_LINEUP_BACKUP_H

#include "mssbTypes.h"

#include "static/character_stats.h"
#include "static/lineup.h"

typedef struct MenuLineupBackup {
    LineupEntry _000[2][9];
} MenuLineupBackup;

extern MenuLineupBackup lbl_2_bss_DCE8;
extern CharacterStats lbl_2_bss_E8CC[2][9];

#endif
