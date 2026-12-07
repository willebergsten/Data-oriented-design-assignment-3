#pragma once
#include "raymath.h"
#include "physics.h"

void StartingPlane(PhysicsData& data, int count)
{
    data.position[0] = { screenWidth / 2.0f, screenHeight / 2.0f };
    for (int i = 1; i < allEntities; ++i)
    {
        data.position[i] = { GetRandomValue(0, screenWidth - 1), GetRandomValue(0, screenHeight - 1) };
        data.velocity[i] = { 0.0f, 0.0f };
        data.acceleration[i] = { 0.0f, 0.0f };
        data.rotation[i] = 0.0f;
        data.angularVelocity[i] = 0.0f;
        data.radius[i] = 20.0f;
    }
}




void ShipThrust(PhysicsData& data, inputData& input)
{
    if (input.thrust == true)
    {
        data.acceleration[0].x = cosf(data.rotation[0]) * GetFrameTime();
        data.acceleration[0].y = sinf(data.rotation[0]) * GetFrameTime();
    }
    else
    {
        data.acceleration[0].x = 0.0f;
        data.acceleration[0].y = 0.0f;
    }
}