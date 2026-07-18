#include "about_vim.h"
#include "../../common.h"
#include <string.h>
#include <math.h>

extern GameState currentGameState;

static int currentSlide = 0;
#define TOTAL_SLIDES 4

static float slideAlpha = 0.0f;
static float cursorGlow = 0.0f;
static int charsPrinted = 0;
static float textTimer = 0.0f;
#define TYPING_SPEED 0.03f 

static const char* slideHeaders[] = {
    "01  THE VIM PHILOSOPHY",
    "02  THE HOME ROW ADVANTAGE",
    "03  COMPOSABLE COMMANDS",
    "04  SYSTEM IMMORTALITY"
};

static const char* slideBodies[][7] = {
    {
	"Hey, What's up Bro? Welcome to the ULTIMATE WORLD of learning VIM!",
        "Standard editors force you to reach for a mouse or arrow keys.",
	"But with VIM...",
	"You can just throw your mouse and arrow keys away! Efficient, right?"
    },
    {
        "By binding movement to [ h j k l ], you eliminate waste.",
        "Your fingers remain locked onto the core keyboard layout.",
        "No micro-movements to grab a mouse! No shoulder strain, no irritation!",
        "Programming becomes much more efficient!"
    },
    {
        "Vim isn't about memorizing shortcuts; it is actually a grammar system.",
        "Verbs (d=delete, c=change, y=yank) combine with Nouns/Motions.",
        "Command 'diw' deletes inside a word. 'cfa' changes up to character 'a'.",
        "You speak to your machine in structural, logical sentences. Isn't it awesome?!"
    },
    {
        "Vim runs everywhere: raw SSH sessions, embedded units, light clusters.",
        "It weighs a few megabytes only, launches instantly, and outlives frameworks.",
        "And the fact is - Mastering Vim means mastering a lifelong environment toolset.",
        "Press [ENTER] to return to systems selection module vectors."
    }
};

void InitModule0(void) {
    currentSlide = 0;
    slideAlpha = 0.0f;
    cursorGlow = 0.0f;
    charsPrinted = 0;
    textTimer = 0.0f;
}

void UpdateModule0(void) {
    float dt = GetFrameTime();

    if (slideAlpha < 1.0f) {
        slideAlpha += dt * 2.5f;
        if (slideAlpha > 1.0f) slideAlpha = 1.0f;
    }

    cursorGlow += dt * 4.0f;

    textTimer += dt;
    if (textTimer >= TYPING_SPEED) {
        textTimer = 0.0f;
        charsPrinted += 2;
    }

    if (IsKeyPressed(KEY_L) || IsKeyPressed(KEY_SPACE) || IsKeyPressed(KEY_RIGHT)) {
        if (currentSlide < TOTAL_SLIDES - 1) {
            currentSlide++;
            slideAlpha = 0.0f;
            charsPrinted = 0;
        } else {
            currentGameState = STATE_MODULE_SELECT;
        }
    }
    
    if (IsKeyPressed(KEY_H) || IsKeyPressed(KEY_LEFT)) {
        if (currentSlide > 0) {
            currentSlide--;
            slideAlpha = 0.0f;
            charsPrinted = 0;
        }
    }

    if (IsKeyPressed(KEY_ESCAPE) || IsKeyPressed(KEY_ENTER)) {
        currentGameState = STATE_MODULE_SELECT;
    }
}

void DrawModule0(Font vimFont, Font hfont, Font introprompt) {
    DrawRectangleGradientV(0, 0, SCREENWIDTH, 80, Fade(COLOR_HUD_GLASS, 0.85f), Fade(COLOR_HUD_GLASS, 0.0f));
    DrawLineEx((Vector2){0, 60}, (Vector2){SCREENWIDTH, 60}, 1.0f, Fade(COLOR_HUD_BORDER, 0.45f));

    DrawTextEx(hfont, "MODULE 00 - PHILOSOPHY", (Vector2){140, 18}, 40, 0, GOLD);
    DrawTextEx(vimFont, TextFormat("SLIDE %02d/%02d", currentSlide + 1, TOTAL_SLIDES), (Vector2){SCREENWIDTH - 250, 20}, 24, 0, COLOR_GEO_BLUE);

    Vector2 headPos = {LEFTMARGIN, TOPMARGIN};
    DrawTextEx(introprompt, slideHeaders[currentSlide], headPos, 20, 0, Fade(GREEN, slideAlpha));

    int accumulatedChars = 0;
    int currentLineDrawing = 2;

    for (int i = 0; i < 4; i++) {
        const char* fullText = slideBodies[currentSlide][i];
        int lineLen = (int)strlen(fullText);
        
        Vector2 textPos = {LEFTMARGIN, TOPMARGIN + CURSORHEIGHT * (currentLineDrawing + i * 1.5f)};

        if (charsPrinted >= accumulatedChars + lineLen) {
            DrawTextEx(vimFont, fullText, textPos, 24, 0, COLOR_TERMINAL_TXT);
        } 
        else if (charsPrinted > accumulatedChars) {
            int visibleCount = charsPrinted - accumulatedChars;
            char partialBuffer[256] = {0};
            strncpy(partialBuffer, fullText, visibleCount);
            
            DrawTextEx(vimFont, partialBuffer, textPos, 24, 0, COLOR_TERMINAL_TXT);
            
            float charWidthOffset = MeasureTextEx(vimFont, partialBuffer, 24, 0).x;
            float pulse = 0.4f + sinf(cursorGlow) * 0.4f;
            DrawRectangle(textPos.x + charWidthOffset + 2, textPos.y + 2, 12, 20, Fade(GREEN, pulse));
            break; 
        } 
        else {
            break;
        }
        accumulatedChars += lineLen;
    }

    int barY = SCREENHEIGHT - 60;
    int barHeight = 40;
    DrawRectangleRounded((Rectangle){ 40, (float)barY, 340, (float)barHeight }, 0.2f, 4, COLOR_HUD_GLASS);
    DrawRectangleRoundedLines((Rectangle){ 40, (float)barY, 340, (float)barHeight }, 0.2f, 4, COLOR_HUD_BORDER);
    DrawRectangle(45, barY + 5, 8, barHeight - 10, GREEN);
    DrawTextEx(vimFont, "DOCUMENTATION", (Vector2){65, barY + 8}, 22, 1, COLOR_TERMINAL_TXT);

    DrawTextEx(vimFont, "[h]: Prev Slide  |  [l / SPACE]: Next Slide  |  [ESC]: Skip Out", (Vector2){410, barY + 12}, 18, 0, Fade(COLOR_HUD_BORDER, 0.8f));
}
