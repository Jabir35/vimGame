#include "module2_levels.h"
#include <string.h>
#include <stdlib.h>
#include <math.h>

extern GameState currentGameState;
extern int score;
extern int highScore;
extern float timeRemaining;
extern Sound key_stroke;

extern Texture2D heartTex;
extern Texture2D popTex;
extern Texture2D bombTex;
extern bool heartTexLoaded;
extern bool popTexLoaded;
extern bool bombTexLoaded;

#define MAX_LINES 20
#define MAX_LINE_LEN 100
#define CODE_LINES 19
#define NUM_BOMBS 5

typedef struct {
    int row;
    int col;
} StaticBomb;

static int currentLine = 0;
static int col = 0;
static int preferredCol = 0;
static float glowTimer = 0.0f;
static int playerLives = 3;
static float popTimer = 0.0f;

static char mutableBuffer[MAX_LINES][MAX_LINE_LEN];
static StaticBomb staticBombs[NUM_BOMBS];

static const char *codeTemplates[CODE_LINES] = {
    "#include <stdio.h>",
    "#include <stdlib.h>",
    "// Clean all alien threat errors",
    "int calculate_sum(int a, int b) {",
    "    int result = a + b;",
    "    return result;",
    "}",
    "void display_message() {",
    "    printf(\"Welcome to the game!\\n\");",
    "    printf(\"Practice your movement...\\n\");",
    "}",
    "int main() {",
    "    int val1 = 10;",
    "    int val2 = 20;",
    "    int total = calculate_sum(val1, val2);",
    "    display_message();",
    "    printf(\"Total value: %d\\n\", total);",
    "    return 0;",
    "}"
};

static int CountXCharacters(void) {
    int count = 0;
    for (int r = 0; r < CODE_LINES; r++) {
        int len = strlen(mutableBuffer[r]);
        for (int c = 0; c < len; c++) {
            if (mutableBuffer[r][c] == 'x') {
                count++;
            }
        }
    }
    return count;
}

