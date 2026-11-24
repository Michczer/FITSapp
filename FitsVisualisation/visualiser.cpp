#include "visualiser.h"
#include <raylib.h>

Visualiser::Visualiser()
{
    InitWindow(300, 600, "Tetris");
    SetTargetFPS(60);
}

Visualiser::~Visualiser()
{
    CloseWindow();
}

void Visualiser::DrawGame(RenderSnapshot snap)
{
    Color darkBlue = { 44, 44, 127, 255 };
    BeginDrawing();
    ClearBackground(darkBlue);
    EndDrawing();
}
