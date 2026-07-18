#include "raylib.h"
#include "common.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

// ==========================================
// CONSTANTS & CONFIGURATIONS
// ==========================================
#define SCREEN_WIDTH SCREENWIDTH
#define SCREEN_HEIGHT SCREENHEIGHT
#define MAX_BALLOONS 10
#define SCORE_FILE "highscore_history.txt"
#define POP_THRESHOLD 120 

// ==========================================
// CUSTOM STRUCTURES
// ==========================================
typedef struct Balloon {
    Vector2 position;
    float speed;
    char targetChar;
    bool active;
    Color baseColor;
    Color shadowColor;
    float radiusX;
    float radiusY;
} Balloon;

typedef struct ScoreHistory {
    int presentScore;
    int previousHighScore;
    int currentHighScore;
} ScoreHistory;

// ==========================================
// GLOBAL STATE
// ==========================================
static Balloon balloons[MAX_BALLOONS];
static ScoreHistory gameScore = { 0, 0, 0 };
static int playerLives = 3;
static int consecutiveMisses = 0;
static bool gameOver = false;
static float environmentScroll = 0.0f; 
static float globalSpeedMultiplier = 1.0f;
static Font typingFont = { 0 };
static bool gamePaused = false;
static bool typingGameExitRequested = false;

// Font customization parameters
static int customFontSize = 34;      // Scalable font size (Adjustable via UP/DOWN keys)
static bool isFontBoldStyle = true;  // Toggle style mode (Toggle via F key)

// ==========================================
// FUNCTION DECLARATIONS
// ==========================================
void InitLevel4(void);
void UpdateLevel4(void);
void DrawLevel4(void);
void UnloadLevel4(void);

static void LoadHighScoreHistory(void);
static void SaveHighScoreHistory(void);
static void SpawnBalloon(int index);
static char GetRandomAlphanumericChar(void);
static void DrawScenicBackground(void);
static void DrawVimText(const char *text, float x, float y, float size, Color color);
static float MeasureVimText(const char *text, float size);
static Rectangle PauseButton(void);
static Rectangle ExitButton(void);

// ==========================================
// FUNCTION IMPLEMENTATIONS
// ==========================================

static char GetRandomAlphanumericChar(void) {
    int dynamicChoice = GetRandomValue(0, 1); 
    if (dynamicChoice == 0) return (char)GetRandomValue('A', 'Z');
    return (char)GetRandomValue('0', '9');
}

static void DrawVimText(const char *text, float x, float y, float size, Color color) {
    DrawTextEx(typingFont, text, (Vector2){ x, y }, size, 1.0f, color);
}

static float MeasureVimText(const char *text, float size) {
    return MeasureTextEx(typingFont, text, size, 1.0f).x;
}

static Rectangle PauseButton(void) {
    return (Rectangle){ SCREEN_WIDTH / 2.0f - 220.0f, 66.0f, 210.0f, 38.0f };
}

static Rectangle ExitButton(void) {
    return (Rectangle){ SCREEN_WIDTH / 2.0f + 10.0f, 66.0f, 210.0f, 38.0f };
}

static void LoadHighScoreHistory(void) {
    FILE *file = fopen(SCORE_FILE, "r");
    if (file == NULL) {
        gameScore.previousHighScore = 0;
        gameScore.currentHighScore = 0;
        return;
    }
    if (fscanf(file, "%d", &gameScore.currentHighScore) != 1) {
        gameScore.currentHighScore = 0;
    }
    gameScore.previousHighScore = gameScore.currentHighScore;
    fclose(file);
}

static void SaveHighScoreHistory(void) {
    FILE *file = fopen(SCORE_FILE, "w");
    if (file != NULL) {
        fprintf(file, "%d", gameScore.currentHighScore);
        fclose(file);
    }
}

