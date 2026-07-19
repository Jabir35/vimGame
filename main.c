#include "raylib.h"
#include <stdlib.h>
#include <stdio.h>
#include "common.h"
#include "intro/intro.h"
#include "menu.h"
#include "modules/module_select.h"
#include "modules/module0/about_vim.h"
#include "typingGame.h"

#define MATRIX_COLS 256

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
static Rectangle GameplayExitButton(void) { return (Rectangle){ SCREENWIDTH - 190, SCREENHEIGHT - 55, 160, 38 }; }

static void DrawGameplayExitButton(Font font) {
    Rectangle button = GameplayExitButton();
    bool hovered = CheckCollisionPointRec(GetMousePosition(), button);
    DrawRectangleRounded(button, 0.2f, 6, hovered ? Fade(RED, 0.35f) : COLOR_HUD_GLASS);
    DrawRectangleRoundedLines(button, 0.2f, 6, hovered ? RED : COLOR_HUD_BORDER);
    DrawTextEx(font, "EXIT GAME", (Vector2){ button.x + 30, button.y + 8 }, 18, 1, hovered ? WHITE : COLOR_TERMINAL_TXT);
}

// Visual-only feedback: it never consumes input or changes gameplay.
static float scorePraiseTimer = 0.0f;
static unsigned int praiseIndex = 0;
static int scorePraiseAmount = 0;

static void TriggerScorePraise(int amount) {
    scorePraiseTimer = 1.18f;
    scorePraiseAmount = amount;
    praiseIndex++;
}

