#ifndef GAME_H
#define GAME_H

#include "snake.h"
#include "food.h"

typedef enum {
    STATE_START,
    STATE_PLAYING,
    STATE_GAMEOVER
} GameState;

typedef struct {
    Snake snake;
    Food food;
    Food specialFood;
    GameState state;
    int score;
    float moveTimer;
    float moveInterval;
    int specialFoodTimer;
} Game;

void GameInit(Game *g);
void GameUpdate(Game *g);
void GameDraw(const Game *g);

#endif