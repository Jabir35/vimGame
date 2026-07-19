#ifndef SHARED_MODULE_UTILS_H
#define SHARED_MODULE_UTILS_H

#include "../common.h"

// --- Level Selection Utilities ---

// Initializes the level selection cursor
void SharedLevelSelect_Init(int* localCursor);

// Updates the level selection cursor and handles common inputs (+/-, ESC, ENTER)
// Returns true if a level was selected (ENTER pressed)
bool SharedLevelSelect_Update(int* localCursor, int totalLevels);

// Draws the level selection screen
void SharedLevelSelect_Draw(const char* title, const char** levelNames, int totalLevels, int localCursor, Font titleFont, Font textFont);


// --- Level Movement Utilities ---

// Function pointer type to get the length of a specific line in the code buffer
typedef int (*GetLineLenFunc)(int lineIndex, void* userData);

// Handles h, j, k, l movement logic
void SharedLevel_HandleMovement(int* currentLine, int* col, int* preferredCol, int totalLines, GetLineLenFunc getLineLen, void* userData);


// --- Level HUD Utilities ---

// Draws the standard HUD with score, time, and mode bar
void SharedLevel_DrawHUD(Font font, int score, float timeRemaining, int lives, vimMode mode);

#endif
