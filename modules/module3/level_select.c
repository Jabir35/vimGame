#include "level_select.h"
#include "../../common.h"

extern GameState currentGameState;
extern int selectedLevel;
extern int selectedModule;

static int localLevelCursor = 0;

#define MOD3_TOTAL_LEVELS 1

static const char* levelNames[MOD3_TOTAL_LEVELS] = {
    "DRILL 01: Insert Mode Ingress (i, ESC)"
};

// ==========================================
// 1. INITIALIZATION
// ==========================================
void InitModule3LevelSelect(void) {
    localLevelCursor = 0;
}

// ==========================================
// 2. KEYBOARD NAVIGATION
// ==========================================
void UpdateModule3LevelSelect(void) {
    if (IsKeyPressed(KEY_K) || IsKeyPressed(KEY_UP)) {
        localLevelCursor--;
        if (localLevelCursor < 0) {
            localLevelCursor = MOD3_TOTAL_LEVELS - 1;
        }
    }
    else if (IsKeyPressed(KEY_J) || IsKeyPressed(KEY_DOWN)) {
        localLevelCursor++;
        if (localLevelCursor >= MOD3_TOTAL_LEVELS) {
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

    // Back out to module selection grid
    if (IsKeyPressed(KEY_ESCAPE)) {
        currentGameState = STATE_MODULE_SELECT;
    }

    // Deploy selected level
    if (IsKeyPressed(KEY_ENTER)) {
        selectedLevel = localLevelCursor;
        
        extern void RouteActiveLevelInit(void);
        RouteActiveLevelInit();
        currentGameState = STATE_GAMEPLAY;
    }
}

// ==========================================
// 3. RENDERING PIPELINE
// ==========================================
void DrawModule3LevelSelect(Font titleFont, Font textFont) {
    DrawTextEx(titleFont, "== AVAILABLE INSERTION VECTORS ==", (Vector2){ 80, 80 }, 32, 2, GOLD);
    DrawLineEx((Vector2){ 80, 130 }, (Vector2){ SCREENWIDTH - 80, 130 }, 1.0f, Fade(COLOR_HUD_BORDER, 0.4f));

    // Display and adjust Time
    DrawTextEx(textFont, TextFormat("GAME DURATION: %.0f SECONDS [+/- to adjust]", gameTimeDuration), (Vector2){ 80, 145 }, 18, 1, SKYBLUE);

    for (int i = 0; i < MOD3_TOTAL_LEVELS; i++) {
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
