#ifndef GAME_RESULT_H
#define GAME_RESULT_H

#include <mex.h>

#include "../Files.h"

typedef enum GameResult_Result {
  GameResult_Result_EMPTY,
  GameResult_Result_WIN,
  GameResult_Result_LOSS
} GameResult_Result;

typedef struct GameResult_State {
  u8 is_visible;
} GameResult_State;

typedef struct GameResult {
  GOBJ* gobj;
  JOBJ* root_jobj;
  GameResult_State state;
} GameResult;

GameResult* GameResult_Init(GUI_GameSetup* gui);
void GameResult_Free(GameResult* gr);

void GameResult_SetResult(GameResult* gr, GameResult_Result res);
void GameResult_SetPos(GameResult* gr, Vec3 p);

#endif