#include "../header_files/input.h"

static bool GetThrustInput()
{
    if (IsKeyDown(KEY_UP) || IsKeyDown(KEY_W))
    {
        return true;
    }
    return false;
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
    if (IsKeyPressed(KEY_SPACE))
    {
        return true;
    }
    return false;
}

static bool GetShootInput()
{
    if (IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_E))
    {
        return true;
    }
    return false;
}

void HandleInput(inputData& input)
{
    input.thrust = GetThrustInput();
    input.steer = GetSteerInput();
    input.hyperspace = GetHyperspaceInput();
    input.shoot = GetShootInput();
}