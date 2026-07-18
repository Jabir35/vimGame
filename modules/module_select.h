// modules/module_select.h
#ifndef MODULE_SELECT_H
#define MODULE_SELECT_H

#include "../common.h"

typedef struct {
    const char *title;
    const char *subtitle;
    const char *description;
} ModuleMeta;

void InitModuleSelect(void);
void UpdateModuleSelect(void);
void DrawModuleSelect(Font font1, Font font, Font font2);

#endif
