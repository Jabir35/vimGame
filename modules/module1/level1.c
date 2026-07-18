#include "module1_levels.h"
#include <string.h>
#include <stdlib.h>
#include <math.h>

// Link external master variables safely
extern GameState currentGameState;
extern int score;
extern int highScore;
extern float timeRemaining;
extern vimMode currentVimMode; // global vim mode from main.c

// Level-isolated metrics variables
static int currentLine = 0;
static int col = 0;
static int preferredCol = 0;
static int targetCol = 0;
static int targetRow = 0;
static float glowTimer = 0.0f;
static int codeLine = 5;

static const char *codeBuffer[] = {
    "#include <stdio.h>",
    "int main(){",
    "printf(\"I love Vim!\");",
    "return 0;",
    "}"
};

// Isolated internal level structural helpers
static void LocalGenerateNewTarget(int playerRow, int playerCol) {
    do {
        targetRow = rand() % codeLine;
        int lineLength = strlen(codeBuffer[targetRow]);
        if (lineLength > 1) {
            targetCol = rand() % (lineLength - 1);
        } else {
            targetCol = 0;
        }
    } while (targetRow == playerRow && targetCol == playerCol);
}

void InitMod1Level1(void) {
    currentLine = 0;
    col = 0;
    preferredCol = 0;
    score = 0;
    timeRemaining = gameTimeDuration;
    glowTimer = 0.0f;
    currentVimMode = MODE_NORMAL; // reset to normal on init
    LocalGenerateNewTarget(currentLine, col);
}

void UpdateMod1Level1(void) {
    timeRemaining -= GetFrameTime();
    if (timeRemaining <= 0.0f) {
        timeRemaining = 0.0f;
        currentGameState = STATE_GAMEOVER;
        if (score > highScore) {
            highScore = score;
        }
    }

    // Capture standard Vim movement input keys maps (only in NORMAL mode)
    if (currentVimMode == MODE_NORMAL) {
        if (IsKeyPressed(KEY_L) || IsKeyPressedRepeat(KEY_L)) {
            int currentLineLength = (int)strlen(codeBuffer[currentLine]);
            if (col < currentLineLength - 1) { col++; preferredCol = col; }
        }
        if (IsKeyPressed(KEY_H) || IsKeyPressedRepeat(KEY_H)) {
            if (col > 0) { col--; preferredCol = col; }
        }
        if (IsKeyPressed(KEY_J) || IsKeyPressedRepeat(KEY_J)) {
            if (currentLine < codeLine - 1) {
                currentLine++;
                int newLen = (int)strlen(codeBuffer[currentLine]);
                col = preferredCol;
                if (col >= newLen) col = newLen > 0 ? newLen - 1 : 0;
            }
        }
        if (IsKeyPressed(KEY_K) || IsKeyPressedRepeat(KEY_K)) {
            if (currentLine > 0) {
                currentLine--;
                int newLen = (int)strlen(codeBuffer[currentLine]);
                col = preferredCol;
                if (col >= newLen) col = newLen > 0 ? newLen - 1 : 0;
            }
        }
    } else {
        // INSERT mode: for this drill we just ignore movement (placeholder for typing)
        // (Could add character insertion later)
    }

    if (targetCol == col && targetRow == currentLine) {
        score++;
        LocalGenerateNewTarget(currentLine, col);
    }
}

void DrawMod1Level1(Font vimFont) {
    // HUD Stats Panels Rendering
    DrawRectangleGradientV(0, 0, SCREENWIDTH, 80, Fade(COLOR_HUD_GLASS, 0.85f), Fade(COLOR_HUD_GLASS, 0.0f));
    DrawLineEx((Vector2){0, 60}, (Vector2){SCREENWIDTH, 60}, 1.0f, Fade(COLOR_HUD_BORDER, 0.45f));

    // Draw hearts on the top-left (Level 1 has infinite hearts)
    if (heartTexLoaded) {
        DrawTexturePro(heartTex, (Rectangle){0.0f, 0.0f, (float)heartTex.width, (float)heartTex.height}, (Rectangle){100.0f, 18.0f, 24.0f, 24.0f}, (Vector2){0.0f, 0.0f}, 0.0f, WHITE);
    } else {
        DrawTextEx(vimFont, "<3", (Vector2){100.0f, 18.0f}, 24, 0, RED);
    }
    DrawTextEx(vimFont, "x INF", (Vector2){135.0f, 20.0f}, 20, 0, COLOR_TERMINAL_TXT);

    DrawTextEx(vimFont, TextFormat("SCORE  //  %d", score), (Vector2){SCREENWIDTH - 250, 20}, 24, 0, GOLD);

    Color timeColor = timeRemaining > 10 ? COLOR_TERMINAL_TXT : RED;
    DrawTextEx(vimFont, TextFormat("TIME REMAINING  //  %.1fs", timeRemaining), (Vector2){SCREENWIDTH - 640, 20}, 24, 0, timeColor);

    // Render Line Numbers gutters
    for (int i = 0; i < codeLine; i++) {
        DrawTextEx(vimFont, TextFormat("%02d", i + 1), (Vector2){100, TOPMARGIN + CURSORHEIGHT * i}, 22, 0, Fade(COLOR_GEO_BLUE, 0.75f));
    }

    // Render Lower Status Bar Panel
    int barY = SCREENHEIGHT - 60;
    int barHeight = 40;
    DrawRectangleRounded((Rectangle){ 40, (float)barY, 260, (float)barHeight }, 0.2f, 4, COLOR_HUD_GLASS);
    DrawRectangleRoundedLines((Rectangle){ 40, (float)barY, 260, (float)barHeight }, 0.2f, 4, COLOR_HUD_BORDER);
    DrawRectangle((int)45, barY + 5, 8, barHeight - 10, (currentVimMode == MODE_NORMAL) ? GREEN : YELLOW);
    DrawTextEx(vimFont, (currentVimMode == MODE_NORMAL) ? "-- NORMAL --" : "-- INSERT --", (Vector2){65, barY + 8}, 22, 1, COLOR_TERMINAL_TXT);

    // Crosshair target rendering formulas logic
    glowTimer += GetFrameTime() * 4.0f;
    int targetX = targetCol * CURSORWIDTH + LEFTMARGIN;
    int targetY = targetRow * CURSORHEIGHT + TOPMARGIN;
    float alpha = 0.4f + sinf(glowTimer) * 0.2f;

    DrawRectangle(targetX, targetY, CURSORWIDTH, CURSORHEIGHT, Fade(DARKGREEN, alpha));
    DrawRectangleLines(targetX - 2, targetY - 2, CURSORWIDTH + 4, CURSORHEIGHT + 4, Fade(GREEN, alpha + 0.2f));

    // Render the isolated level text buffer line arrays out
    for (int i = 0; i < codeLine; i++) {
        Vector2 textPos = {LEFTMARGIN, TOPMARGIN + CURSORHEIGHT * i};
        DrawTextEx(vimFont, codeBuffer[i], (Vector2){textPos.x + 1, textPos.y + 1}, 32, 0, Fade(BLACK, 0.5f));
        DrawTextEx(vimFont, codeBuffer[i], textPos, 32, 0, COLOR_TERMINAL_TXT);
    }

    // Render Player Cursor box coordinates positioning indicators
    int cursorX = CURSORWIDTH * col + LEFTMARGIN;
    int cursorY = CURSORHEIGHT * currentLine + TOPMARGIN;
    DrawRectangle(cursorX, cursorY, CURSORWIDTH, CURSORHEIGHT, COLOR_TERMINAL_TXT);
}
