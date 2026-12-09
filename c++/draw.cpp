#include "../header_files/draw.h"

void draw(const PhysicsData& data, const renderData& render, int count)
{
    DrawTexture(render.shipTexture, 
    static_cast<float>(data.position[0].x - render.shipTexture.width), 
    static_cast<float>(data.position[0].y - render.shipTexture.height), 
    WHITE);
}