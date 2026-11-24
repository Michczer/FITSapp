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
    Color green = { 44, 255, 127, 255 };
    Color black = { 50, 50, 50, 255 };
    int cellSize = 32;
    BeginDrawing();
    ClearBackground(darkBlue);

    for (int row = 0; row < snap.grid_height; row++) {
        for (int column = 0; column < snap.grid_width; column++) {
            int cellValue = snap.grid[row][column];
            if (cellValue == 0) {
                DrawRectangle(column * cellSize + 1, row * cellSize + 1, cellSize - 1, cellSize - 1, black);
            }
            else {
                DrawRectangle(column * cellSize + 1, row * cellSize + 1, cellSize - 1, cellSize - 1, green);
            }

        }
    }


    EndDrawing();
}
