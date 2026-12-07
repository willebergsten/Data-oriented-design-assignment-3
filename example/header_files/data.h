#pragma once
#include "../../ext/raylib/include/raylib.h"

const int screenWidth = 800;
const int screenHeight = 600;

const int shipCount = 1;
const int asteroidCount = 7;
const int bulletCount = 100;
const int allEntities = shipCount + asteroidCount + bulletCount;

struct inputData
{
    float thrust;
    float steer;
    bool hyperspace;
    bool shoot;
};

struct PhysicsData
{
    Vector2 position[allEntities]{};
    Vector2 velocity[allEntities]{};
    Vector2 acceleration[allEntities]{};
    float rotation[allEntities]{};
    float angularVelocity[allEntities]{};
    float radius[allEntities]{};
    float scale[allEntities]{};
    bool active[allEntities]{};
    int type[allEntities]{};
};

struct renderData
{
    Texture2D shipTexture{};
    Texture2D asteroidTexture{};
};

enum EntityType
{
    ENTITY_NONE = 0,
    ENTITY_SHIP = 1,
    ENTITY_ASTEROID = 2,
    ENTITY_BULLET = 3
};

struct ShipState
{
    float heading = 0.0f;
    float hyperspaceCooldown = 0.0f;
    float invulnerability = 0.0f;
    float respawnTimer = 0.0f;
    bool alive = true;
};
