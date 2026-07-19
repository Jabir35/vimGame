#include "level_select.h"
#include "../../common.h"
extern GameState currentGameState; extern int selectedLevel;
static int cursor;
static const char *names[]={"DRILL 01: Word Forward (w)","DRILL 02: Word Backward (b) + Static Hazards","DRILL 03: Word End (e) + Dynamic Hazards","DRILL 04: Motion Circuit (w, b, e) + Combined Hazards"};
void InitModule3LevelSelect(void){cursor=0;}
void UpdateModule3LevelSelect(void){if(IsKeyPressed(KEY_K)||IsKeyPressed(KEY_UP))cursor=(cursor+3)%4;else if(IsKeyPressed(KEY_J)||IsKeyPressed(KEY_DOWN))cursor=(cursor+1)%4;if(IsKeyPressed(KEY_ESCAPE))currentGameState=STATE_MODULE_SELECT;if(IsKeyPressed(KEY_ENTER)){selectedLevel=cursor;extern void RouteActiveLevelInit(void);RouteActiveLevelInit();currentGameState=STATE_GAMEPLAY;}}
void DrawModule3LevelSelect(Font a,Font b){DrawTextEx(a,"== MODULE 3: WORD MOTION DRILLS ==",(Vector2){80,80},32,2,GOLD);for(int i=0;i<4;i++){float y=180+i*60;DrawTextEx(b,TextFormat("%s %s",i==cursor?">>":"  ",names[i]),(Vector2){100,y},20,1,i==cursor?GREEN:COLOR_TERMINAL_TXT);}DrawTextEx(b,"[j/k]: Navigate | [ENTER]: Deploy | [ESC]: Back",(Vector2){80,SCREENHEIGHT-60},16,1,COLOR_HUD_BORDER);}
