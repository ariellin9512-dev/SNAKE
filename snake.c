#include "snake.h"
#include <string.h>

void SnakeInit(Snake *s) {
    s->length = 3;
    s->dir = DIR_RIGHT;
    s->nextDir = DIR_RIGHT;
    s->alive = true;
    s->body[0] = (Cell){GRID_W / 2,     GRID_H / 2};
    s->body[1] = (Cell){GRID_W / 2 - 1, GRID_H / 2};
    s->body[2] = (Cell){GRID_W / 2 - 2, GRID_H / 2};
}

void SnakeSetDir(Snake *s, Direction d) {
    if (d == DIR_UP    && s->dir == DIR_DOWN)  return;
    if (d == DIR_DOWN  && s->dir == DIR_UP)    return;
    if (d == DIR_LEFT  && s->dir == DIR_RIGHT) return;
    if (d == DIR_RIGHT && s->dir == DIR_LEFT)  return;
    s->nextDir = d;
}

void SnakeMove(Snake *s) {
    s->dir = s->nextDir;
    for (int i = s->length - 1; i > 0; i--)
        s->body[i] = s->body[i - 1];
    switch (s->dir) {
        case DIR_UP:    s->body[0].y--; break;
        case DIR_DOWN:  s->body[0].y++; break;
        case DIR_LEFT:  s->body[0].x--; break;
        case DIR_RIGHT: s->body[0].x++; break;
    }
}

void SnakeGrow(Snake *s) {
    if (s->length < MAX_SNAKE_LENGTH) {
        s->body[s->length] = s->body[s->length - 1];
        s->length++;
    }
}

bool SnakeSelfCollide(const Snake *s) {
    for (int i = 1; i < s->length; i++) {
        if (s->body[0].x == s->body[i].x &&
            s->body[0].y == s->body[i].y)
            return true;
    }
    return false;
}

bool SnakeHitWall(const Snake *s) {
    return s->body[0].x < 0 || s->body[0].x >= GRID_W ||
           s->body[0].y < 0 || s->body[0].y >= GRID_H;
}

bool SnakeHeadAt(const Snake *s, int x, int y) {
    return s->body[0].x == x && s->body[0].y == y;
}