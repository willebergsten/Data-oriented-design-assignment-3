#pragma once
#include "../ext/raylib/include/raylib.h"

const int screenWidth = 800;
const int screenHeight = 600;

const int shipCount = 1;
const int asteroidCount = 7;
const int bulletCount = 7;
const int allEntities = shipCount + asteroidCount + bulletCount;

struct inputData
{
    float thrust;
    float steer;
    bool hyperspace;
    bool shoot;
};

struct shipData
{

};

struct PhysicsData
{
    Vector2 position[allEntities]{};
    Vector2 velocity[allEntities]{};
    Vector2 acceleration[allEntities]{};
    float rotation[allEntities]{};
    float angularVelocity[allEntities]{};
    float radius[allEntities]{};
};

struct renderData
{
    float scale[allEntities]{};
    Texture2D shipTexture = LoadTexture("data/sprites/ship.png");
    Texture2D asteroidTexture = LoadTexture("data/sprites/asteroid.png");
};