#pragma once
#include "../ext/raylib/include/raylib.h"

const int screenWidth = 1600;
const int screenHeight = 1200;

const int shipCount = 1;
const int asteroidCount = 7;
const int bulletCount = 7;
const int allEntities = shipCount + asteroidCount + bulletCount;

struct inputData
{
    bool thrust;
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

    const float timeStep = GetFrameTime();
};

struct renderData
{
    float scale[allEntities]{};
    Texture2D shipTexture = LoadTexture("../data/sprites/ship.png");
    Texture2D asteroidTexture = LoadTexture("../data/sprites/asteroid.png");
};