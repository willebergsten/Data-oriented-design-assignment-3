#pragma once
#include "../ext/raylib/include/raylib.h"
#include "../ext/raylib/include/raymath.h"
#include "../header_files/physics.h"

void StartingPlane(PhysicsData& data, int count)
{
    data.position[0] = { screenWidth / 2.0f, screenHeight / 2.0f };
    for (int i = 1; i < allEntities; ++i)
    {
        data.position[i] = {
            static_cast<float>(GetRandomValue(0, screenWidth - 1)),
            static_cast<float>(GetRandomValue(0, screenHeight - 1))
        };
        data.velocity[i] = { 0.0f, 0.0f };
        data.acceleration[i] = { 0.0f, 0.0f };
        data.rotation[i] = 0.0f;
        data.angularVelocity[i] = 0.0f;
        data.radius[i] = 20.0f;
    }
}




void ShipThrust(PhysicsData& data, inputData& input)
{
    if (!input.thrust)
    {
        data.velocity[0] = { 0.0f, 0.0f };
        data.acceleration[0] = { 0.0f, 0.0f };
        return;
    }

    data.acceleration[0].x = sinf(data.rotation[0]) * data.timeStep;
    data.acceleration[0].y = -cosf(data.rotation[0]) * 2.0f * data.timeStep;
}

void UpdatePhysics(PhysicsData* data, int count, float timeStep)
{
    if (data == nullptr || count <= 0)
    {
        return;
    }

    const int entityCount = count < allEntities ? count : allEntities;
    for (int i = 0; i < entityCount; ++i)
    {
        data[0].position[i].x += data[0].velocity[i].x * timeStep;
        data[0].position[i].y += data[0].velocity[i].y * timeStep;
        data[0].velocity[i].x += data[0].acceleration[i].x * timeStep;
        data[0].velocity[i].y += data[0].acceleration[i].y * timeStep;
        data[0].rotation[i] += data[0].angularVelocity[i] * timeStep;
        data[0].acceleration[i] = { 0.0f, 0.0f };
    }
}