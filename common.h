#ifndef COMMON_H
#define COMMON_H
#include "raylib.h"
#include <math.h>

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
	STATE_TYPING_GAME,
	STATE_UNDER_CONSTRUCTION,
	STATE_EXIT
} GameState;



// Keep the original size as the startup size, while all drawing follows the
// current window dimensions (including a maximized or fullscreen window).
#define BASE_SCREENWIDTH 1280
#define BASE_SCREENHEIGHT 720
#define SCREENWIDTH GetScreenWidth()
#define SCREENHEIGHT GetScreenHeight()
#define TARGETFPS 60




#define COLOR_BG_DARK       (Color){ 13,  16,  23, 255 }
#define COLOR_NEBULA_BLUE   (Color){ 24,  44,  64, 255 }
#define COLOR_NEBULA_PURPLE (Color){ 34,  24,  48, 255 }
#define COLOR_GEO_GOLD      (Color){ 194, 157, 107, 40  }
#define COLOR_GEO_BLUE      (Color){ 74,  122, 150, 45  }
#define COLOR_TERMINAL_TXT  (Color){ 198, 218, 230, 255 }
#define COLOR_HUD_GLASS     (Color){ 20,  28,  38, 180 }
#define COLOR_HUD_BORDER    (Color){ 52,  83,  105, 120 }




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


extern Texture2D heartTex;
extern Texture2D popTex;
extern Texture2D bombTex;
extern Texture2D shipTex;
extern bool heartTexLoaded;
extern bool popTexLoaded;
extern bool bombTexLoaded;
extern bool shipTexLoaded;

static inline float ClampFloat(float value, float minValue, float maxValue) {
    return value < minValue ? minValue : (value > maxValue ? maxValue : value);
}
static inline void DrawAnimatedBomb(Texture2D texture, bool textureLoaded, float x, float y, float clock) {
    float pulse = .5f + .5f * sinf(clock * 7.0f + x * .04f + y * .03f), size = 28.0f + pulse * 4.0f;
    float cx = x + CURSORWIDTH * .5f, cy = y + CURSORHEIGHT * .5f + sinf(clock * 4.0f + x) * 2.0f;
    DrawCircleV((Vector2){cx, cy}, 18.0f + pulse * 8.0f, Fade(RED, .08f + pulse * .08f));
    DrawCircleLines((int)cx, (int)cy, 15.0f + pulse * 3.0f, Fade(ORANGE, .35f + pulse * .35f));
    if (textureLoaded) DrawTexturePro(texture, (Rectangle){0, 0, texture.width, texture.height}, (Rectangle){cx - size / 2, cy - size / 2, size, size}, (Vector2){0}, sinf(clock * 5.0f + x) * 4.0f, WHITE);
    else { DrawCircleV((Vector2){cx, cy}, 10.0f, MAROON); DrawLineEx((Vector2){cx + 4, cy - 8}, (Vector2){cx + 10, cy - 17}, 2, GOLD); DrawCircleV((Vector2){cx + 11, cy - 18}, 2 + pulse * 2, YELLOW); }
}

static inline void DrawPopFeedback(Texture2D texture, bool textureLoaded, Font font, float remaining) {
    float progress = ClampFloat((2.0f - remaining) / 2.0f, 0, 1), punch = 1 + sinf(ClampFloat(progress / .22f, 0, 1) * PI) * .18f;
    float fade = progress < .72f ? 1 : (1 - progress) / .28f, width = 560 * punch, height = 400 * punch, shake = sinf(progress * 80) * (1 - progress) * 10;
    DrawRectangle(0, 0, SCREENWIDTH, SCREENHEIGHT, Fade(RED, .10f * fade));
    DrawCircle(SCREENWIDTH / 2, SCREENHEIGHT / 2, 120 + progress * 220, Fade(ORANGE, .12f * (1 - progress)));
    if (textureLoaded) DrawTexturePro(texture, (Rectangle){0, 0, texture.width, texture.height}, (Rectangle){SCREENWIDTH / 2 - width / 2 + shake, SCREENHEIGHT / 2 - height / 2, width, height}, (Vector2){0}, sinf(progress * 45) * (1 - progress) * 3, Fade(WHITE, fade));
    else { float size = 56 * punch; Vector2 m = MeasureTextEx(font, "HIT!", size, 2); DrawTextEx(font, "HIT!", (Vector2){SCREENWIDTH / 2 - m.x / 2 + shake, SCREENHEIGHT / 2 - m.y / 2}, size, 2, Fade(RED, fade)); }
}

static inline void DrawTargetSuccess(Font font, float x, float y, float remaining) {
    float progress = ClampFloat((.55f - remaining) / .55f, 0, 1), alpha = 1 - progress, cx = x + CURSORWIDTH / 2, cy = y + CURSORHEIGHT / 2;
    DrawCircleLines((int)cx, (int)cy, 8 + progress * 32, Fade(LIME, alpha)); DrawCircleV((Vector2){cx, cy}, 7 + progress * 10, Fade(GREEN, alpha * .4f));
    if (progress < .7f) DrawTextEx(font, "+", (Vector2){x + 3, y - 18 - progress * 18}, 24, 1, Fade(LIME, alpha));
}

#endif