static void DrawScorePraise(Font font) {
    if (scorePraiseTimer <= 0.0f) return;
    static const char *words[] = { "MARVELOUS!", "EXCELLENT!", "EXTRAORDINARY!", "GREAT!", "SUPER!", "OSTHIR!" };
    const float duration = 1.18f;
    float progress = 1.0f - scorePraiseTimer / duration;
    float enter = sinf(ClampFloat(progress / 0.16f, 0.0f, 1.0f) * PI * 0.5f);
    float exit = progress > 0.74f ? (1.0f - progress) / 0.26f : 1.0f;
    float fade = ClampFloat(enter * exit, 0.0f, 1.0f);
    float punch = 0.58f + enter * 0.42f + sinf(ClampFloat((progress - 0.08f) / 0.36f, 0.0f, 1.0f) * PI * 2.0f) * 0.11f * (1.0f - progress);
    const char *word = words[praiseIndex % 6];
    float centerX = SCREENWIDTH * 0.5f;
    float centerY = SCREENHEIGHT * 0.47f - progress * 34.0f;
    float burst = ClampFloat(progress / 0.42f, 0.0f, 1.0f);
    float ringFade = (1.0f - burst) * fade;

    // The brief glow and expanding rings make a score increase register instantly.
    DrawCircleV((Vector2){centerX, centerY}, 100.0f + burst * 145.0f, Fade(GOLD, 0.075f * ringFade));
    DrawCircleLines((int)centerX, (int)centerY, 54.0f + burst * 175.0f, Fade(GOLD, 0.70f * ringFade));
    DrawCircleLines((int)centerX, (int)centerY, 30.0f + burst * 108.0f, Fade(GREEN, 0.52f * ringFade));

    // A deterministic starburst keeps the effect lively without needing extra assets.
    for (int i = 0; i < 18; i++) {
        float angle = (float)i * (2.0f * PI / 18.0f) + (float)(praiseIndex % 7) * 0.19f;
        float wobble = sinf(progress * 19.0f + i * 1.7f) * 5.0f;
        float start = 76.0f + burst * 15.0f;
        float end = start + 34.0f + burst * (62.0f + (i % 4) * 15.0f);
        Vector2 from = { centerX + cosf(angle) * start, centerY + sinf(angle) * start };
        Vector2 to = { centerX + cosf(angle) * end, centerY + sinf(angle) * (end + wobble) };
        DrawLineEx(from, to, 1.5f + (i % 3), Fade(i % 2 ? GOLD : LIME, 0.62f * ringFade));
    }
    for (int i = 0; i < 12; i++) {
        float angle = (float)i * (2.0f * PI / 12.0f) + (float)(praiseIndex % 5) * 0.31f;
        float travel = 84.0f + burst * (118.0f + (i % 3) * 18.0f);
        float px = centerX + cosf(angle) * travel;
        float py = centerY + sinf(angle) * travel - burst * burst * 32.0f;
        float sparkle = 3.0f + (i % 3) * 1.7f;
        Color color = i % 2 ? GOLD : LIME;
        DrawTriangle((Vector2){px, py - sparkle}, (Vector2){px + sparkle, py}, (Vector2){px, py + sparkle}, Fade(color, 0.85f * ringFade));
        DrawTriangle((Vector2){px, py - sparkle}, (Vector2){px - sparkle, py}, (Vector2){px, py + sparkle}, Fade(color, 0.85f * ringFade));
    }

    float cardWidth = 430.0f * punch;
    float cardHeight = 128.0f * punch;
    Rectangle card = { centerX - cardWidth * 0.5f, centerY - cardHeight * 0.5f, cardWidth, cardHeight };
    DrawRectangleRounded(card, 0.16f, 10, Fade((Color){12, 22, 31, 255}, 0.94f * fade));
    DrawRectangleRoundedLines(card, 0.16f, 10, Fade(GOLD, fade));
    DrawRectangleRoundedLines((Rectangle){card.x + 5.0f, card.y + 5.0f, card.width - 10.0f, card.height - 10.0f}, 0.13f, 10, Fade(GREEN, 0.45f * fade));
    DrawRectangle(card.x + 22.0f * punch, card.y + 20.0f * punch, 5.0f * punch, card.height - 40.0f * punch, Fade(LIME, fade));

    float wordSize = 45.0f * punch;
    float pointsSize = 23.0f * punch;
    Vector2 wordSizePx = MeasureTextEx(font, word, wordSize, 2.0f);
    const char *amountText = TextFormat("+%d POINTS", scorePraiseAmount);
    Vector2 amountSizePx = MeasureTextEx(font, amountText, pointsSize, 1.0f);
    float wordX = centerX - wordSizePx.x * 0.5f + 13.0f * punch;
    float wordY = centerY - 43.0f * punch;
    DrawTextEx(font, word, (Vector2){wordX + 3.0f, wordY + 4.0f}, wordSize, 2.0f, Fade(BLACK, 0.80f * fade));
    DrawTextEx(font, word, (Vector2){wordX, wordY}, wordSize, 2.0f, Fade(GOLD, fade));
    DrawTextEx(font, amountText, (Vector2){centerX - amountSizePx.x * 0.5f + 13.0f * punch, centerY + 17.0f * punch}, pointsSize, 1.0f, Fade(LIME, fade));
}

