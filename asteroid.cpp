#include "asteroid.h"

static Texture2D asteroidTexture = {};

static float RandomFloat(float min, float max)
{
    return min + (float)GetRandomValue(0, 10000) / 10000 * (max - min);
}

static void Wrap(Vector2& p, float margin)
{
    if (p.x < -margin) p.x = screenWidth + margin;
    if (p.x > screenWidth + margin) p.x = -margin;
    if (p.y < -margin) p.y = screenHeight + margin;
    if (p.y > screenHeight + margin) p.y = -margin;
}

static void Spawn(AsteroidData& asteroid, float radius, Vector2 position)
{
    asteroid.position = position;
    float angle = RandomFloat(0, 360) * DEG2RAD;
    float speed = RandomFloat(35, 75);
    asteroid.velocity =
        Vector2Scale(Vector2Rotate({ 1, 0 }, angle), speed);
    asteroid.rotation = RandomFloat(0, 360);
    asteroid.angularVelocity = RandomFloat(-90, 90);
    asteroid.radius = radius;
    asteroid.alive = true;
}

static void DrawWrapped(const AsteroidData& asteroid)
{
    if (!asteroidTexture.id) return;

    float longest = static_cast<float>(
        asteroidTexture.width > asteroidTexture.height
            ? asteroidTexture.width : asteroidTexture.height);
    float scale = asteroid.radius * 2 / longest;
    Vector2 size = { asteroidTexture.width * scale,
                     asteroidTexture.height * scale };
    Rectangle source = { 0, 0, (float)asteroidTexture.width,
                         (float)asteroidTexture.height };
    Vector2 origin = { size.x / 2, size.y / 2 };

    float xs[2] = { asteroid.position.x, asteroid.position.x };
    float ys[2] = { asteroid.position.y, asteroid.position.y };
    int xc = 1, yc = 1;
    if (asteroid.position.x < size.x / 2) xs[xc++] += screenWidth;
    else if (asteroid.position.x > screenWidth - size.x / 2) xs[xc++] -= screenWidth;
    if (asteroid.position.y < size.y / 2) ys[yc++] += screenHeight;
    else if (asteroid.position.y > screenHeight - size.y / 2) ys[yc++] -= screenHeight;

    for (int x = 0; x < xc; ++x)
        for (int y = 0; y < yc; ++y)
            DrawTexturePro(asteroidTexture, source,
                           { xs[x], ys[y], size.x, size.y },
                           origin, asteroid.rotation, WHITE);
}

void InitializeAsteroids(AsteroidPool& pool, const ShipData& ship)
{
    for (int i = 0; i < asteroidCapacity; ++i)
    {
        Vector2 position;
        do
            position = { RandomFloat(0, screenWidth), RandomFloat(0, screenHeight) };
        while (Vector2Distance(position, ship.position) < 180);
        Spawn(pool.items[i], RandomFloat(24, 34), position);
    }
}

void UpdateAsteroids(AsteroidPool& pool, float dt)
{
    for (int i = 0; i < asteroidCapacity; ++i)
    {
        AsteroidData& asteroid = pool.items[i];
        if (!asteroid.alive) continue;
        asteroid.position =
            Vector2Add(asteroid.position, Vector2Scale(asteroid.velocity, dt));
        asteroid.rotation += asteroid.angularVelocity * dt;
        Wrap(asteroid.position, asteroid.radius);
    }
}

void DrawAsteroids(const AsteroidPool& pool)
{
    for (int i = 0; i < asteroidCapacity; ++i)
        if (pool.items[i].alive) DrawWrapped(pool.items[i]);
}

void InitializeAsteroidTexture()
{
    asteroidTexture = LoadTexture("data/sprites/asteroid.png");
    if (!asteroidTexture.id)
        asteroidTexture = LoadTexture("../data/sprites/asteroid.png");
}

void UnloadAsteroidTexture()
{
    if (asteroidTexture.id) UnloadTexture(asteroidTexture);
}
