#include "module3_levels.h"
#include <string.h>
#include <stdlib.h>
#include <math.h>

// Link master architecture variables
extern GameState currentGameState;
extern int score;
extern int highScore;
extern float timeRemaining;
extern float gameTimeDuration;

// Assets mapping pipelines
extern Texture2D heartTex;
extern Texture2D popTex;
extern Texture2D shipTex;
extern bool heartTexLoaded;
extern bool popTexLoaded;
extern bool shipTexLoaded;

// Internal structural state metrics
static int currentLine = 0;
static int col = 0;
static int preferredCol = 0;
static int codeLine = 9;
static int playerLives = 3;
static float popTimer = 0.0f;
static float glowTimer = 0.0f;

static vimMode currentVimMode = MODE_NORMAL;

#define MAX_LINE_LEN 128
static char codeBuffer[9][MAX_LINE_LEN];

static const char *baseCodeBuffer[] = {
    "#include <stdio.h>",
    "void alert() {",
    "    printf(\"CRITICAL: \");",
    "}",
    "int main() {",
    "    alert();",
    "    return 0;",
    "}",
    "// Complete the warning string above!"
};

// Target parameters for level 3
static int targetRow = 2;
static int targetCol = 22; // Inside the printf quotes right after "CRITICAL: "
static const char *targetStr = "SYS_ERR";
static char inputBuffer[16] = "\0";

#define NUM_SHIP_HAZARDS 3
typedef struct {
    int row;
    int col;
    int dir;
    float moveTimer;
    float moveSpeed;
} ShipHazard;
static ShipHazard ships[NUM_SHIP_HAZARDS];

static void GenerateShipsL3(void) {
    for (int i = 0; i < NUM_SHIP_HAZARDS; i++) {
        ships[i].row = 1 + (i * 2);
        ships[i].col = 0;
        ships[i].dir = 1;
        ships[i].moveTimer = 0.0f;
        ships[i].moveSpeed = 0.4f + (i * 0.1f);
    }
}

void InitMod3Level3(void) {
    currentLine = 0; col = 0; preferredCol = 0; score = 0;
    timeRemaining = gameTimeDuration;
    playerLives = 3; popTimer = 0.0f; glowTimer = 0.0f;
    currentVimMode = MODE_NORMAL;
    memset(inputBuffer, 0, sizeof(inputBuffer));

    for (int i = 0; i < codeLine; i++) {
        strncpy(codeBuffer[i], baseCodeBuffer[i], MAX_LINE_LEN - 1);
        codeBuffer[i][MAX_LINE_LEN - 1] = '\0';
    }

    GenerateShipsL3();
}

