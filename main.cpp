#include "game.h"
#include "input.h"
#include "physics.h"
#include "collision.h"
#include "ship.h"
#include "asteroid.h"
#include "bullet.h"

int main()
{
    SetConfigFlags(FLAG_MSAA_4X_HINT);
    InitWindow(screenWidth, screenHeight, "Asteroids");
    SetTargetFPS(60);

    GameData game = {};
    InputData input = {};
    InitializeShipTexture();
    InitializeAsteroidTexture();
    InitializeGame(game);

    bool win = false;
    while (!WindowShouldClose())
    {
        if (!win)
        {
            float dt = GetFrameTime();
            HandleInput(input);
            UpdatePhysics(game, input, dt);
            CheckCollisions(game);

            win = true;
            for (int i = 0; i < asteroidCapacity; ++i)
                if (game.asteroids.items[i].alive) win = false;
        }

        BeginDrawing();
        ClearBackground(BLACK);
        if (win)
        {
            const char* message = "YOU WIN!";
            int width = MeasureText(message, 40);
            DrawText(message, (screenWidth - width) / 2,
                     (screenHeight - 40) / 2, 40, WHITE);
        }
        else
        {
            DrawShip(game.ship);
            DrawAsteroids(game.asteroids);
            DrawBullets(game.bullets);
        }
        EndDrawing();
    }

    UnloadShipTexture();
    UnloadAsteroidTexture();
    CloseWindow();
    return 0;
}
