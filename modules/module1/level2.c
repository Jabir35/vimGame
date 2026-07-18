#include "module1_levels.h"
#include <string.h>
#include <stdlib.h>
#include <math.h>

// Link external master variables safely
extern GameState currentGameState;
extern int score;
extern int highScore;
extern float timeRemaining;

extern Texture2D heartTex;
extern Texture2D popTex;
extern Texture2D bombTex;
extern bool heartTexLoaded;
extern bool popTexLoaded;
extern bool bombTexLoaded;

// Level-isolated metrics variables
static int currentLine = 0;
static int col = 0;
static int preferredCol = 0;
static int targetCol = 0;
static int targetRow = 0;
static float glowTimer = 0.0f;
static int codeLine = 10;
static int playerLives = 3;
static float popTimer = 0.0f;

#define NUM_BOMBS_L2 5 
typedef struct {
    int row;
    int col;
} StaticBombL2;
static StaticBombL2 staticBombs[NUM_BOMBS_L2];

static const char *codeBuffer[] = {
    "#include <stdlib.h>",
    "#include <stdbool.h>",
    "// Static threat detection system",
    "bool check_collision(int px, int py, int bx, int by) {",
    "    if (px == bx && py == by) {",
    "        return true;",
    "    }",
    "    return false;",
    "}",
    "// Navigate carefully!"
};

// Generate static bombs safely
static void GenerateBombsL2(void) {
    for (int i = 0; i < NUM_BOMBS_L2; i++) {
        bool valid = false;
        while (!valid) {
            int r = rand() % codeLine;
            int len = strlen(codeBuffer[r]);
            int c = (len > 1) ? (rand() % (len - 1)) : 0;
            
            // Avoid starting position (0,0) and the current target row/col
            if (r == 0 && c == 0) continue;
            if (r == targetRow && c == targetCol) continue;
            
            // Avoid duplicates
            bool duplicate = false;
            for (int j = 0; j < i; j++) {
                if (staticBombs[j].row == r && staticBombs[j].col == c) {
                    duplicate = true;
                    break;
                }
            }
            if (duplicate) continue;
            
            staticBombs[i].row = r;
            staticBombs[i].col = c;
            valid = true;
        }
    }
}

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

void InitMod1Level2(void) {
    currentLine = 0;
    col = 0;
    preferredCol = 0;
    score = 0;
    timeRemaining = gameTimeDuration;
    glowTimer = 0.0f;
    playerLives = 3;
    popTimer = 0.0f;
    LocalGenerateNewTarget(currentLine, col);
    GenerateBombsL2();
}

void UpdateMod1Level2(void) {
    if (popTimer > 0.0f) {
        popTimer -= GetFrameTime();
        return; // Freeze gameplay/inputs while pop-up is active
    }

    timeRemaining -= GetFrameTime();
    if (timeRemaining <= 0.0f) {
        timeRemaining = 0.0f;
        currentGameState = STATE_GAMEOVER;
        if (score > highScore) {
            highScore = score;
        }
    }

    // Capture standard Vim movement input keys maps
    bool moved = false;
    if (IsKeyPressed(KEY_L) || IsKeyPressedRepeat(KEY_L)) {
        int currentLineLength = (int)strlen(codeBuffer[currentLine]);
        if (col < currentLineLength - 1) { col++; preferredCol = col; moved = true; }
    }
    if (IsKeyPressed(KEY_H) || IsKeyPressedRepeat(KEY_H)) {
        if (col > 0) { col--; preferredCol = col; moved = true; }
    }
    if (IsKeyPressed(KEY_J) || IsKeyPressedRepeat(KEY_J)) {
        if (currentLine < codeLine - 1) {
            currentLine++;
            int newLen = (int)strlen(codeBuffer[currentLine]);
            col = preferredCol;
            if (col >= newLen) col = newLen > 0 ? newLen - 1 : 0;
            moved = true;
        }
    }
    if (IsKeyPressed(KEY_K) || IsKeyPressedRepeat(KEY_K)) {
        if (currentLine > 0) {
            currentLine--;
            int newLen = (int)strlen(codeBuffer[currentLine]);
            col = preferredCol;
            if (col >= newLen) col = newLen > 0 ? newLen - 1 : 0;
            moved = true;
        }
    }

    // Check bomb collisions
    if (moved) {
        for (int i = 0; i < NUM_BOMBS_L2; i++) {
            if (staticBombs[i].row == currentLine && staticBombs[i].col == col) {
                playerLives--;
                popTimer = 2.0f;
                currentLine = 0;
                col = 0;
                preferredCol = 0;

                if (playerLives <= 0) {
                    playerLives = 0;
                    currentGameState = STATE_GAMEOVER;
                    if (score > highScore) {
                        highScore = score;
                    }
                }
                break;
            }
        }
    }

    if (targetCol == col && targetRow == currentLine) {
        score++;
        LocalGenerateNewTarget(currentLine, col);
        GenerateBombsL2(); // Generate fresh threat locations
    }
}

