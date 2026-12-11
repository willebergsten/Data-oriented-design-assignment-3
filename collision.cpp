#include "collision.h"

static float RandomFloat(float min, float max)
{
    return min + (float)GetRandomValue(0, 10000) / 10000 * (max - min);
}

static void Split(AsteroidPool& pool, int index)
{
    AsteroidData& asteroid = pool.items[index];
    if (asteroid.radius <= 16) return;

    int other = -1;
    for (int i = 0; i < asteroidCapacity; ++i)
        if (!pool.items[i].alive) { other = i; break; }
    if (other < 0) return;

    float radius = asteroid.radius * 0.6f;
    if (radius < 12) radius = 12;
    Vector2 position = asteroid.position;

    for (int i : { index, other })
    {
        AsteroidData& child = pool.items[i];
        float angle = RandomFloat(0, 360) * DEG2RAD;
        child.position = position;
        child.velocity = Vector2Scale(
            Vector2Rotate({ 1, 0 }, angle), RandomFloat(55, 95));
        child.rotation = RandomFloat(0, 360);
        child.angularVelocity = RandomFloat(-120, 120);
        child.radius = radius;
        child.alive = true;
    }
    asteroid.velocity = Vector2Rotate(asteroid.velocity, 45 * DEG2RAD);
    pool.items[other].velocity =
        Vector2Rotate(pool.items[other].velocity, -45 * DEG2RAD);
}

void CheckCollisions(GameData& game)
{
    ShipData& ship = game.ship;
    if (ship.alive && ship.invulnerability <= 0)
    {
        for (int i = 0; i < asteroidCapacity; ++i)
        {
            AsteroidData& asteroid = game.asteroids.items[i];
            if (asteroid.alive &&
                CheckCollisionCircles(ship.position, ship.radius,
                                      asteroid.position, asteroid.radius))
            {
                ship.alive = false;
                ship.respawnTimer = 1.5f;
                ship.velocity = {};
                break;
            }
        }
    }

    for (int b = 0; b < bulletCapacity; ++b)
    {
        BulletData& bullet = game.bullets.items[b];
        if (!bullet.alive) continue;

        for (int a = 0; a < asteroidCapacity; ++a)
        {
            AsteroidData& asteroid = game.asteroids.items[a];
            if (asteroid.alive &&
                CheckCollisionCircles(bullet.position, bullet.radius,
                                      asteroid.position, asteroid.radius))
            {
                bullet.alive = false;
                if (asteroid.radius <= 16) asteroid.alive = false;
                else Split(game.asteroids, a);
                break;
            }
        }
    }
}
