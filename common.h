#ifndef COMMON_H
#define COMMON_H
#include "raylib.h"

typedef enum {
    MODE_NORMAL,
    MODE_INSERT
} vimMode;

typedef enum {
	STATE_INTRO,
	STATE_PROFILE,
	STATE_MAIN_MENU,
	STATE_SETTINGS,
	STATE_HIGH_SCORES,
	STATE_MODULE_SELECT,
	STATE_LEVEL_SELECT,
	STATE_GAMEPLAY,
	STATE_GAMEOVER,
	STATE_MODULE0,
	STATE_TYPING_GAME
} GameState;

// Screen Features

#define SCREENWIDTH 1280
#define SCREENHEIGHT 720
#define TARGETFPS 60


// Color definitions

#define COLOR_BG_DARK       (Color){ 13,  16,  23, 255 }
#define COLOR_NEBULA_BLUE   (Color){ 24,  44,  64, 255 }
#define COLOR_NEBULA_PURPLE (Color){ 34,  24,  48, 255 }
#define COLOR_GEO_GOLD      (Color){ 194, 157, 107, 40  }
#define COLOR_GEO_BLUE      (Color){ 74,  122, 150, 45  }
#define COLOR_TERMINAL_TXT  (Color){ 198, 218, 230, 255 }
#define COLOR_HUD_GLASS     (Color){ 20,  28,  38, 180 }
#define COLOR_HUD_BORDER    (Color){ 52,  83,  105, 120 }


//Cursor and Margin

#define CURSORWIDTH 16
#define CURSORHEIGHT 32
#define TOPMARGIN 120
#define LEFTMARGIN 140

#define MAX_MODULES 8
#define MAX_LEVEL 5

typedef struct{
	char name[32];
	int age;
	int highestUnlockedModule;
	int highestUnlockedLevel;
} PlayerProfile;

extern GameState currentGameState;
extern int selectedModule;
extern int selectedLevel;
extern PlayerProfile currentPlayer;
extern float gameTimeDuration;

// Global Texture Assets
extern Texture2D heartTex;
extern Texture2D popTex;
extern Texture2D bombTex;
extern Texture2D shipTex;
extern bool heartTexLoaded;
extern bool popTexLoaded;
extern bool bombTexLoaded;
extern bool shipTexLoaded;

#endif
