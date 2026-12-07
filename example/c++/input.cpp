#include "input.h"

static float GetThrustInput()
{
    if (IsKeyDown(KEY_UP) || IsKeyDown(KEY_W))
    {
        return 1.0f;
    }
    return 0.0f;
}

static float GetSteerInput()
{
    if (IsKeyDown(KEY_RIGHT) || IsKeyDown(KEY_D))
    {
        return 1.0f;
    }
    else if (IsKeyDown(KEY_LEFT) || IsKeyDown(KEY_A))
    {
        return -1.0f;
    }
    return 0.0f;
}

static bool GetHyperspaceInput()
{
    return IsKeyPressed(KEY_SPACE);
}

static bool GetShootInput()
{
    return IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_E);
}

void HandleInput(inputData& input)
{
    input.thrust = GetThrustInput();
    input.steer = GetSteerInput();
    input.hyperspace = GetHyperspaceInput();
    input.shoot = GetShootInput();
}
