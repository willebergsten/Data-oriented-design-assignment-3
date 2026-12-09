#include "ext/raylib/include/raylib.h"
#include "ext/raylib/include/raymath.h"
#include "header_files/data.h"
#include "header_files/draw.h"
#include "header_files/input.h"
#include "header_files/physics.h"

int main(int argc, char* argv[])
{
    SetConfigFlags(FLAG_MSAA_4X_HINT);
    InitWindow(screenWidth, screenHeight, "Asteroids");
    SetTargetFPS(60);

    PhysicsData data{};
    renderData render{};
    inputData input{};

    StartingPlane(data, allEntities);

    while (!WindowShouldClose())
    {
        HandleInput(input);
        ShipThrust(data, input, data.timeStep);
        UpdatePhysics(&data, allEntities, data.timeStep);

        BeginDrawing();
        ClearBackground(BLACK);
        draw(data, render, shipCount);

        EndDrawing();
    }

    UnloadTexture(render.shipTexture);
    UnloadTexture(render.asteroidTexture);
    CloseWindow();
    return 0;
}
