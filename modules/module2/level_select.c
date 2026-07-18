#include "level_select.h"
#include "../../common.h"

extern GameState currentGameState;
extern int selectedLevel;
extern int selectedModule;

static int localLevelCursor = 0;

#define MOD2_TOTAL_LEVELS 4

static const char* levelNames[MOD2_TOTAL_LEVELS] = {
    "DRILL 01: Pure Eradication (x - Clear all 'x' characters)", // Infinite Lives, No bombs
    "DRILL 02: Hostile Sector Cleansing (x with Static Bombs)", // 3 Lives, Static bombs
    "DRILL 03: Flight Path Intercept (x with Dynamic Hazards)", // 3 Lives, Dynamic ships
    "DRILL 04: Absolute System Sanitize (x with Combined Threats)" // 3 Lives, Static + Dynamic
};

void InitModule2LevelSelect(void) {
    localLevelCursor = 0;
}

void UpdateModule2LevelSelect(void) {
    if (IsKeyPressed(KEY_K) || IsKeyPressed(KEY_UP)) {
        localLevelCursor--;
        if (localLevelCursor < 0) {
            localLevelCursor = MOD2_TOTAL_LEVELS - 1;
        }
    }
    else if (IsKeyPressed(KEY_J) || IsKeyPressed(KEY_DOWN)) {
        localLevelCursor++;
        if (localLevelCursor >= MOD2_TOTAL_LEVELS) {
            localLevelCursor = 0;
        }
    }

    if (IsKeyPressed(KEY_EQUAL)) { // '+' key
        gameTimeDuration += 30.0f;
        if (gameTimeDuration > 300.0f) gameTimeDuration = 300.0f;
    }
    else if (IsKeyPressed(KEY_MINUS)) {
        gameTimeDuration -= 30.0f;
        if (gameTimeDuration < 30.0f) gameTimeDuration = 30.0f;
    }

    if (IsKeyPressed(KEY_ESCAPE)) {
        currentGameState = STATE_MODULE_SELECT;
    }

    if (IsKeyPressed(KEY_ENTER)) {
        selectedLevel = localLevelCursor;
        extern void RouteActiveLevelInit(void);
        RouteActiveLevelInit();
        currentGameState = STATE_GAMEPLAY;
    }
}

void DrawModule2LevelSelect(Font titleFont, Font textFont) {
    DrawTextEx(titleFont, "== MODULE 2: AVAILABLE DRILLS ==", (Vector2){ 80, 80 }, 32, 2, GOLD);
    DrawLineEx((Vector2){ 80, 130 }, (Vector2){ SCREENWIDTH - 80, 130 }, 1.0f, Fade(COLOR_HUD_BORDER, 0.4f));

    // Display and adjust Time
    DrawTextEx(textFont, TextFormat("GAME DURATION: %.0f SECONDS [+/- to adjust]", gameTimeDuration), (Vector2){ 80, 145 }, 18, 1, SKYBLUE);

    for (int i = 0; i < MOD2_TOTAL_LEVELS; i++) {
        float yPos = 200.0f + (i * 60.0f);
        bool isSelected = (i == localLevelCursor);

        if (isSelected) {
            DrawRectangle(80, yPos - 5, SCREENWIDTH - 160, 40, Fade(GREEN, 0.15f));
            DrawRectangleLines(80, yPos - 5, SCREENWIDTH - 160, 40, Fade(GREEN, 0.4f));
            DrawTextEx(textFont, TextFormat(">> %s", levelNames[i]), (Vector2){ 100, yPos }, 20, 1, GREEN);
        } else {
            DrawTextEx(textFont, TextFormat("   %s", levelNames[i]), (Vector2){ 100, yPos }, 20, 1, COLOR_TERMINAL_TXT);
        }
    }

    DrawTextEx(textFont, "[j/k]: Navigate  |  [+/-]: Adjust Time  |  [ENTER]: Deploy Vector  |  [ESC]: Back", (Vector2){ 80, SCREENHEIGHT - 60 }, 16, 1, COLOR_HUD_BORDER);
}
