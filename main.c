#include "raylib.h"
#include "game.h"
#include "serial.h"

int main(int argc, char *argv[]) {
    const char *port = (argc > 1) ? argv[1] : "COM3";

    InitWindow(600, 600, "Snake Game");
    SetTargetFPS(60);

    Game g;
    GameInit(&g);
    g.remote = SerialOpen(port);

    while (!WindowShouldClose()) {
        GameUpdate(&g);
        GameDraw(&g);
    }

    SerialClose();
    CloseWindow();
    return 0;
}
