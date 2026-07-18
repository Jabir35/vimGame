#include "module1_levels.h"
#include <string.h>
#include <stdlib.h>
#include <math.h>

extern GameState currentGameState;
extern int score;
extern int highScore;
extern float timeRemaining;

extern Texture2D heartTex;
extern Texture2D popTex;
extern Texture2D bombTex;
extern Texture2D shipTex;
extern bool heartTexLoaded;
extern bool popTexLoaded;
extern bool bombTexLoaded;
extern bool shipTexLoaded;

static int currentLine = 0;
static int col = 0;
static int preferredCol = 0;
static int targetCol = 0;
static int targetRow = 0;
static int codeLine = 10;
static int playerLives = 3;
static float popTimer = 0.0f;

#define NUM_STATIC_BOMBS 3
#define NUM_SHIP_HAZARDS 2

typedef struct { int row; int col; } StaticBomb;
typedef struct { int row; int col; int dir; float moveTimer; float moveSpeed; } ShipHazard;

static StaticBomb staticBombs[NUM_STATIC_BOMBS];
static ShipHazard ships[NUM_SHIP_HAZARDS];

static const char *codeBuffer[] = {
    "#include <stdio.h>",
    "// Combination threat!",
    "void chaos() {",
    "    printf(\"Danger!\");",
    "}",
    "int main() {",
    "    chaos();",
    "    return 0;",
    "}",
    "// Total war!"
};

static void GenerateThreatsL4(void) {
    for (int i = 0; i < NUM_STATIC_BOMBS; i++) {
        staticBombs[i].row = rand() % codeLine;
        int len = strlen(codeBuffer[staticBombs[i].row]);
        staticBombs[i].col = (len > 1) ? (rand() % (len - 1)) : 0;
    }
    for (int i = 0; i < NUM_SHIP_HAZARDS; i++) {
        ships[i].row = rand() % codeLine;
        ships[i].col = 0;
        ships[i].dir = 1;
        ships[i].moveTimer = 0.0f;
        ships[i].moveSpeed = 0.4f + (rand() % 4) * 0.1f;
    }
}

static void LocalGenerateNewTarget(int playerRow, int playerCol) {
    do {
        targetRow = rand() % codeLine;
        int lineLength = strlen(codeBuffer[targetRow]);
        targetCol = (lineLength > 1) ? (rand() % (lineLength - 1)) : 0;
    } while (targetRow == playerRow && targetCol == playerCol);
}

void InitMod1Level4(void) {
    currentLine = 0; col = 0; preferredCol = 0; score = 0; timeRemaining = gameTimeDuration;
    playerLives = 3; popTimer = 0.0f;
    LocalGenerateNewTarget(currentLine, col);
    GenerateThreatsL4();
}

void UpdateMod1Level4(void) {
    if (popTimer > 0.0f) { popTimer -= GetFrameTime(); return; }
    timeRemaining -= GetFrameTime();
    if (timeRemaining <= 0.0f) { currentGameState = STATE_GAMEOVER; if(score > highScore) highScore = score; }

    bool moved = false;
    if (IsKeyPressed(KEY_L) || IsKeyPressedRepeat(KEY_L)) {
        int len = (int)strlen(codeBuffer[currentLine]);
        if (col < len - 1) { col++; preferredCol = col; moved = true; }
    }
    if (IsKeyPressed(KEY_H) || IsKeyPressedRepeat(KEY_H)) {
        if (col > 0) { col--; preferredCol = col; moved = true; }
    }
    if (IsKeyPressed(KEY_J) || IsKeyPressedRepeat(KEY_J)) {
        if (currentLine < codeLine - 1) {
            currentLine++;
            int len = (int)strlen(codeBuffer[currentLine]);
            col = preferredCol;
            if (col >= len) col = len > 0 ? len - 1 : 0;
            moved = true;
        }
    }
    if (IsKeyPressed(KEY_K) || IsKeyPressedRepeat(KEY_K)) {
        if (currentLine > 0) {
            currentLine--;
            int len = (int)strlen(codeBuffer[currentLine]);
            col = preferredCol;
            if (col >= len) col = len > 0 ? len - 1 : 0;
            moved = true;
        }
    }

    if (moved) {
        for (int i = 0; i < NUM_STATIC_BOMBS; i++) {
            if (staticBombs[i].row == currentLine && staticBombs[i].col == col) {
                playerLives--; popTimer = 2.0f; currentLine = 0; col = 0;
            }
        }
    }

    float dt = GetFrameTime();
    for (int i = 0; i < NUM_SHIP_HAZARDS; i++) {
        ships[i].moveTimer += dt;
        if (ships[i].moveTimer >= ships[i].moveSpeed) {
            ships[i].moveTimer = 0.0f;
            int len = strlen(codeBuffer[ships[i].row]);
            ships[i].col += ships[i].dir;
            if (ships[i].col >= len - 1 || ships[i].col <= 0) ships[i].dir *= -1;
        }
        if (moved && ships[i].row == currentLine && ships[i].col == col) {
            playerLives--; popTimer = 2.0f; currentLine = 0; col = 0;
        }
    }
    if (playerLives <= 0) currentGameState = STATE_GAMEOVER;

    if (targetCol == col && targetRow == currentLine) {
        score += 200;
        LocalGenerateNewTarget(currentLine, col);
    }
}