static void SpawnBalloon(int index) {
    balloons[index].position.x = (float)GetRandomValue(60, SCREEN_WIDTH - 60);
    balloons[index].position.y = (float)(SCREEN_HEIGHT + GetRandomValue(20, 180)); 
    balloons[index].speed = (float)GetRandomValue(60, 110) / 100.0f; 
    balloons[index].targetChar = GetRandomAlphanumericChar();
    
    // Dynamically size balloon boundary scale structure around custom font configuration
    balloons[index].radiusX = (float)customFontSize * 0.88f; 
    balloons[index].radiusY = (float)customFontSize * 1.12f; 
    balloons[index].active = true;

    int paletteStyle = GetRandomValue(0, 2);
    if (paletteStyle == 0) {
        balloons[index].baseColor = (Color){ 230, 70, 70, 255 };      
        balloons[index].shadowColor = (Color){ 140, 30, 30, 255 };
    } else if (paletteStyle == 1) {
        balloons[index].baseColor = (Color){ 60, 130, 220, 255 };      
        balloons[index].shadowColor = (Color){ 30, 65, 120, 255 };
    } else {
        balloons[index].baseColor = (Color){ 245, 170, 50, 255 };     
        balloons[index].shadowColor = (Color){ 140, 95, 20, 255 };
    }
}

void InitLevel4(void) {
    srand((unsigned int)time(NULL));
    LoadHighScoreHistory();
    
    playerLives = 3;
    consecutiveMisses = 0;
    gameScore.presentScore = 0;
    globalSpeedMultiplier = 1.0f;
    environmentScroll = 0.0f;
    gameOver = false;
    gamePaused = false;
    typingGameExitRequested = false;

    for (int i = 0; i < MAX_BALLOONS; i++) {
        SpawnBalloon(i);
        balloons[i].position.y += i * 65; 
    }
}

void UpdateLevel4(void) {
    Vector2 mousePosition = GetMousePosition();

    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) && CheckCollisionPointRec(mousePosition, ExitButton())) {
        typingGameExitRequested = true;
        return;
    }

    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) && CheckCollisionPointRec(mousePosition, PauseButton())) {
        gamePaused = !gamePaused;
    }

    if (gamePaused) return;

    if (gameOver) {
        if (IsKeyPressed(KEY_R)) {
            InitLevel4(); 
        }
        return;
    }

    environmentScroll += 0.5f;

    // --- REAL-TIME CUSTOM FONT CONFIGURATION OPTIONS ---
    if (IsKeyPressed(KEY_UP)) {
        if (customFontSize < 50) {
            customFontSize += 4;
            for (int i = 0; i < MAX_BALLOONS; i++) {
                balloons[i].radiusX = (float)customFontSize * 0.88f;
                balloons[i].radiusY = (float)customFontSize * 1.12f;
            }
        }
    }
    if (IsKeyPressed(KEY_DOWN)) {
        if (customFontSize > 22) {
            customFontSize -= 4;
            for (int i = 0; i < MAX_BALLOONS; i++) {
                balloons[i].radiusX = (float)customFontSize * 0.88f;
                balloons[i].radiusY = (float)customFontSize * 1.12f;
            }
        }
    }
    if (IsKeyPressed(KEY_F)) {
        isFontBoldStyle = !isFontBoldStyle;
    }

    // Direct hardware scan key loops
    int rawKeyCode = GetKeyPressed();
    while (rawKeyCode > 0) {
        char processedInputChar = '\0';

        if (rawKeyCode >= KEY_A && rawKeyCode <= KEY_Z) {
            processedInputChar = 'A' + (rawKeyCode - KEY_A);
        } else if (rawKeyCode >= KEY_ZERO && rawKeyCode <= KEY_NINE) {
            processedInputChar = '0' + (rawKeyCode - KEY_ZERO);
        }

        if (processedInputChar != '\0') {
            bool targetDemolished = false;
            int prioritizedIndex = -1;
            float lowestBalloonY = 0.0f; 

            for (int i = 0; i < MAX_BALLOONS; i++) {
                if (balloons[i].active && balloons[i].targetChar == processedInputChar && balloons[i].position.y >= POP_THRESHOLD) {
                    if (balloons[i].position.y > lowestBalloonY) {
                        lowestBalloonY = balloons[i].position.y;
                        prioritizedIndex = i;
                    }
                }
            }

            if (prioritizedIndex != -1) {
                balloons[prioritizedIndex].active = false;
                gameScore.presentScore += 5;
                consecutiveMisses = 0; 
                targetDemolished = true;
                globalSpeedMultiplier += 0.01f; 
                
                if (gameScore.presentScore > gameScore.currentHighScore) {
                    gameScore.currentHighScore = gameScore.presentScore;
                }
                SpawnBalloon(prioritizedIndex);
            }

            if (!targetDemolished) {
                consecutiveMisses++;
                if (consecutiveMisses >= 10) {
                    playerLives--;
                    consecutiveMisses = 0; 
                    if (playerLives <= 0) {
                        gameOver = true;
                        SaveHighScoreHistory();
                    }
                }
            }
        }
        rawKeyCode = GetKeyPressed(); 
    }

    for (int i = 0; i < MAX_BALLOONS; i++) {
        if (balloons[i].active) {
            balloons[i].position.y -= (balloons[i].speed * globalSpeedMultiplier); 

            if (balloons[i].position.y < SCREEN_HEIGHT * 0.4f) {
                balloons[i].radiusX -= 0.005f;
                balloons[i].radiusY -= 0.008f;
            }

            if (balloons[i].position.y < -balloons[i].radiusY || balloons[i].radiusX < 8.0f) {
                consecutiveMisses++;
                if (consecutiveMisses >= 10) {
                    playerLives--;
                    consecutiveMisses = 0;
                    if (playerLives <= 0) {
                        gameOver = true;
                        SaveHighScoreHistory();
                    }
                }
                SpawnBalloon(i); 
            }
        }
    }
}

