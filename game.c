#include "game.h"
#include "raylib.h"
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

#define BASE_INTERVAL   0.15f
#define SPEED_INTERVAL  0.08f
#define SLOW_INTERVAL   0.25f
#define SPECIAL_EVERY   5

void GameInit(Game *g) {
    srand((unsigned)time(NULL));
    SnakeInit(&g->snake);
    FoodSpawn(&g->food, &g->snake, FOOD_NORMAL);
    g->specialFood.active = false;
    g->state = STATE_START;
    g->score = 0;
    g->moveTimer = 0.0f;
    g->moveInterval = BASE_INTERVAL;
    g->specialFoodTimer = 0;
}

void GameUpdate(Game *g) {
    if (g->state == STATE_START) {
        if (IsKeyPressed(KEY_ENTER)) g->state = STATE_PLAYING;
        return;
    }
    if (g->state == STATE_GAMEOVER) {
        if (IsKeyPressed(KEY_ENTER)) GameInit(g);
        return;
    }

    if (IsKeyPressed(KEY_UP)    || IsKeyPressed(KEY_W)) SnakeSetDir(&g->snake, DIR_UP);
    if (IsKeyPressed(KEY_DOWN)  || IsKeyPressed(KEY_S)) SnakeSetDir(&g->snake, DIR_DOWN);
    if (IsKeyPressed(KEY_LEFT)  || IsKeyPressed(KEY_A)) SnakeSetDir(&g->snake, DIR_LEFT);
    if (IsKeyPressed(KEY_RIGHT) || IsKeyPressed(KEY_D)) SnakeSetDir(&g->snake, DIR_RIGHT);

    g->moveTimer += GetFrameTime();
    if (g->moveTimer < g->moveInterval) return;
    g->moveTimer = 0.0f;

    SnakeMove(&g->snake);

    if (SnakeHitWall(&g->snake) || SnakeSelfCollide(&g->snake)) {
        g->state = STATE_GAMEOVER;
        return;
    }

    if (SnakeHeadAt(&g->snake, g->food.x, g->food.y)) {
        SnakeGrow(&g->snake);
        g->score++;
        g->specialFoodTimer++;
        g->moveInterval = BASE_INTERVAL;
        FoodSpawn(&g->food, &g->snake, FOOD_NORMAL);

        if (g->specialFoodTimer >= SPECIAL_EVERY) {
            g->specialFoodTimer = 0;
            FoodSpawnRandom(&g->specialFood, &g->snake);
        }
    }

    if (g->specialFood.active &&
        SnakeHeadAt(&g->snake, g->specialFood.x, g->specialFood.y)) {
        SnakeGrow(&g->snake);
        g->score += 3;
        g->specialFood.active = false;

        if (g->specialFood.type == FOOD_SPEED)
            g->moveInterval = SPEED_INTERVAL;
        else if (g->specialFood.type == FOOD_SLOW)
            g->moveInterval = SLOW_INTERVAL;
    }
}

static Color FoodColor(FoodType type) {
    switch (type) {
        case FOOD_NORMAL: return GREEN;
        case FOOD_SPEED:  return RED;
        case FOOD_SLOW:   return BLUE;
        default:          return GREEN;
    }
}

void GameDraw(const Game *g) {
    BeginDrawing();
    ClearBackground((Color){30, 30, 30, 255});

    if (g->state == STATE_START) {
        DrawText("SNAKE GAME",          160, 220, 40, GREEN);
        DrawText("Press ENTER to start", 145, 290, 20, LIGHTGRAY);
        DrawText("WASD / Arrow Keys",    165, 320, 18, DARKGRAY);
        EndDrawing();
        return;
    }

    if (g->state == STATE_GAMEOVER) {
        char buf[64];
        sprintf(buf, "Score: %d", g->score);
        DrawText("GAME OVER",             185, 230, 36, RED);
        DrawText(buf,                     240, 280, 22, WHITE);
        DrawText("Press ENTER to retry",  148, 320, 20, LIGHTGRAY);
        EndDrawing();
        return;
    }

    for (int x = 0; x <= GRID_W; x++)
        DrawLine(x * CELL_SIZE, 0, x * CELL_SIZE, GRID_H * CELL_SIZE,
                 (Color){50, 50, 50, 255});
    for (int y = 0; y <= GRID_H; y++)
        DrawLine(0, y * CELL_SIZE, GRID_W * CELL_SIZE, y * CELL_SIZE,
                 (Color){50, 50, 50, 255});

    for (int i = 0; i < g->snake.length; i++) {
        Color c = (i == 0) ? (Color){100, 220, 100, 255}
                           : (Color){60,  160,  60, 255};
        DrawRectangle(g->snake.body[i].x * CELL_SIZE + 1,
                      g->snake.body[i].y * CELL_SIZE + 1,
                      CELL_SIZE - 2, CELL_SIZE - 2, c);
    }

    DrawRectangle(g->food.x * CELL_SIZE + 2,
                  g->food.y * CELL_SIZE + 2,
                  CELL_SIZE - 4, CELL_SIZE - 4, GREEN);

    if (g->specialFood.active) {
        Color sc = FoodColor(g->specialFood.type);
        DrawRectangle(g->specialFood.x * CELL_SIZE + 2,
                      g->specialFood.y * CELL_SIZE + 2,
                      CELL_SIZE - 4, CELL_SIZE - 4, sc);
        DrawRectangleLines(g->specialFood.x * CELL_SIZE + 1,
                           g->specialFood.y * CELL_SIZE + 1,
                           CELL_SIZE - 2, CELL_SIZE - 2, WHITE);
    }

    char buf[32];
    sprintf(buf, "Score: %d", g->score);
    DrawText(buf, 8, 8, 18, WHITE);

    if (g->moveInterval <= SPEED_INTERVAL)
        DrawText("FAST!", 500, 8, 18, RED);
    else if (g->moveInterval >= SLOW_INTERVAL)
        DrawText("SLOW~", 500, 8, 18, SKYBLUE);

    EndDrawing();
}