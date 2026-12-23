#ifndef __MENUS_rep_0A58_H_
#define __MENUS_rep_0A58_H_

#include "mssbTypes.h"

struct MenuTask0A58;
struct MenuItem0A58;
struct MenuEntry0A58;

void CatalogDebugMenuTask(void);
void CatalogGridTask(void);
s16 GridObjRequestedState(struct MenuItem0A58* item);
s16 GridCellRequestedState(struct MenuItem0A58* item);
void GridHideAllCellObjs(struct MenuTask0A58* task);
void GridResetCellSlots(struct MenuTask0A58* task);
void GridUpdateAllCells(struct MenuTask0A58* task);
void GridRunCellCallbacks(struct MenuTask0A58* task);
void GridClearAllFlagRows(void);
void GridClearFlags(void);
void GridInitCellsFromSpawnList(struct MenuEntry0A58* entries, s32 count);
void GridSpawnCells(struct MenuEntry0A58* entries, s32 count);
void MenuClearGridCells(void);
void fn_2_54844(void);
void fn_2_54848(void);
void fn_2_54874(void);
void CatalogSpawnGrid(void);
void CatalogAssetsLoadTask(void);
void CatalogUpdateRender(void);
void fn_2_54BAC(void);
void CatalogMenuStep(void);
s32 CatalogTabOfEntry(void);
void CatalogReleaseAssets(void);
void GridCellPageIndexFrame(struct MenuTask0A58* task, struct MenuItem0A58* item);
void GridCellPageCountFrame(struct MenuTask0A58* task, struct MenuItem0A58* item);
void fn_2_55DD8(struct MenuTask0A58* task, struct MenuItem0A58* item);
void fn_2_55FD8(struct MenuTask0A58* task, struct MenuItem0A58* item);
void fn_2_56160(struct MenuTask0A58* task, struct MenuItem0A58* item);
void GridCellTextTableNumber(struct MenuTask0A58* task, struct MenuItem0A58* item);
void GridCellTextWrappedNumber(struct MenuTask0A58* task, struct MenuItem0A58* item);
void GridCellTextPageNumber(struct MenuTask0A58* task, struct MenuItem0A58* item);
void GridCellTextId213(struct MenuTask0A58* task, struct MenuItem0A58* item);
void GridCellTextId215(struct MenuTask0A58* task, struct MenuItem0A58* item);
void fn_2_570E4(struct MenuTask0A58* task, struct MenuItem0A58* item);
void fn_2_57294(struct MenuTask0A58* task, struct MenuItem0A58* item);
void fn_2_5754C(struct MenuTask0A58* task, struct MenuItem0A58* item);
void fn_2_57724(struct MenuTask0A58* task, struct MenuItem0A58* item);
void fn_2_5786C(struct MenuTask0A58* task, struct MenuItem0A58* item);
void fn_2_579B4(struct MenuTask0A58* task, struct MenuItem0A58* item);
void fn_2_57BF8(struct MenuTask0A58* task, struct MenuItem0A58* item);
void fn_2_57F50(struct MenuTask0A58* task, struct MenuItem0A58* item);
void fn_2_58098(struct MenuTask0A58* task, struct MenuItem0A58* item);
void fn_2_581E0(struct MenuTask0A58* task, struct MenuItem0A58* item);
void fn_2_58328(struct MenuTask0A58* task, struct MenuItem0A58* item);
void fn_2_58470(struct MenuTask0A58* task, struct MenuItem0A58* item);
void fn_2_58510(struct MenuTask0A58* task, struct MenuItem0A58* item);

#endif // !__MENUS_rep_0A58_H_