static void DrawScenicBackground(void) {
    // Beautiful Sky Gradient
    DrawRectangleGradientV(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, (Color){ 102, 165, 232, 255 }, (Color){ 204, 227, 247, 255 });

    // Distant Back Green Hills
    for (int i = 0; i < 6; i++) {
        float hillX = (float)(i * 250) - fmodf(environmentScroll * 0.2f, 250.0f);
        DrawCircleSector((Vector2){ hillX + 100, 630 }, 220, 180, 360, 24, (Color){ 114, 159, 115, 255 });
    }

    // Near Green Hills Layer
    for (int i = 0; i < 7; i++) {
        float hillX = (float)(i * 200) - fmodf(environmentScroll * 0.5f, 200.0f);
        DrawCircleSector((Vector2){ hillX + 80, 660 }, 140, 180, 360, 24, (Color){ 86, 138, 87, 255 });
    }

    // Moving Blue River Base
    DrawRectangle(0, 650, SCREEN_WIDTH, 70, (Color){ 65, 125, 190, 255 });
    for (int i = 0; i < 3; i++) {
        float waveX = fmodf(environmentScroll + (i * 300), 900.0f) - 100.0f;
        DrawLineEx((Vector2){ waveX, 670.0f + (i * 10) }, (Vector2){ waveX + 120.0f, 670.0f + (i * 10) }, 3.0f, (Color){ 100, 160, 220, 255 });
    }

    // Pine Trees on Riverbanks
    for (int i = 0; i < 8; i++) {
        int treeX = i * 180 + 40;
        DrawRectangle(treeX - 4, 615, 8, 40, (Color){ 105, 75, 55, 255 });
        DrawTriangle((Vector2){ (float)treeX, 570 }, (Vector2){ (float)(treeX - 20), 600 }, (Vector2){ (float)(treeX + 20), 600 }, (Color){ 46, 100, 50, 255 });
        DrawTriangle((Vector2){ (float)treeX, 585 }, (Vector2){ (float)(treeX - 16), 615 }, (Vector2){ (float)(treeX + 16), 615 }, (Color){ 52, 115, 57, 255 });
    }
}