void DrawMod1Level4(Font vimFont) {
    DrawRectangleGradientV(0, 0, SCREENWIDTH, 80, Fade(COLOR_HUD_GLASS, 0.8f), Fade(COLOR_HUD_GLASS, 0.0f));
    for (int i = 0; i < 3; i++) {
        float hx = 100.0f + i * 32.0f;
        if (i < playerLives) {
            if (heartTexLoaded) DrawTexturePro(heartTex, (Rectangle){0,0, (float)heartTex.width, (float)heartTex.height}, (Rectangle){hx, 18.0f, 24.0f, 24.0f}, (Vector2){0,0}, 0.0f, WHITE);
            else DrawTextEx(vimFont, "<3", (Vector2){hx, 18.0f}, 24, 0, RED);
        } else DrawTextEx(vimFont, "x", (Vector2){hx + 4, 20.0f}, 20, 0, GRAY);
    }
    DrawTextEx(vimFont, TextFormat("SCORE  //  %d", score), (Vector2){SCREENWIDTH - 250, 20}, 24, 0, GOLD);

    for (int i = 0; i < codeLine; i++) {
        DrawTextEx(vimFont, codeBuffer[i], (Vector2){LEFTMARGIN, TOPMARGIN + CURSORHEIGHT * i}, 32, 0, COLOR_TERMINAL_TXT);
    }

    for (int i = 0; i < NUM_STATIC_BOMBS; i++) {
        int bx = staticBombs[i].col * CURSORWIDTH + LEFTMARGIN;
        int by = staticBombs[i].row * CURSORHEIGHT + TOPMARGIN;
        if (bombTexLoaded) {
            float sizeX = 32.0f;
            float sizeY = 32.0f;
            float posX = (float)bx + (CURSORWIDTH - sizeX) / 2.0f;
            float posY = (float)by + (CURSORHEIGHT - sizeY) / 2.0f;
            DrawTexturePro(bombTex, (Rectangle){0.0f, 0.0f, (float)bombTex.width, (float)bombTex.height}, (Rectangle){posX, posY, sizeX, sizeY}, (Vector2){0.0f, 0.0f}, 0.0f, WHITE);
        } else {
            DrawTextEx(vimFont, "*", (Vector2){(float)bx, (float)by}, 32, 0, RED);
        }
    }
    for (int i = 0; i < NUM_SHIP_HAZARDS; i++) {
        int sx = ships[i].col * CURSORWIDTH + LEFTMARGIN;
        int sy = ships[i].row * CURSORHEIGHT + TOPMARGIN;
        if (shipTexLoaded) {
            float sizeX = 32.0f;
            float sizeY = 32.0f;
            float posX = (float)sx + (CURSORWIDTH - sizeX) / 2.0f;
            float posY = (float)sy + (CURSORHEIGHT - sizeY) / 2.0f;
            DrawTexturePro(shipTex, (Rectangle){0.0f, 0.0f, (float)shipTex.width, (float)shipTex.height}, (Rectangle){posX, posY, sizeX, sizeY}, (Vector2){0.0f, 0.0f}, 0.0f, WHITE);
        } else {
            DrawTextEx(vimFont, ">", (Vector2){(float)sx, (float)sy}, 32, 0, RED);
        }
    }

    int tx = targetCol * CURSORWIDTH + LEFTMARGIN;
    int ty = targetRow * CURSORHEIGHT + TOPMARGIN;
    DrawRectangleLines(tx-2, ty-2, CURSORWIDTH+4, CURSORHEIGHT+4, GREEN);

    int cx = col * CURSORWIDTH + LEFTMARGIN;
    int cy = currentLine * CURSORHEIGHT + TOPMARGIN;
    DrawRectangle(cx, cy, CURSORWIDTH, CURSORHEIGHT, COLOR_TERMINAL_TXT);

    if (popTimer > 0.0f) {
        if (popTexLoaded) DrawTexturePro(popTex, (Rectangle){0,0, (float)popTex.width, (float)popTex.height}, (Rectangle){(float)(SCREENWIDTH/2-280), (float)(SCREENHEIGHT/2-200), 560, 400}, (Vector2){0,0}, 0.0f, WHITE);
        else DrawTextEx(vimFont, "HIT!", (Vector2){(float)SCREENWIDTH/2, (float)SCREENHEIGHT/2}, 40, 0, RED);
    }
}
