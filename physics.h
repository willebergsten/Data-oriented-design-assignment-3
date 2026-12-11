#pragma once

#include "game.h"

void InitializeGame(GameData& game);
void UpdatePhysics(GameData& game, const InputData& input, float time_step);
