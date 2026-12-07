#pragma once
#include "data.h"

void InitializeWorld(PhysicsData& physics, renderData& render, ShipState& ship);
void UpdatePhysics(PhysicsData& physics, ShipState& ship, const inputData& input, float timeStep);