void DrawMod1Level2(Font vimFont) {
    // HUD Stats Panels Rendering
    DrawRectangleGradientV(0, 0, SCREENWIDTH, 80, Fade(COLOR_HUD_GLASS, 0.8f), Fade(COLOR_HUD_GLASS, 0.0f));
    DrawLineEx((Vector2){0, 60}, (Vector2){SCREENWIDTH, 60}, 1.0f, Fade(COLOR_HUD_BORDER, 0.4f));

    // Draw hearts on the top-left (3 lives max)
    for (int i = 0; i < 3; i++) {
        float hx = 100.0f + i * 32.0f;
        float hy = 18.0f;
        if (i < playerLives) {
            if (heartTexLoaded) {
                DrawTexturePro(heartTex, (Rectangle){0.0f, 0.0f, (float)heartTex.width, (float)heartTex.height}, (Rectangle){hx, hy, 24.0f, 24.0f}, (Vector2){0.0f, 0.0f}, 0.0f, WHITE);
            } else {
                DrawTextEx(vimFont, "<3", (Vector2){hx, hy}, 24, 0, RED);
            }
        } else {
            DrawTextEx(vimFont, "x", (Vector2){hx + 4, hy + 2}, 20, 0, GRAY);
        }
    }

    DrawTextEx(vimFont, TextFormat("SCORE  //  %d", score), (Vector2){SCREENWIDTH - 250, 20}, 24, 0, GOLD);

    Color timeColor = timeRemaining > 10 ? COLOR_TERMINAL_TXT : RED;
    DrawTextEx(vimFont, TextFormat("TIME REMAINING  //  %.1fs", timeRemaining), (Vector2){SCREENWIDTH - 640, 20}, 24, 0, timeColor);

    // Render Line Numbers gutters
    for (int i = 0; i < codeLine; i++) {
        DrawTextEx(vimFont, TextFormat("%02d", i + 1), (Vector2){100, TOPMARGIN + CURSORHEIGHT * i}, 22, 0, Fade(COLOR_GEO_BLUE, 0.7f));
    }

    // Render Lower Status Bar Panel
    int barY = SCREENHEIGHT - 60;
    int barHeight = 40;
    DrawRectangleRounded((Rectangle){ 40, (float)barY, 260, (float)barHeight }, 0.2f, 4, COLOR_HUD_GLASS);
    DrawRectangleRoundedLines((Rectangle){ 40, (float)barY, 260, (float)barHeight }, 0.2f, 4, COLOR_HUD_BORDER);
    DrawRectangle((int)45, barY + 5, 8, barHeight - 10, GREEN);
    DrawTextEx(vimFont, "-- NORMAL --", (Vector2){65, barY + 8}, 22, 1, COLOR_TERMINAL_TXT);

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

    // Render static bombs
    for (int i = 0; i < NUM_BOMBS_L2; i++) {
        int bx = staticBombs[i].col * CURSORWIDTH + LEFTMARGIN;
        int by = staticBombs[i].row * CURSORHEIGHT + TOPMARGIN;
        if (bombTexLoaded) {
            float sizeX = 32.0f;
            float sizeY = 32.0f;
            float posX = (float)bx + (CURSORWIDTH - sizeX) / 2.0f;
            float posY = (float)by + (CURSORHEIGHT - sizeY) / 2.0f;
            DrawTexturePro(bombTex, (Rectangle){0.0f, 0.0f, (float)bombTex.width, (float)bombTex.height}, (Rectangle){posX, posY, sizeX, sizeY}, (Vector2){0.0f, 0.0f}, 0.0f, WHITE);
        } else {
            DrawRectangle(bx, by, CURSORWIDTH, CURSORHEIGHT, Fade(RED, 0.3f));
            DrawTextEx(vimFont, "*", (Vector2){(float)bx + 2, (float)by}, 32, 0, RED);
        }
    }

    // Render Player Cursor box coordinates positioning indicators
    int cursorX = CURSORWIDTH * col + LEFTMARGIN;
    int cursorY = CURSORHEIGHT * currentLine + TOPMARGIN;
    DrawRectangle(cursorX, cursorY, CURSORWIDTH, CURSORHEIGHT, COLOR_TERMINAL_TXT);

    // Render pop-up overlay if hit
    if (popTimer > 0.0f) {
        if (popTexLoaded) {
            int imgW = 560;
            int imgH = 400;
            int posX = (SCREENWIDTH - imgW) / 2;
            int posY = (SCREENHEIGHT - imgH) / 2;
            // DrawRectangle(posX - 4, posY - 4, imgW + 8, imgH + 8, RED);
            DrawTexturePro(popTex, (Rectangle){0.0f, 0.0f, (float)popTex.width, (float)popTex.height}, (Rectangle){(float)posX, (float)posY, (float)imgW, (float)imgH}, (Vector2){0.0f, 0.0f}, 0.0f, WHITE);
        } else {
            int boxW = 500;
            int boxH = 200;
            int boxX = (SCREENWIDTH - boxW) / 2;
            int boxY = (SCREENHEIGHT - boxH) / 2;
            DrawRectangleRounded((Rectangle){(float)boxX, (float)boxY, (float)boxW, (float)boxH}, 0.1f, 4, COLOR_HUD_GLASS);
            DrawRectangleRoundedLines((Rectangle){(float)boxX, (float)boxY, (float)boxW, (float)boxH}, 0.1f, 4, RED);
            DrawTextEx(vimFont, "COLLISION DETECTED!", (Vector2){(float)boxX + 70, (float)boxY + 50}, 32, 0, RED);
            DrawTextEx(vimFont, "SYSTEM RESETTING TO (0,0)", (Vector2){(float)boxX + 90, (float)boxY + 110}, 22, 0, COLOR_TERMINAL_TXT);
        }
    }
}
