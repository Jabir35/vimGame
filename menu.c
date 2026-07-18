// menu.c
#include "menu.h"
#include "common.h"
#include "modules/module_select.h"
#include "typingGame.h"
#include <raylib.h>

#define MENU_OPTIONS_COUNT 5

extern Sound key_stroke;

static const char *menuOptions[MENU_OPTIONS_COUNT] = {
    "[ START ]",
    "[ SETTINGS ]",
    "[ HIGH SCORES ]",
    "[ TYPING GAME ]",
    "[ EXIT ]"
};

static int activeSelection = 0;

void InitMainMenu(void) {
    activeSelection = 0; 
}

GameState UpdateMainMenu(void) {
    if (IsKeyPressed(KEY_K) || IsKeyPressed(KEY_UP)) {
        activeSelection--;
        if (activeSelection < 0) activeSelection = MENU_OPTIONS_COUNT - 1;
    }
    if (IsKeyPressed(KEY_J) || IsKeyPressed(KEY_DOWN)) {
        activeSelection++;
        if (activeSelection >= MENU_OPTIONS_COUNT) activeSelection = 0;
    }

    if (IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_SPACE)) {
	PlaySound(key_stroke);
	while(GetKeyPressed() > 0);
        switch (activeSelection) {
            case 0:{
			InitModuleSelect();
			return STATE_MODULE_SELECT;
		   }
            case 1: return STATE_SETTINGS;
            case 2: return STATE_HIGH_SCORES;
            case 3:
                InitTypingGame();
                return STATE_TYPING_GAME;
            case 4: 
                return STATE_MAIN_MENU; 
        }
    }

    return STATE_MAIN_MENU; 
}

void DrawMainMenu(Font font, Font font1) {
    int startY = SCREENHEIGHT / 2 - 100;
    int spacingY = 60;

    const char *headerText = "MAIN MENU"; 
    Vector2 headerSize = MeasureTextEx(font, headerText, 32.0f, 2.0f);
    DrawTextEx(font, headerText, (Vector2){ (float)((float)SCREENWIDTH/2 - headerSize.x/2), 100.0f }, 32.0f, 2.0f, COLOR_TERMINAL_TXT);

    for (int i = 0; i < MENU_OPTIONS_COUNT; i++) {
        Vector2 textSize = MeasureTextEx(font, menuOptions[i], 28.0f, 2.0f);
        float posX = (float)((float)SCREENWIDTH / 2 - textSize.x / 2);
        float posY = (float)(startY + (i * spacingY));

        if (i == activeSelection) {
            DrawRectangleRec((Rectangle){ posX - 20, posY - 5, textSize.x + 40, 40 }, COLOR_HUD_GLASS);
            DrawRectangleLinesEx((Rectangle){ posX - 20, posY - 5, textSize.x + 40, 40 }, 1.5f, GREEN);

            DrawTextEx(font, menuOptions[i], (Vector2){ posX, posY }, 28.0f, 2.0f, GREEN);
        } else {
            DrawTextEx(font, menuOptions[i], (Vector2){ posX, posY }, 28.0f, 2.0f, Fade(COLOR_TERMINAL_TXT, 0.6f));
        }
    }

    // Interactive Footer Prompt
    const char *footerPrompt = "USE [J/K] OR ARROWS TO NAVIGATE . [ENTER] TO SELECT";
    Vector2 footerSize = MeasureTextEx(font, footerPrompt, 10.0f, 1.0f);
    DrawTextEx(font1, footerPrompt, (Vector2){ (float)((float)SCREENWIDTH/2 - footerSize.x/2 - 120), (float)(SCREENHEIGHT - 80) }, 10.0f, 1.0f, GRAY);
}
