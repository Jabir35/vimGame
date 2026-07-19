#include "module_select.h"
#include "../common.h"
#include <math.h>
#include <raylib.h>

#define TOTAL_MODULES 6
#define COLS 3

extern PlayerProfile currentPlayer;
extern GameState currentGameState;
extern int selectedModule;
extern Sound key_stroke;

static ModuleMeta moduleList[TOTAL_MODULES] = {
    {"MOD 0: PHILOSOPHY", "Why Learn Vim?", "A short introduction to the habits and ideas behind Vim."},
    {"MOD 1: THE FUNDAMENTAL CROSS", "Core Navigation", "Build precise cursor control with h, j, k and l."},
    {"MOD 2: BASIC ERADICATION", "Character Deletion", "Find corrupted characters and remove them with x."},
    {"MOD 3: WORD MOTION", "w, b and e", "Learn fast word-wise movement while avoiding hazards."},
    {"MOD 4: SEAMLESS ANNEXATION", "Append Protocols", "New training material is being assembled."},
    {"MOD 5: DEMOLITION LEAPS", "Advanced Motions", "New training material is being assembled."}
};

static int gridCursor = 0;
static float UIAnimTimer = 0.0f;

static void DrawTextWrapped(Font font, const char *text, Rectangle rec, float fontSize, float spacing, Color color) {
    char line[128] = {0};
    const char *word = text;
    float y = rec.y;
    while (*word && y + fontSize <= rec.y + rec.height) {
        const char *end = word;
        while (*end && *end != ' ') end++;
        int wordLength = (int)(end - word);
        int used = (int)TextLength(line);
        if (used && MeasureTextEx(font, TextFormat("%s %.*s", line, wordLength, word), fontSize, spacing).x > rec.width) {
            DrawTextEx(font, line, (Vector2){rec.x, y}, fontSize, spacing, color);
            y += fontSize + 6.0f;
            line[0] = '\0'; used = 0;
        }
        int appendAt = (int)TextLength(line);
        char nextWord[128] = {0};
        TextCopy(nextWord, TextSubtext(word, 0, wordLength));
        TextAppend(line, nextWord, &appendAt);
        if (*end == ' ') TextAppend(line, " ", &appendAt);
        word = *end ? end + 1 : end;
    }
    if (line[0] && y + fontSize <= rec.y + rec.height) DrawTextEx(font, line, (Vector2){rec.x, y}, fontSize, spacing, color);
}

void InitModuleSelect(void) {
    gridCursor = 0;
    UIAnimTimer = 0.0f;
}

void UpdateModuleSelect(void) {
    UIAnimTimer += GetFrameTime();

    int row = gridCursor / COLS;
    int col = gridCursor % COLS;
    int totalRows = (TOTAL_MODULES + COLS - 1) / COLS;

    if (IsKeyPressed(KEY_H) || IsKeyPressed(KEY_LEFT)) {
        col--;
        if (col < 0) col = COLS - 1;
    }
    if (IsKeyPressed(KEY_L) || IsKeyPressed(KEY_RIGHT)) {
        col++;
        if (col >= COLS) col = 0;
    }
    if (IsKeyPressed(KEY_K) || IsKeyPressed(KEY_UP)) {
        row--;
        if (row < 0) row = totalRows - 1;
    }
    if (IsKeyPressed(KEY_J) || IsKeyPressed(KEY_DOWN)) {
        row++;
        if (row >= totalRows) row = 0;
    }

    gridCursor = row * COLS + col;
    if (gridCursor >= TOTAL_MODULES) gridCursor = TOTAL_MODULES - 1;

    if (IsKeyPressed(KEY_ESCAPE)) {
        currentGameState = STATE_MAIN_MENU;
    }

    if (IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_SPACE)) {
        PlaySound(key_stroke);
        while(GetKeyPressed() > 0);
        if (gridCursor <= currentPlayer.highestUnlockedModule) {
            selectedModule = gridCursor;
            while (GetKeyPressed() > 0);

            if (selectedModule == 0) {
                extern void InitModule0(void);
                InitModule0();
                currentGameState = STATE_MODULE0;
            } else {
                if (selectedModule == 1) {
                    extern void InitModule1LevelSelect(void);
                    InitModule1LevelSelect();
                } else if (selectedModule == 2) {
                    extern void InitModule2LevelSelect(void);
                    InitModule2LevelSelect();
                } else if (selectedModule == 3) {
                    extern void InitModule3LevelSelect(void);
                    InitModule3LevelSelect();
                } else {
                    currentGameState = STATE_UNDER_CONSTRUCTION;
                    return;
                }
                currentGameState = STATE_LEVEL_SELECT;
            }
        }
    }
}

