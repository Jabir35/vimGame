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
extern Texture2D shipTex;
extern bool heartTexLoaded;
extern bool popTexLoaded;
extern bool bombTexLoaded;
extern bool shipTexLoaded;

#define MAX_LINES 20
#define MAX_LINE_LEN 100
#define CODE_LINES 19
#define NUM_STATIC_BOMBS 3
#define NUM_SHIP_HAZARDS 2

typedef struct { int row; int col; } StaticBomb;
typedef struct { int row; int col; int dir; float moveTimer; float moveSpeed; } ShipHazard;

static int currentLine = 0;
static int col = 0;
static int preferredCol = 0;
static float glowTimer = 0.0f;
static int playerLives = 3;
static float popTimer = 0.0f;

static char mutableBuffer[MAX_LINES][MAX_LINE_LEN];
static StaticBomb staticBombs[NUM_STATIC_BOMBS];
static ShipHazard ships[NUM_SHIP_HAZARDS];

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

static void GenerateThreats(void) {
    for (int i = 0; i < NUM_STATIC_BOMBS; i++) {
        bool valid = false;
        while (!valid) {
            int r = rand() % CODE_LINES;
            int len = strlen(mutableBuffer[r]);
            int c = (len > 1) ? (rand() % (len - 1)) : 0;

            if (r == 0 && c == 0) continue;
            if (mutableBuffer[r][c] == ' ' || mutableBuffer[r][c] == 'x') continue;

            staticBombs[i].row = r;
            staticBombs[i].col = c;
            valid = true;
        }
    }
    for (int i = 0; i < NUM_SHIP_HAZARDS; i++) {
        ships[i].row = rand() % CODE_LINES;
        ships[i].col = 0;
        ships[i].dir = 1;
        ships[i].moveTimer = 0.0f;
        ships[i].moveSpeed = 0.4f + (rand() % 4) * 0.1f;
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

void InitMod2Level4(void) {
    currentLine = 0;
    col = 0;
    preferredCol = 0;
    score = 0;
    timeRemaining = gameTimeDuration;
    glowTimer = 0.0f;
    playerLives = 3;
    popTimer = 0.0f;
    GenerateXCharacters(5);
    GenerateThreats();
}

void UpdateMod2Level4(void) {
    if (popTimer > 0.0f) {
        popTimer -= GetFrameTime();
        return;
    }

    timeRemaining -= GetFrameTime();
    if (timeRemaining <= 0.0f) {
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
        for (int i = 0; i < NUM_STATIC_BOMBS; i++) {
            if (staticBombs[i].row == currentLine && staticBombs[i].col == col) {
                playerLives--;
                popTimer = 2.0f;
                currentLine = 0;
                col = 0;
                preferredCol = 0;
                break;
            }
        }
    }

    // Dynamic movement & ship hazard checking
    float dt = GetFrameTime();
    for (int i = 0; i < NUM_SHIP_HAZARDS; i++) {
        ships[i].moveTimer += dt;
        if (ships[i].moveTimer >= ships[i].moveSpeed) {
            ships[i].moveTimer = 0.0f;
            int len = strlen(mutableBuffer[ships[i].row]);
            ships[i].col += ships[i].dir;
            if (ships[i].col >= len - 1 || ships[i].col <= 0) {
                ships[i].dir *= -1;
            }
        }
        if (moved && ships[i].row == currentLine && ships[i].col == col) {
            playerLives--;
            popTimer = 2.0f;
            currentLine = 0;
            col = 0;
            preferredCol = 0;
        }
    }

    if (playerLives <= 0) {
        currentGameState = STATE_GAMEOVER;
    }

    // Delete character using 'x'
    if (IsKeyPressed(KEY_X) && popTimer <= 0.0f) {
        int len = (int)strlen(mutableBuffer[currentLine]);
        if (len > 0 && col < len) {
            if (mutableBuffer[currentLine][col] == 'x') {
                for (int i = col; i < len; i++) {
                    mutableBuffer[currentLine][i] = mutableBuffer[currentLine][i + 1];
                }
                score += 200;
                PlaySound(key_stroke);

                if (CountXCharacters() == 0) {
                    score += 800;
                    GenerateXCharacters(5);
                    GenerateThreats();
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

void DrawMod2Level4(Font vimFont) {
    // HUD Stats Bar
    DrawRectangleGradientV(0, 0, SCREENWIDTH, 80, Fade(COLOR_HUD_GLASS, 0.8f), Fade(COLOR_HUD_GLASS, 0.0f));
    for (int i = 0; i < 3; i++) {
        float hx = 100.0f + i * 32.0f;
        if (i < playerLives) {
            if (heartTexLoaded) {
                DrawTexturePro(heartTex, (Rectangle){0,0, (float)heartTex.width, (float)heartTex.height}, (Rectangle){hx, 18.0f, 24.0f, 24.0f}, (Vector2){0,0}, 0.0f, WHITE);
            } else {
                DrawTextEx(vimFont, "<3", (Vector2){hx, 18.0f}, 24, 0, RED);
            }
        } else {
            DrawTextEx(vimFont, "x", (Vector2){hx + 4, 20.0f}, 20, 0, GRAY);
        }
    }
    DrawTextEx(vimFont, TextFormat("SCORE  //  %d", score), (Vector2){SCREENWIDTH - 250, 20}, 24, 0, GOLD);

    Color timeColor = timeRemaining > 10 ? COLOR_TERMINAL_TXT : RED;
    DrawTextEx(vimFont, TextFormat("TIME REMAINING  //  %.1fs", timeRemaining), (Vector2){SCREENWIDTH - 640, 20}, 24, 0, timeColor);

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

    // Render buffer text
    for (int i = 0; i < CODE_LINES; i++) {
        DrawTextEx(vimFont, mutableBuffer[i], (Vector2){LEFTMARGIN, TOPMARGIN + CURSORHEIGHT * i}, 32, 0, COLOR_TERMINAL_TXT);
    }

    // Render Static Bombs (32x32 size)
    for (int i = 0; i < NUM_STATIC_BOMBS; i++) {
        int bx = staticBombs[i].col * CURSORWIDTH + LEFTMARGIN;
        int by = staticBombs[i].row * CURSORHEIGHT + TOPMARGIN;
        if (bombTexLoaded) {
            float sizeX = 32.0f;
            float sizeY = 32.0f;
            float posX = (float)bx + (CURSORWIDTH - sizeX) / 2.0f;
            float posY = (float)by + (CURSORHEIGHT - sizeY) / 2.0f;
            DrawTexturePro(bombTex, (Rectangle){0,0, (float)bombTex.width, (float)bombTex.height}, (Rectangle){posX, posY, sizeX, sizeY}, (Vector2){0,0}, 0.0f, WHITE);
        } else {
            DrawTextEx(vimFont, "*", (Vector2){(float)bx, (float)by}, 32, 0, RED);
        }
    }

    // Render Dynamic Hazards (32x32 size)
    for (int i = 0; i < NUM_SHIP_HAZARDS; i++) {
        int sx = ships[i].col * CURSORWIDTH + LEFTMARGIN;
        int sy = ships[i].row * CURSORHEIGHT + TOPMARGIN;
        if (shipTexLoaded) {
            float sizeX = 32.0f;
            float sizeY = 32.0f;
            float posX = (float)sx + (CURSORWIDTH - sizeX) / 2.0f;
            float posY = (float)sy + (CURSORHEIGHT - sizeY) / 2.0f;
            DrawTexturePro(shipTex, (Rectangle){0,0, (float)shipTex.width, (float)shipTex.height}, (Rectangle){posX, posY, sizeX, sizeY}, (Vector2){0,0}, 0.0f, WHITE);
        } else {
            DrawTextEx(vimFont, ">", (Vector2){(float)sx, (float)sy}, 32, 0, RED);
        }
    }

    // Player Cursor
    int cx = col * CURSORWIDTH + LEFTMARGIN;
    int cy = currentLine * CURSORHEIGHT + TOPMARGIN;
    DrawRectangle(cx, cy, CURSORWIDTH, CURSORHEIGHT, COLOR_TERMINAL_TXT);

    // Hit screen popup
    if (popTimer > 0.0f) {
        if (popTexLoaded) {
            DrawTexturePro(popTex, (Rectangle){0,0, (float)popTex.width, (float)popTex.height}, (Rectangle){(float)(SCREENWIDTH/2-280), (float)(SCREENHEIGHT/2-200), 560, 400}, (Vector2){0,0}, 0.0f, WHITE);
        } else {
            DrawTextEx(vimFont, "HIT!", (Vector2){(float)SCREENWIDTH/2, (float)SCREENHEIGHT/2}, 40, 0, RED);
        }
    }
}