void DrawLevel4(void) {
    ClearBackground(RAYWHITE);

    DrawScenicBackground();

    // Red Lockout threshold boundary line
    DrawLineEx((Vector2){0, POP_THRESHOLD}, (Vector2){SCREEN_WIDTH, POP_THRESHOLD}, 2.0f, Fade(RED, 0.6f));
    DrawVimText("LOCKOUT BOUNDARY", SCREEN_WIDTH - 190, POP_THRESHOLD + 6, 16, Fade(RED, 0.8f));

    if (!gameOver) {
        for (int i = 0; i < MAX_BALLOONS; i++) {
            if (balloons[i].active) {
                Vector2 pos = balloons[i].position;
                float rx = balloons[i].radiusX;
                float ry = balloons[i].radiusY;

                // Balloon String
                DrawLineEx((Vector2){pos.x, pos.y + ry}, (Vector2){pos.x + (float)sin(pos.y * 0.05f) * 4, pos.y + ry + 28}, 1.2f, (Color){ 80, 80, 90, 180 });

                // Volumetric Balloon Shading
                DrawEllipse((int)pos.x, (int)pos.y, rx, ry, balloons[i].shadowColor);
                DrawEllipse((int)pos.x - 2, (int)pos.y - 2, rx - 2, ry - 2, balloons[i].baseColor);
                DrawEllipse((int)(pos.x - rx * 0.3f), (int)(pos.y - ry * 0.4f), rx * 0.25f, ry * 0.2f, (Color){ 255, 255, 255, 140 });
                DrawTriangle((Vector2){pos.x, pos.y + ry - 2}, (Vector2){pos.x - 4, pos.y + ry + 4}, (Vector2){pos.x + 4, pos.y + ry + 4}, balloons[i].shadowColor);

                // --- KEYBOARD KEYCAP STYLE VARIABLE FONT DRAWING ---
                char charStr[2] = { balloons[i].targetChar, '\0' };
                int textWidth = (int)MeasureVimText(charStr, (float)customFontSize);
                
                int posX = (int)(pos.x - (textWidth / 2.0f));
                int posY = (int)(pos.y - (customFontSize / 2.0f));

                if (isFontBoldStyle) {
                    // Render custom 8-Way Pixel Bold Contrast Stencil
                    DrawVimText(charStr, posX - 2, posY,     customFontSize, BLACK);
                    DrawVimText(charStr, posX + 2, posY,     customFontSize, BLACK);
                    DrawVimText(charStr, posX,     posY - 2, customFontSize, BLACK);
                    DrawVimText(charStr, posX,     posY + 2, customFontSize, BLACK);
                    DrawVimText(charStr, posX - 1, posY - 1, customFontSize, BLACK);
                    DrawVimText(charStr, posX + 1, posY - 1, customFontSize, BLACK);
                    DrawVimText(charStr, posX - 1, posY + 1, customFontSize, BLACK);
                    DrawVimText(charStr, posX + 1, posY + 1, customFontSize, BLACK);
                } else {
                    // Simple drop shadow for regular clean flat mode
                    DrawVimText(charStr, posX + 2, posY + 2, customFontSize, Fade(BLACK, 0.4f));
                }

                // Crisp Core Text Matrix Overlay
                DrawVimText(charStr, posX, posY, customFontSize, WHITE);
            }
        }
    }

    // HUD Panel Safely Positioned Above Threshold (Top-Left)
    DrawRectangle(10, 8, 330, 104, Fade(BLACK, 0.75f));
    DrawRectangleLines(10, 8, 330, 104, (Color){ 255, 255, 255, 80 });

    DrawVimText(TextFormat("SCORE: %04d", gameScore.presentScore), 20, 14, 24, (Color){ 255, 215, 0, 255 });
    DrawVimText(TextFormat("SPEED: %.2fx", globalSpeedMultiplier), 210, 18, 16, LIGHTGRAY);
    
    DrawVimText("LIVES:", 20, 46, 16, WHITE);
    for(int l = 0; l < 3; l++) {
        Color barColor = (l < playerLives) ? ((playerLives == 1) ? RED : (Color){ 50, 205, 50, 255 }) : DARKGRAY;
        DrawRectangle(75 + (l * 24), 44, 18, 10, barColor);
    }
    
    DrawVimText(TextFormat("FAULT RISK SYSTEM: %d / 10 STRIKES", consecutiveMisses), 20, 70, 15, (consecutiveMisses > 6) ? ORANGE : LIGHTGRAY);
    DrawVimText(TextFormat("RECORD: %d", gameScore.currentHighScore), 20, 91, 15, (Color){ 175, 220, 255, 255 });

    // Custom Font Customization Configuration Dashboard (Top-Right)
    DrawRectangle(SCREEN_WIDTH - 240, 8, 230, 94, Fade(BLACK, 0.75f));
    DrawRectangleLines(SCREEN_WIDTH - 240, 8, 230, 94, (Color){ 255, 255, 255, 80 });
    DrawVimText(TextFormat("FONT SIZE: %d px [UP/DN]", customFontSize), SCREEN_WIDTH - 230, 14, 15, GREEN);
    DrawVimText(TextFormat("FONT TYPE: %s [F]", isFontBoldStyle ? "HEAVY BOLD" : "CLASSIC FLAT"), SCREEN_WIDTH - 230, 38, 15, YELLOW);
    DrawVimText("MOUSE CONTROLS", SCREEN_WIDTH - 230, 66, 15, LIGHTGRAY);

    Rectangle pauseButton = PauseButton();
    Rectangle exitButton = ExitButton();
    bool pauseHovered = CheckCollisionPointRec(GetMousePosition(), pauseButton);
    bool exitHovered = CheckCollisionPointRec(GetMousePosition(), exitButton);
    DrawRectangleRounded(pauseButton, 0.2f, 6, pauseHovered ? Fade(GREEN, 0.55f) : Fade(GREEN, 0.30f));
    DrawRectangleRoundedLines(pauseButton, 0.2f, 6, GREEN);
    DrawVimText(gamePaused ? "RESUME GAME" : "PAUSE GAME", pauseButton.x + 48, pauseButton.y + 10, 17, RAYWHITE);
    DrawRectangleRounded(exitButton, 0.2f, 6, exitHovered ? Fade(RED, 0.55f) : Fade(RED, 0.30f));
    DrawRectangleRoundedLines(exitButton, 0.2f, 6, RED);
    DrawVimText("EXIT GAME", exitButton.x + 65, exitButton.y + 10, 17, RAYWHITE);

    if (gamePaused) {
        const char *pausedText = "[ GAME PAUSED ]";
        float pausedWidth = MeasureVimText(pausedText, 42);
        DrawRectangle(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, Fade(BLACK, 0.48f));
        DrawVimText(pausedText, (SCREEN_WIDTH - pausedWidth) / 2.0f, SCREEN_HEIGHT / 2.0f - 36, 42, GOLD);
        DrawVimText("Click RESUME GAME to continue or EXIT GAME to leave", SCREEN_WIDTH / 2.0f - 275, SCREEN_HEIGHT / 2.0f + 24, 20, RAYWHITE);
    }

    if (gameOver) {
        DrawRectangle(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, Fade(BLACK, 0.85f));
        
        int mainTitleWidth = (int)MeasureVimText("CRITICAL ANNIHILATION DETECTED", 28);
        DrawVimText("CRITICAL ANNIHILATION DETECTED", SCREEN_WIDTH / 2 - mainTitleWidth / 2, SCREEN_HEIGHT / 2 - 50, 28, (Color){ 220, 60, 60, 255 });
        
        int finalScoreWidth = (int)MeasureVimText(TextFormat("Final Evaluation Score: %d Points", gameScore.presentScore), 18);
        DrawVimText(TextFormat("Final Evaluation Score: %d Points", gameScore.presentScore), SCREEN_WIDTH / 2 - finalScoreWidth / 2, SCREEN_HEIGHT / 2 + 5, 18, WHITE);
        
        int promptTextWidth = (int)MeasureVimText("Press [R] to Reset Processing System Module", 16);
        DrawVimText("Press [R] to Reset Processing System Module", SCREEN_WIDTH / 2 - promptTextWidth / 2, SCREEN_HEIGHT / 2 + 65, 16, LIGHTGRAY);
    }

}

void UnloadLevel4(void) {
    SaveHighScoreHistory();
}

// The main application owns the window and frame loop. These wrappers expose
// this existing game to the menu state without creating a second window.
void InitTypingGame(void) {
    InitLevel4();
}

void UpdateTypingGame(void) {
    UpdateLevel4();
}

void DrawTypingGame(Font font, Font font1) {
    typingFont = font;
    (void)font1;
    DrawLevel4();
}

bool IsTypingGameExitRequested(void) {
    return typingGameExitRequested;
}

void UnloadTypingGame(void) {
    UnloadLevel4();
}
