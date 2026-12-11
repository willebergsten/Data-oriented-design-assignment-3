#include "physics.h"
#include "ship.h"
#include "asteroid.h"
#include "bullet.h"

void InitializeGame(GameData& game)
{
    InitializeShip(game.ship);
    InitializeAsteroids(game.asteroids, game.ship);
    InitializeBullets(game.bullets);
}

void UpdatePhysics(GameData& game, const InputData& input, float dt)
{
    UpdateShip(game.ship, input, dt);
    UpdateAsteroids(game.asteroids, dt);
    UpdateBullets(game.bullets, input, game.ship, dt);
}
