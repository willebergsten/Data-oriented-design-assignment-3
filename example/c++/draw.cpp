#include "draw.h"

static void DrawCenteredTexture(Texture2D texture, const PhysicsData& physics, int index, float rotation)
{
    Rectangle source = { 0.0f, 0.0f, static_cast<float>(texture.width), static_cast<float>(texture.height) };
    Rectangle destination = {
        physics.position[index].x,
        physics.position[index].y,
        texture.width * physics.scale[index],
        texture.height * physics.scale[index]
    };
    Vector2 origin = { destination.width * 0.5f, destination.height * 0.5f };
    DrawTexturePro(texture, source, destination, origin, rotation, WHITE);
}

void DrawWorld(const PhysicsData& physics, const renderData& render, const ShipState& ship)
{
    if (ship.alive && physics.active[0] &&
        (ship.invulnerability <= 0.0f || static_cast<int>(ship.invulnerability * 10.0f) % 2 == 0))
    {
        DrawCenteredTexture(render.shipTexture, physics, 0, ship.heading * RAD2DEG);
    }

    for (int i = 1; i < allEntities; ++i)
    {
        if (!physics.active[i]) continue;

        if (physics.type[i] == ENTITY_ASTEROID)
            DrawCenteredTexture(render.asteroidTexture, physics, i, physics.rotation[i]);
        else if (physics.type[i] == ENTITY_BULLET)
            DrawCircleV(physics.position[i], physics.radius[i], YELLOW);
    }

    int remainingAsteroids = 0;
    for (int i = 1; i < 1 + asteroidCount; ++i)
    {
        if (physics.active[i])
            ++remainingAsteroids;
    }
    DrawText(TextFormat("Asteroids: %d", remainingAsteroids), 10, 10, 20, RAYWHITE);
}

void UnloadWorldTextures(renderData& render)
{
    UnloadTexture(render.shipTexture);
    UnloadTexture(render.asteroidTexture);
}