void UpdateMod3Level3(void) {
    if (popTimer > 0.0f) { popTimer -= GetFrameTime(); return; }

    timeRemaining -= GetFrameTime();
    if (timeRemaining <= 0.0f) {
        currentGameState = STATE_GAMEOVER;
        if(score > highScore) highScore = score;
    }

    bool moved = false;

    if (currentVimMode == MODE_NORMAL) {
        if (IsKeyPressed(KEY_L) || IsKeyPressedRepeat(KEY_L)) {
            int len = (int)strlen(codeBuffer[currentLine]);
            if (col < len) { col++; preferredCol = col; moved = true; }
        }
        if (IsKeyPressed(KEY_H) || IsKeyPressedRepeat(KEY_H)) {
            if (col > 0) { col--; preferredCol = col; moved = true; }
        }
        if (IsKeyPressed(KEY_J) || IsKeyPressedRepeat(KEY_J)) {
            if (currentLine < codeLine - 1) {
                currentLine++;
                int len = (int)strlen(codeBuffer[currentLine]);
                col = preferredCol;
                if (col > len) col = len;
                moved = true;
            }
        }
        if (IsKeyPressed(KEY_K) || IsKeyPressedRepeat(KEY_K)) {
            if (currentLine > 0) {
                currentLine--;
                int len = (int)strlen(codeBuffer[currentLine]);
                col = preferredCol;
                if (col > len) col = len;
                moved = true;
            }
        }

        if (IsKeyPressed(KEY_I)) {
            currentVimMode = MODE_INSERT;
            memset(inputBuffer, 0, sizeof(inputBuffer));
        }
    } 
    else if (currentVimMode == MODE_INSERT) {
        if (IsKeyPressed(KEY_ESCAPE)) {
            currentVimMode = MODE_NORMAL;
        }

        int key = GetCharPressed();
        while (key > 0) {
            if ((key >= 32) && (key <= 125) && (strlen(inputBuffer) < sizeof(inputBuffer) - 1)) {
                int len = strlen(inputBuffer);
                inputBuffer[len] = (char)key;
                inputBuffer[len + 1] = '\0';

                int origLen = strlen(codeBuffer[currentLine]);
                if (origLen < MAX_LINE_LEN - 2) {
                    memmove(&codeBuffer[currentLine][col + 1], &codeBuffer[currentLine][col], origLen - col + 1);
                    codeBuffer[currentLine][col] = (char)key;
                    col++; preferredCol = col;
                }
            }
            key = GetCharPressed();
        }

        if (IsKeyPressed(KEY_BACKSPACE)) {
            int len = strlen(inputBuffer);
            if (len > 0) {
                inputBuffer[len - 1] = '\0';
                int origLen = strlen(codeBuffer[currentLine]);
                if (col > 0) {
                    memmove(&codeBuffer[currentLine][col - 1], &codeBuffer[currentLine][col], origLen - col + 1);
                    col--; preferredCol = col;
                }
            }
        }

        if (currentLine == targetRow && strcmp(inputBuffer, targetStr) == 0) {
            score += 700;
            currentVimMode = MODE_NORMAL;
            currentGameState = STATE_MODULE_SELECT;
        }
    }

    float dt = GetFrameTime();
    for (int i = 0; i < NUM_SHIP_HAZARDS; i++) {
        ships[i].moveTimer += dt;
        if (ships[i].moveTimer >= ships[i].moveSpeed) {
            ships[i].moveTimer = 0.0f;
            int len = strlen(codeBuffer[ships[i].row]);
            ships[i].col += ships[i].dir;
            if (ships[i].col >= len || ships[i].col <= 0) ships[i].dir *= -1;
        }
        if (ships[i].row == currentLine && ships[i].col == col) {
            playerLives--; popTimer = 2.0f; currentLine = 0; col = 0;
            currentVimMode = MODE_NORMAL;
            if (playerLives <= 0) currentGameState = STATE_GAMEOVER;
        }
    }
}

