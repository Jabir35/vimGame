#include "level_select.h"
#include "../../common.h"
#include "../shared_module_utils.h"

static int localLevelCursor = 0;

#define MOD1_TOTAL_LEVELS 4

static const char* levelNames[MOD1_TOTAL_LEVELS] = {
    "DRILL 01: Full Cross Calibration (h, j, k, l)",
    "DRILL 02: Static Field Navigation (h, j, k, l)",
    "DRILL 03: Dynamic Threat Avoidance (h, j, k, l)",
    "DRILL 04: Surgical Field Examination (h, j, k, l)"
};

void InitModule1LevelSelect(void) {
    SharedLevelSelect_Init(&localLevelCursor);
}

void UpdateModule1LevelSelect(void) {
    SharedLevelSelect_Update(&localLevelCursor, MOD1_TOTAL_LEVELS);
}

void DrawModule1LevelSelect(Font titleFont, Font textFont) {
    SharedLevelSelect_Draw("== AVAILABLE DRILL VECTORS ==", levelNames, MOD1_TOTAL_LEVELS, localLevelCursor, titleFont, textFont);
}