int main(void) {

    SetConfigFlags(FLAG_WINDOW_HIDDEN | FLAG_WINDOW_RESIZABLE);
    InitWindow(BASE_SCREENWIDTH, BASE_SCREENHEIGHT, "VimGame");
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
    FILE *scoreFile = fopen("highscore_history.txt", "r");
    if (scoreFile) {
        fscanf(scoreFile, "%d", &highScore);
        fclose(scoreFile);
    }

    InitIntroScene();
    ClearWindowState(FLAG_WINDOW_HIDDEN);

    int matrixY[MATRIX_COLS];
    float matrixTimer[MATRIX_COLS];
    for(int i = 0; i < MATRIX_COLS; i++){
        matrixY[i] = rand() % SCREENHEIGHT;
        matrixTimer[i] = (float)(rand() % 100) / 100.0f;
    }

    while (!WindowShouldClose()) {

        // F11 toggles fullscreen; the title-bar maximize control remains available.
        if (IsKeyPressed(KEY_F11)) ToggleFullscreen();

        if (IsKeyPressed(KEY_ESCAPE)) {
            PlaySound(key_stroke);
            if (currentGameState == STATE_GAMEPLAY) {

                currentVimMode = MODE_NORMAL;
            } else {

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
            GameState nextState = UpdateMainMenu();
            if (nextState == STATE_EXIT) {
                break;
            }
            currentGameState = nextState;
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

            if ((IsMouseButtonPressed(MOUSE_BUTTON_LEFT) && CheckCollisionPointRec(GetMousePosition(), GameplayExitButton())) || IsKeyPressed(KEY_TAB)) {
                HandleBackNavigation();
            } else {
                RouteActiveLevelUpdate();
            }
        }
        else if (currentGameState == STATE_SETTINGS || currentGameState == STATE_HIGH_SCORES || currentGameState == STATE_UNDER_CONSTRUCTION) {
            if (currentGameState == STATE_SETTINGS && (IsKeyPressed(KEY_EQUAL) || IsKeyPressed(KEY_KP_ADD))) {
                gameTimeDuration = ClampFloat(gameTimeDuration + 30.0f, 30.0f, 300.0f);
            } else if (currentGameState == STATE_SETTINGS && (IsKeyPressed(KEY_MINUS) || IsKeyPressed(KEY_KP_SUBTRACT))) {
                gameTimeDuration = ClampFloat(gameTimeDuration - 30.0f, 30.0f, 300.0f);
            } else if (IsKeyPressed(KEY_ENTER)) HandleBackNavigation();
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

        /* Visual-only feedback: never consumes input or delays gameplay. */
        static int displayedScore = 0;
        if (currentGameState == STATE_GAMEPLAY) {
            if (score > displayedScore) TriggerScorePraise(score - displayedScore);
            displayedScore = score;
            scorePraiseTimer = fmaxf(0.0f, scorePraiseTimer - GetFrameTime());
        } else {
            displayedScore = score;
            scorePraiseTimer = 0.0f;
        }


        BeginDrawing();
        DrawBackground(GetTime());

        int matrixCols = SCREENWIDTH / 16 + 1;
        if (matrixCols > MATRIX_COLS) matrixCols = MATRIX_COLS;
        for(int i = 0; i < matrixCols; i++){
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
            DrawScorePraise(vimFont);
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
            DrawScorePraise(vimFont);
            DrawGameplayExitButton(vimFont);
        }
        else if (currentGameState == STATE_SETTINGS || currentGameState == STATE_HIGH_SCORES || currentGameState == STATE_UNDER_CONSTRUCTION) {
            const char *title = currentGameState == STATE_SETTINGS ? "SETTINGS" : currentGameState == STATE_HIGH_SCORES ? "HIGH SCORES" : "UNDER CONSTRUCTION";
            const char *message = currentGameState == STATE_SETTINGS ? TextFormat("GAME DURATION: %.0f SECONDS  [+/- TO ADJUST]", gameTimeDuration) : currentGameState == STATE_HIGH_SCORES ? TextFormat("CURRENT HIGH SCORE: %d", highScore) : "This module is being prepared. Please check back soon.";
            Vector2 titleSize = MeasureTextEx(vimFont, title, 42, 2);
            Vector2 messageSize = MeasureTextEx(vimFont, message, 22, 1);
            DrawRectangleRounded((Rectangle){220, 190, 840, 300}, 0.08f, 8, COLOR_HUD_GLASS);
            DrawRectangleRoundedLines((Rectangle){220, 190, 840, 300}, 0.08f, 8, COLOR_HUD_BORDER);
            DrawTextEx(vimFont, title, (Vector2){SCREENWIDTH / 2 - titleSize.x / 2, 250}, 42, 2, GOLD);
            DrawTextEx(vimFont, message, (Vector2){SCREENWIDTH / 2 - messageSize.x / 2, 340}, 22, 1, COLOR_TERMINAL_TXT);
            DrawTextEx(vimFont, "[ENTER/ESC] RETURN TO MENU", (Vector2){440, 425}, 18, 1, GREEN);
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
    scoreFile = fopen("highscore_history.txt", "w");
    if (scoreFile) {
        fprintf(scoreFile, "%d\n", highScore);
        fclose(scoreFile);
    }

    if (heartTexLoaded) UnloadTexture(heartTex);
    if (popTexLoaded) UnloadTexture(popTex);
    if (bombTexLoaded) UnloadTexture(bombTex);
    if (shipTexLoaded) UnloadTexture(shipTex);

    CloseAudioDevice();
    CloseWindow();
    return 0;
}
