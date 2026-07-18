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
extern Texture2D shipTex;
extern bool heartTexLoaded;
extern bool popTexLoaded;
extern bool shipTexLoaded;

static int currentLine = 0;
static int col = 0;
static int preferredCol = 0;
static int targetCol = 0;
static int targetRow = 0;
static float glowTimer = 0.0f;
static int codeLine = 10;
static int playerLives = 3;
static float popTimer = 0.0f;

#define NUM_SHIP_HAZARDS 3
typedef struct {
    int row;
    int col;
    int dir; // 1 = right, -1 = left
    float moveTimer;
    float moveSpeed;
} ShipHazard;
static ShipHazard ships[NUM_SHIP_HAZARDS];

static const char *codeBuffer[] = {
    "#include <stdio.h>",
    "// Spaceship threat incoming!",
    "void fire_laser() {",
    "    printf(\"Pew pew!\");",
    "}",
    "int main() {",
    "    fire_laser();",
    "    return 0;",
    "}",
    "// Avoid the ships!"
};

static void GenerateShipsL3(void) {
    for (int i = 0; i < NUM_SHIP_HAZARDS; i++) {
        ships[i].row = rand() % codeLine;
        ships[i].col = 0;
        ships[i].dir = 1;
        ships[i].moveTimer = 0.0f;
        ships[i].moveSpeed = 0.5f + (rand() % 5) * 0.1f;
    }
}

static void LocalGenerateNewTarget(int playerRow, int playerCol) {
    do {
        targetRow = rand() % codeLine;
        int lineLength = strlen(codeBuffer[targetRow]);
        targetCol = (lineLength > 1) ? (rand() % (lineLength - 1)) : 0;
    } while (targetRow == playerRow && targetCol == playerCol);
}

void InitMod1Level3(void) {
    currentLine = 0; col = 0; preferredCol = 0; score = 0; timeRemaining = gameTimeDuration;
    playerLives = 3; popTimer = 0.0f;
    LocalGenerateNewTarget(currentLine, col);
    GenerateShipsL3();
}

void UpdateMod1Level3(void) {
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

    // Dynamic movement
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
            playerLives--;
            popTimer = 2.0f;
            currentLine = 0; col = 0;
            if (playerLives <= 0) currentGameState = STATE_GAMEOVER;
        }
    }

    if (targetCol == col && targetRow == currentLine) {
        score += 150;
        LocalGenerateNewTarget(currentLine, col);
    }
}

void DrawMod1Level3(Font vimFont) {
    // HUD (reuse Level 2 style)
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
