#include "collision.h"

void CheckCollisions(PhysicsData& physics, ShipState& ship)
{
    if (ship.alive && ship.invulnerability <= 0.0f && physics.active[0])
    {
        for (int asteroid = 1; asteroid < 1 + asteroidCount; ++asteroid)
        {
            if (!physics.active[asteroid]) continue;

            float dx = physics.position[0].x - physics.position[asteroid].x;
            float dy = physics.position[0].y - physics.position[asteroid].y;
            float distanceSquared = dx * dx + dy * dy;
            float radii = physics.radius[0] + physics.radius[asteroid];

            if (distanceSquared < radii * radii)
            {
                ship.alive = false;
                ship.respawnTimer = 1.5f;
                physics.active[0] = false;
                physics.velocity[0] = {};
                physics.acceleration[0] = {};
                break;
            }
        }
    }

    for (int bullet = 1 + asteroidCount; bullet < allEntities; ++bullet)
    {
        if (!physics.active[bullet]) continue;

        for (int asteroid = 1; asteroid < 1 + asteroidCount; ++asteroid)
        {
            if (!physics.active[asteroid]) continue;

            float dx = physics.position[bullet].x - physics.position[asteroid].x;
            float dy = physics.position[bullet].y - physics.position[asteroid].y;
            float distanceSquared = dx * dx + dy * dy;
            float radii = physics.radius[bullet] + physics.radius[asteroid];

            if (distanceSquared < radii * radii)
            {
                physics.active[bullet] = false;
                physics.active[asteroid] = false;
                break;
            }
        }
    }
}
