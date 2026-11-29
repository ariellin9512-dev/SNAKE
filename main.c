#include "raylib.h"
#include "game.h"

int main(void) {
    InitWindow(600, 600, "Snake Game");
    SetTargetFPS(60);

    Game g;
    GameInit(&g);

    while (!WindowShouldClose()) {
        GameUpdate(&g);
        GameDraw(&g);
    }

    CloseWindow();
    return 0;
}