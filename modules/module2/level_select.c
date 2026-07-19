#include "level_select.h"
#include "../../common.h"
#include "../shared_module_utils.h"

static int localLevelCursor = 0;

#define MOD2_TOTAL_LEVELS 4

static const char* levelNames[MOD2_TOTAL_LEVELS] = {
    "DRILL 01: Pure Eradication (x - Clear all 'x' characters)",
    "DRILL 02: Hostile Sector Cleansing (x with Static Bombs)",
    "DRILL 03: Flight Path Intercept (x with Dynamic Hazards)",
    "DRILL 04: Absolute System Sanitize (x with Combined Threats)"
};

void InitModule2LevelSelect(void) {
    SharedLevelSelect_Init(&localLevelCursor);
}

void UpdateModule2LevelSelect(void) {
    SharedLevelSelect_Update(&localLevelCursor, MOD2_TOTAL_LEVELS);
}

void DrawModule2LevelSelect(Font titleFont, Font textFont) {
    SharedLevelSelect_Draw("== MODULE 2: AVAILABLE DRILLS ==", levelNames, MOD2_TOTAL_LEVELS, localLevelCursor, titleFont, textFont);
}
