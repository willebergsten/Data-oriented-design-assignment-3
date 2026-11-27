#include "ext/raylib/include/raylib.h"
#include "ext/raylib/include/raymath.h"

const int screenWidth = 800;
const int screenHeight = 600;

int main(int argc, char* argv[])
{
    SetConfigFlags(FLAG_MSAA_4X_HINT);
    InitWindow(screenWidth, screenHeight, "Asteroids");
    SetTargetFPS(60);
    
    while (!WindowShouldClose())
    {
        BeginDrawing();
        ClearBackground(BLACK);

        DrawText("Hello World!", screenWidth / 2 - 80, screenHeight / 2, 32, WHITE);

        EndDrawing();
    }

    CloseWindow();
    return 0;
}
