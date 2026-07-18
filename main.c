#include "raylib.h"
#include <stdlib.h>
#include "common.h"
#include "intro/intro.h"
#include "menu.h"
#include "modules/module_select.h"
#include "modules/module0/about_vim.h"
#include "typingGame.h"

#define MATRIX_COLS 80

GameState currentGameState = STATE_INTRO;
int selectedModule = 0;
int selectedLevel = 0;
PlayerProfile currentPlayer = {"Jabir", 21, 20, 20}; 
Sound key_stroke;

extern void RouteLevelSelectUpdate(void);
extern void RouteLevelSelectDraw(Font font);

void RouteModuleIntroInit(void);
void RouteModuleIntroUpdate(void);
void RouteModuleIntroDraw(Font titleFont, Font textFont);

void RouteActiveLevelInit(void);
void RouteActiveLevelUpdate(void);
void RouteActiveLevelDraw(Font font);

int score = 0;
int highScore = 0;
float timeRemaining = 45.0f;
float gameTimeDuration = 90.0f;

Texture2D heartTex;
Texture2D popTex;
Texture2D bombTex;
Texture2D shipTex;
bool heartTexLoaded = false;
bool popTexLoaded = false;
bool bombTexLoaded = false;
bool shipTexLoaded = false;

// Vim mode tracking (global so levels can read)
vimMode currentVimMode = MODE_NORMAL;

void DrawBackground(float time) {
    (void)time;
    ClearBackground(COLOR_BG_DARK);
    DrawRectangleGradientEx((Rectangle){ 0, 0, SCREENWIDTH, SCREENHEIGHT }, COLOR_NEBULA_BLUE, COLOR_BG_DARK, COLOR_BG_DARK, COLOR_NEBULA_PURPLE);
    DrawRectangleGradientV(0, 0, SCREENWIDTH, SCREENHEIGHT, Fade(COLOR_NEBULA_BLUE, 0.4f), Fade(COLOR_NEBULA_PURPLE, 0.3f));
    DrawLineEx((Vector2){ 80, 0 }, (Vector2){ 80, SCREENHEIGHT }, 1.5f, COLOR_GEO_BLUE);
    DrawLineEx((Vector2){ 85, 0 }, (Vector2){ 85, SCREENHEIGHT }, 0.5f, Fade(COLOR_GEO_BLUE, 0.5f));
    DrawLineEx((Vector2){ 110, 0 }, (Vector2){ 110, SCREENHEIGHT }, 1.0f, Fade(COLOR_GEO_BLUE, 0.3f));
}

void HandleBackNavigation(void) {
    switch (currentGameState) {
        case STATE_GAMEPLAY:
            currentGameState = STATE_LEVEL_SELECT;
            break;
        case STATE_LEVEL_SELECT:
            currentGameState = STATE_MODULE_SELECT;
            InitModuleSelect();
            break;
        case STATE_MODULE_SELECT:
            currentGameState = STATE_MAIN_MENU;
            InitMainMenu();
            break;
        case STATE_SETTINGS:
        case STATE_HIGH_SCORES:
        case STATE_PROFILE:
        case STATE_TYPING_GAME:
            currentGameState = STATE_MAIN_MENU;
            InitMainMenu();
            break;
        default:
            break;
    }
}
static Rectangle GameplayExitButton(void) { return (Rectangle){ 1080, SCREENHEIGHT - 55, 160, 38 }; }

static void DrawGameplayExitButton(Font font) {
    Rectangle button = GameplayExitButton();
    bool hovered = CheckCollisionPointRec(GetMousePosition(), button);
    DrawRectangleRounded(button, 0.2f, 6, hovered ? Fade(RED, 0.35f) : COLOR_HUD_GLASS);
    DrawRectangleRoundedLines(button, 0.2f, 6, hovered ? RED : COLOR_HUD_BORDER);
    DrawTextEx(font, "EXIT GAME", (Vector2){ 1110, SCREENHEIGHT - 47 }, 18, 1, hovered ? WHITE : COLOR_TERMINAL_TXT);
}

