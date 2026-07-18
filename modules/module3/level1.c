#include "module3_levels.h"
#include <string.h>

extern GameState currentGameState;
extern int score;
extern int highScore;
extern float timeRemaining;
extern vimMode currentVimMode;

#define MOD3_LEVEL1_LINES 15
#define MOD3_LEVEL1_WIDTH 128

static int currentLine;
static int col;
static int preferredCol;
static const int codeLine = MOD3_LEVEL1_LINES;
static const int targetRow = 11; /* Line 12 in the on-screen gutter. */
static const int targetCol = 28;
static char liveBuffer[20][128];

static const char *const levelTemplate[MOD3_LEVEL1_LINES] = {
    "#include <arpa/inet.h>", "#include <stdbool.h>", "#include <stddef.h>",
    "#include <stdint.h>", "", "typedef struct PacketHeader {",
    "    uint16_t wire_length;", "    uint16_t flags;", "} PacketHeader;", "",
    "static bool handle_packet(const uint8_t *frame, size_t frame_len) {",
    "    if (frame_len < sizeof header) return false;",
    "    const PacketHeader *header = (const PacketHeader *)frame;",
    "    return ntohs(header->wire_length) <= frame_len;", "}"
};

static int LineLength(int line) { return (int)strlen(liveBuffer[line]); }

static void ClampCursorToLine(void) {
    if (col > LineLength(currentLine)) col = LineLength(currentLine);
}

static bool InsertCharacter(char character) {
    int lineLength = LineLength(currentLine);
    if (lineLength >= MOD3_LEVEL1_WIDTH - 1 || col < 0 || col > lineLength) return false;
    memmove(&liveBuffer[currentLine][col + 1], &liveBuffer[currentLine][col],
            (size_t)(lineLength - col + 1));
    liveBuffer[currentLine][col] = character;
    col++;
    preferredCol = col;
    return true;
}

static void DeleteCharacter(void) {
    int lineLength = LineLength(currentLine);
    if (col <= 0 || col > lineLength) return;
    memmove(&liveBuffer[currentLine][col - 1], &liveBuffer[currentLine][col],
            (size_t)(lineLength - col + 1));
    col--;
    preferredCol = col;
}

static bool PatchIsValid(void) {
    return strcmp(liveBuffer[targetRow],
                  "    if (frame_len < sizeof *header) return false;") == 0;
}

void InitMod3Level1(void) {
    currentLine = 0;
    col = 0;
    preferredCol = 0;
    score = 0;
    timeRemaining = gameTimeDuration;
    currentVimMode = MODE_NORMAL;
    for (int i = 0; i < codeLine; i++) {
        strncpy(liveBuffer[i], levelTemplate[i], sizeof(liveBuffer[i]) - 1);
        liveBuffer[i][sizeof(liveBuffer[i]) - 1] = '\0';
    }
}

void UpdateMod3Level1(void) {
    timeRemaining -= GetFrameTime();
    if (timeRemaining <= 0.0f) {
        timeRemaining = 0.0f;
        if (score > highScore) highScore = score;
        currentGameState = STATE_GAMEOVER;
        return;
    }

    if (currentVimMode == MODE_NORMAL) {
        if (IsKeyPressed(KEY_L) || IsKeyPressedRepeat(KEY_L)) {
            if (col < LineLength(currentLine)) col++;
            preferredCol = col;
        }
        if (IsKeyPressed(KEY_H) || IsKeyPressedRepeat(KEY_H)) {
            if (col > 0) col--;
            preferredCol = col;
        }
        if (IsKeyPressed(KEY_J) || IsKeyPressedRepeat(KEY_J)) {
            if (currentLine < codeLine - 1) currentLine++;
            ClampCursorToLine();
        }
        if (IsKeyPressed(KEY_K) || IsKeyPressedRepeat(KEY_K)) {
            if (currentLine > 0) currentLine--;
            ClampCursorToLine();
        }
        if (IsKeyPressed(KEY_I)) currentVimMode = MODE_INSERT;
        return;
    }

    if (IsKeyPressed(KEY_ESCAPE)) {
        currentVimMode = MODE_NORMAL;
        return;
    }

    int character = GetCharPressed();
    while (character > 0) {
        if (character >= 32 && character <= 126) InsertCharacter((char)character);
        character = GetCharPressed();
    }
    if (IsKeyPressed(KEY_BACKSPACE)) DeleteCharacter();

    if (PatchIsValid()) {
        score += 500;
        currentVimMode = MODE_NORMAL;
        currentGameState = STATE_LEVEL_SELECT;
    }
}

void DrawMod3Level1(Font vimFont) {
    for (int i = 0; i < codeLine; i++) {
        DrawTextEx(vimFont, TextFormat("%02d", i + 1),
                   (Vector2){LEFTMARGIN - 48, TOPMARGIN + CURSORHEIGHT * i},
                   22, 0, Fade(COLOR_GEO_BLUE, 0.75f));
        Vector2 textPos = {LEFTMARGIN, TOPMARGIN + CURSORHEIGHT * i};
        DrawTextEx(vimFont, liveBuffer[i], textPos, 32, 0, COLOR_TERMINAL_TXT);
    }

    DrawRectangleLines(targetCol * CURSORWIDTH + LEFTMARGIN - 2, targetRow * CURSORHEIGHT + TOPMARGIN - 2, CURSORWIDTH + 4, CURSORHEIGHT + 4, GREEN);
    DrawRectangle(CURSORWIDTH * col + LEFTMARGIN, CURSORHEIGHT * currentLine + TOPMARGIN, CURSORWIDTH, CURSORHEIGHT, COLOR_TERMINAL_TXT);

    DrawRectangleRounded((Rectangle){ 40, (float)(SCREENHEIGHT - 60), 260, 40.0f }, 0.2f, 4, COLOR_HUD_GLASS);
    DrawRectangleRoundedLines((Rectangle){ 40, (float)(SCREENHEIGHT - 60), 260, 40.0f }, 0.2f, 4, COLOR_HUD_BORDER);
    DrawTextEx(vimFont, currentVimMode == MODE_NORMAL ? "-- NORMAL --" : "-- INSERT --",
               (Vector2){58, SCREENHEIGHT - 50}, 22, 1, COLOR_TERMINAL_TXT);
    DrawTextEx(vimFont, "L12: insert '*' before header", (Vector2){320, SCREENHEIGHT - 50},
               18, 1, PatchIsValid() ? GREEN : GOLD);
}
