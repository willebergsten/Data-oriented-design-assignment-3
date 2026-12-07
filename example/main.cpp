#include "../ext/raylib/include/raylib.h"
#include "header_files/data.h"
#include "header_files/draw.h"
#include "header_files/input.h"
#include "header_files/physics.h"
#include "header_files/collision.h"

int main()
{
    SetConfigFlags(FLAG_MSAA_4X_HINT);
    InitWindow(screenWidth, screenHeight, "Asteroids - reference example");
    SetTargetFPS(60);

    PhysicsData physics{};
    renderData render{};
    inputData input{};
    ShipState ship{};
    InitializeWorld(physics, render, ship);

    while (!WindowShouldClose())
    {
        float timeStep = GetFrameTime();
        HandleInput(input);
        UpdatePhysics(physics, ship, input, timeStep);
        CheckCollisions(physics, ship);

        BeginDrawing();
        ClearBackground(BLACK);
        DrawWorld(physics, render, ship);
        EndDrawing();
    }

    UnloadWorldTextures(render);
    CloseWindow();
    return 0;
}
