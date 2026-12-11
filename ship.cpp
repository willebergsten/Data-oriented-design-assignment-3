#include "ship.h"

static Texture2D shipTexture = {};

static void Wrap(Vector2& p, float margin)
{
    if (p.x < -margin) p.x = screenWidth + margin;
    if (p.x > screenWidth + margin) p.x = -margin;
    if (p.y < -margin) p.y = screenHeight + margin;
    if (p.y > screenHeight + margin) p.y = -margin;
}

void InitializeShip(ShipData& ship)
{
    ship = {};
    ship.position = { screenWidth / 2.0f, screenHeight / 2.0f };
    ship.radius = 18;
    ship.invulnerability = 1.5f;
}

void InitializeShipTexture()
{
    shipTexture = LoadTexture("data/sprites/ship.png");
    if (!shipTexture.id)
        shipTexture = LoadTexture("../data/sprites/ship.png");
}

void UpdateShip(ShipData& ship, const InputData& input, float dt)
{
    if (!ship.alive)
    {
        ship.respawnTimer -= dt;
        if (ship.respawnTimer <= 0)
        {
            ship.position = { screenWidth / 2.0f, screenHeight / 2.0f };
            ship.velocity = {};
            ship.acceleration = {};
            ship.rotation = ship.angularVelocity = 0;
            ship.invulnerability = 2;
            ship.alive = true;
        }
        return;
    }

    ship.acceleration = {};
    ship.angularVelocity = input.angularVelocity;
    ship.shootCooldown = fmaxf(ship.shootCooldown - dt, 0);

    if (input.thrust)
    {
        Vector2 direction =
            Vector2Rotate({ 0, -1 }, ship.rotation * DEG2RAD);
        ship.acceleration = Vector2Scale(direction, 180);
    }

    ship.velocity =
        Vector2Add(ship.velocity, Vector2Scale(ship.acceleration, dt));
    ship.position =
        Vector2Add(ship.position, Vector2Scale(ship.velocity, dt));
    ship.rotation += ship.angularVelocity * dt;
    if (ship.rotation >= 360) ship.rotation -= 360;
    if (ship.rotation < 0) ship.rotation += 360;

    ship.invulnerability = fmaxf(ship.invulnerability - dt, 0);
    ship.hyperspaceCooldown = fmaxf(ship.hyperspaceCooldown - dt, 0);
    if (input.hyperSpace && ship.hyperspaceCooldown <= 0)
    {
        ship.position = {
            static_cast<float>(GetRandomValue(40, screenWidth - 40)),
            static_cast<float>(GetRandomValue(40, screenHeight - 40))
        };
        ship.velocity = {};
        ship.hyperspaceCooldown = 1.5f;
        ship.invulnerability = 1;
    }
    Wrap(ship.position, ship.radius);
}

void DrawShip(const ShipData& ship)
{
    if (!ship.alive || !shipTexture.id) return;

    float longest = static_cast<float>(
        shipTexture.width > shipTexture.height
            ? shipTexture.width : shipTexture.height);
    float scale = 2 * ship.radius / longest;
    Vector2 size = { shipTexture.width * scale, shipTexture.height * scale };
    Rectangle source = { 0, 0, (float)shipTexture.width,
                         (float)shipTexture.height };
    DrawTexturePro(shipTexture, source,
                   { ship.position.x, ship.position.y, size.x, size.y },
                   { size.x / 2, size.y / 2 }, ship.rotation, WHITE);
}

void UnloadShipTexture()
{
    if (shipTexture.id) UnloadTexture(shipTexture);
}
