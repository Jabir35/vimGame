#include "intro.h"
#include "../common.h"
#include <raylib.h>
#include <stdbool.h>
#include <math.h>

static float titleAlpha = 0.0f;
static float promptTimer = 0.0f;
static bool fadeComplete = false;

void InitIntroScene(void){
	titleAlpha = 0.0f;
	promptTimer = 0.0f;
	fadeComplete = false;
}

GameState UpdateIntroScene(float deltaTime){
	if(!fadeComplete){
		titleAlpha += deltaTime * 0.25f;
		if(titleAlpha >= 1.0f){
			titleAlpha = 1.0f;
			fadeComplete = true;
		}
	} else{
		promptTimer += deltaTime * 4.0f;

	}

	return STATE_INTRO;

}

void DrawIntroScene(Font font1, Font font2){
	int centerX = SCREENWIDTH/2;
	int centerY = SCREENHEIGHT/2;

	const char *titleMain = "VIM GAME";
	const char *promptText = "Press any key to proceed";

	Vector2 sizeMain = MeasureTextEx(font1, titleMain, 150.0f, 1.0f);
	Vector2 sizePrompt = MeasureTextEx(font2, promptText, 10.0f, 1.0f);

	DrawTextEx(
		font1,
		titleMain,
		(Vector2){(float)centerX - sizeMain.x/2, (float) centerY - 100.0f},
		150.0f,
		1.0f,
		Fade(WHITE, titleAlpha * 0.6f)
	);

	if(fadeComplete){

		float promptAlpha = 0.6f + sinf(promptTimer) * 0.4f;

		DrawRectangle((float)centerX - sizePrompt.x/2.0f - 10 + 275, (float)SCREENHEIGHT - 128 , 12 , 20, Fade(WHITE, promptAlpha));

		DrawTextEx(
			font2,
			promptText,
			(Vector2){(float) centerX - sizePrompt.x/2.0f - 10, (float) SCREENHEIGHT - 120},
			10.0f,
			1.0f,
			WHITE
		);
	}
}