int main(void) {
    // Keep the native window hidden while fonts, textures, and audio are loading.
    SetConfigFlags(FLAG_WINDOW_HIDDEN);
    InitWindow(SCREENWIDTH, SCREENHEIGHT, "VimGame");
    SetExitKey(KEY_NULL);
    InitAudioDevice();

    heartTex = LoadTexture("resources/heart.png");
    heartTexLoaded = (heartTex.id > 0);
    popTex = LoadTexture("resources/pop.png");
    popTexLoaded = (popTex.id > 0);
    bombTex = LoadTexture("resources/bomb.png");
    bombTexLoaded = (bombTex.id > 0);
    shipTex = LoadTexture("resources/ship.png");
    shipTexLoaded = (shipTex.id > 0);
    key_stroke = LoadSound("resources/audio/single_keystroke.mp3");

    Font vimFont = LoadFontEx("resources/font.ttf", 40, NULL, 0);
    Font introFont = LoadFontEx("resources/intro_font.ttf", 150, NULL, 0);
    Font menuFont = LoadFontEx("resources/font.ttf", 90, NULL, 0); 
    Font introPrompt = LoadFontEx("resources/pixel_font.ttf", 40 , NULL, 0);
   
    SetTargetFPS(TARGETFPS);

    InitIntroScene();
    ClearWindowState(FLAG_WINDOW_HIDDEN);

    int matrixY[MATRIX_COLS];
    float matrixTimer[MATRIX_COLS];
    for(int i = 0; i < MATRIX_COLS; i++){ 
        matrixY[i] = rand() % SCREENHEIGHT;
        matrixTimer[i] = (float)(rand() % 100) / 100.0f;
    }
    
    while (!WindowShouldClose()) {
        // Global ESC handling - toggles vim mode in gameplay, goes back in menus
        if (IsKeyPressed(KEY_ESCAPE)) {
            PlaySound(key_stroke);
            if (currentGameState == STATE_GAMEPLAY) {
                // In gameplay, ESC always returns to NORMAL mode (like vim)
                currentVimMode = MODE_NORMAL;
            } else {
                // In menus, ESC goes back
                HandleBackNavigation();
            }
        }

        if (currentGameState == STATE_INTRO) {
            UpdateIntroScene(GetFrameTime());
            if (GetKeyPressed() > 0) {
                PlaySound(key_stroke);
                while (GetKeyPressed() > 0); 
                InitMainMenu();             
                currentGameState = STATE_MAIN_MENU; 
            }
        } 
        else if (currentGameState == STATE_MAIN_MENU) {
            currentGameState = UpdateMainMenu();
        } 
        else if (currentGameState == STATE_MODULE_SELECT) {
            UpdateModuleSelect();
        } 
	else if (currentGameState == STATE_MODULE0){
			UpdateModule0();
	}
        else if (currentGameState == STATE_LEVEL_SELECT) {
            RouteLevelSelectUpdate();
        }
        else if (currentGameState == STATE_GAMEPLAY) {
            // Tab still exits to level select as alternative back key
            if ((IsMouseButtonPressed(MOUSE_BUTTON_LEFT) && CheckCollisionPointRec(GetMousePosition(), GameplayExitButton())) || IsKeyPressed(KEY_TAB)) {
                HandleBackNavigation();
            } else {
                RouteActiveLevelUpdate();
            }
        }
        else if (currentGameState == STATE_TYPING_GAME) {
            UpdateTypingGame();
            if (IsTypingGameExitRequested()) {
                HandleBackNavigation();
            }
        }
        else if (currentGameState == STATE_GAMEOVER) {
            if (IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_TAB) || IsKeyPressed(KEY_ESCAPE)) {
                while (GetKeyPressed() > 0); 
                currentGameState = STATE_LEVEL_SELECT;
            }
        }

        BeginDrawing();
        DrawBackground(GetTime());

        for(int i = 0; i < MATRIX_COLS; i++){
            matrixTimer[i] += GetFrameTime() * 5.0f;
            if(matrixTimer[i] >= 1.0f){
                matrixTimer[i] = 0.0f;
                matrixY[i] += CURSORHEIGHT;
                if(matrixY[i] > SCREENHEIGHT) matrixY[i] = 0;
            } 
            char ch[2] = { (char)('!' + rand() % 93), '\0' };
            DrawTextEx(vimFont, ch, (Vector2){i * 16.0f, (float)matrixY[i]}, 20, 0, Fade(COLOR_GEO_BLUE, 0.15f));
        }

        for(int y = 0; y < SCREENHEIGHT; y += 8){
            DrawRectangle(0, y, SCREENWIDTH, 2, Fade(COLOR_BG_DARK, 0.25f));
        }

        if (currentGameState == STATE_INTRO) {
            DrawIntroScene(introFont, introPrompt);
        } 
        else if (currentGameState == STATE_MAIN_MENU) {
            DrawMainMenu(introFont, introPrompt); 
        } 
        else if (currentGameState == STATE_MODULE_SELECT) {
            DrawModuleSelect(introFont, menuFont, introPrompt); 
        } else if(currentGameState == STATE_MODULE0){
		DrawModule0(vimFont, introFont, introPrompt);
		} 
        else if (currentGameState == STATE_LEVEL_SELECT) {
            RouteLevelSelectDraw(menuFont);
        }
        else if (currentGameState == STATE_GAMEPLAY) {
            RouteActiveLevelDraw(vimFont);
            DrawGameplayExitButton(vimFont);
        } 
        else if (currentGameState == STATE_TYPING_GAME) {
            DrawTypingGame(vimFont, introPrompt);
        }
        else if (currentGameState == STATE_GAMEOVER) {
            int boxWidth = 600; int boxHeight = 300;
            int boxX = (SCREENWIDTH - boxWidth) / 2; int boxY = (SCREENHEIGHT - boxHeight) / 2;
            DrawRectangle(boxX - 4, boxY - 4, boxWidth + 8, boxHeight + 8, Fade(COLOR_HUD_BORDER, 0.3f));
            DrawRectangleRounded((Rectangle){(float)boxX, (float)boxY, (float)boxWidth, (float)boxHeight}, 0.1f, 8, COLOR_HUD_GLASS);
            DrawRectangleRoundedLines((Rectangle){(float)boxX, (float)boxY, (float)boxWidth, (float)boxHeight}, 0.1f, 8, COLOR_HUD_BORDER);
            DrawRectangle(boxX, boxY, boxWidth, 4, GREEN);
            DrawRectangle(boxX, boxY + boxHeight - 4, boxWidth, 4, GREEN);
            DrawTextEx(vimFont, "[ SESSION ENDED ]", (Vector2){boxX + 145, boxY + 40}, 36, 2, GREEN);
            DrawLine(boxX + 40, boxY + 90, boxX + boxWidth - 40, boxY + 90, Fade(COLOR_HUD_BORDER, 0.6f));
            DrawTextEx(vimFont, "Muscle memory metrics logged.", (Vector2){boxX + 130, boxY + 110}, 22, 1, Fade(COLOR_TERMINAL_TXT, 0.7f));
            DrawTextEx(vimFont, TextFormat("FINAL SCORE  >>  %d", score), (Vector2){boxX + 170, boxY + 160}, 30, 2, GOLD);
            DrawLine(boxX + 40, boxY + 210, boxX + boxWidth - 40, boxY + 210, Fade(COLOR_HUD_BORDER, 0.6f));
            if((int)(GetTime() * 2) % 2 == 0){
                DrawTextEx(vimFont, "[ press ENTER to return to level select ]", (Vector2){boxX + 100, boxY + 245}, 20, 1, Fade(GREEN, 0.9f));
            }
        }

        EndDrawing();
    }

    UnloadFont(vimFont);
    UnloadFont(introFont);
    UnloadFont(menuFont);
    UnloadFont(introPrompt);
    UnloadTypingGame();
    UnloadSound(key_stroke);

    if (heartTexLoaded) UnloadTexture(heartTex);
    if (popTexLoaded) UnloadTexture(popTex);
    if (bombTexLoaded) UnloadTexture(bombTex);
    if (shipTexLoaded) UnloadTexture(shipTex);

    CloseAudioDevice();
    CloseWindow();
    return 0;
}
