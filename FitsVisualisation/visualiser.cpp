#include "visualiser.h"
#include <raylib.h>
#include "blockcolors.cpp"

Visualiser::Visualiser()
{
    InitWindow(400, 600, "Tetris");
    SetTargetFPS(60);
}

Visualiser::~Visualiser()
{
    CloseWindow();
}

void Visualiser::DrawGame(RenderSnapshot snap)
{
    snapshot = snap;

    Color darkBlue = { 44, 44, 127, 255 };

    BeginDrawing();
    ClearBackground(darkBlue);

    DrawGrid();
    DrawGridShapes();
    DrawGridBlocks();
    DrawActiveBlock();
    DrawUI();


    EndDrawing();
}

bool Visualiser::ShouldClose()
{
    return WindowShouldClose();
}

void Visualiser::DrawGrid()
{
    int cellSize = 32;
    Color green = { 44, 255, 127, 255 };
    Color black = { 50, 50, 50, 255 };
    for (int row = 0; row < snapshot.grid_height; row++) {
        for (int column = 0; column < snapshot.grid_width; column++) {
            int cellValue = snapshot.grid[row][column];
            if (cellValue == 0) {
                DrawRectangle(column * cellSize + 1, (row + 4) * cellSize + 1, cellSize - 1, cellSize - 1, black);
            }
        }
    }
}

void Visualiser::DrawGridShapes()
{
}

void Visualiser::DrawGridBlocks()
{
    int cellSize = 32;
    for (int row = 0; row < snapshot.grid_height; row++) {
        for (int column = 0; column < snapshot.grid_width; column++) {
            int cellValue = snapshot.grid[row][column];
            if (cellValue != 0) {
                DrawRectangle(column * cellSize + 1, (row + 4) * cellSize + 1, cellSize - 1, cellSize - 1, blockColors[cellValue-1]);
            }
        }
    }
}

void Visualiser::DrawActiveBlock()
{
    Color green = { 44, 255, 127, 255 };
    std::vector<Position> tiles = snapshot.currentBlockTiles;
    int columnOffset = snapshot.currentBlockColumnOffset;
    int rowOffset = snapshot.currentBlockRowOffset;


    for (Position item : tiles) {
        DrawRectangle((item.column+columnOffset) * 32 + 1, (item.row+rowOffset) * 32 + 1, 32 - 1, 32 - 1, green);
    }
}

void Visualiser::DrawUI()
{
    DrawText(TextFormat("Round: %d", snapshot.round+1), 216, 44, 24, RAYWHITE);
    DrawText(TextFormat("Score: %d", snapshot.RoundScore), 216, 84, 24, RAYWHITE);
    DrawText(TextFormat("Total: %d", snapshot.TotalScore), 216, 124, 24, RAYWHITE);
}

//Some draw rect function for drawing squares belonging to blocks
