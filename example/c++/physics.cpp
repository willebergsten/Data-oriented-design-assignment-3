#include "physics.h"
#include <cmath>
#include <cstdlib>

static float RandomFloat(float minimum, float maximum)
{
    return minimum + static_cast<float>(rand()) / static_cast<float>(RAND_MAX) * (maximum - minimum);
}

static void WrapEntity(PhysicsData& physics, int index)
{
    float radius = physics.radius[index];
    if (physics.position[index].x < -radius) physics.position[index].x = screenWidth + radius;
    if (physics.position[index].x > screenWidth + radius) physics.position[index].x = -radius;
    if (physics.position[index].y < -radius) physics.position[index].y = screenHeight + radius;
    if (physics.position[index].y > screenHeight + radius) physics.position[index].y = -radius;
}

void InitializeWorld(PhysicsData& physics, renderData& render, ShipState& ship)
{
    render.shipTexture = LoadTexture("data/sprites/ship.png");
    render.asteroidTexture = LoadTexture("data/sprites/asteroid.png");
    physics = PhysicsData{};
    ship = ShipState{};

    physics.active[0] = true;
    physics.type[0] = ENTITY_SHIP;
    physics.position[0] = { screenWidth * 0.5f, screenHeight * 0.5f };
    physics.radius[0] = 15.0f;
    physics.scale[0] = 0.8f;

    for (int i = 1; i < 1 + asteroidCount; ++i)
    {
        float asteroidScale = RandomFloat(0.6f, 1.1f);
        physics.active[i] = true;
        physics.type[i] = ENTITY_ASTEROID;
        physics.position[i] = {
            RandomFloat(0.0f, static_cast<float>(screenWidth)),
            RandomFloat(0.0f, static_cast<float>(screenHeight))
        };
        physics.velocity[i] = {
            RandomFloat(-65.0f, 65.0f),
            RandomFloat(-65.0f, 65.0f)
        };
        physics.rotation[i] = RandomFloat(0.0f, 360.0f);
        physics.angularVelocity[i] = RandomFloat(-90.0f, 90.0f);
        physics.scale[i] = asteroidScale;
        physics.radius[i] = 32.0f * asteroidScale;
    }

    for (int i = 1 + asteroidCount; i < allEntities; ++i)
    {
        physics.type[i] = ENTITY_BULLET;
        physics.active[i] = false;
    }
}

static void UpdateTimers(ShipState& ship, float timeStep)
{
    if (ship.hyperspaceCooldown > 0.0f)
        ship.hyperspaceCooldown -= timeStep;
    if (ship.invulnerability > 0.0f)
        ship.invulnerability -= timeStep;

    if (!ship.alive)
    {
        ship.respawnTimer -= timeStep;
    }
}

static void FireBullet(PhysicsData& physics, const ShipState& ship)
{
    int bulletIndex = -1;
    for (int i = 1 + asteroidCount; i < allEntities; ++i)
    {
        if (!physics.active[i])
        {
            bulletIndex = i;
            break;
        }
    }
    if (bulletIndex < 0) return;

    physics.active[bulletIndex] = true;
    physics.position[bulletIndex] = {
        physics.position[0].x + sinf(ship.heading) * 20.0f,
        physics.position[0].y - cosf(ship.heading) * 20.0f
    };
    physics.velocity[bulletIndex] = {
        physics.velocity[0].x + sinf(ship.heading) * 360.0f,
        physics.velocity[0].y - cosf(ship.heading) * 360.0f
    };
    physics.acceleration[bulletIndex] = {};
    physics.radius[bulletIndex] = 4.0f;
    physics.scale[bulletIndex] = 1.0f;
}

void UpdatePhysics(PhysicsData& physics, ShipState& ship, const inputData& input, float timeStep)
{
    UpdateTimers(ship, timeStep);

    if (!ship.alive && ship.respawnTimer <= 0.0f)
    {
        ship.alive = true;
        ship.invulnerability = 2.0f;
        ship.hyperspaceCooldown = 0.0f;
        physics.active[0] = true;
        physics.position[0] = { screenWidth * 0.5f, screenHeight * 0.5f };
        physics.velocity[0] = {};
        physics.acceleration[0] = {};
        ship.heading = 0.0f;
    }

    if (ship.alive)
    {
        physics.active[0] = true;
        ship.heading += input.steer * 3.0f * timeStep;

        if (input.thrust > 0.0f)
        {
            physics.acceleration[0].x += 220.0f * sinf(ship.heading) * timeStep;
            physics.acceleration[0].y -= 220.0f * cosf(ship.heading) * timeStep;
        }

        if (input.hyperspace && ship.hyperspaceCooldown <= 0.0f)
        {
            physics.position[0].x = RandomFloat(20.0f, screenWidth - 20.0f);
            physics.position[0].y = RandomFloat(20.0f, screenHeight - 20.0f);
            physics.velocity[0] = {};
            ship.hyperspaceCooldown = 1.5f;
            ship.invulnerability = 1.0f;
        }

        if (input.shoot)
            FireBullet(physics, ship);
    }
    else
    {
        physics.active[0] = false;
    }

    for (int i = 0; i < allEntities; ++i)
    {
        if (!physics.active[i]) continue;

        physics.position[i].x += physics.velocity[i].x * timeStep;
        physics.position[i].y += physics.velocity[i].y * timeStep;
        physics.velocity[i].x += physics.acceleration[i].x;
        physics.velocity[i].y += physics.acceleration[i].y;
        physics.rotation[i] += physics.angularVelocity[i] * timeStep;
        physics.acceleration[i] = {};

        if (physics.type[i] == ENTITY_BULLET &&
            (physics.position[i].x < 0.0f || physics.position[i].x > screenWidth ||
             physics.position[i].y < 0.0f || physics.position[i].y > screenHeight))
        {
            physics.active[i] = false;
            continue;
        }

        if (physics.type[i] == ENTITY_SHIP || physics.type[i] == ENTITY_ASTEROID)
            WrapEntity(physics, i);
    }
}
