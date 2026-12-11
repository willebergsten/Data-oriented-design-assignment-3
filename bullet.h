#pragma once

#include "game.h"

void InitializeBullets(BulletList& list);
void UpdateBullets(BulletList& list, const InputData& input, ShipData& ship, float time_step);
void DrawBullets(const BulletList& list);