static void GenerateBombs(void) {
    for (int i = 0; i < NUM_BOMBS; i++) {
        bool valid = false;
        while (!valid) {
            int r = rand() % CODE_LINES;
            int len = strlen(mutableBuffer[r]);
            int c = (len > 1) ? (rand() % (len - 1)) : 0;

            // Avoid starting position
            if (r == 0 && c == 0) continue;
            // Avoid spaces and existing target 'x's
            if (mutableBuffer[r][c] == ' ' || mutableBuffer[r][c] == 'x') continue;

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

static void GenerateXCharacters(int count) {
    for (int i = 0; i < CODE_LINES; i++) {
        strcpy(mutableBuffer[i], codeTemplates[i]);
    }

    int inserted = 0;
    while (inserted < count) {
        int r = rand() % CODE_LINES;
        int len = strlen(mutableBuffer[r]);
        if (len > 3) {
            int c = rand() % (len - 1);
            if (mutableBuffer[r][c] != ' ' && mutableBuffer[r][c] != 'x' && mutableBuffer[r][c] != '\n' && mutableBuffer[r][c] != '\r') {
                // Shift right and insert 'x'
                for (int j = len; j >= c; j--) {
                    mutableBuffer[r][j + 1] = mutableBuffer[r][j];
                }
                mutableBuffer[r][c] = 'x';
                inserted++;
            }
        }
    }
}

void InitMod2Level2(void) {
    currentLine = 0;
    col = 0;
    preferredCol = 0;
    score = 0;
    timeRemaining = gameTimeDuration;
    glowTimer = 0.0f;
    playerLives = 3;
    popTimer = 0.0f;
    GenerateXCharacters(5);
    GenerateBombs();
}

void UpdateMod2Level2(void) {
    if (popTimer > 0.0f) {
        popTimer -= GetFrameTime();
        return; // Pause during hit pop-up screen
    }

    timeRemaining -= GetFrameTime();
    if (timeRemaining <= 0.0f) {
        timeRemaining = 0.0f;
        currentGameState = STATE_GAMEOVER;
        if (score > highScore) {
            highScore = score;
        }
    }

    bool moved = false;
    // Navigation keys
    if (IsKeyPressed(KEY_L) || IsKeyPressedRepeat(KEY_L)) {
        int len = (int)strlen(mutableBuffer[currentLine]);
        if (col < len - 1) { col++; preferredCol = col; moved = true; }
    }
    if (IsKeyPressed(KEY_H) || IsKeyPressedRepeat(KEY_H)) {
        if (col > 0) { col--; preferredCol = col; moved = true; }
    }
    if (IsKeyPressed(KEY_J) || IsKeyPressedRepeat(KEY_J)) {
        if (currentLine < CODE_LINES - 1) {
            currentLine++;
            int len = (int)strlen(mutableBuffer[currentLine]);
            col = preferredCol;
            if (col >= len) col = len > 0 ? len - 1 : 0;
            moved = true;
        }
    }
    if (IsKeyPressed(KEY_K) || IsKeyPressedRepeat(KEY_K)) {
        if (currentLine > 0) {
            currentLine--;
            int len = (int)strlen(mutableBuffer[currentLine]);
            col = preferredCol;
            if (col >= len) col = len > 0 ? len - 1 : 0;
            moved = true;
        }
    }

    // Check bomb collision
    if (moved) {
        for (int i = 0; i < NUM_BOMBS; i++) {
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

    // Delete character using 'x'
    if (IsKeyPressed(KEY_X) && popTimer <= 0.0f) {
        int len = (int)strlen(mutableBuffer[currentLine]);
        if (len > 0 && col < len) {
            if (mutableBuffer[currentLine][col] == 'x') {
                for (int i = col; i < len; i++) {
                    mutableBuffer[currentLine][i] = mutableBuffer[currentLine][i + 1];
                }
                score += 100;
                PlaySound(key_stroke);

                if (CountXCharacters() == 0) {
                    score += 500;
                    GenerateXCharacters(5);
                    GenerateBombs();
                }

                // Adjust column if past end of line
                int newLen = (int)strlen(mutableBuffer[currentLine]);
                if (col >= newLen && newLen > 0) {
                    col = newLen - 1;
                }
            }
        }
    }
}

void DrawMod2Level2(Font vimFont) {
    // Top Stats Bar
    DrawRectangleGradientV(0, 0, SCREENWIDTH, 80, Fade(COLOR_HUD_GLASS, 0.8f), Fade(COLOR_HUD_GLASS, 0.0f));
    DrawLineEx((Vector2){0, 60}, (Vector2){SCREENWIDTH, 60}, 1.0f, Fade(COLOR_HUD_BORDER, 0.4f));

    // Draw hearts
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

    // Render line numbers
    for (int i = 0; i < CODE_LINES; i++) {
        DrawTextEx(vimFont, TextFormat("%02d", i + 1), (Vector2){100, TOPMARGIN + CURSORHEIGHT * i}, 22, 0, Fade(COLOR_GEO_BLUE, 0.7f));
    }

    // Status Bar
    int barY = SCREENHEIGHT - 60;
    int barHeight = 40;
    DrawRectangleRounded((Rectangle){ 40, (float)barY, 260, (float)barHeight }, 0.2f, 4, COLOR_HUD_GLASS);
    DrawRectangleRoundedLines((Rectangle){ 40, (float)barY, 260, (float)barHeight }, 0.2f, 4, COLOR_HUD_BORDER);
    DrawRectangle((int)45, barY + 5, 8, barHeight - 10, GREEN);
    DrawTextEx(vimFont, "-- NORMAL --", (Vector2){65, barY + 8}, 22, 1, COLOR_TERMINAL_TXT);

    // Target overlays
    glowTimer += GetFrameTime() * 4.0f;
    float alpha = 0.4f + sinf(glowTimer) * 0.2f;

    for (int r = 0; r < CODE_LINES; r++) {
        int len = strlen(mutableBuffer[r]);
        for (int c = 0; c < len; c++) {
            if (mutableBuffer[r][c] == 'x') {
                int tx = c * CURSORWIDTH + LEFTMARGIN;
                int ty = r * CURSORHEIGHT + TOPMARGIN;
                DrawRectangle(tx, ty, CURSORWIDTH, CURSORHEIGHT, Fade(DARKGREEN, alpha));
                DrawRectangleLines(tx - 2, ty - 2, CURSORWIDTH + 4, CURSORHEIGHT + 4, Fade(GREEN, alpha + 0.2f));
            }
        }
    }

    // Render static bombs (32x32)
    for (int i = 0; i < NUM_BOMBS; i++) {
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

    // Render the buffer text
    for (int i = 0; i < CODE_LINES; i++) {
        Vector2 textPos = {LEFTMARGIN, TOPMARGIN + CURSORHEIGHT * i};
        DrawTextEx(vimFont, mutableBuffer[i], (Vector2){textPos.x + 1, textPos.y + 1}, 32, 0, Fade(BLACK, 0.5f));
        DrawTextEx(vimFont, mutableBuffer[i], textPos, 32, 0, COLOR_TERMINAL_TXT);
    }

    // Player Cursor
    int cursorX = CURSORWIDTH * col + LEFTMARGIN;
    int cursorY = CURSORHEIGHT * currentLine + TOPMARGIN;
    DrawRectangle(cursorX, cursorY, CURSORWIDTH, CURSORHEIGHT, COLOR_TERMINAL_TXT);

    // Collision Pop-up Screen
    if (popTimer > 0.0f) {
        if (popTexLoaded) {
            int imgW = 560;
            int imgH = 400;
            int posX = (SCREENWIDTH - imgW) / 2;
            int posY = (SCREENHEIGHT - imgH) / 2;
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
