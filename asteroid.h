#pragma once

#include "game.h"

void InitializeAsteroids(AsteroidPool& pool, const ShipData& ship);
void UpdateAsteroids(AsteroidPool& pool, float time_step);
void DrawAsteroids(const AsteroidPool& pool);
void InitializeAsteroidTexture();
void UnloadAsteroidTexture();
