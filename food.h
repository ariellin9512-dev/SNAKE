#ifndef FOOD_H
#define FOOD_H

#include "snake.h"
#include <stdbool.h>

typedef enum {
    FOOD_NORMAL,
    FOOD_SPEED,
    FOOD_SLOW
} FoodType;

typedef struct {
    int x, y;
    bool active;
    FoodType type;
} Food;

void FoodSpawn(Food *f, const Snake *s, FoodType type);
void FoodSpawnRandom(Food *f, const Snake *s);

#endif