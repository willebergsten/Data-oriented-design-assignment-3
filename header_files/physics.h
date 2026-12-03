#pragma once
#include "../ext/raylib/include/raylib.h"
#include "data.h"

void UpdatePhysics(PhysicsData* data, int count, float timeStep);
void HandleInput(const inputData& input, shipData& ship);