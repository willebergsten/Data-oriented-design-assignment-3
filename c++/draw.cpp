#include "draw.h"

void draw(const PhysicsData& data, const renderData& render, int count)
{
    if (count <= 0)
    {
        return;
    }

    DrawTexture(
        render.shipTexture,
        static_cast<int>(data.position[0].x - render.shipTexture.width / 2.0f),
        static_cast<int>(data.position[0].y - render.shipTexture.height / 2.0f),
        WHITE
    );
}