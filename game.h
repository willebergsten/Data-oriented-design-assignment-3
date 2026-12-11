#pragma once

#include "ext/raylib/include/raylib.h"
#include "ext/raylib/include/raymath.h"

const int screenWidth = 1200;
const int screenHeight = 1000;

const int asteroidCapacity = 20;
const int bulletCapacity = 100;

struct InputData
{
    bool thrust;
    float angularVelocity;
    bool hyperSpace;
    bool shoot;
};

struct ShipData
{
    Vector2 position;
    Vector2 velocity;
    Vector2 acceleration;
    float rotation;
    float angularVelocity;
    float radius;
    float hyperspaceCooldown;
    float invulnerability;
    float respawnTimer;
    float shootCooldown;
    bool alive;
};

struct AsteroidData
{
    Vector2 position;
    Vector2 velocity;
    float rotation;
    float angularVelocity;
    float radius;
    bool alive;
};

struct BulletData
{
    Vector2 position;
    Vector2 velocity;
    float radius;
    float lifeTime;
    bool alive;
};

struct AsteroidPool
{
    AsteroidData items[asteroidCapacity];
};

struct BulletList
{
    BulletData items[bulletCapacity];
};

struct GameData
{
    ShipData ship;
    AsteroidPool asteroids;
    BulletList bullets;
};
