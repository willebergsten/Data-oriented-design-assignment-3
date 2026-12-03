#pragma once
#include "../ext/raylib/include/raylib.h"

const int screenWidth = 800;
const int screenHeight = 600;

const int shipCount = 1;
const int asteroidCount = 7;
const int bulletCount = 7;
const int maxEntities = shipCount + asteroidCount + bulletCount;

struct inputData
{
    bool thrust = false;
    float steer = 0.0f;
    bool hyperspace = false;
    bool shoot = false;
};

struct shipData
{
    
};

struct PhysicsData
{
    Vector2 position[maxEntities]{};
    Vector2 velocity[maxEntities]{};
    Vector2 acceleration[maxEntities]{};
    float rotation[maxEntities]{};
    float angularVelocity[maxEntities]{};
    float radius[maxEntities]{};
};

struct renderData
{
    float scale[maxEntities]{};
    Texture2D shipTexture{};
    Texture2D asteroidTexture{};
};