void DrawModuleSelect(Font font1, Font font, Font font2) {

    const char *titleText = "GAME MODULES";
    Vector2 titleSize = MeasureTextEx(font1, titleText, 36.0f, 2.0f);
    DrawTextEx(font1, titleText, (Vector2){ (float)(SCREENWIDTH/2 - titleSize.x/2), 50.0f }, 36.0f, 2.0f, GOLD);

    DrawLineEx((Vector2){ 80, 100 }, (Vector2){ SCREENWIDTH - 80, 100 }, 1.5f, Fade(COLOR_HUD_BORDER, 0.4f));

    float startX = 80.0f;
    float startY = 140.0f;
    float cardWidth = 340.0f;
    float cardHeight = 220.0f;
    float gapX = 40.0f;
    float gapY = 30.0f;

    for (int i = 0; i < TOTAL_MODULES; i++) {
        int r = i / COLS;
        int c = i % COLS;

        float x = startX + c * (cardWidth + gapX);
        float y = startY + r * (cardHeight + gapY);
        Rectangle cardBounds = { x, y, cardWidth, cardHeight };

        bool isSelected = (i == gridCursor);
        bool isUnlocked = (i <= currentPlayer.highestUnlockedModule);

        float glowAlpha = 0.3f + sinf(UIAnimTimer * 5.0f) * 0.15f;

        if (isSelected) {
            DrawRectangleRec(cardBounds, Fade(COLOR_HUD_GLASS, 0.85f));
            DrawRectangleLinesEx(cardBounds, 2.0f, isUnlocked ? GREEN : RED);
            DrawRectangleLinesEx((Rectangle){ x - 3, y - 3, cardWidth + 6, cardHeight + 6 }, 1.0f, Fade(isUnlocked ? GREEN : RED, glowAlpha));
        } else {
            DrawRectangleRec(cardBounds, Fade(COLOR_HUD_GLASS, 0.5f));
            DrawRectangleLinesEx(cardBounds, 1.0f, isUnlocked ? Fade(COLOR_HUD_BORDER, 0.6f) : Fade(RED, 0.25f));
        }


        if (isUnlocked) {
            DrawTextEx(font, moduleList[i].title, (Vector2){ x + 24, y + 22 }, 14.0f, 1.0f, isSelected ? GREEN : GOLD);
            DrawRectangle(x + 24, y + 50, cardWidth - 48, 1, Fade(COLOR_GEO_BLUE, 0.3f));


            DrawTextEx(font1, moduleList[i].subtitle, (Vector2){ x + 24, y + 58 }, 17.0f, 1.0f, COLOR_TERMINAL_TXT);
            DrawTextWrapped(font, moduleList[i].description, (Rectangle){ x + 24, y + 88, cardWidth - 48, cardHeight - 110 }, 14.0f, 1.0f, Fade(COLOR_TERMINAL_TXT, 0.8f));

            if (isSelected) {
                DrawTextEx(font, ">> READY TO DEPLOY", (Vector2){ x + 24, y + cardHeight - 32 }, 12.0f, 1.0f, GREEN);
            }
        } else {
            DrawTextEx(font, moduleList[i].title, (Vector2){ x + 24, y + 22 }, 18.0f, 1.0f, Fade(COLOR_TERMINAL_TXT, 0.3f));
            DrawTextEx(font, " [ LOCKED PROTOCOL ] ", (Vector2){ x + 24, y + 58 }, 14.0f, 1.0f, Fade(RED, 0.7f));
            DrawTextWrapped(font, "Complete prior system modules to clear cryptographic lock blocks.", (Rectangle){ x + 24, y + 88, cardWidth - 48, cardHeight - 110 }, 14.0f, 1.0f, Fade(COLOR_TERMINAL_TXT, 0.3f));
            DrawRectangle(x + 24, y + cardHeight - 26, 6, 6, RED);
            DrawTextEx(font, "ACCESS RESTRICTED", (Vector2){ x + 36, y + cardHeight - 30 }, 12.0f, 1.0f, Fade(RED, 0.6f));
        }
    }


    int barY = SCREENHEIGHT - 50;
    DrawRectangle(0, barY, SCREENWIDTH, 50, COLOR_BG_DARK);
    DrawLine(0, barY, SCREENWIDTH, barY, Fade(COLOR_HUD_BORDER, 0.5f));
    DrawRectangle(40, barY + 10, 110, 30, GREEN);
    DrawTextEx(font, "MODULE", (Vector2){ 68, barY + 16 }, 16, 1, BLACK);

    char statsBuffer[64];
    TextCopy(statsBuffer, TextFormat("INDEX: %d/%d | PROTOCOL: %s", gridCursor, TOTAL_MODULES - 1, (gridCursor <= currentPlayer.highestUnlockedModule) ? "UNLOCKED" : "SECURED"));
    DrawTextEx(font, statsBuffer, (Vector2){ 170, barY + 16 }, 16, 1, GRAY);

    const char *footerHelp = "h/j/k/l: Navigate | Enter: Select | Esc: Menu";
    Vector2 footerSize = MeasureTextEx(font, footerHelp, 15.0f, 1.0f);
    DrawTextEx(font, footerHelp, (Vector2){ (float)(SCREENWIDTH - footerSize.x - 40), barY + 16 }, 15.0f, 1.0f, COLOR_HUD_BORDER);
}
