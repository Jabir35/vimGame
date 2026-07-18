#ifndef TYPING_GAME_H
#define TYPING_GAME_H

#include "raylib.h"

void InitTypingGame(void);
void UpdateTypingGame(void);
void DrawTypingGame(Font font, Font font1);
bool IsTypingGameExitRequested(void);
void UnloadTypingGame(void);

#endif
