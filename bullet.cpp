#include "bullet.h"

static int FindFreeBullet(BulletList& list)
{
    for (int i = 0; i < bulletCapacity; ++i)
        if (!list.items[i].alive) return i;
    return -1;
}

void InitializeBullets(BulletList& list)
{
    for (int i = 0; i < bulletCapacity; ++i) list.items[i].alive = false;
}

void UpdateBullets(BulletList& list, const InputData& input,
                   ShipData& ship, float dt)
{
    if (input.shoot && ship.alive && ship.shootCooldown <= 0)
    {
        int i = FindFreeBullet(list);
        if (i >= 0)
        {
            BulletData& bullet = list.items[i];
            Vector2 direction =
                Vector2Rotate({ 0, -1 }, ship.rotation * DEG2RAD);
            bullet.position =
                ship.position + Vector2Scale(direction, ship.radius + 5);
            bullet.velocity =
                ship.velocity + Vector2Scale(direction, 500);
            bullet.radius = 4;
            bullet.lifeTime = 1.6f;
            bullet.alive = true;
            ship.shootCooldown = 0.18f;
        }
    }

    for (int i = 0; i < bulletCapacity; ++i)
    {
        BulletData& bullet = list.items[i];
        if (!bullet.alive) continue;

        bullet.position =
            Vector2Add(bullet.position, Vector2Scale(bullet.velocity, dt));
        bullet.lifeTime -= dt;
        if (bullet.lifeTime <= 0 ||
            bullet.position.x < -bullet.radius ||
            bullet.position.x > screenWidth + bullet.radius ||
            bullet.position.y < -bullet.radius ||
            bullet.position.y > screenHeight + bullet.radius)
            bullet.alive = false;
    }
}

void DrawBullets(const BulletList& list)
{
    for (int i = 0; i < bulletCapacity; ++i)
        if (list.items[i].alive)
            DrawCircleV(list.items[i].position, list.items[i].radius, WHITE);
}
