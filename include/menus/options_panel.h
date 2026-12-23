#ifndef __MENUS_OPTIONS_PANEL_H_
#define __MENUS_OPTIONS_PANEL_H_

#include "mssbTypes.h"

struct SpaniTask;

void OptionsBackdropTask(void);
void OptionsBackdropTaskInit(void);
void OptionsEditToggleWait(struct SpaniTask* task);
void OptionsEditToggleStart(struct SpaniTask* task);
void OptionsValueChangeWait(void);
void OptionsValueChangeStart(struct SpaniTask* task);
void OptionsRowChangeWait(void);
void OptionsRowChangeStart(struct SpaniTask* task);
void OptionsPanelCloseWait(struct SpaniTask* task);
void OptionsPanelCloseStart(struct SpaniTask* task);
void OptionsPanelOpenWait(struct SpaniTask* task);
void OptionsPanelOpenStart(struct SpaniTask* task);
void OptionsPanelTask(void);
void OptionsPanelTaskInit(void);
void OptionsBannerShow(void);

#endif // !__MENUS_OPTIONS_PANEL_H_
