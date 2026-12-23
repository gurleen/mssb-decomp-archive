#ifndef __MENUS_CATALOG_MENU_H_
#define __MENUS_CATALOG_MENU_H_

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
void CatalogSetTenCountFlag(void);
void CatalogClearTenCountFlag(void);
void CatalogSpawnGrid(void);
void CatalogAssetsLoadTask(void);
void CatalogUpdateRender(void);
void fn_2_54BAC(void);
void CatalogMenuStep(void);
s32 CatalogTabOfEntry(void);
void CatalogReleaseAssets(void);
void GridCellPageIndexFrame(struct MenuTask0A58* task, struct MenuItem0A58* item);
void GridCellPageCountFrame(struct MenuTask0A58* task, struct MenuItem0A58* item);
void GridCellPageFlipAnim(struct MenuTask0A58* task, struct MenuItem0A58* item);
void GridCellShowDelayedHide(struct MenuTask0A58* task, struct MenuItem0A58* item);
void GridCellPagedEntryAnim(struct MenuTask0A58* task, struct MenuItem0A58* item);
void GridCellTextTableNumber(struct MenuTask0A58* task, struct MenuItem0A58* item);
void GridCellTextWrappedNumber(struct MenuTask0A58* task, struct MenuItem0A58* item);
void GridCellTextPageNumber(struct MenuTask0A58* task, struct MenuItem0A58* item);
void GridCellTextId213(struct MenuTask0A58* task, struct MenuItem0A58* item);
void GridCellTextId215(struct MenuTask0A58* task, struct MenuItem0A58* item);
void GridCellTabCursor(struct MenuTask0A58* task, struct MenuItem0A58* item);
void GridCellCatalogTab(struct MenuTask0A58* task, struct MenuItem0A58* item);
void GridCellListCursor(struct MenuTask0A58* task, struct MenuItem0A58* item);
void GridCellInOutAnimObj13(struct MenuTask0A58* task, struct MenuItem0A58* item);
void GridCellInOutAnimObj12(struct MenuTask0A58* task, struct MenuItem0A58* item);
void GridCellShowIfMultiPage(struct MenuTask0A58* task, struct MenuItem0A58* item);
void GridCellListRow(struct MenuTask0A58* task, struct MenuItem0A58* item);
void GridCellInOutAnimObj10(struct MenuTask0A58* task, struct MenuItem0A58* item);
void GridCellInOutAnimObj4(struct MenuTask0A58* task, struct MenuItem0A58* item);
void GridCellInOutAnimObj3(struct MenuTask0A58* task, struct MenuItem0A58* item);
void GridCellInOutAnimObj2(struct MenuTask0A58* task, struct MenuItem0A58* item);
void GridCellStateOnly(struct MenuTask0A58* task, struct MenuItem0A58* item);
void GridCellHideObj(struct MenuTask0A58* task, struct MenuItem0A58* item);

#endif // !__MENUS_CATALOG_MENU_H_