void DrawMod3Level3(Font vimFont) {
    DrawRectangleGradientV(0, 0, SCREENWIDTH, 80, Fade(COLOR_HUD_GLASS, 0.8f), Fade(COLOR_HUD_GLASS, 0.0f));
    for (int i = 0; i < 3; i++) {
        float hx = 100.0f + i * 32.0f;
        if (i < playerLives) {
            if (heartTexLoaded) DrawTexturePro(heartTex, (Rectangle){0,0, (float)heartTex.width, (float)heartTex.height}, (Rectangle){hx, 18.0f, 24.0f, 24.0f}, (Vector2){0,0}, 0.0f, WHITE);
            else DrawTextEx(vimFont, "<3", (Vector2){hx, 18.0f}, 24, 0, RED);
        } else DrawTextEx(vimFont, "x", (Vector2){hx + 4, 20.0f}, 20, 0, GRAY);
    }
    DrawTextEx(vimFont, TextFormat("SCORE  //  %d", score), (Vector2){SCREENWIDTH - 250, 20}, 24, 0, GOLD);
    DrawTextEx(vimFont, TextFormat("TIME REMAINING  //  %.1fs", timeRemaining), (Vector2){SCREENWIDTH - 640, 20}, 24, 0, SKYBLUE);

    for (int i = 0; i < codeLine; i++) {
        DrawTextEx(vimFont, TextFormat("%02d", i + 1), (Vector2){LEFTMARGIN - 50, TOPMARGIN + CURSORHEIGHT * i}, 22, 0, Fade(COLOR_GEO_BLUE, 0.6f));
        DrawTextEx(vimFont, codeBuffer[i], (Vector2){LEFTMARGIN, TOPMARGIN + CURSORHEIGHT * i}, 32, 0, COLOR_TERMINAL_TXT);
    }

    for (int i = 0; i < NUM_SHIP_HAZARDS; i++) {
        int sx = ships[i].col * CURSORWIDTH + LEFTMARGIN;
        int sy = ships[i].row * CURSORHEIGHT + TOPMARGIN;
        if (shipTexLoaded) {
            DrawTexturePro(shipTex, (Rectangle){0.0f, 0.0f, (float)shipTex.width, (float)shipTex.height}, (Rectangle){(float)sx, (float)sy, 24.0f, 24.0f}, (Vector2){0,0}, 0.0f, WHITE);
        } else {
            DrawTextEx(vimFont, ">", (Vector2){(float)sx, (float)sy}, 32, 0, RED);
        }
    }

    glowTimer += GetFrameTime() * 4.0f;
    int tx = targetCol * CURSORWIDTH + LEFTMARGIN;
    int ty = targetRow * CURSORHEIGHT + TOPMARGIN;
    float alpha = 0.4f + sinf(glowTimer) * 0.2f;
    DrawRectangleLines(tx - 2, ty - 2, CURSORWIDTH + 4, CURSORHEIGHT + 4, Fade(GREEN, alpha + 0.3f));

    int cx = col * CURSORWIDTH + LEFTMARGIN;
    int cy = currentLine * CURSORHEIGHT + TOPMARGIN;
    if (currentVimMode == MODE_NORMAL) {
        DrawRectangle(cx, cy, CURSORWIDTH, CURSORHEIGHT, Fade(COLOR_TERMINAL_TXT, 0.8f));
    } else {
        DrawRectangle(cx, cy, 4, CURSORHEIGHT, GOLD);
    }

    int barY = SCREENHEIGHT - 100;
    DrawRectangleRounded((Rectangle){ 40, (float)barY, SCREENWIDTH - 80, 80 }, 0.15f, 4, COLOR_HUD_GLASS);
    DrawRectangleRoundedLines((Rectangle){ 40, (float)barY, SCREENWIDTH - 80, 80 }, 0.15f, 4, COLOR_HUD_BORDER);

    DrawRectangle(55, barY + 15, 12, 50, (currentVimMode == MODE_NORMAL) ? GREEN : GOLD);
    DrawTextEx(vimFont, (currentVimMode == MODE_NORMAL) ? "-- NORMAL --" : "-- INSERT --", (Vector2){80, (float)barY + 15}, 22, 1, COLOR_TERMINAL_TXT);

    if (currentVimMode == MODE_NORMAL) {
        DrawTextEx(vimFont, "INSTRUCTION: Maneuver safely into the printf string on Line 3, then press [i].", (Vector2){80, (float)barY + 45}, 18, 1, WHITE);
    } else {
        DrawTextEx(vimFont, TextFormat("TASK: Complete the diagnostic warning text parameter by typing \"%s\". Typed: [%s]", targetStr, inputBuffer), (Vector2){80, (float)barY + 45}, 18, 1, GOLD);
    }

    DrawTextEx(vimFont, "[ESC]: Normal Mode  |  [i]: Insert Mode  |  [Backspace]: Delete Char", (Vector2){ SCREENWIDTH - 620, (float)barY + 15 }, 16, 1, Fade(COLOR_HUD_BORDER, 0.8f));

    if (popTimer > 0.0f) {
        if (popTexLoaded) DrawTexturePro(popTex, (Rectangle){0,0, (float)popTex.width, (float)popTex.height}, (Rectangle){(float)(SCREENWIDTH/2-280), (float)(SCREENHEIGHT/2-200), 560, 400}, (Vector2){0,0}, 0.0f, WHITE);
        else DrawTextEx(vimFont, "SHIPS COLLISION DETECTED!", (Vector2){(float)SCREENWIDTH/2 - 150, (float)SCREENHEIGHT/2}, 30, 0, RED);
    }
}
