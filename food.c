#include "food.h"
#include <stdlib.h>

static bool OnSnake(const Snake *s, int x, int y) {
    for (int i = 0; i < s->length; i++)
        if (s->body[i].x == x && s->body[i].y == y)
            return true;
    return false;
}

void FoodSpawn(Food *f, const Snake *s, FoodType type) {
    int x, y;
    do {
        x = rand() % GRID_W;
        y = rand() % GRID_H;
    } while (OnSnake(s, x, y));

    f->x = x;
    f->y = y;
    f->active = true;
    f->type = type;
}

void FoodSpawnRandom(Food *f, const Snake *s) {
    int r = rand() % 100;
    FoodType type;
    if (r < 70)      type = FOOD_NORMAL;
    else if (r < 85) type = FOOD_SPEED;
    else             type = FOOD_SLOW;

    FoodSpawn(f, s, type);
}