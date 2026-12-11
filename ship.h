#pragma once

#include "game.h"

void InitializeShip(ShipData& ship);
void InitializeShipTexture();
void UpdateShip(ShipData& ship, const InputData& input, float time_step);
void DrawShip(const ShipData& ship);
void UnloadShipTexture();
