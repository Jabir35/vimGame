#include "../common.h"
#include "module1/level_select.h"
#include "module2/level_select.h"
#include "module3/level_select.h"

extern int selectedModule;
extern int selectedLevel;

void RouteLevelSelectUpdate(void) {
    if (selectedModule == 1) {
        UpdateModule1LevelSelect();
    } else if (selectedModule == 2) {
        UpdateModule2LevelSelect();
    } else if (selectedModule == 3) {
        UpdateModule3LevelSelect();
    }
}

void RouteLevelSelectDraw(Font font) {
    if (selectedModule == 1) {
        DrawModule1LevelSelect(font, font);
    } else if (selectedModule == 2) {
        DrawModule2LevelSelect(font, font);
    } else if (selectedModule == 3) {
        DrawModule3LevelSelect(font, font);
    }
}

void RouteActiveLevelInit(void) {
    if (selectedModule == 1) {
        switch (selectedLevel) {
            case 0: { extern void InitMod1Level1(void); InitMod1Level1(); break; }
            case 1: { extern void InitMod1Level2(void); InitMod1Level2(); break; }
            case 2: { extern void InitMod1Level3(void); InitMod1Level3(); break; }
            case 3: { extern void InitMod1Level4(void); InitMod1Level4(); break; }
            default: break;
        }
    } else if (selectedModule == 2) {
        switch (selectedLevel) {
            case 0: { extern void InitMod2Level1(void); InitMod2Level1(); break; }
            case 1: { extern void InitMod2Level2(void); InitMod2Level2(); break; }
            case 2: { extern void InitMod2Level3(void); InitMod2Level3(); break; }
            case 3: { extern void InitMod2Level4(void); InitMod2Level4(); break; }
            default: break;
        }
    } else if (selectedModule == 3) {
        switch (selectedLevel) {
            case 0: { extern void InitMod3Level1(void); InitMod3Level1(); break; }
            case 1: { extern void InitMod3Level2(void); InitMod3Level2(); break; }
            case 2: { extern void InitMod3Level3(void); InitMod3Level3(); break; }
            case 3: { extern void InitMod3Level4(void); InitMod3Level4(); break; }
            default: break;
        }
    }
}

void RouteActiveLevelUpdate(void) {
    if (selectedModule == 1) {
        switch (selectedLevel) {
            case 0: { extern void UpdateMod1Level1(void); UpdateMod1Level1(); break; }
            case 1: { extern void UpdateMod1Level2(void); UpdateMod1Level2(); break; }
            case 2: { extern void UpdateMod1Level3(void); UpdateMod1Level3(); break; }
            case 3: { extern void UpdateMod1Level4(void); UpdateMod1Level4(); break; }
            default: break;
        }
    } else if (selectedModule == 2) {
        switch (selectedLevel) {
            case 0: { extern void UpdateMod2Level1(void); UpdateMod2Level1(); break; }
            case 1: { extern void UpdateMod2Level2(void); UpdateMod2Level2(); break; }
            case 2: { extern void UpdateMod2Level3(void); UpdateMod2Level3(); break; }
            case 3: { extern void UpdateMod2Level4(void); UpdateMod2Level4(); break; }
            default: break;
        }
    } else if (selectedModule == 3) {
        switch (selectedLevel) {
            case 0: { extern void UpdateMod3Level1(void); UpdateMod3Level1(); break; }
            case 1: { extern void UpdateMod3Level2(void); UpdateMod3Level2(); break; }
            case 2: { extern void UpdateMod3Level3(void); UpdateMod3Level3(); break; }
            case 3: { extern void UpdateMod3Level4(void); UpdateMod3Level4(); break; }
            default: break;
        }
    }
}

void RouteActiveLevelDraw(Font font) {
    if (selectedModule == 1) {
        switch (selectedLevel) {
            case 0: { extern void DrawMod1Level1(Font font); DrawMod1Level1(font); break; }
            case 1: { extern void DrawMod1Level2(Font font); DrawMod1Level2(font); break; }
            case 2: { extern void DrawMod1Level3(Font font); DrawMod1Level3(font); break; }
            case 3: { extern void DrawMod1Level4(Font font); DrawMod1Level4(font); break; }
            default: break;
        }
    } else if (selectedModule == 2) {
        switch (selectedLevel) {
            case 0: { extern void DrawMod2Level1(Font font); DrawMod2Level1(font); break; }
            case 1: { extern void DrawMod2Level2(Font font); DrawMod2Level2(font); break; }
            case 2: { extern void DrawMod2Level3(Font font); DrawMod2Level3(font); break; }
            case 3: { extern void DrawMod2Level4(Font font); DrawMod2Level4(font); break; }
            default: break;
        }
    } else if (selectedModule == 3) {
        switch (selectedLevel) {
            case 0: { extern void DrawMod3Level1(Font font); DrawMod3Level1(font); break; }
            case 1: { extern void DrawMod3Level2(Font font); DrawMod3Level2(font); break; }
            case 2: { extern void DrawMod3Level3(Font font); DrawMod3Level3(font); break; }
            case 3: { extern void DrawMod3Level4(Font font); DrawMod3Level4(font); break; }
            default: break;
        }
    }
}
