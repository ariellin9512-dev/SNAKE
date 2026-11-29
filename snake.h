#ifndef SNAKE_H
#define SNAKE_H

#include <stdbool.h>

#define MAX_SNAKE_LENGTH 256
#define CELL_SIZE 20
#define GRID_W 30
#define GRID_H 30

typedef enum {
    DIR_UP, DIR_DOWN, DIR_LEFT, DIR_RIGHT
} Direction;

typedef struct {
    int x, y;
} Cell;

typedef struct {
    Cell body[MAX_SNAKE_LENGTH];
    int length;
    Direction dir;
    Direction nextDir;
    bool alive;
} Snake;

void SnakeInit(Snake *s);
void SnakeSetDir(Snake *s, Direction d);
void SnakeMove(Snake *s);
void SnakeGrow(Snake *s);
bool SnakeSelfCollide(const Snake *s);
bool SnakeHitWall(const Snake *s);
bool SnakeHeadAt(const Snake *s, int x, int y);

#endif
