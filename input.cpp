#include "input.h"

void HandleInput(InputData& input)
{
    input.thrust = IsKeyDown(KEY_W) || IsKeyDown(KEY_UP);
    bool rotateLeft = IsKeyDown(KEY_A) || IsKeyDown(KEY_LEFT);
    bool rotateRight = IsKeyDown(KEY_D) || IsKeyDown(KEY_RIGHT);
    input.angularVelocity = 0.0f;
    if (rotateLeft) 
    {
        input.angularVelocity -= 220.0f;
    }
    if (rotateRight) 
    {
        input.angularVelocity += 220.0f;
    }
    input.hyperSpace = IsKeyPressed(KEY_SPACE);
    input.shoot = IsKeyPressed(KEY_ENTER) || IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
}
