#pragma once
#include "data.h"

void StartingPlane(PhysicsData& data, int count);
void UpdatePhysics(PhysicsData* data, int count, float timeStep);
void ShipThrust(PhysicsData& data, inputData& input);