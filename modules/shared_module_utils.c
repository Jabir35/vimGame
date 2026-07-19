#include "shared_module_utils.h"
#include <string.h>
#include <math.h>

extern GameState currentGameState;
extern int selectedLevel;
extern float gameTimeDuration;

// --- Level Selection Utilities ---

void SharedLevelSelect_Init(int* localCursor) {
    if (localCursor) *localCursor = 0;
}

bool SharedLevelSelect_Update(int* localCursor, int totalLevels) {
    if (IsKeyPressed(KEY_K) || IsKeyPressed(KEY_UP)) {
        (*localCursor)--;
        if (*localCursor < 0) {
            *localCursor = totalLevels - 1;
        }
    }
    else if (IsKeyPressed(KEY_J) || IsKeyPressed(KEY_DOWN)) {
        (*localCursor)++;
        if (*localCursor >= totalLevels) {
            *localCursor = 0;
        }
    }

    if (IsKeyPressed(KEY_EQUAL)) {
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
        selectedLevel = *localCursor;
        extern void RouteActiveLevelInit(void);
        RouteActiveLevelInit();
        currentGameState = STATE_GAMEPLAY;
        return true;
    }

    return false;
}

void SharedLevelSelect_Draw(const char* title, const char** levelNames, int totalLevels, int localCursor, Font titleFont, Font textFont) {
    DrawTextEx(titleFont, title, (Vector2){ 80, 80 }, 32, 2, GOLD);
    DrawLineEx((Vector2){ 80, 130 }, (Vector2){ SCREENWIDTH - 80, 130 }, 1.0f, Fade(COLOR_HUD_BORDER, 0.4f));

    DrawTextEx(textFont, TextFormat("GAME DURATION: %.0f SECONDS [+/- to adjust]", gameTimeDuration), (Vector2){ 80, 145 }, 18, 1, SKYBLUE);

    for (int i = 0; i < totalLevels; i++) {
        float yPos = 200.0f + (i * 60.0f);
        bool isSelected = (i == localCursor);

        if (isSelected) {
            DrawRectangle(80, (int)yPos - 5, SCREENWIDTH - 160, 40, Fade(GREEN, 0.15f));
            DrawRectangleLines(80, (int)yPos - 5, SCREENWIDTH - 160, 40, Fade(GREEN, 0.4f));
            DrawTextEx(textFont, TextFormat(">> %s", levelNames[i]), (Vector2){ 100, yPos }, 20, 1, GREEN);
        } else {
            DrawTextEx(textFont, TextFormat("   %s", levelNames[i]), (Vector2){ 100, yPos }, 20, 1, COLOR_TERMINAL_TXT);
        }
    }

    DrawTextEx(textFont, "[j/k]: Navigate  |  [+/-]: Adjust Time  |  [ENTER]: Deploy Vector  |  [ESC]: Back", (Vector2){ 80, SCREENHEIGHT - 60 }, 16, 1, COLOR_HUD_BORDER);
}


// --- Level Movement Utilities ---

void SharedLevel_HandleMovement(int* currentLine, int* col, int* preferredCol, int totalLines, GetLineLenFunc getLineLen, void* userData) {
    if (IsKeyPressed(KEY_L) || IsKeyPressedRepeat(KEY_L)) {
        int len = getLineLen(*currentLine, userData);
        if (*col < len - 1) { (*col)++; *preferredCol = *col; }
    }
    if (IsKeyPressed(KEY_H) || IsKeyPressedRepeat(KEY_H)) {
        if (*col > 0) { (*col)--; *preferredCol = *col; }
    }
    if (IsKeyPressed(KEY_J) || IsKeyPressedRepeat(KEY_J)) {
        if (*currentLine < totalLines - 1) {
            (*currentLine)++;
            int len = getLineLen(*currentLine, userData);
            *col = *preferredCol;
            if (*col >= len) *col = len > 0 ? len - 1 : 0;
        }
    }
    if (IsKeyPressed(KEY_K) || IsKeyPressedRepeat(KEY_K)) {
        if (*currentLine > 0) {
            (*currentLine)--;
            int len = getLineLen(*currentLine, userData);
            *col = *preferredCol;
            if (*col >= len) *col = len > 0 ? len - 1 : 0;
        }
    }
}


// --- Level HUD Utilities ---

void SharedLevel_DrawHUD(Font font, int score, float timeRemaining, int lives, vimMode mode) {
    // Header background
    DrawRectangleGradientV(0, 0, SCREENWIDTH, 80, Fade(COLOR_HUD_GLASS, 0.8f), Fade(COLOR_HUD_GLASS, 0.0f));
    DrawLineEx((Vector2){0, 60}, (Vector2){SCREENWIDTH, 60}, 1.0f, Fade(COLOR_HUD_BORDER, 0.4f));

    // Lives
    if (lives >= 0) {
        if (heartTexLoaded) {
            DrawTexturePro(heartTex, (Rectangle){0.0f, 0.0f, (float)heartTex.width, (float)heartTex.height}, (Rectangle){100.0f, 18.0f, 24.0f, 24.0f}, (Vector2){0.0f, 0.0f}, 0.0f, WHITE);
        } else {
            DrawTextEx(font, "<3", (Vector2){100.0f, 18.0f}, 24, 0, RED);
        }
        DrawTextEx(font, TextFormat("x %d", lives), (Vector2){135.0f, 20.0f}, 20, 0, COLOR_TERMINAL_TXT);
    } else {
        // Some levels have "INF" lives or no lives displayed, handle that if needed
        if (heartTexLoaded) {
            DrawTexturePro(heartTex, (Rectangle){0.0f, 0.0f, (float)heartTex.width, (float)heartTex.height}, (Rectangle){100.0f, 18.0f, 24.0f, 24.0f}, (Vector2){0.0f, 0.0f}, 0.0f, WHITE);
        } else {
            DrawTextEx(font, "<3", (Vector2){100.0f, 18.0f}, 24, 0, RED);
        }
        DrawTextEx(font, "x INF", (Vector2){135.0f, 20.0f}, 20, 0, COLOR_TERMINAL_TXT);
    }

    // Score
    DrawTextEx(font, TextFormat("SCORE  //  %d", score), (Vector2){SCREENWIDTH - 250, 20}, 24, 0, GOLD);

    // Time
    Color timeColor = timeRemaining > 10 ? COLOR_TERMINAL_TXT : RED;
    DrawTextEx(font, TextFormat("TIME REMAINING  //  %.1fs", timeRemaining), (Vector2){SCREENWIDTH - 640, 20}, 24, 0, timeColor);

    // Mode Bar
    int barY = SCREENHEIGHT - 60;
    int barHeight = 40;
    DrawRectangleRounded((Rectangle){ 40, (float)barY, 260, (float)barHeight }, 0.2f, 4, COLOR_HUD_GLASS);
    DrawRectangleRoundedLines((Rectangle){ 40, (float)barY, 260, (float)barHeight }, 0.2f, 4, COLOR_HUD_BORDER);
    
    if (mode == MODE_NORMAL) {
        DrawRectangle(45, barY + 5, 8, barHeight - 10, GREEN);
        DrawTextEx(font, "-- NORMAL --", (Vector2){65, barY + 8}, 22, 1, COLOR_TERMINAL_TXT);
    } else {
        DrawRectangle(45, barY + 5, 8, barHeight - 10, SKYBLUE);
        DrawTextEx(font, "-- INSERT --", (Vector2){65, barY + 8}, 22, 1, COLOR_TERMINAL_TXT);
    }
}
